/* NAT-013 / NET-009: sample actual frame-end continuations, never manufacture
 * a pass flag, guest return address, CPU clock or completion result. */
static void coop_continuation_check(void) {
  const size_t cap=2u*1024u*1024u,rs=X2CoopRuntimeStateSize();
  uint8_t *start=malloc(cap),*expected=malloc(cap),*actual=malloc(cap),*state=malloc(rs);
  uint32_t seen[96];unsigned count=0,observed[7]={0};
  check(start && expected && actual && state,"native continuation comparison allocates");
  size_t initial=RtlSaveSnapshotToMemory(start,cap);uint8_t *source=malloc(initial);
  check(initial && source,"native continuation source saves");memcpy(source,start,initial);
  for(unsigned tick=0;tick<900;++tick) {
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    unsigned phase=tick%300,pad=phase<201?SNES_PAD_Y:phase==220 || phase==250?SNES_PAD_Y:0;
    if(phase>=260 && phase<276)pad|=SNES_PAD_B;
    frame(pad|(pad<<12));
    check(X2CoopRuntimeStateSave(state,rs)==rs,"live continuation state serializes");
    const uint8_t *p=state+8+X2CoopContextSize();
    unsigned flags[7]={p[24],0,0,0,0,0,0},pc[7]={0x9430,0xc31d,0,0,0,0,0};p+=26;
    for(unsigned kind=1;kind<6;++kind,p+=27) {flags[kind]=p[26];if(kind>1)pc[kind]=coop_word(p+24);}
    /* Lifecycle12 then item continuation27, slot2, stack2, active1. */
    p+=12;flags[6]=p[31]?p[26]+1:0;pc[6]=coop_word(p+24);
    for(unsigned kind=0;kind<7;++kind)if(flags[kind]) {
      uint32_t key=(kind<<24)|(flags[kind]<<16)|pc[kind];unsigned found=0;
      ++observed[kind];for(unsigned i=0;i<count;++i)found|=seen[i]==key;
      if(found)continue;
      check(count<96,"native continuation keys remain bounded");seen[count++]=key;
      printf("Native continuation capture: roster=%u tick=%u kind=%u pass=%u pc=%04x current=%u anchor=%u liveCPU=%02x:%04x S=%04x\n",
          coop_context.players[0].character,tick,kind,flags[kind],pc[kind],coop_context.current,coop_context.anchor,
          g_cpu.PB,(unsigned)interp_bridge_lle_resume_pc()&65535,g_cpu.S);
      check(X2CoopRuntimeStateValid(state,rs),"actual suspended native state passes current-build validation");
      size_t n=RtlSaveSnapshotToMemory(start,cap);check(n,"actual suspended native snapshot captures");
      for(unsigned i=0;i<8;++i)frame(0);size_t en=RtlNetplaySnapshotToMemory(expected,cap);
      check(RtlLoadSnapshotFromMemory(start,n),"actual suspended native snapshot restores");
      for(unsigned i=0;i<8;++i)frame(0);size_t an=RtlNetplaySnapshotToMemory(actual,cap);
      same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),
          "suspended native continuation retains its exact canonical future after save/load");
      check(RtlLoadSnapshotFromMemory(start,n),"suspended native comparison returns to its original continuation");
      coop_combat_replay("suspended native continuation retains actual rollback replay");
    }
  }
  printf("Native continuation coverage: roster=%u distinct=%u controller=%u terrain=%u owned=%u contact=%u draw=%u solid=%u item=%u\n",
      coop_context.players[0].character,count,observed[0],observed[1],observed[2],observed[3],observed[4],observed[5],observed[6]);
  check(count,"the native workload actually suspends at least one co-op continuation");
  check(RtlLoadSnapshotFromMemory(source,initial),"native continuation comparison restores the untouched encounter");
  free(source);free(start);free(expected);free(actual);free(state);
}

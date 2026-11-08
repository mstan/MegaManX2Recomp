/* NAT-013 / NET-009: reuse the E77 serialized-pass decoder on the actual
 * heavier Burner workload, without supplying a continuation or guest clock. */
static unsigned coop_continuation_observed[2][7],coop_continuation_distinct[2];
static uint32_t coop_continuation_keys[2][96];
static void coop_continuation_sample(uint8_t *state,size_t rs,unsigned tick,unsigned lane) {
  if(!state)return;
  unsigned roster=coop_context.players[0].character;
  check(X2CoopRuntimeStateSave(state,rs)==rs && state[4]==21,"actual current native continuation fields serialize");
  const uint8_t *p=state+8+X2CoopContextSize();
  unsigned flags[7]={p[24],0,0,0,0,0,0},pc[7]={0x9430,0xc31d,0,0,0,0,0};p+=26;
  for(unsigned kind=1;kind<6;++kind,p+=27){flags[kind]=p[26];if(kind>1)pc[kind]=coop_word(p+24);}
  p+=12;flags[6]=p[31]?p[26]+1:0;pc[6]=coop_word(p+24);
  for(unsigned kind=0;kind<7;++kind)if(flags[kind]) {
    uint32_t key=(kind<<24)|(flags[kind]<<16)|pc[kind];unsigned found=0;
    ++coop_continuation_observed[roster][kind];
    for(unsigned i=0;i<coop_continuation_distinct[roster];++i)found|=coop_continuation_keys[roster][i]==key;
    if(found)continue;
    unsigned index=coop_continuation_distinct[roster]++;
    check(index<96,"actual continuation identities stay bounded");coop_continuation_keys[roster][index]=key;
    printf("Native Burner continuation capture: roster=%u tick=%u lane=%u kind=%u pass=%u pc=%04x current=%u anchor=%u liveCPU=%02x:%04x S=%04x\n",roster,tick,lane,kind,flags[kind],pc[kind],coop_context.current,coop_context.anchor,g_cpu.PB,(unsigned)interp_bridge_lle_resume_pc()&65535,g_cpu.S);
    check(X2CoopRuntimeStateValid(state,rs),"actual interrupted native state passes current-build validation");
    const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
    check(saved && expected && actual,"actual continuation replay buffers allocate");
    size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"actual interrupted native snapshot captures");
    unsigned observed=coop_world_updates;
    for(unsigned i=0;i<8;++i)frame(0);size_t en=RtlNetplaySnapshotToMemory(expected,cap);
    check(RtlLoadSnapshotFromMemory(saved,n),"actual interrupted current-build snapshot restores");
    for(unsigned i=0;i<8;++i)frame(0);size_t an=RtlNetplaySnapshotToMemory(actual,cap);
    same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"actual interrupted native continuation retains its exact future after save/load");
    check(RtlLoadSnapshotFromMemory(saved,n),"actual continuation comparison restores its interrupted source");
    coop_combat_replay("actual interrupted native continuation retains rollback replay");
    coop_world_updates=observed;free(saved);free(expected);free(actual);
  }
}

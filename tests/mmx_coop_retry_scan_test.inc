/* CAM-007: one actual streamed record, native retry, same native allocation. */
typedef struct CoopRetryRecord {unsigned rom,ram,slot,kind,sub,x,y;} CoopRetryRecord;
static CoopRetryRecord coop_retry_record,coop_retry_reference[2];
static unsigned coop_retry_observing,coop_retry_wanted,coop_retry_stream_calls,coop_retry_bad;
static void coop_retry_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_retry_observing)return;
  if((pc&65535)==0xdc50){++coop_retry_stream_calls;return;}
  unsigned d=cpu->X,record=coop_word(g_ram+cpu->D+0x18),flag=coop_word(g_ram+cpu->D+0x14);
  if(d<0xd18 || d>=0x10d8 || (d-0xd18)%64 || !g_ram[d] || !(g_ram[flag]&1) || coop_word(g_ram+d+12)!=flag)return;
  unsigned x=coop_word(g_ram+d+5);if(coop_retry_record.rom || (coop_retry_wanted?record!=coop_retry_wanted:x<512))return;
  coop_retry_record=(CoopRetryRecord){record,flag,d,g_ram[d+10],g_ram[d+11],x,coop_word(g_ram+d+8)};
}
static bool coop_retry_approach(bool stock,unsigned owner) {
  unsigned updates=0;
  for(;updates<600 && !coop_retry_record.rom;++updates){
    if(stock)g_ram[X2_COOP_BODY+0x28]=128;else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    frame(stock?SNES_PAD_RIGHT:SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
  }
  coop_retry_observing=0;
  if(coop_retry_record.rom){
    for(unsigned i=0;i<4;++i)frame(0);
    printf("Native retry allocation: stock=%u roster=%u owner=%u updates=%u record=29:%04x flag=%04x/%02x slot=%04x class=%02x/%02x spawn=%u,%u camera=%u,%u prior=%u,%u stream_calls=%u width=%u\n",stock,coop_context.players[0].character,owner,updates,coop_retry_record.rom,coop_retry_record.ram,g_ram[coop_retry_record.ram],coop_retry_record.slot,coop_retry_record.kind,coop_retry_record.sub,coop_retry_record.x,coop_retry_record.y,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e7a),coop_word(g_ram+0x1e7c),coop_retry_stream_calls,256+g_ppu->extraLeftRight*2);
  }else printf("Native retry allocation missing: stock=%u roster=%u owner=%u wanted=%04x body=%u,%u camera=%u,%u stream_calls=%u\n",stock,coop_context.players[0].character,owner,coop_retry_wanted,coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_retry_stream_calls);
  return coop_retry_record.rom!=0;
}
static bool coop_retry_same(CoopRetryRecord a,CoopRetryRecord b){return a.rom==b.rom && a.ram==b.ram && a.kind==b.kind && a.sub==b.sub && a.x==b.x && a.y==b.y;}
static void coop_retry_scan_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);check(source!=NULL,"native retry scanner source allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native retry scanner source saves");
  check(interp_bridge_add_pre_opcode_hook(0x00dc50,coop_retry_observe) && interp_bridge_add_pre_opcode_hook(0x00dd97,coop_retry_observe),"native retry observes the existing stream and completed record allocation");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  for(unsigned wide=0;wide<2;++wide)for(unsigned lane=0;lane<3;++lane){
    bool stock=!lane;if(stock && coop_context.players[0].character!=X2_COOP_X)continue;unsigned owner=lane?lane-1:x;
    check(RtlLoadSnapshotFromMemory(source,n),"retry scanner restores its actual original source");check(X2Display_SetFixedAspect(wide?"16:9":"native"),"retry scanner selects one representative native or wide view");
    check(X2CoopContextSelect(&coop_context,g_ram,owner),"retry scanner projects its chosen actual owner");coop_context.anchor=(uint8_t)owner;
    if(stock)check(X2CoopRuntimeDetach(),"retry scanner reference uses original single-player simulation");
    coop_retry_wanted=stock?0:coop_retry_reference[wide].rom;coop_retry_record=(CoopRetryRecord){0};coop_retry_stream_calls=0;coop_retry_observing=1;
    check(coop_retry_approach(stock,owner),"the pre-retry approach genuinely allocates the original encounter record");CoopRetryRecord before=coop_retry_record;
    check(coop_retry_stream_calls && g_ram[before.slot] && (g_ram[before.ram]&1),"tested record is actually resident and consumed before retry");
    if(stock)coop_retry_reference[wide]=before;else check(coop_retry_same(before,coop_retry_reference[wide]),"co-op prerequisite reaches the same original native record and spawn data");
    if(!stock)coop_combat_replay("actual consumed encounter record and wide cursor survive rollback");
    unsigned lives=g_ram[0x1fb3],stage=g_ram[0x1fad];coop_retry_wanted=before.rom;coop_retry_record=(CoopRetryRecord){0};coop_retry_stream_calls=0;coop_retry_observing=1;
    /* Zero HP prepares the already-qualified native retry. It supplies no
     * life decrement, loader, stream cursor, record flag or allocation. */
    if(stock)g_ram[X2_COOP_BODY+0x27]=0;else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x27]=0;
    unsigned elapsed=0,cleared=0;
    for(;elapsed<2400;++elapsed){
      frame(0);cleared+=!(g_ram[before.ram]&1);bool ready=g_ram[0x1fad]==stage && g_ram[0xd1]==4 && g_ram[0xd2]==4 && g_ram[0x1fb3]+1==lives;
      for(unsigned seat=0;seat<(stock?1u:2u);++seat){const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);ready&=b[1]==2 && (b[0x27]&127) && !b[2] && (b[0x2b]&4) && (stock || (coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase));}
      if(ready)break;
    }
    check(elapsed<2400,"native retry returns controlled grounded actors and charges exactly one life");
    if(!stock){check(X2CoopContextSelect(&coop_context,g_ram,owner),"post-retry approach retains the requested world owner");coop_context.anchor=(uint8_t)owner;}
    bool found=coop_retry_approach(stock,owner),same=found && coop_retry_same(before,coop_retry_record),passed=cleared && same && coop_retry_stream_calls;
    printf("Native retry scanner decision: stock=%u roster=%u owner=%u wide=%u elapsed=%u flag_clear_samples=%u found=%u same=%u calls=%u checkpoint=%u lives=%u/%u\n",stock,coop_context.players[0].character,owner,wide,elapsed,cleared,found,same,coop_retry_stream_calls,g_ram[0x1fb4],g_ram[0x1fb3],lives);
    if(stock){check(passed,"original native retry rearms and reallocates the same encounter record");check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"retry scanner restores its co-op attachment");}
    else {if(!passed)coop_retry_bad|=1u<<(coop_context.players[0].character*4+wide*2+owner);if(found)coop_combat_replay("actual post-retry encounter allocation and cursor survive rollback");}
  }
  coop_retry_observing=0;check(X2Display_SetFixedAspect(NULL),"retry scanner restores adaptive aspect");check(RtlLoadSnapshotFromMemory(source,n),"retry scanner restores untouched original game");free(source);
}

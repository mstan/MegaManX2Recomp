/* CAM-007: one actual streamed record, native retry, same native allocation. */
typedef struct CoopRetryRecord {unsigned rom,ram,slot,kind,sub,x,y;} CoopRetryRecord;
static CoopRetryRecord coop_retry_record,coop_retry_reference[2];
static unsigned coop_retry_wanted,coop_retry_bad;
static void coop_retry_sample_view(int camera_x,int camera_y) {
  if(coop_retry_record.rom)return;
  for(unsigned d=0xd18;d<0x10d8;d+=64) {
    unsigned flag=coop_word(g_ram+d+12);if(!g_ram[d] || flag<0xf800 || flag>0xfffa || !(g_ram[flag]&1))continue;
    /* Native DC50/DCE9's five-byte WRAM entry is flag,Y,ROM29 pointer.
     * The stream stores its exact address in the allocated object's +0C. */
    int sx=(int)coop_word(g_ram+d+5)-camera_x,sy=(int)coop_word(g_ram+d+8)-camera_y;
    if(!g_ram[d+14] || sx<32 || sx>224 || sy<32 || sy>192)continue;
    unsigned record=coop_word(g_ram+flag+3);if(record<0x8000 || (coop_retry_wanted && record!=coop_retry_wanted))continue;
    size_t off=0x29u*32768u+(record&32767u);if(off+7>g_snes->cart->romImageSize)continue;const uint8_t *r=g_snes->cart->rom+off;
    if(r[3]!=g_ram[d+10] || r[4]!=g_ram[d+11])continue;
    coop_retry_record=(CoopRetryRecord){record,flag,d,r[3],r[4],coop_word(r+5)&8191,coop_word(r+1)&8191};break;
  }
}
static void coop_retry_sample(void) {
  coop_retry_sample_view((int)coop_word(g_ram+0x1e5d),(int)coop_word(g_ram+0x1e60));
}
/* Ordinary P2 world ownership is reached by a real P1 withdrawal. A P1
 * ground rejoin restores P1 ownership; do not manufacture a two-body owner. */
static void coop_retry_owner_with_frame(unsigned owner,void (*advance)(unsigned)) {
  if(coop_context.anchor==owner)return;
  check(owner==1 && coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,"P2 retry ownership starts from both living players");
  unsigned lives=g_ram[0x1fb3],held=0,beam=0;advance(0);
  for(;held<240 && coop_context.players[0].status==X2_COOP_ALIVE;++held) {
    for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x28]=128;
    advance(SNES_PAD_SELECT);
  }
  check(coop_context.players[0].status==X2_COOP_ABSENT && coop_context.anchor==1,"real P1 Select withdrawal gives P2 native world ownership");
  for(;beam<180 && coop_context.players[0].transport.phase;++beam){coop_hurt_body(1)[0x28]=128;advance(0);}
  advance(0);
  check(beam<180 && coop_context.players[0].status==X2_COOP_ABSENT && coop_context.players[1].status==X2_COOP_ALIVE && coop_context.anchor==1 && g_ram[0x1fb3]==lives,"P2 owns the actual playable world after completed departure without a life charge");
  printf("Native retry P2 owner: roster=%u withdrawal=%u beam=%u owner=%u lives=%u\n",coop_context.players[0].character,held,beam,coop_context.anchor,lives);
}
static void coop_retry_owner(unsigned owner) {coop_retry_owner_with_frame(owner,frame);}
static bool coop_retry_approach(bool stock,unsigned owner) {
  unsigned updates=0;
  for(;updates<300 && !coop_retry_record.rom;++updates){
    coop_retry_sample();if(coop_retry_record.rom)break;
    if(stock)g_ram[X2_COOP_BODY+0x28]=128;else for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x28]=128;
    unsigned pad=SNES_PAD_RIGHT|((updates%60)<16?SNES_PAD_B:0);frame(stock?pad:pad|(pad<<12));
  }
  coop_retry_sample();
  if(coop_retry_record.rom){
    for(unsigned i=0;i<4;++i)frame(0);
    printf("Native retry allocation: stock=%u roster=%u owner=%u updates=%u record=29:%04x flag=%04x/%02x slot=%04x class=%02x/%02x spawn=%u,%u camera=%u,%u prior=%u,%u width=%u\n",stock,coop_context.players[0].character,owner,updates,coop_retry_record.rom,coop_retry_record.ram,g_ram[coop_retry_record.ram],coop_retry_record.slot,coop_retry_record.kind,coop_retry_record.sub,coop_retry_record.x,coop_retry_record.y,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e7a),coop_word(g_ram+0x1e7c),256+g_ppu->extraLeftRight*2);
  }else printf("Native retry allocation missing: stock=%u roster=%u owner=%u wanted=%04x body=%u,%u camera=%u,%u\n",stock,coop_context.players[0].character,owner,coop_retry_wanted,coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
  return coop_retry_record.rom!=0;
}
static bool coop_retry_same(CoopRetryRecord a,CoopRetryRecord b){return a.rom==b.rom && a.ram==b.ram && a.kind==b.kind && a.sub==b.sub && a.x==b.x && a.y==b.y;}
static void coop_retry_scan_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);check(source!=NULL,"native retry scanner source allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native retry scanner source saves");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  for(unsigned wide=0;wide<2;++wide)for(unsigned lane=0;lane<3;++lane){
    bool stock=!lane;if(stock && coop_context.players[0].character!=X2_COOP_X)continue;unsigned owner=lane?lane-1:x;
    check(RtlLoadSnapshotFromMemory(source,n),"retry scanner restores its actual original source");check(X2Display_SetFixedAspect(wide?"16:9":"native"),"retry scanner selects one representative native or wide view");
    if(stock){check(X2CoopContextSelect(&coop_context,g_ram,x),"native retry reference projects original X");coop_context.anchor=(uint8_t)x;check(X2CoopRuntimeDetach(),"retry scanner reference uses original single-player simulation");}
    else coop_retry_owner(owner);
    for(unsigned settle=0;settle<4;++settle)frame(0);
    coop_retry_wanted=stock?0:coop_retry_reference[wide].rom;coop_retry_record=(CoopRetryRecord){0};
    check(coop_retry_approach(stock,owner),"the pre-retry approach genuinely allocates the original encounter record");CoopRetryRecord before=coop_retry_record;
    check(256+g_ppu->extraLeftRight*2==(wide?342:256),"retry decision uses the actual selected native or widescreen framebuffer");
    check(g_ram[before.slot] && (g_ram[before.ram]&1),"tested record is actually resident and consumed before retry");
    if(stock)coop_retry_reference[wide]=before;else check(coop_retry_same(before,coop_retry_reference[wide]),"co-op prerequisite reaches the same original native record and spawn data");
    if(!stock)coop_combat_replay("actual consumed encounter record and wide cursor survive rollback");
    unsigned lives=g_ram[0x1fb3],stage=g_ram[0x1fad];coop_retry_wanted=before.rom;coop_retry_record=(CoopRetryRecord){0};
    /* Zero HP prepares the already-qualified native retry. It supplies no
     * life decrement, loader, stream cursor, record flag or allocation. */
    if(stock)g_ram[X2_COOP_BODY+0x27]=0;else for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x27]=0;
    unsigned elapsed=0,cleared=0;
    for(;elapsed<2400;++elapsed){
      frame(0);cleared+=!(g_ram[before.ram]&1);bool ready=g_ram[0x1fad]==stage && g_ram[0xd1]==4 && g_ram[0xd2]==4 && g_ram[0x1fb3]+1==lives;
      for(unsigned seat=0;seat<(stock?1u:2u);++seat){const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);ready&=b[1]==2 && (b[0x27]&127) && !b[2] && (b[0x2b]&4) && (stock || (coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase));}
      if(ready)break;
    }
    check(elapsed<2400,"native retry returns controlled grounded actors and charges exactly one life");
    if(!stock)coop_retry_owner(owner);
    bool found=coop_retry_approach(stock,owner),same=found && coop_retry_same(before,coop_retry_record),passed=cleared && same;
    printf("Native retry scanner decision: stock=%u roster=%u owner=%u wide=%u elapsed=%u flag_clear_samples=%u found=%u same=%u checkpoint=%u lives=%u/%u\n",stock,coop_context.players[0].character,owner,wide,elapsed,cleared,found,same,g_ram[0x1fb4],g_ram[0x1fb3],lives);
    if(stock){check(passed,"original native retry rearms and reallocates the same encounter record");check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"retry scanner restores its co-op attachment");}
    else {if(!passed)coop_retry_bad|=1u<<(coop_context.players[0].character*4+wide*2+owner);if(found)coop_combat_replay("actual post-retry encounter allocation and cursor survive rollback");}
  }
  check(X2Display_SetFixedAspect(NULL),"retry scanner restores adaptive aspect");check(RtlLoadSnapshotFromMemory(source,n),"retry scanner restores untouched original game");free(source);
}

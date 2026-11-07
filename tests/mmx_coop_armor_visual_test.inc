/* VIS-009: reuse the genuinely earned native capsule armor. */
static unsigned coop_armor_visual_active,coop_armor_visual_calls[3],coop_armor_visual_missing;
static void coop_armor_visual_draw(CpuState *cpu,uint32_t pc) {
  (void)pc;if(!coop_armor_visual_active)return;unsigned d=(cpu->D+cpu->X)&65535;
  if(d>=X2_COOP_AUX && d<X2_COOP_AUX+96 && !((d-X2_COOP_AUX)%32))++coop_armor_visual_calls[(d-X2_COOP_AUX)/32];
}
static unsigned coop_armor_visual_sample(unsigned x,unsigned phase,bool stock) {
  memset(coop_armor_visual_calls,0,sizeof(coop_armor_visual_calls));coop_armor_visual_active=1;
  for(unsigned i=0;i<12;++i)frame(0);coop_armor_visual_active=0;
  unsigned available=0,drawn=0;
  const uint8_t *a=stock || x==coop_context.current?g_ram+X2_COOP_AUX:coop_context.players[x].auxiliaries;
  for(unsigned i=0;i<3;++i) {if(a[i*32] && a[i*32+14])available|=1u<<i;if(coop_armor_visual_calls[i])drawn|=1u<<i;}
  const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(x);
  printf("Native earned armor visibility: roster=%u X=%u stock=%u phase=%u owner=%u upgrades=%02x available=%x drawn=%x calls=%u/%u/%u body=%u,%u action=%02x/%02x\n",coop_context.players[0].character,x,stock,phase,coop_context.anchor,g_ram[0x1fd0],available,drawn,coop_armor_visual_calls[0],coop_armor_visual_calls[1],coop_armor_visual_calls[2],coop_word(b+5),coop_word(b+8),b[2],b[3]);
  const char *prefix=getenv("MMX2_ARMOR_VISUAL_PICTURE");if(prefix) {char path[1024];snprintf(path,sizeof(path),"%s.r%u-p%u.ppm",prefix,coop_context.players[0].character,phase);coop_vehicle_picture(path);}
  if(!stock && available && (drawn&available)!=available)coop_armor_visual_missing|=1u<<(coop_context.players[0].character*4+phase-1);
  return available && (drawn&available)==available?available:0;
}
static void coop_earned_armor_visual_check(unsigned x) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"earned native armor comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"genuinely earned native armor source saves");
  check(interp_bridge_add_pre_opcode_hook(0x00d42a,coop_armor_visual_draw),"native armor draw observation registers");
  check(X2CoopContextSelect(&coop_context,g_ram,x),"original armor reference projects its actual X owner");coop_context.anchor=(uint8_t)x;
  check(X2CoopRuntimeDetach(),"earned armor reference uses original single-player drawing");X2CoopControllerSetRoutingEnabled(true);
  unsigned reference=coop_armor_visual_sample(x,0,true);check(reference,"actual original renderer draws the earned armor parts");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(saved,n),"original armor reference restores the actual co-op acquisition");
  check(coop_armor_visual_sample(x,1,false)==reference,"native capsule completion retains its earned armor draw requests");
  frame(0);unsigned held=0;
  for(;held<240 && coop_context.players[x].status==X2_COOP_ALIVE;++held)frame(SNES_PAD_SELECT<<(x*12));
  check(coop_context.players[x].status==X2_COOP_ABSENT && coop_context.anchor==(x^1),"real withdrawal gives the counterpart native world ownership");
  for(unsigned i=0;i<60;++i)frame(0);frame(SNES_PAD_SELECT<<(x*12));frame(0);
  unsigned arrival=0;
  for(;arrival<180 && (coop_context.players[x].status!=X2_COOP_ALIVE || coop_context.players[x].transport.phase);++arrival)frame(0);
  printf("Native earned armor return: roster=%u X=%u withdraw=%u arrival=%u status=%u owner=%u\n",coop_context.players[0].character,x,held,arrival,coop_context.players[x].status,coop_context.anchor);
  check(arrival<180 && coop_context.players[x].status==X2_COOP_ALIVE,"actual safe Select return completes before armor comparison");
  unsigned returned=coop_armor_visual_sample(x,2,false);if(returned!=reference)coop_armor_visual_missing|=1u<<(coop_context.players[0].character*4+1);
  coop_combat_replay("actual earned armor and returned world ownership survive rollback");
  for(unsigned owner=0;owner<2;++owner) {
    frame(SNES_PAD_START<<(owner*12));unsigned opened=0;
    for(;opened<180 && (g_ram[0x1ed9]!=2 || X2CoopRuntimeMenuOwner()!=owner+1);++opened)frame(0);
    check(opened<180,"either actual owner opens its original native pause menu with earned armor");
    for(unsigned i=0;i<20;++i)frame(0);frame(SNES_PAD_START<<(owner*12));
    unsigned closed=0;for(;closed<240 && X2CoopRuntimeMenuOwner();++closed)frame(0);
    check(closed<240,"native menu closes through its real fade and returns control");
    unsigned result=coop_armor_visual_sample(x,3+owner,false);if(result!=reference)coop_armor_visual_missing|=1u<<(coop_context.players[0].character*4+2+owner);
    coop_combat_replay("earned armor and native pause fade result survive rollback");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"earned armor comparison restores its actual acquisition source");free(saved);
}

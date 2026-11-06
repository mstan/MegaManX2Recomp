/* RES-009: original authored collectibles and their native allocated slots. */
typedef struct AcquiredTankReference {uint8_t upgrades,tanks[4];unsigned new_slot;} AcquiredTankReference;
static AcquiredTankReference coop_subtank_original_reference(unsigned item,unsigned x,unsigned y) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"actual SubTank reference allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n && X2CoopRuntimeDetach(),"actual SubTank uses detached original grant reference");
  uint8_t before=g_ram[0x1fd0],before_tanks[4],flag=g_ram[item+11]&240,energy[X2_COOP_ENERGY_BYTES];
  memcpy(before_tanks,g_ram+0x1fb6,4);memcpy(energy,g_ram+X2_COOP_ENERGY,sizeof(energy));
  check(flag && !(flag&(flag-1)) && !(before&flag),"original authored tank starts without its own collected flag");
  unsigned lives=g_ram[0x1fb3];g_ram[X2_COOP_BODY+0x27]=(uint8_t)(128|g_ram[0x1fd1]);g_ram[X2_COOP_BODY+0x28]=128;
  coop_place(g_ram+X2_COOP_BODY,x,y);unsigned tick=0;
  for(;tick<600 && (g_ram[item] || g_ram[0x1f2b]);++tick)frame(0);
  AcquiredTankReference result={g_ram[0x1fd0],{0},4};memcpy(result.tanks,g_ram+0x1fb6,4);
  unsigned added=0;
  for(unsigned i=0;i<4;++i)if(before_tanks[i]!=result.tanks[i]) {
    check(!before_tanks[i] && result.tanks[i]==128,"original tank grant adds one genuinely new empty slot");
    result.new_slot=i;++added;
  }
  printf("original authored SubTank: ticks=%u flags=%02x->%02x tanks=%02x/%02x/%02x/%02x lives=%u/%u\n",
      tick,before,result.upgrades,result.tanks[0],result.tanks[1],result.tanks[2],result.tanks[3],g_ram[0x1fb3],lives);
  check(!g_ram[item] && !g_ram[0x1f2b] && result.upgrades==(before|flag) && added==1 && g_ram[0x1fb3]==lives,
      "original authored SubTank grants its own collected flag and one empty tank");
  check(!memcmp(energy,g_ram+X2_COOP_ENERGY,sizeof(energy)),"original SubTank grant preserves native weapon inventory");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(saved,n),
      "original SubTank comparison restores genuinely uncollected co-op room");free(saved);return result;
}
static void coop_acquired_subtank_stage_check(const AcquiredTankReference *reference) {
  uint8_t tanks[4];memcpy(tanks,g_ram+0x1fb6,4);
  unsigned target=g_ram[0x1fad]==1?2:1;
  /* Bypass route selection only; use the original complete stage loader. */
  g_ram[0x1fad]=(uint8_t)target;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;unsigned tick=0;
  for(;tick<3000;++tick) {frame(0);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
  check(tick<3000,"actual acquired SubTank enters a different original stage loader");
  for(unsigned i=0;i<120;++i)frame(0);
  printf("actual SubTank stage persistence: roster=%u stage=%u flags=%02x tanks=%02x/%02x/%02x/%02x seats=%u/%u\n",
      coop_context.players[0].character,g_ram[0x1fad],g_ram[0x1fd0],g_ram[0x1fb6],g_ram[0x1fb7],g_ram[0x1fb8],g_ram[0x1fb9],
      coop_context.players[0].status,coop_context.players[1].status);
  check(g_ram[0x1fad]==target && g_ram[0x1fd0]==reference->upgrades && !memcmp(tanks,g_ram+0x1fb6,4) &&
      coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "actual shared SubTank collected flag and fill persist across native stage initialization");
  coop_combat_replay("native stage load retains actual SubTank and shared fill");
}
static void coop_acquired_subtank_menu_check(const AcquiredTankReference *reference) {
  check(g_ram[0x1fd0]==reference->upgrades && !memcmp(g_ram+0x1fb6,reference->tanks,4),
      "either co-op collector earns exactly the original shared SubTank state");
  /* The collectible can be airborne over a drop. Evaluate later filling/UI
   * on the established safe stage, after proving the real award survived. */
  coop_acquired_subtank_stage_check(reference);
  unsigned lives=g_ram[0x1fb3];
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    b[0x27]=(uint8_t)(128|g_ram[0x1fd1]);b[0x28]=128;
  }
  for(unsigned drop=0;drop<5;++drop) {
    unsigned d=0x1518;while(d<0x1818 && g_ram[d])d+=48;check(d<0x1818,"earned tank fill finds a free native item slot");
    memset(g_ram+d,0,48);g_ram[d]=1;g_ram[d+10]=2;g_ram[d+11]=128;
    coop_place(g_ram+d,coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8)-12);
    unsigned tick=0;for(;tick<400 && g_ram[d];++tick)frame(0);
    check(!g_ram[d] && !g_ram[0x1f2b],"real full-health drop fills the actually earned tank and retires");
  }
  unsigned slot=reference->new_slot;check(slot<4,"original reference identifies the actually earned tank slot");
  printf("actually earned SubTank filled: roster=%u flags=%02x slot=%u tank=%02x lives=%u/%u\n",
      coop_context.players[0].character,g_ram[0x1fd0],slot,g_ram[0x1fb6+slot],g_ram[0x1fb3],lives);
  unsigned filled=g_ram[0x1fb6+slot]&31;
  check(g_ram[0x1fd0]==reference->upgrades && filled>=10 && g_ram[0x1fb3]==lives,
      "native overflow fills the actual acquired tank without supplying its fill/unlock");
  coop_combat_replay("actually acquired and natively filled shared SubTank survives rollback");
  coop_menu_check(true,slot);
  uint8_t tanks[4];memcpy(tanks,g_ram+0x1fb6,4);
  check(g_ram[0x1fd0]==reference->upgrades && (tanks[slot]&128) && (tanks[slot]&31)<filled,
      "actual menu consumption retains the real SubTank unlock");
  coop_acquired_subtank_stage_check(reference);
}

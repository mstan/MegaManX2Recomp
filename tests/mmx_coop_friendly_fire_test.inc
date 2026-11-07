/* DMG-003: real native attacks cross a living, unprotected teammate. */
static unsigned coop_friendly_hp,coop_friendly_overlap,coop_friendly_x,coop_friendly_y;
static uint64_t coop_support_classes,coop_support_calls[2];
static unsigned coop_support_observing;
static void coop_friendly_support_observe(CpuState *cpu,uint32_t pc) {
  unsigned d=cpu->D;
  if(!coop_support_observing || d<X2_COOP_SHOTS || d>=X2_COOP_SHOTS+X2_COOP_SHOT_BYTES || (d-X2_COOP_SHOTS)%64)return;
  unsigned kind=g_ram[d+10],helper=(pc&65535)==0xcd2e;
  if(kind<64 && !(coop_support_calls[helper]&(UINT64_C(1)<<kind))) {
    printf("Native friendly support caller: roster=%u owner=%u weapon=%u helper=%06x slot=%04x class=%02x mode=%u/%u/%u xy=%u,%u player=%u,%u\n",
        coop_context.players[0].character,coop_context.current,g_ram[X2_COOP_BODY+0x33],pc,d,kind,g_ram[d+1],g_ram[d+2],g_ram[d+3],coop_word(g_ram+d+5),coop_word(g_ram+d+8),coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8));
    coop_support_calls[helper]|=UINT64_C(1)<<kind;
  }
}
static void coop_friendly_begin(unsigned shooter) {
  uint8_t *b=coop_hurt_body(shooter^1);
  check(coop_context.players[shooter^1].status==X2_COOP_ALIVE && b[1]==2 && b[2]!=0x0e,
      "friendly-fire target starts as a living controllable teammate");
  b[0x28]=0;coop_friendly_hp=b[0x27]&127;coop_friendly_overlap=0;
  coop_friendly_x=coop_word(coop_hurt_body(shooter)+5);coop_friendly_y=coop_word(coop_hurt_body(shooter)+8);
}
static void coop_friendly_frame(unsigned input,unsigned shooter) {
  uint8_t *other=coop_hurt_body(shooter^1);unsigned x=coop_friendly_x+40,y=coop_friendly_y;
  for(unsigned slot=0;slot<9;++slot) {
    const uint8_t *shot=coop_hurt_owned_shot(shooter,X2_COOP_SHOTS+slot*64);
    unsigned box=coop_word(shot+0x20);if(!shot[0] || !box)continue;
    const uint8_t *bounds=g_snes->cart->rom+0x30000+(box&32767);
    if(!bounds[2] || !bounds[3])continue;
    int sx=(int)coop_word(shot+5)+(shot[0x11]&64?-(int8_t)bounds[0]:(int8_t)bounds[0]);
    int sy=(int)coop_word(shot+8)+(int8_t)bounds[1];
    if(abs(sx-(int)coop_friendly_x)>120 || abs(sy-(int)coop_friendly_y)>64)continue;
    /* Align the real body collision center with the real offensive box.
     * Only positions/previous positions/velocity are assisted. */
    x=(unsigned)sx;y=(unsigned)(sy+(coop_context.players[shooter^1].character==X2_COOP_ZERO?5:1));
    ++coop_friendly_overlap;break;
  }
  coop_place(other,x,y);memcpy(other+0x22,other+5,2);memcpy(other+0x24,other+8,2);memset(other+0x1a,0,4);
  frame(input);other=coop_hurt_body(shooter^1);
  if(coop_support_observing)for(unsigned i=0;i<9;++i) {
    const uint8_t *shot=coop_hurt_owned_shot(shooter,X2_COOP_SHOTS+i*64);
    if(shot[0] && shot[10]<64)coop_support_classes|=UINT64_C(1)<<shot[10];
  }
  check((other[0x27]&127)==coop_friendly_hp && !other[0x28] && other[2]!=0x0e &&
      coop_context.players[shooter^1].status==X2_COOP_ALIVE,
      "real attack geometry cannot hurt or grant damage immunity to the unprotected teammate");
}
static void coop_friendly_weapon_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"friendly-fire actual-input fixture allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n,"friendly-fire actual-input source saves");
  bool charged=getenv("MMX2_FRIENDLY_CHARGED_PROBE")!=NULL;
  if(getenv("MMX2_FRIENDLY_SUPPORT_PROBE")) {
    check(interp_bridge_add_pre_opcode_hook(0x08cc7f,coop_friendly_support_observe) &&
          interp_bridge_add_pre_opcode_hook(0x08cd2e,coop_friendly_support_observe),"actual friendly support caller observation registers");
    coop_support_observing=1;
  }
  for(unsigned shooter=0;shooter<2;++shooter)for(unsigned weapon=0;weapon<=16;weapon+=2) {
    if(charged && !weapon && coop_context.players[shooter].character==X2_COOP_ZERO)continue;
    check(RtlLoadSnapshotFromMemory(saved,n),"friendly-fire weapon restores the safe original scene");
    if(weapon) {
      check(X2CoopContextSelect(&coop_context,g_ram,shooter),"friendly weapon prerequisite projects its owner");
      unsigned at=X2_COOP_ENERGY+weapon-2;g_ram[at]=0;g_ram[at+1]=0xdc;
      g_ram[X2_COOP_BODY+0x33]=(uint8_t)weapon;
      g_ram[X2_COOP_BODY+0x67]=g_snes->cart->rom[0x32f56+weapon/2];
      check(X2CoopContextSelect(&coop_context,g_ram,0),"friendly weapon prerequisite restores the world projection");
    }
    coop_hurt_body(shooter)[0x69]&=191;coop_friendly_begin(shooter);
    coop_support_classes=coop_support_calls[0]=coop_support_calls[1]=0;
    unsigned energy_before=weapon?coop_word((shooter==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[shooter].energy)+weapon-2)&0x3fff:0;
    uint8_t globals[128];memcpy(globals,g_ram+0x1f00,sizeof(globals));
    if(charged) {
      g_ram[0x1fd0]|=2; /* Native arm armor is the charge prerequisite. */
      for(unsigned tick=0;tick<201;++tick)coop_friendly_frame(SNES_PAD_Y<<(shooter*12),shooter);
      const uint8_t *b=coop_hurt_body(shooter);
      printf("friendly native charge prerequisite: shooter=%u weapon=%u original_clock=%02x/%02x/%02x/%02x/%02x\n",
          shooter,weapon,b[0x57],b[0x58],b[0x59],b[0x5a],b[0x5b]);
      coop_friendly_overlap=0;
    }
    for(unsigned tick=0;tick<80;++tick)coop_friendly_frame(!charged && tick==0?SNES_PAD_Y<<(shooter*12):0,shooter);
    printf("native friendly-fire weapon: roster=%u shooter=%u weapon=%u charged=%u offensive_overlap_samples=%u HP=%u\n",
        coop_context.players[0].character,shooter,weapon,charged,coop_friendly_overlap,coop_friendly_hp);
    if(coop_support_observing)printf("Native friendly support decision: roster=%u shooter=%u weapon=%u charged=%u classes=%016llx support=%016llx carry=%016llx\n",
        coop_context.players[0].character,shooter,weapon,charged,(unsigned long long)coop_support_classes,(unsigned long long)coop_support_calls[0],(unsigned long long)coop_support_calls[1]);
    if(charged && weapon==2) {
      unsigned energy_after=coop_word((shooter==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[shooter].energy)+weapon-2)&0x3fff;
      printf("actual charged Crystal non-offensive effect: roster=%u shooter=%u energy=%04x->%04x changed_globals=",
          coop_context.players[0].character,shooter,energy_before,energy_after);
      for(unsigned i=0;i<128;++i)if(globals[i]!=g_ram[0x1f00+i])printf(" %04x:%02x->%02x",0x1f00+i,globals[i],g_ram[0x1f00+i]);
      puts("");check(energy_after<energy_before,"real charged Crystal activation spends its owner's native reserve");
    } else check(coop_friendly_overlap,"actual input produces an initialized offensive box crossing the teammate");
    coop_combat_replay("actual friendly projectile and uninjured teammate survive rollback");
  }
  coop_support_observing=0;
  check(RtlLoadSnapshotFromMemory(saved,n),"friendly-fire weapons restore the untouched source scene");free(saved);
}
static void coop_zero_check_frame(unsigned input,unsigned zero) {
  if(getenv("MMX2_FRIENDLY_FIRE_PROBE"))coop_friendly_frame(input,zero);else frame(input);
}

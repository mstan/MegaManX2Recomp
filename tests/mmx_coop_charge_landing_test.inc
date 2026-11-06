/* ZER-010: held original Zero charge across a real native jump and landing. */
static void coop_zero_charge_landing_check(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"held-charge landing fixture allocates");
  /* The shared host arrives here directly after its movement check. Let
   * original input/physics settle instead of requiring an already-idle body. */
  for(unsigned tick=0;tick<120;++tick) {
    const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
    X2ZeroCombat *z=&coop_context.players[zero].zero_combat;
    if(!tick)printf("charge landing initial: seat=%u action=%02x/%02x ground=%02x charge=%u combo=%u slash=%u\n",
        zero,b[2],b[3],b[0x2b],z->charge,z->combo,z->slash);
    if((b[0x2b]&4) && !b[2] && !z->charge && !z->combo && !z->slash)break;
    frame(0);
  }
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"held-charge landing fixture saves");
  const unsigned thresholds[]={21,81,141,201};
  unsigned fire=SNES_PAD_Y<<(zero*12),jump=SNES_PAD_B<<(zero*12);
  for(unsigned c=0;c<sizeof(thresholds)/sizeof(thresholds[0]);++c) {
    check(RtlLoadSnapshotFromMemory(saved,n),"charge landing starts from the same actual grounded world");
    X2ZeroCombat *z=&coop_context.players[zero].zero_combat;
    const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
    check(!z->charge && !z->combo && !z->slash && (b[0x2b]&4) && !b[2],
        "charge landing starts with native idle and no supplied charge or attack");
    unsigned initial_y=coop_word(b+8),min_y=initial_y,hp=b[0x27]&127,lives=g_ram[0x1fb3];
    for(unsigned tick=0;tick<thresholds[c];++tick)frame(fire);
    check(z->charge==thresholds[c],"actual held input reaches the original charge threshold");
    unsigned previous=z->charge,air=0,landed=0;
    for(unsigned tick=0;tick<180;++tick) {
      frame(fire|(tick<16?jump:0));
      b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
      check(z->charge>=previous && z->charge<=201 && !z->combo && !z->burst && !z->slash,
          "held original charge never cancels or fires through native jump and landing recovery");
      previous=z->charge;unsigned y=coop_word(b+8);if(y<min_y)min_y=y;
      if(!(b[0x2b]&4)) {
        if(!air)coop_combat_replay("held charge during actual native ascent survives rollback");
        ++air;
      } else if(air && !b[2]) {
        landed=tick+1;coop_combat_replay("held charge after natural native landing survives rollback");break;
      }
    }
    printf("charge landing motion: seat=%u threshold=%u air=%u landed=%u rise=%u charge=%u\n",
        zero,thresholds[c],air,landed,initial_y-min_y,z->charge);
    check(air>=8 && landed && min_y+32<initial_y,
        "held-charge case actually leaves native ground, rises and naturally recovers its landing");
    b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
    check((b[0x27]&127)==hp && g_ram[0x1fb3]==lives &&
        coop_context.players[zero].status==X2_COOP_ALIVE && coop_context.players[zero^1].status==X2_COOP_ALIVE,
        "native charge landing retains both living players and resources");
    for(unsigned tick=0;tick<220 && z->charge<201;++tick)frame(fire);
    check(z->charge==201,"charge retained through landing still reaches original saber readiness");
    unsigned emitted=0,recovered=0;
    for(unsigned tick=1;tick<=24;++tick) {
      frame(0);if(!emitted && z->fired)emitted=tick;
      if(!recovered && !z->burst)recovered=tick;
    }
    check(emitted==8 && recovered==18 && z->combo==1 && z->ready,
        "natural landed release emits and recovers the original first charged beam");
    printf("original Zero charge landing: roster=%u seat=%u threshold=%u air=%u landed=%u rise=%u beam=%u/%u hp=%u lives=%u\n",
        coop_context.players[0].character,zero,thresholds[c],air,landed,initial_y-min_y,emitted,recovered,hp,lives);
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"charge landing fixture restores its original world");free(saved);
}

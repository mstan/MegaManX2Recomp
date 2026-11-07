/* ZER-028: an actual boss killing blow supplies the stage-clear lock. */
static unsigned coop_zero_firelock_missing;
static void coop_zero_firelock_frame(unsigned input) {
  for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
  frame(input);
}
static void coop_zero_firelock_check(const void *source,size_t n,unsigned boss) {
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);
  check(ready!=NULL,"actual stage-clear fire-lock source allocates");
  check(RtlLoadSnapshotFromMemory(source,n),"actual fire-lock check restores its living native boss");
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1,x=zero^1;
  X2ZeroCombat *z=&coop_context.players[zero].zero_combat;unsigned fire=SNES_PAD_Y<<(zero*12);
  coop_zero_firelock_frame(SNES_PAD_LEFT<<(zero*12));coop_zero_firelock_frame(0);
  unsigned held=0;for(;held<600 && z->charge<201;++held)coop_zero_firelock_frame(fire);
  check(z->charge==201,"real held input prepares Zero's full charge before the native killing blow");
  for(unsigned tick=0;tick<90 && !(z->combo==1 && z->ready && !z->burst);++tick)coop_zero_firelock_frame(0);
  check(z->combo==1 && z->ready && !z->burst,"actual first beam reaches native second-burst readiness");
  coop_zero_firelock_frame(fire);
  for(unsigned tick=0;tick<90 && !(z->combo==2 && z->ready && !z->burst);++tick)coop_zero_firelock_frame(0);
  for(unsigned tick=0;tick<300 && (z->shot_mask || coop_hurt_body(zero)[0x7d]);++tick)coop_zero_firelock_frame(0);
  check(z->combo==2 && z->ready && !z->burst && !z->shot_mask && !coop_hurt_body(zero)[0x7d] &&
        g_ram[boss] && (g_ram[boss+0x27]&127) && !g_ram[0x1f36],"real native boss remains alive while Zero genuinely reaches unlocked saber readiness");
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"actual pre-kill Zero readiness saves");
  coop_zero_firelock_frame(fire);unsigned positive=0;
  for(unsigned tick=0;tick<12;++tick) {
    if(z->slash && z->projectile>=X2_COOP_SHOTS && z->projectile<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES) {
      const uint8_t *p=coop_hurt_owned_shot(zero,z->projectile);positive+=p[0] && coop_word(p+0x3e)==0x5a53 && coop_word(p+0x20);
    }
    coop_zero_firelock_frame(0);
  }
  check(positive,"unlocked actual Fire positively creates Zero's real offensive saber geometry");
  check(RtlLoadSnapshotFromMemory(ready,rn),"native killing blow restores the identical genuinely prepared Zero");
  /* One HP is a kill prerequisite. Original native contact/death code alone
   * must produce HP0, the actual world lock and the departure/result script. */
  unsigned kind=g_ram[boss+10];g_ram[boss+0x27]=1;unsigned elapsed=0,killed=0;
  for(;elapsed<900 && !killed;++elapsed) {
    check(g_ram[boss] && g_ram[boss+10]==kind && (g_ram[boss+0x27]&127)==1,
        "native boss remains the same living one-HP parent until the killing blow");
    /* Reuse coop_boss_check's qualified position/protection prerequisite.
     * Keeping only the old body Y is unsafe in this vertical arena. */
    unsigned bx=coop_word(g_ram+boss+5),by=coop_word(g_ram+boss+8);
    unsigned cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60);
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=coop_hurt_body(seat);unsigned px=bx-(seat==x?64:112),py=by+14;
      if(px<cx+24)px=cx+24;if(px>cx+208)px=cx+208;
      if(py<cy+24)py=cy+24;if(py>cy+208)py=cy+208;
      coop_place(b,px,py);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
      b[0x27]=(uint8_t)((b[0x27]&128)|g_ram[0x1fd1]);b[0x28]=128;
    }
    unsigned pad=elapsed%12==0?SNES_PAD_RIGHT:elapsed%12==1?SNES_PAD_Y:0;
    frame(pad<<(x*12));
    check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
        "both native boss-test actors remain alive through the killing-blow prerequisite");
    killed=g_ram[boss] && g_ram[boss+10]==kind && !(g_ram[boss+0x27]&127);
  }
  check(killed,"actual native X projectile supplies the boss killing blow before the lock test");
  /* Reuse the established boss-result budget and its semantic departure
   * mode. 1F36 and generic frozen-idle1E are not stage-clear markers here. */
  unsigned waited=0;
  for(;waited<1200 && !(g_ram[0xd1]==4 && g_ram[0xd2]==8);++waited)coop_zero_firelock_frame(0);
  printf("Native Zero fire-lock prerequisite: roster=%u zero=%u held=%u kill_frames=%u waited=%u HP=%u scene=%u/%u active=%u combo=%u ready=%u action=%02x/%02x\n",coop_context.players[0].character,zero,held,elapsed,waited,g_ram[boss+0x27]&127,g_ram[0xd1],g_ram[0xd2],X2CoopRuntimeActive(),z->combo,z->ready,coop_hurt_body(zero)[2],coop_hurt_body(zero)[3]);
  check(waited<1200 && g_ram[0xd1]==4 && g_ram[0xd2]==8 && !z->slash,"actual boss result reaches its established native departure mode");
  size_t dn=RtlSaveSnapshotToMemory(ready,cap);check(dn,"naturally reached native departure snapshot saves");
  for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,dn),"neutral/Fire departure lanes restore the identical actual result");
    unsigned locked=0,bypass=0,buster=0,offensive=0;
    for(unsigned tick=0;tick<40;++tick) {
      unsigned before=g_ram[0xd1]==4 && g_ram[0xd2]==8;
      coop_zero_firelock_frame(lane && tick<20?fire:0);locked+=before!=0;
      if(before && z->slash) {
        ++bypass;const uint8_t *p=coop_hurt_owned_shot(zero,z->projectile);
        offensive+=p[0] && coop_word(p+0x3e)==0x5a53 && coop_word(p+0x20);
      }
      if(before)for(unsigned slot=0;slot<9;++slot) {
        const uint8_t *p=coop_hurt_owned_shot(zero,X2_COOP_SHOTS+slot*64);
        /* Ordinary native pellets use class00 in the actual unlocked control.
         * Count every new untagged shot, including the charged class03 family. */
        buster+=p[0] && coop_word(p+0x3e)!=0x5a53;
      }
    }
    coop_combat_replay("actual native departure and Fire request retain exact rollback replay");
    for(unsigned tick=40;tick<1200-waited && !(g_ram[0xd1]==4 && g_ram[0xd2]==10 && g_ram[0xd3]==4);++tick)coop_zero_firelock_frame(0);
    printf("Native Zero stage-clear fire-lock decision: roster=%u zero=%u lane=%u positive_geometry=%u locked_frames=%u slash_bypass=%u buster_samples=%u offensive=%u scene=%u/%u/%u active=%u\n",coop_context.players[0].character,zero,lane,positive,locked,bypass,buster,offensive,g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],X2CoopRuntimeActive());
    check(locked && g_ram[0xd1]==4 && g_ram[0xd2]==10 && g_ram[0xd3]==4,"native stage-clear input control continues to the original password result");
    if(bypass || buster)coop_zero_firelock_missing|=1u<<coop_context.players[0].character;
  }
  check(RtlLoadSnapshotFromMemory(source,n),"actual native fire-lock check restores its untouched boss source");free(ready);
}

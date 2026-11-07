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
  g_ram[boss+0x27]=1;coop_zero_firelock_frame(SNES_PAD_RIGHT<<(x*12));unsigned elapsed=0;
  for(;elapsed<900 && (g_ram[boss+0x27]&127);++elapsed)coop_hit_frame(boss,elapsed%12==0?SNES_PAD_Y<<(x*12):0,false,true);
  check(!(g_ram[boss+0x27]&127),"actual native X projectile supplies the boss killing blow before the lock test");
  unsigned waited=0;for(;waited<240 && !g_ram[0x1f36] && g_ram[0xd1]==4 && g_ram[0xd2]==4;++waited)coop_zero_firelock_frame(0);
  printf("Native Zero fire-lock prerequisite: roster=%u zero=%u held=%u kill_frames=%u waited=%u HP=%u lock=%02x scene=%u/%u active=%u combo=%u ready=%u slash=%u action=%02x/%02x\n",coop_context.players[0].character,zero,held,elapsed,waited,g_ram[boss+0x27]&127,g_ram[0x1f36],g_ram[0xd1],g_ram[0xd2],X2CoopRuntimeActive(),z->combo,z->ready,z->slash,coop_hurt_body(zero)[2],coop_hurt_body(zero)[3]);
  check(g_ram[0x1f36] && g_ram[0xd1]==4 && g_ram[0xd2]==4 && !z->slash,"real boss death reaches the native stage-clear lock before departure");
  unsigned locked=0,bypass=0,offensive=0,replayed=0;
  for(unsigned tick=0;tick<20;++tick) {
    unsigned before=g_ram[0x1f36];coop_zero_firelock_frame(tick==0?fire:0);locked+=before!=0;
    if(before && z->slash) {
      ++bypass;
      const uint8_t *p=coop_hurt_owned_shot(zero,z->projectile);offensive+=p[0] && coop_word(p+0x3e)==0x5a53 && coop_word(p+0x20);
    }
    if(tick==8){coop_combat_replay("actual stage-clear lock and requested Zero attack survive rollback");replayed=1;}
  }
  printf("Native Zero stage-clear fire-lock decision: roster=%u zero=%u positive_geometry=%u locked_frames=%u slash_bypass=%u offensive=%u replayed=%u final_lock=%02x scene=%u/%u\n",coop_context.players[0].character,zero,positive,locked,bypass,offensive,replayed,g_ram[0x1f36],g_ram[0xd1],g_ram[0xd2]);
  check(locked && replayed,"native stage-clear lock actually covers the input attempt and rollback");
  if(bypass)coop_zero_firelock_missing|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(source,n),"actual native fire-lock check restores its untouched boss source");free(ready);
}

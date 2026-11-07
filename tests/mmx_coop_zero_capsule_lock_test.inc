/* ZER-028: genuine unlocked attacks, then the already qualified healthy
 * X-owned capsule movie. Script entry may cancel readiness normally. */
static unsigned coop_zero_capsule_lock_bad,coop_zero_capsule_locked,coop_zero_capsule_requested;
static unsigned coop_zero_capsule_untagged,coop_zero_capsule_tagged,coop_zero_capsule_offensive,coop_zero_capsule_slash,coop_zero_capsule_positive;
static void coop_zero_lock_prepare_frame(unsigned input) {
  if(getenv("MMX2_ZERO_CAPTURE_LOCK")) {
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    coop_charged_native_frame(input,8);
  } else coop_zero_firelock_frame(input);
}
static void coop_zero_lock_prepare(unsigned zero,const char *mode) {
  check(mode && (!strcmp(mode,"plain") || !strcmp(mode,"saber")),"capsule fire-lock selects a bounded actual attack preparation");
  bool saber=!strcmp(mode,"saber");unsigned fire=SNES_PAD_Y<<(zero*12);
  X2ZeroCombat *z=&coop_context.players[zero].zero_combat;
  coop_zero_capsule_locked=coop_zero_capsule_requested=coop_zero_capsule_untagged=coop_zero_capsule_tagged=0;
  coop_zero_capsule_offensive=coop_zero_capsule_slash=coop_zero_capsule_positive=0;
  check(!g_ram[0x1f24] && !g_ram[0x1f63] && !coop_hurt_body(zero)[0x33],"actual Zero preparation precedes the native capsule script with buster selected");
  if(getenv("MMX2_ZERO_CAPTURE_LOCK"))check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"capture readiness reuses the actual native world-update boundary");
  coop_zero_lock_prepare_frame(SNES_PAD_LEFT<<(zero*12));coop_zero_lock_prepare_frame(0);
  if(saber) {
    for(unsigned tick=0;tick<600 && z->charge<201;++tick)coop_zero_lock_prepare_frame(fire);
    check(z->charge==201,"real held Fire reaches Zero full charge before capsule entry");
    for(unsigned tick=0;tick<90 && !(z->combo==1 && z->ready && !z->burst);++tick)coop_zero_lock_prepare_frame(0);
    check(z->combo==1 && z->ready && !z->burst,"real first beam supplies second-burst readiness before capsule entry");
    coop_zero_lock_prepare_frame(fire);
    for(unsigned tick=0;tick<90 && !(z->combo==2 && z->ready && !z->burst);++tick)coop_zero_lock_prepare_frame(0);
  }
  for(unsigned tick=0;tick<300 && coop_zero_state_attacks(zero);++tick)coop_zero_lock_prepare_frame(0);
  check(!coop_zero_state_attacks(zero) && (saber?(z->combo==2 && z->ready && !z->burst):!z->combo && !z->charge),"actual unlocked capsule readiness has no pre-existing projectile");
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);check(ready!=NULL,"capsule attack control allocates");
  size_t n=RtlSaveSnapshotToMemory(ready,cap);check(n,"genuine pre-script attack readiness saves");
  if(getenv("MMX2_ZERO_CAPTURE_LOCK")) {
    /* A departing pellet at the left camera edge can retire before the first
     * observation. Only the discarded unlocked control moves into view;
     * restore the actual ready source before the native grab child appears. */
    uint8_t *b=coop_hurt_body(zero);
    printf("Native Zero capture positive placement: roster=%u source=%u,%u camera=%u,%u action=%02x/%02x forced=%02x locks=%02x/%02x\n",coop_context.players[0].character,coop_word(b+5),coop_word(b+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),b[2],b[3],b[0xa3],b[0x6e],g_ram[0x1f28]);
    coop_place(b,coop_word(g_ram+0x1e5d)+128,coop_word(b+8));memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
  }
  for(unsigned tick=0;tick<16;++tick) {
    coop_zero_lock_prepare_frame(!tick?fire:0);
    for(unsigned slot=0;slot<9;++slot) {
      const uint8_t *p=coop_hurt_owned_shot(zero,X2_COOP_SHOTS+slot*64);
      coop_zero_capsule_positive+=p[0] && (saber?coop_word(p+0x3e)==0x5a53 && coop_word(p+0x20):coop_word(p+0x3e)!=0x5a53);
    }
  }
  check(coop_zero_capsule_positive && RtlLoadSnapshotFromMemory(ready,n),"identical unlocked Fire positively attacks, then restores genuine readiness before X enters");free(ready);
  printf("Native Zero capsule lock positive: roster=%u zero=%u mode=%s samples=%u combo=%u ready=%u\n",coop_context.players[0].character,zero,mode,coop_zero_capsule_positive,z->combo,z->ready);
}
static void coop_zero_capsule_lock_begin(unsigned zero) {
  coop_zero_lock_prepare(zero,getenv("MMX2_ZERO_CAPSULE_LOCK"));
}
static void coop_zero_capsule_lock_sample(unsigned zero,bool requested) {
  ++coop_zero_capsule_locked;coop_zero_capsule_requested+=requested;
  coop_zero_capsule_slash+=coop_context.players[zero].zero_combat.slash!=0;
  for(unsigned slot=0;slot<9;++slot) {
    const uint8_t *p=coop_hurt_owned_shot(zero,X2_COOP_SHOTS+slot*64);if(!p[0])continue;
    if(coop_word(p+0x3e)==0x5a53) {++coop_zero_capsule_tagged;coop_zero_capsule_offensive+=coop_word(p+0x20)!=0;}
    else ++coop_zero_capsule_untagged;
  }
}

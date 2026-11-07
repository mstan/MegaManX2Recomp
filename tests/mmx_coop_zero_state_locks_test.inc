/* ZER-028 subsets: actual personal menus and an actual hostile-contact death.
 * Inputs prepare ordinary buster / saber readiness; never assign a lock,
 * attack, menu, damage or death result. Capture/other script locks stay open. */
static unsigned coop_zero_state_lock_missing;
static unsigned coop_zero_state_attacks(unsigned zero) {
  unsigned n=0;
  for(unsigned slot=0;slot<9;++slot)
    n+=coop_hurt_owned_shot(zero,X2_COOP_SHOTS+slot*64)[0]!=0;
  return n;
}
static void coop_zero_state_locks_check(const void *source,size_t n,unsigned enemy) {
  const size_t cap=2u*1024u*1024u;
  uint8_t *ready=malloc(cap),*locked=malloc(cap);
  check(ready && locked,"native Zero state-lock snapshots allocate");
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1,other=zero^1;
  unsigned fire=SNES_PAD_Y<<(zero*12),roster=coop_context.players[0].character;
  for(unsigned saber=0;saber<2;++saber) {
    check(RtlLoadSnapshotFromMemory(source,n),"Zero lock readiness restores the real damaging encounter");
    X2ZeroCombat *z=&coop_context.players[zero].zero_combat;
    coop_zero_firelock_frame(SNES_PAD_LEFT<<(zero*12));coop_zero_firelock_frame(0);
    if(saber) {
      for(unsigned tick=0;tick<600 && z->charge<201;++tick)coop_zero_firelock_frame(fire);
      check(z->charge==201,"actual held Zero Fire prepares full charge for state locks");
      for(unsigned tick=0;tick<90 && !(z->combo==1 && z->ready && !z->burst);++tick)coop_zero_firelock_frame(0);
      check(z->combo==1 && z->ready && !z->burst,"actual first beam supplies native second-burst readiness");
      coop_zero_firelock_frame(fire);
      for(unsigned tick=0;tick<90 && !(z->combo==2 && z->ready && !z->burst);++tick)coop_zero_firelock_frame(0);
    }
    for(unsigned tick=0;tick<300 && coop_zero_state_attacks(zero);++tick)coop_zero_firelock_frame(0);
    check(!coop_zero_state_attacks(zero) && (!saber || (z->combo==2 && z->ready && !z->burst)),
        "actual readiness has no pre-existing projectile before a lock is entered");
    size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"real unlocked Zero readiness saves");
    check(!coop_hurt_body(zero)[0x33],"unlocked Zero positive control uses the actual native buster selection");
    unsigned positive=0;uint64_t classes=0;
    for(unsigned tick=0;tick<16;++tick) {
      coop_zero_firelock_frame(!tick?fire:0);
      for(unsigned slot=0;slot<9;++slot) {
        const uint8_t *p=coop_hurt_owned_shot(zero,X2_COOP_SHOTS+slot*64);
        if(p[0] && p[10]<64)classes|=1ull<<p[10];
        positive+=p[0] && (saber?p[10]==3 && coop_word(p+0x3e)==0x5a53 && coop_word(p+0x20):coop_word(p+0x3e)!=0x5a53);
      }
    }
    printf("Native Zero lock positive control: roster=%u zero=%u saber=%u samples=%u classes=%016llx action=%02x/%02x\n",roster,zero,saber,positive,(unsigned long long)classes,coop_hurt_body(zero)[2],coop_hurt_body(zero)[3]);
    check(positive,"unlocked identical Fire positively creates the requested real buster or offensive saber");
    for(unsigned owner=0;owner<2;++owner) {
      check(RtlLoadSnapshotFromMemory(ready,rn),"personal menu starts from actual unlocked readiness");
      coop_zero_firelock_frame(SNES_PAD_START<<(owner*12));unsigned opened=0;
      for(;opened<180 && (g_ram[0x1ed9]!=2 || X2CoopRuntimeMenuOwner()!=owner+1);++opened)coop_zero_firelock_frame(0);
      check(opened<180,"actual Start opens the requested owner's native personal menu");
      size_t ln=RtlSaveSnapshotToMemory(locked,cap);check(ln,"actual personal-menu lock saves");
      for(unsigned lane=0;lane<2;++lane) {
        check(RtlLoadSnapshotFromMemory(locked,ln),"menu neutral/Fire restores identical actual pause state");
        unsigned locked_frames=0,attacks=0,slash=0;
        for(unsigned tick=0;tick<48;++tick) {
          unsigned before=X2CoopRuntimeMenuOwner();
          coop_zero_firelock_frame(lane && tick<24?fire:0);
          if(before==owner+1) {++locked_frames;attacks+=coop_zero_state_attacks(zero);slash+=z->slash!=0;}
        }
        printf("Native Zero menu lock: roster=%u zero=%u saber=%u owner=%u lane=%u positive=%u locked=%u shots=%u slash=%u menu=%u\n",roster,zero,saber,owner,lane,positive,locked_frames,attacks,slash,X2CoopRuntimeMenuOwner());
        check(locked_frames==48 && X2CoopRuntimeMenuOwner()==owner+1,"neutral/Fire exercises the entire real personal-menu lock");
        if(attacks || slash)coop_zero_state_lock_missing|=1u<<roster;
        coop_combat_replay("actual personal menu and blocked Zero Fire retain canonical rollback");
        coop_zero_firelock_frame(SNES_PAD_START<<(owner*12));unsigned closed=0;
        for(;closed<240 && X2CoopRuntimeMenuOwner();++closed)coop_zero_firelock_frame(0);
        check(closed<240,"native personal menu exits through its real Start/fade after lock input");
      }
    }
    check(RtlLoadSnapshotFromMemory(ready,rn),"native fatal lock restores the living enemy and Zero readiness");
    check(g_ram[enemy] && g_ram[enemy+0x26] && (g_ram[enemy+0x27]&127),"actual damaging hostile survives the lock-readiness prerequisite");
    unsigned ex=coop_word(g_ram+enemy+5),ey=coop_word(g_ram+enemy+8),lives=g_ram[0x1fb3];
    uint8_t *body=coop_hurt_body(zero);body[0x27]=1;body[0x28]=0;coop_place(body,ex,ey);
    coop_place(coop_hurt_body(other),ex-80,ey);coop_hurt_body(other)[0x27]=137;coop_hurt_body(other)[0x28]=128;
    unsigned fatal=0;
    for(;fatal<64 && coop_context.players[zero].status==X2_COOP_ALIVE;++fatal) {coop_hurt_body(other)[0x28]=128;frame(0);}
    check(fatal<64 && coop_context.players[zero].status==X2_COOP_FALLEN && !(coop_hurt_body(zero)[0x27]&127),
        "real hostile contact produces death before Zero's locked Fire inputs");
    size_t dn=RtlSaveSnapshotToMemory(locked,cap);check(dn,"actual native death lock saves");
    for(unsigned lane=0;lane<2;++lane) {
      check(RtlLoadSnapshotFromMemory(locked,dn),"dying/fallen neutral/Fire restores identical actual death");
      unsigned attacks=0,slash=0,dying=0,finished=0;
      for(unsigned tick=0;tick<180;++tick) {
        coop_hurt_body(other)[0x28]=128;frame(lane && tick<90?fire:0);
        body=coop_hurt_body(zero);attacks+=coop_zero_state_attacks(zero);slash+=z->slash!=0;
        dying+=body[2]==0x0c && body[0x0e]!=0;finished+=body[2]==0x0c && !body[0x0e];
        if(coop_context.players[zero].status!=X2_COOP_FALLEN || coop_context.players[other].status!=X2_COOP_ALIVE ||
            coop_context.anchor!=other || g_ram[0x1fb3]!=lives || (body[0x27]&127))check(false,"locked Fire cannot revive Zero, remove its survivor or charge a life");
        if(tick==8 || tick==120)coop_combat_replay("actual dying/fallen Zero and held/released Fire retain canonical rollback");
      }
      printf("Native Zero death lock: roster=%u zero=%u saber=%u lane=%u positive=%u fatal=%u dying=%u finished=%u shots=%u slash=%u HP=%u lives=%u/%u\n",roster,zero,saber,lane,positive,fatal,dying,finished,attacks,slash,coop_hurt_body(other)[0x27]&127,g_ram[0x1fb3],lives);
      check(dying && finished && (coop_hurt_body(other)[0x27]&127)==9,"Zero fire-lock control spans actual death presentation and completed fallen state with injured survivor");
      if(attacks || slash)coop_zero_state_lock_missing|=1u<<(roster+2);
    }
  }
  check(RtlLoadSnapshotFromMemory(source,n),"native Zero menu/death lock comparison restores its untouched encounter");
  free(ready);free(locked);
}

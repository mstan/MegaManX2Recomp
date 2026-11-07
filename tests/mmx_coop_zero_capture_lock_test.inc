/* ZER-028: reuse the real class34 child and fixed native owner from E130.
 * Fire begins at the actual forced96 boundary, before action16 need appear.
 * Never assign a grab, lock, combat readiness, projectile or escape result. */
static unsigned coop_zero_capture_lock_bad,coop_zero_capture_lock_seen;
static void coop_zero_capture_lock_check(const void *source,size_t n,unsigned boss) {
  const size_t cap=2u*1024u*1024u;uint8_t *locked=malloc(cap);
  check(locked && RtlLoadSnapshotFromMemory(source,n),"Zero capture lock restores the actual living encounter");
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1,other=zero^1;
  unsigned roster=coop_context.players[0].character,owner=coop_context.anchor;
  check(owner==zero,"actual native door input makes Zero the existing grab child's selected owner");
  unsigned hurt=0;for(;hurt<180 && coop_hurt_body(zero)[2]==0x0e;++hurt)coop_zero_firelock_frame(0);
  printf("Native Zero capture readiness recovery: roster=%u waited=%u action=%02x/%02x forced=%02x\n",roster,hurt,coop_hurt_body(zero)[2],coop_hurt_body(zero)[3],coop_hurt_body(zero)[0xa3]);
  check(hurt<180 && !coop_capture_child_locked(coop_hurt_body(zero)),"original hurt recovery finishes naturally before unlocked attack preparation");
  coop_zero_lock_prepare(zero,getenv("MMX2_ZERO_CAPTURE_LOCK"));
  check(g_ram[boss] && (g_ram[boss+0x27]&127) && !(g_ram[boss+0x36]&1),"genuine Zero readiness precedes a living uncaptured native parent");
  unsigned child=0,waited=0;
  for(;waited<3600 && !child;++waited) {
    for(unsigned d=0xd18;d<0x1518;d+=64)
      if(g_ram[d] && g_ram[d+10]==0x34 && g_ram[d+11]==2 && coop_word(g_ram+d+12)==boss && g_ram[d+1]<=2) {child=d;break;}
    if(!child)coop_zero_firelock_frame(0);
  }
  check(child && !(g_ram[boss+0x36]&1),"actual native parent allocates the initialized grab child before the fire-lock check");
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *b=coop_hurt_body(seat);b[0x27]=(uint8_t)(128|(seat==zero?5:9));b[0x28]=128;
    if(seat==other) {const uint8_t *v=coop_hurt_body(zero);coop_place(b,coop_word(v+5)-96,coop_word(v+8));memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;}
  }
  unsigned acquired=0;
  for(;acquired<240;++acquired) {
    if((g_ram[boss+0x36]&1) && coop_capture_child_locked(coop_hurt_body(zero)))break;
    coop_zero_firelock_frame(0);
  }
  const uint8_t *v=coop_hurt_body(zero);X2ZeroCombat *z=&coop_context.players[zero].zero_combat;
  printf("Native Zero capture lock boundary: roster=%u zero=%u mode=%s waited=%u acquired=%u grab=%02x action=%02x/%02x forced=%02x combo=%u ready=%u prior_shots=%u positive=%u\n",roster,zero,getenv("MMX2_ZERO_CAPTURE_LOCK"),waited,acquired,g_ram[boss+0x36],v[2],v[3],v[0xa3],z->combo,z->ready,coop_zero_state_attacks(zero),coop_zero_capsule_positive);
  check(acquired<240 && !coop_capture_child_locked(coop_hurt_body(other)) && !coop_zero_state_attacks(zero),"native child actually captures only ready Zero with no pre-existing attack");
  coop_combat_replay("actual pending native Zero capture lock retains canonical rollback");
  size_t ln=RtlSaveSnapshotToMemory(locked,cap);check(ln,"actual first native capture boundary saves before requested Fire");
  unsigned native_release_attack[2]={0},native_release[2]={0};
  for(unsigned lane=0;lane<5;++lane) {
    bool stock=lane<2,fire_lane=lane!=2;unsigned delay=lane==1 || lane==4?8:0;
    check(RtlLoadSnapshotFromMemory(locked,ln),"neutral and Fire capture lanes restore the identical actual lock boundary");
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,zero),"native capture Fire control projects the genuinely captured body");
      check(X2CoopRuntimeDetach(),"capture release-input control runs detached original X");
    }
    X2CoopContextCapture(&coop_context,g_ram);
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];for(unsigned seat=0;seat<2;++seat)memcpy(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
    unsigned lives=g_ram[0x1fb3],pinned=0,requested=0,untagged=0,tagged=0,offensive=0,slash=0,stolen=0,release=0,release_attacks=0;
    for(unsigned tick=0;tick<48;++tick) {
      v=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);
      if(!stock) {
        uint8_t *partner=coop_hurt_body(other);
        coop_place(partner,coop_word(v+5)+8,coop_word(v+8));memcpy(partner+0x22,partner+5,2);memcpy(partner+0x24,partner+8,2);memset(partner+0x1a,0,4);partner[4]=partner[7]=0;
      }
      bool before=(g_ram[boss+0x36]&1) || coop_capture_child_locked(v),fire=fire_lane && tick>=delay && tick<delay+24;
      requested+=before && fire;
      if(stock) {g_ram[X2_COOP_BODY+0x28]=128;frame(fire?SNES_PAD_Y:0);}
      else coop_zero_firelock_frame(fire?SNES_PAD_Y<<(zero*12):0);
      unsigned shots=0;for(unsigned slot=0;slot<9;++slot) {const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(zero,X2_COOP_SHOTS+slot*64);shots+=p[0]!=0;}
      v=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);
      if(before && ((g_ram[boss+0x36]&1) || coop_capture_child_locked(v))) {
        ++pinned;if(!stock) {stolen+=coop_capture_child_locked(coop_hurt_body(other));slash+=z->slash!=0;}
        for(unsigned slot=0;slot<9;++slot) {const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(zero,X2_COOP_SHOTS+slot*64);if(!p[0])continue;
          if(coop_word(p+0x3e)==0x5a53) {++tagged;offensive+=coop_word(p+0x20)!=0;}else ++untagged;
        }
      }
      v=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);
      if(before && !(g_ram[boss+0x36]&1) && !coop_capture_child_locked(v)) {release=tick+1;release_attacks=shots+(!stock && z->slash!=0);break;}
      if(!stock && tick==8)coop_combat_replay("actual captured Zero with neutral or requested Fire retains canonical rollback");
    }
    check(fire_lane?requested!=0:pinned==48,"Fire requests reach actual capture, including legitimate native Fire-to-escape");
    if(!fire_lane)check(!release && !untagged && !tagged && !slash,"neutral original capture remains pinned without any attack");
    for(unsigned tick=0;tick<160 && !release;++tick) {
      unsigned input=(tick%4)<2?((tick&4)?SNES_PAD_LEFT:SNES_PAD_RIGHT):0;
      if(stock) {g_ram[X2_COOP_BODY+0x28]=128;frame(input);}else coop_zero_firelock_frame(input<<(zero*12));
      if(!(g_ram[boss+0x36]&1) && !coop_capture_child_locked(stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero)))release=49+tick;
    }
    if(stock) {
      native_release_attack[delay!=0]=release_attacks;native_release[delay!=0]=release;
      printf("Native original capture Fire reference: roster=%u delay=%u pinned=%u requested=%u shots_while_pinned=%u release=%u release_attacks=%u HP=%u lives=%u/%u\n",roster,delay,pinned,requested,untagged+tagged,release,release_attacks,g_ram[X2_COOP_BODY+0x27]&127,g_ram[0x1fb3],lives);
      check(release && !untagged && !tagged && g_ram[0x1fb3]==lives,"actual original Fire may escape but cannot attack while the captor retains its lock");
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original capture Fire reference restores co-op attachment");continue;
    }
    X2CoopContextCapture(&coop_context,g_ram);bool resources=true;
    for(unsigned seat=0;seat<2;++seat)resources=resources && !memcmp(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
    printf("Native Zero capture lock decision: roster=%u zero=%u mode=%s lane=%u delay=%u pinned=%u requested=%u positive=%u untagged=%u tagged=%u offensive=%u slash=%u stolen=%u release=%u release_attacks=%u native_release=%u native_release_attacks=%u HP=%u/%u lives=%u/%u resources=%u\n",roster,zero,getenv("MMX2_ZERO_CAPTURE_LOCK"),lane,delay,pinned,requested,coop_zero_capsule_positive,untagged,tagged,offensive,slash,stolen,release,release_attacks,native_release[delay!=0],native_release_attack[delay!=0],coop_hurt_body(zero)[0x27]&127,coop_hurt_body(other)[0x27]&127,g_ram[0x1fb3],lives,resources);
    if(untagged || tagged || offensive || slash || stolen || !release || (!native_release_attack[delay!=0] && release_attacks) || !resources || g_ram[0x1fb3]!=lives || (coop_hurt_body(zero)[0x27]&127)!=5 || (coop_hurt_body(other)[0x27]&127)!=9)coop_zero_capture_lock_bad|=1u<<roster;
    coop_combat_replay("actual capture Fire outcome and native release retain canonical rollback");
  }
  coop_zero_capture_lock_seen|=1u<<roster;
  check(RtlLoadSnapshotFromMemory(source,n),"Zero capture fire-lock check restores the untouched living encounter");free(locked);
}

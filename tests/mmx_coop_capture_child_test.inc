/* DMG-015: class34/subtype2 performs the grab query; its parent owns the pin.
 * Wait for actual allocation/initialization. Position/protection prepare contact;
 * never supply a child, grab/forced action, escape count, release or result. */
static unsigned coop_capture_child_missing;
static unsigned coop_capture_independent_seen;
static unsigned coop_capture_binding_samples;
static void coop_capture_binding_observe(CpuState *cpu,uint32_t pc) {
  if(!X2CoopRuntimeActive() || coop_capture_binding_samples>=128)return;
  unsigned at=pc&0x7fffff,d=cpu->D;
  if(d<0xd18 || d>=0x10d8 || (d-0xd18)%64 || g_ram[d+10]!=0x34)return;
  if(getenv("MMX2_CAPTURE_INDEPENDENT_PROBE") && at==0x04b31d) {
    const uint8_t *target=g_ram+X2_COOP_BODY;const X2CoopPlayer *p=&coop_context.players[coop_context.current];
    check(p->status==X2_COOP_ALIVE && (target[0x27]&127) && target[0xe] && !p->transport.phase &&
        !target[0x30] && !target[0x6e] && !target[0xa3],"actual independent native AI constructs its grab against an eligible living body");
  }
  if(at==0x00d1cd && !(g_ram[d+0x36]&1))return;
  ++coop_capture_binding_samples;
  printf("Native capture binding: roster=%u pc=%06x actor=%04x subtype=%u tag=%u child=%04x child_tag=%u current=%u anchor=%u pads=%03x/%03x actions=%04x previous=%04x edges=%04x escape=%u grab=%02x\n",
      coop_context.players[0].character,at,d,g_ram[d+11],g_ram[d+0x3f],cpu->X,
      cpu->X<0x1fc0?g_ram[cpu->X+0x3f]:0,coop_context.current,coop_context.anchor,
      coop_context.players[0].input,coop_context.players[1].input,
      coop_word(g_ram+X2_COOP_BODY+0x36),coop_word(g_ram+X2_COOP_BODY+0x38),
      coop_word(g_ram+X2_COOP_BODY+0x3a),g_ram[d+0x37],g_ram[d+0x36]);
}
static bool coop_capture_child_locked(const uint8_t *b) {return b[2]==0x16 || b[0xa3]==0x96;}
static void coop_capture_child_check(const void *source,size_t n,unsigned boss) {
  bool independent=getenv("MMX2_CAPTURE_INDEPENDENT_PROBE")!=NULL,prior_independent=X2CoopViewsIndependent();
  if(getenv("MMX2_CAPTURE_BINDING_TRACE") || independent) {
    const unsigned sites[]={0x04b31d,0x04b668,0x00d1cd};
    for(unsigned i=0;i<sizeof(sites)/sizeof(sites[0]);++i)
      check(interp_bridge_add_pre_opcode_hook(sites[i],coop_capture_binding_observe),"bounded actual capture binding observer registers");
    coop_capture_binding_samples=0;
  }
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);
  check(ready && RtlLoadSnapshotFromMemory(source,n),"capture child restores the actual living native parent");
  if(independent)X2CoopViewsConfigure(true);
  unsigned caller=coop_context.anchor;
  unsigned child=0,waited=0;
  for(;waited<3600 && !child;++waited) {
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    frame(0);
    for(unsigned d=0xd18;d<0x1518;d+=64)
      if(g_ram[d] && g_ram[d+10]==0x34 && g_ram[d+11]==2 && coop_word(g_ram+d+12)==boss && g_ram[d+1]<=2) {child=d;break;}
  }
  unsigned owner=coop_context.anchor;
  if(independent && child) {
    /* Independent AI may choose a body other than its caller. The actual
     * construction binding identifies that result; world ownership does not. */
    unsigned completed=0;
    for(;completed<16;++completed) {
      unsigned pc=(unsigned)interp_bridge_lle_resume_pc();
      if(pc==0x008100 || pc==0x008103)break;
      frame(0);
    }
    check(completed<16 && coop_context.current==caller && coop_context.anchor==caller,
        "actual independent capture construction restores its native caller before the completed-frame boundary");
    check(g_ram[child+0x3f]>=1 && g_ram[child+0x3f]<=2 && g_ram[boss+0x3f]==g_ram[child+0x3f],
        "independent capture victim comes from the real native child construction binding");
    owner=g_ram[child+0x3f]-1;
    const uint8_t *target=coop_hurt_body(owner);
    printf("Native independent capture target: roster=%u caller=%u victim=%u child=%04x HP=%u status=%u visible=%02x hold=%02x/%02x/%02x\n",
        coop_context.players[0].character,caller,owner,child,target[0x27]&127,coop_context.players[owner].status,target[0xe],target[0x30],target[0x6e],target[0xa3]);
    check(coop_context.players[owner].status==X2_COOP_ALIVE && (target[0x27]&127),
        "actual independent construction binding retains its living selected victim");
  }
  printf("Native capture child prerequisite: roster=%u owner=%u waited=%u parent=%04x child=%04x modes=%u/%u timer=%u xy=%u,%u parent_xy=%u,%u\n",coop_context.players[0].character,owner,waited,boss,child,child?g_ram[child+1]:0,child?g_ram[child+2]:0,child?g_ram[child+0x37]:0,child?coop_word(g_ram+child+5):0,child?coop_word(g_ram+child+8):0,coop_word(g_ram+boss+5),coop_word(g_ram+boss+8));
  if(child)printf("Native capture construction tags: parent=%u child=%u\n",g_ram[boss+0x3f],g_ram[child+0x3f]);
  check(child && !(g_ram[boss+0x36]&1),"original parent actually allocates its uncaptured subtype2 grab child");
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"actual initialized grab-child source saves");
  /* 04:B735 copies the currently projected body at child construction. Keep
   * that genuine victim; moving a different body onto an allocated child
   * cannot retrospectively choose its target. Existing door inputs select
   * the actual world owner, without assigning an anchor/capture result. */
  for(unsigned lane=0;lane<3;++lane) {
    bool stock=lane==0;unsigned victim=stock?0:owner,other=victim^1;
    check(RtlLoadSnapshotFromMemory(ready,rn),"native capture lanes restore the identical actual child and parent");
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,owner),"original capture reference projects the genuinely selected victim");
      if(independent)coop_context.anchor=(uint8_t)owner; /* Isolated original control for the actual selected body. */
      check(X2CoopRuntimeDetach(),"grab-child reference uses detached original gameplay");
    }
    unsigned lives=g_ram[0x1fb3],captured=0,foreign=0,eligible=0;
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      b[0x27]=(uint8_t)(128|(seat==victim?5:9));b[0x28]=128;
      if(!stock && seat==other) {
        const uint8_t *captive=coop_hurt_body(victim);
        coop_place(b,coop_word(captive+5)-96,coop_word(captive+8));memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
      }
    }
    uint8_t energy_before[2][X2_COOP_ENERGY_BYTES];
    if(!stock) {
      X2CoopContextCapture(&coop_context,g_ram);
      for(unsigned seat=0;seat<2;++seat)memcpy(energy_before[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
    }
    unsigned dragged=0;
    for(unsigned tick=0;tick<240 && !captured && !foreign;++tick) {
      /* The actual child has120 native drag updates. B538 carries the
       * selected body; B547 waits until it reaches its saved destination.
       * Do not reposition the victim or replace those native results. */
      const uint8_t *before=stock?g_ram+X2_COOP_BODY:coop_hurt_body(victim);
      eligible+=g_ram[child] && (before[0x27]&127) && !before[0x88];
      frame(0);
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(victim);
      dragged+=g_ram[child] && coop_word(b+5)==coop_word(g_ram+child+5) && coop_word(b+8)==coop_word(g_ram+child+8);
      captured=(g_ram[boss+0x36]&1) && coop_capture_child_locked(b);
      if(!stock)foreign=(g_ram[boss+0x36]&1) && coop_capture_child_locked(coop_hurt_body(other));
    }
    const uint8_t *v=stock?g_ram+X2_COOP_BODY:coop_hurt_body(victim);
    printf("Native capture child acquisition: stock=%u roster=%u owner=%u victim=%u eligible=%u dragged=%u captured=%u foreign=%u grab=%02x action=%02x/%02x forced=%02x hurtlock=%02x child=%u/%u/%u timer=%u sequence=%02x pose=%02x\n",stock,coop_context.players[0].character,owner,victim,eligible,dragged,captured,foreign,g_ram[boss+0x36],v[2],v[3],v[0xa3],v[0x88],g_ram[child],g_ram[child+1],g_ram[child+2],g_ram[child+0x37],v[0x3c],v[0x17]);
    check(eligible,"capture victim genuinely reaches the native child with positive HP and no hurt lock");
    if(stock)check(captured && !foreign,"detached original child positively acquires its real native victim");
    if(!captured || foreign) {
      coop_capture_child_missing|=1u<<(coop_context.players[0].character*2+victim);
      coop_combat_replay("observed native capture eligibility outcome retains canonical rollback");continue;
    }
    if(!stock)coop_combat_replay("actual active native capture retains victim ownership across rollback");
    if(independent && !stock) {
      check(X2CoopViewsNearest(g_ram,&coop_context,(int)coop_word(v+5),(int)coop_word(v+8))==other,
          "actual native captured body is ineligible while the living free partner remains a valid AI target");
    }
    unsigned pinned=0,stolen=0,released=0,post_pinned=0,post_free=0;
    for(unsigned tick=0;tick<160;++tick) {
      if(lane==2 && tick==8) {
        /* X1 G009 varies the projected world actor while the original
         * captor is holding its victim. This is an assisted projection
         * prerequisite, not an authored scene-transfer qualification.
         * Preserve all native grab/forced-action/escape fields. */
        unsigned idle_wait=0;
        for(;idle_wait<16;++idle_wait) {
          unsigned pc=(unsigned)interp_bridge_lle_resume_pc();
          if((pc==0x008100 || pc==0x008103) && !X2CoopRuntimeController()->pass)break;
          frame(0);
        }
        check(idle_wait<16,"capture projection changes only at the original completed-frame wait loop");
        uint8_t native_parent[64];memcpy(native_parent,g_ram+boss,64);
        uint8_t action=coop_hurt_body(victim)[2],forced=coop_hurt_body(victim)[0xa3];
        X2CoopContextCapture(&coop_context,g_ram);
        check(X2CoopContextSelect(&coop_context,g_ram,other),"active capture selects the other ordinary native world projection");
        coop_context.anchor=(uint8_t)other;
        X2CoopRuntimeStateLoaded(); /* Existing restore hook applies the selected character's collision profile. */
        check(!memcmp(native_parent,g_ram+boss,64) && coop_hurt_body(victim)[2]==action && coop_hurt_body(victim)[0xa3]==forced,
            "projection preserves native captor and actual victim lock fields");
        printf("Native active capture projection: roster=%u victim=%u old_owner=%u new_owner=%u idle_wait=%u grab=%02x action=%02x/%02x forced=%02x/%02x\n",coop_context.players[0].character,victim,owner,coop_context.anchor,idle_wait,g_ram[boss+0x36],coop_hurt_body(victim)[2],coop_hurt_body(other)[2],coop_hurt_body(victim)[0xa3],coop_hurt_body(other)[0xa3]);
        coop_combat_replay("valid active-capture projection and native collision profile retain canonical rollback");
      }
      if(!stock) {
        const uint8_t *captive=coop_hurt_body(victim);uint8_t *b=coop_hurt_body(other);
        coop_place(b,coop_word(captive+5)+8,coop_word(captive+8));memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
      }
      unsigned input=tick>=16 && (tick%4)<2?((tick&4)?SNES_PAD_LEFT:SNES_PAD_RIGHT):0;
      frame(input<<((stock?0:victim)*12));
      v=stock?g_ram+X2_COOP_BODY:coop_hurt_body(victim);
      if(lane==2 && tick>=8 && tick<16) {
        post_pinned+=(g_ram[boss+0x36]&1) && coop_capture_child_locked(v);
        post_free+=!coop_capture_child_locked(coop_hurt_body(other));
      }
      if(g_ram[boss+0x36]&1) {
        pinned+=coop_capture_child_locked(v);
        if(!stock)stolen+=coop_capture_child_locked(coop_hurt_body(other));
      } else if(!coop_capture_child_locked(v)) {released=tick+1;break;}
    }
    printf("Native capture child ownership: stock=%u roster=%u lane=%u victim=%u pinned=%u stolen=%u release=%u post_pinned=%u post_free=%u grab=%02x forced=%02x HP=%u otherHP=%u lives=%u/%u sequence=%02x pose=%02x\n",stock,coop_context.players[0].character,lane,victim,pinned,stolen,released,post_pinned,post_free,g_ram[boss+0x36],v[0xa3],v[0x27]&127,stock?0:coop_hurt_body(other)[0x27]&127,g_ram[0x1fb3],lives,v[0x3c],v[0x17]);
    if(stock)check(pinned && !stolen && released,"original capture pins before actual directional struggle releases its victim");
    else {
      X2CoopContextCapture(&coop_context,g_ram);bool resources=true;
      for(unsigned seat=0;seat<2;++seat)resources=resources && !memcmp(energy_before[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
      if(!pinned || stolen || !released || g_ram[0x1fb3]!=lives || !resources || (v[0x27]&127)!=5 ||
          (coop_hurt_body(other)[0x27]&127)!=9 || (lane==2 && (post_pinned!=8 || post_free!=8)))coop_capture_child_missing|=1u<<(coop_context.players[0].character*2+victim);
      coop_combat_replay("actual capture release and counterpart preserve canonical rollback");
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original grab control restores co-op attachment");
  }
  if(independent) {coop_capture_independent_seen|=1u<<coop_context.players[0].character;X2CoopViewsConfigure(prior_independent);}
  check(RtlLoadSnapshotFromMemory(source,n),"capture-child comparison restores the untouched living encounter");free(ready);
}

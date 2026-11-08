/* NAT-014: one authored stage6 class0B personal trap. This is neither a
 * ground-shock nor a wind/current oracle. Spawn/contact/phase/countdown and
 * release remain native, including the original X/imported-Zero positives. */
static bool coop_trap_observing;
static unsigned coop_trap_slot,coop_trap_boss,coop_trap_world,coop_trap_parent,coop_trap_updates;
static unsigned coop_trap_world_parent,coop_trap_world_child,coop_trap_source_bad;
static unsigned coop_trap_timer_calls,coop_trap_timer_bad,coop_trap_timer,coop_trap_edge,coop_trap_edges;
static void coop_trap_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_trap_observing)return;
  unsigned at=pc&0x7fffff,d=cpu->D;
  if(at==0x00ce73){
    if(coop_trap_world && coop_trap_world_parent!=1)++coop_trap_source_bad;
    coop_trap_world_parent=coop_trap_world_child=0;++coop_trap_world;return;
  }
  if(at==0x00d1cd && d==coop_trap_boss){
    ++coop_trap_parent;if(++coop_trap_world_parent>1)++coop_trap_source_bad;return;
  }
  if(d!=coop_trap_slot)return;
  if(at==0x02d9ad){++coop_trap_updates;if(++coop_trap_world_child>1)++coop_trap_source_bad;return;}
  if(at==0x02dbb9) {
    coop_trap_timer=g_ram[d+0x38];coop_trap_edge=coop_word(g_ram+0x0a12)!=0;
    if(!coop_trap_timer_calls && coop_trap_timer!=50)++coop_trap_timer_bad;
    coop_trap_edges+=coop_trap_edge;return;
  }
  if(at==0x02dbd8) {
    ++coop_trap_timer_calls;
    if(g_ram[d+0x38]!=(uint8_t)(coop_trap_timer-coop_trap_edge))++coop_trap_timer_bad;
  }
}
static void coop_trap_frame(unsigned input) {
  unsigned world=coop_trap_world,hardware=0;
  do {frame(input);++hardware;}while(coop_trap_world==world && hardware<16);
  check(coop_trap_world==world+1,"personal trap samples one actual native world update");
}
static bool coop_trap_locked(const uint8_t *b) {return b[2]==0x16 || b[0xa3]==0x96;}
static bool coop_trap_separated(unsigned x,unsigned y,const uint8_t *boss,const uint8_t *body) {
  /* Native bank06 records are signed center X/Y, half width/height. Add the
   * actual selected X/Zero body extent, rather than hiding parent damage. */
  unsigned a=coop_word(boss+0x20),b=coop_word(body+0x20);
  const uint8_t *rom=g_snes->cart->rom;size_t size=g_snes->cart->romImageSize;
  size_t pa=6*32768+(a&32767),pb=6*32768+(b&32767);
  if(a<32768 || b<32768 || pa+4>size || pb+4>size)return false;
  int ax=(int)coop_word(boss+5)+(boss[0x11]&64?-(int8_t)rom[pa]:(int8_t)rom[pa]);
  int ay=(int)coop_word(boss+8)+(boss[0x11]&128?-(int8_t)rom[pa+1]:(int8_t)rom[pa+1]);
  int bx=(int)x+(body[0x11]&64?-(int8_t)rom[pb]:(int8_t)rom[pb]);
  int by=(int)y+(body[0x11]&128?-(int8_t)rom[pb+1]:(int8_t)rom[pb+1]);
  return abs(ax-bx)>(int)(rom[pa+2]+rom[pb+2]+8) || abs(ay-by)>(int)(rom[pa+3]+rom[pb+3]+8);
}
static void coop_crystal_trap_check(const void *ready,size_t n,unsigned boss) {
  const unsigned hooks[]={0x00ce73,0x00d1cd,0x02d9ad,0x02dbb9,0x02dbd8};
  for(unsigned i=0;i<sizeof(hooks)/sizeof(hooks[0]);++i)
    check(interp_bridge_add_pre_opcode_hook(hooks[i],coop_trap_observe),"bounded native trap boundary observes actual source and countdown");
  /* Both original geometry controls precede either cooperative verdict. */
  for(unsigned lane=0;lane<4;++lane) {
    bool stock=lane<2;unsigned seat=stock?lane:lane-2,other=seat^1;
    check(RtlLoadSnapshotFromMemory(ready,n),"personal trap restores the existing living stage6 encounter");
    uint8_t original[X2_COOP_BODY_BYTES];memcpy(original,coop_hurt_body(seat),sizeof(original));
    X2ZeroGeometry shape={0};
    if(stock) {
      check(X2CoopRuntimeDetach() && X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) &&
          X2ZeroGeometrySelect(&shape,coop_context.players[seat].character==X2_COOP_ZERO),
          "personal trap original uses the selected original X or independently imported Zero geometry");
      memcpy(g_ram+X2_COOP_BODY,original,sizeof(original));X2CoopControllerSetRoutingEnabled(true);
    }
    unsigned lives=g_ram[0x1fb3],ground_y=coop_word(original+8),spawn=0,child=0,captured=0;
    coop_trap_slot=~0u;coop_trap_boss=boss;
    coop_trap_world=coop_trap_parent=coop_trap_updates=coop_trap_timer_calls=coop_trap_timer_bad=0;
    coop_trap_edges=0;
    coop_trap_world_parent=coop_trap_world_child=coop_trap_source_bad=0;
    coop_trap_observing=true;
    /* One bounded arena/attack. Wait for an actual class0B to travel clear
     * of its parent's real damage box; never manufacture a hostile child. */
    for(;spawn<1200 && !child;++spawn) {
      uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      body[0x27]=(uint8_t)(128|g_ram[0x1fd1]);
      if(!stock)coop_hurt_body(other)[0x27]=(uint8_t)(128|g_ram[0x1fd1]);
      coop_trap_frame(0);
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(body[0x88] || coop_trap_locked(body))continue;
      for(unsigned d=0x1318;d<0x1518;d+=64)
        if(g_ram[d] && g_ram[d+10]==0x0b && g_ram[d+1]==2 && g_ram[d+2]<8 &&
           g_ram[d+0xe] && coop_trap_separated(coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram+boss,body)) {child=d;break;}
    }
    printf("Native personal trap prerequisite: stock=%u roster=%u seat=%u character=%u waited=%u boss=%04x child=%04x phase=%u/%u xy=%u,%u hurtlock=%02x\n",
        stock,coop_context.players[0].character,seat,coop_context.players[seat].character,spawn,boss,child,
        child?g_ram[child+1]:0,child?g_ram[child+2]:0,child?coop_word(g_ram+child+5):0,child?coop_word(g_ram+child+8):0,
        (stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x88]);
    check(child,"original personal-trap prerequisite genuinely allocates an eligible parent-separated class0B");
    coop_trap_slot=child;
    uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    unsigned cx=coop_word(g_ram+0x1e5d),px=coop_word(g_ram+child+5),py=coop_word(g_ram+child+8);
    coop_place(body,px,py);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);
    body[0x27]=133; /* Positive HP prerequisite; no protection/force/timer is supplied. */
    if(!stock) {
      uint8_t *peer=coop_hurt_body(other);
      unsigned away=px>=coop_word(g_ram+boss+5)?px+80:px-80;
      if(away<cx+16)away=cx+16;if(away>cx+240)away=cx+240;
      coop_place(peer,away,ground_y);memcpy(peer+0x22,peer+5,2);memcpy(peer+0x24,peer+8,2);peer[0x27]=137;
    }
    uint8_t reserves[2][X2_COOP_ENERGY_BYTES];
    if(!stock) {X2CoopContextCapture(&coop_context,g_ram);for(unsigned s=0;s<2;++s)memcpy(reserves[s],coop_context.players[s].energy,sizeof(reserves[s]));}
    unsigned quiet=0,motion=0,pinned=0,foreign=0,released=0,prior_y=py,active_replay=0;
    for(unsigned tick=0;tick<560 && !released;++tick) {
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(!captured && tick>=32)break;
      /* First let the authored motion reach its genuine escape phase. Then
       * each press/release supplies real directional edges to its counter. */
      unsigned input=quiet>=16 && g_ram[child+2]==8 && g_ram[child+3]==6 && tick%4<2?
          ((tick&4)?SNES_PAD_LEFT:SNES_PAD_RIGHT):0;
      coop_trap_frame(input<<((stock?0:seat)*12));
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(coop_trap_locked(body) && g_ram[child] && g_ram[child+2]==8) {
        captured=1;++pinned;if(!input)++quiet;
        motion+=coop_word(body+8)!=prior_y;prior_y=coop_word(body+8);
        if(!stock && !active_replay && g_ram[child+3]==6) {
          coop_trap_observing=false;coop_combat_replay("genuine personal-trap motion and native escape phase retain canonical rollback");
          coop_trap_observing=true;active_replay=1;
        }
      } else if(captured && g_ram[child+2]==10 && !coop_trap_locked(body))released=tick+1;
      if(!stock)foreign+=coop_trap_locked(coop_hurt_body(other));
    }
    body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    bool resources=true;
    if(!stock) {X2CoopContextCapture(&coop_context,g_ram);for(unsigned s=0;s<2;++s)resources&=!memcmp(reserves[s],coop_context.players[s].energy,sizeof(reserves[s]));}
    printf("Native personal trap decision: stock=%u roster=%u seat=%u captured=%u pinned=%u motion=%u quiet=%u release=%u countdown_calls=%u edges=%u countdown_bad=%u source_bad=%u foreign=%u HP=%u/%u lives=%u/%u rollback=%u\n",
        stock,coop_context.players[0].character,seat,captured,pinned,motion,quiet,released,coop_trap_timer_calls,coop_trap_edges,coop_trap_timer_bad,coop_trap_source_bad,foreign,
        body[0x27]&127,stock?0:coop_hurt_body(other)[0x27]&127,g_ram[0x1fb3],lives,active_replay);
    check(captured && pinned>=16 && motion && quiet>=16 && released && coop_trap_timer_calls>=50 && coop_trap_edges==50 &&
        !coop_trap_timer_bad && !coop_trap_source_bad && !foreign && resources && g_ram[0x1fb3]==lives &&
        (body[0x27]&127)==5 && (stock || ((coop_hurt_body(other)[0x27]&127)==9 && active_replay)),
        stock?"original personal trap positively moves, holds and releases through actual directional countdown":
        "personal trap retains its actual victim, one source/timer update, private reserves and team lives");
    coop_trap_observing=false;
    if(stock)check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"personal trap original restores normal co-op geometry and attachment");
    else coop_combat_replay("genuine personal-trap release and counterpart preserve canonical rollback");
  }
  coop_trap_observing=false;check(RtlLoadSnapshotFromMemory(ready,n),"personal trap restores its untouched living encounter");
}

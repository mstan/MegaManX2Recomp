/* WPN-033: real Crystal Hunter contact must create the native support. */
static unsigned coop_crystal_rider_slot,coop_crystal_rider_stock,coop_crystal_rider_active,coop_crystal_rider_enemy;
static unsigned coop_crystal_pool_active,coop_crystal_pool_owner,coop_crystal_pool_allocations,coop_crystal_pool_returns,coop_crystal_finite_owner;
static unsigned coop_crystal_caller_unready,coop_crystal_caller_seen;
static void coop_native_suspend_source_check(unsigned prepared_source);
static bool coop_native_idle_ready(void);
static unsigned coop_crystal_ladder_active,coop_crystal_ladder_slot,coop_crystal_ladder_flag,coop_crystal_ladder_births;
static unsigned coop_crystal_rider_top[2],coop_crystal_rider_carry[2],coop_crystal_rider_missing;
static int coop_crystal_original_top;
static int coop_crystal_original_contact_top;
static struct {unsigned worlds,completed,parent,enemy,entries[2],controllers[2],resolved[2];} coop_crystal_rider_native;
static bool coop_crystal_fire_diagnostic,coop_crystal_fire_stock;
static unsigned coop_crystal_fire_caster,coop_crystal_fire_entries,coop_crystal_fire_allocations;
static bool coop_crystal_approach_protection,coop_crystal_recovered_controller;
static unsigned coop_crystal_ready_action=~0u;
static bool coop_crystal_fire_ready(const uint8_t *b) {
  unsigned action=b[2];
  /* Original AOT need not visit interior9631 as an opcode. At the existing
   * 9430/94C1 boundaries, require an initialized neutral state that remains
   * stable across actual controller work. Idle96D1 tests5E before Fire96DA;
   * 9436 folds2B/2C into5E. Fall98CD and landing999B test Fire first. */
  return b[1]==2 && b[3]==2 && (b[0x27]&127) &&
      !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63] &&
      !(coop_word(b+0x36)&0x4000) && !(coop_word(b+0x3a)&0x4000) &&
      ((action==0 && ((b[0x2b]|b[0x2c])&4)) || action==8 || action==0x0a);
}
static void coop_crystal_approach_guard(CpuState *cpu,uint32_t pc) {
  if(!coop_crystal_approach_protection || cpu->D!=X2_COOP_BODY)return;
  /* As in the qualified LAN approach, native D752 tests88/8A, not28.
   * Clear only the approach bit before943C folds88 into the Fire/input
   * guards, and rearm it after actual controller work. Native hurt/recovery
   * and inputs still run; protection is carried by the native body. */
  if((pc&65535)==0x9430) {
    if(coop_crystal_fire_stock || coop_context.current==coop_crystal_fire_caster) {
      const uint8_t *b=g_ram+X2_COOP_BODY;
      coop_crystal_ready_action=coop_crystal_fire_ready(b)?b[2]:~0u;coop_crystal_recovered_controller=false;
    }
    g_ram[X2_COOP_BODY+0x88]&=127;
  }
  else {
    const uint8_t *b=g_ram+X2_COOP_BODY;
    if(coop_crystal_fire_stock || coop_context.current==coop_crystal_fire_caster)
      coop_crystal_recovered_controller=coop_crystal_ready_action!=~0u && b[1]==2 &&
          b[2]==coop_crystal_ready_action && coop_crystal_fire_ready(b);
    g_ram[X2_COOP_BODY+0x88]|=128;
  }
}
static void coop_crystal_fire_state(const char *phase,unsigned tick) {
  const uint8_t *b=coop_crystal_fire_stock?g_ram+X2_COOP_BODY:coop_hurt_body(coop_crystal_fire_caster);
  unsigned active=0,crystals=0;
  for(unsigned i=0;i<9;++i) {
    const uint8_t *p=coop_crystal_fire_stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(coop_crystal_fire_caster,X2_COOP_SHOTS+i*64);
    if(p[0]){active|=1u<<i;if(p[10]==7)crystals|=1u<<i;}
  }
  printf("Native Crystal fire gate: phase=%s tick=%u stock=%u caster=%u current=%u entry=%u allocation=%u world=%u action=%02x/%02x/%02x held=%04x edge=%04x weapon=%02x count35=%02x limit67=%02x global1F1E=%02x A5=%02x AA=%02x lock7D=%02x lock3D=%02x charge59=%02x frozen1F45=%02x pool=%03x crystals=%03x reserve=%04x\n",
      phase,tick,coop_crystal_fire_stock,coop_crystal_fire_caster,coop_context.current,coop_crystal_fire_entries,coop_crystal_fire_allocations,coop_world_updates,
      b[1],b[2],b[3],coop_word(b+0x36),coop_word(b+0x3a),b[0x33],b[0x35],b[0x67],g_ram[0x1f1e],b[0xa5],b[0xaa],b[0x7d],b[0x3d],b[0x59],g_ram[0x1f45],active,crystals,
      coop_crystal_energy(coop_crystal_fire_caster,coop_crystal_fire_stock));
}
static void coop_crystal_fire_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_crystal_fire_diagnostic || cpu->D!=X2_COOP_BODY ||
      (!coop_crystal_fire_stock && coop_context.current!=coop_crystal_fire_caster))return;
  if((pc&0x7fffff)==0x08b79a || (pc&0x7fffff)==0x08b6e7) {
    ++coop_crystal_fire_entries;
    if(coop_crystal_fire_entries==1)coop_crystal_fire_state((pc&65535)==0xb6e7?"native-b6e7":"native-b79a",0);
  } else if(cpu->X>=X2_COOP_SHOTS && cpu->X<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES && !((cpu->X-X2_COOP_SHOTS)%64))++coop_crystal_fire_allocations;
}
static void coop_crystal_rider_observe(CpuState *cpu,uint32_t pc) {
  unsigned at=pc&0x7fffff;
  if(at==0x00daff && coop_crystal_pool_active && coop_context.current==coop_crystal_pool_owner && cpu->X==coop_crystal_rider_slot) {
    check(cpu->_flag_Z && !g_ram[cpu->X],"counterpart Fire actually allocates its empty matching native shot slot");++coop_crystal_pool_returns;
  }
  if(at==0x00dd95 && coop_crystal_ladder_active && coop_word(g_ram+0x18)==0xd911) {
    unsigned d=cpu->X;
    check(coop_word(g_ram+0x14)==coop_crystal_ladder_flag && d>=0xd18 && d<0x10d8 && !((d-0xd18)%64) &&
        g_ram[d] && g_ram[d+10]==0x10 && !g_ram[d+11] && coop_word(g_ram+d+12)==coop_crystal_ladder_flag &&
        coop_word(g_ram+d+5)==3664 && coop_word(g_ram+d+8)==1136 && g_ram[coop_crystal_ladder_flag]==1,
        "actual native DD95 constructs the authored unconsumed D911 target at X3664/Y1136");
    coop_crystal_ladder_slot=d;++coop_crystal_ladder_births;
  }
  if(!coop_crystal_rider_active)return;
  if((at==0x00d1cd || at==0x00d1f1) && cpu->D==coop_crystal_rider_enemy){++coop_crystal_rider_native.enemy;return;}
  unsigned seat=coop_crystal_rider_stock?0:coop_context.current;
  if(at==0x00ce73){++coop_crystal_rider_native.worlds;return;}
  if(at==0x00cf4e){++coop_crystal_rider_native.completed;return;}
  if((at==0x089430 || at==0x0894c1) && cpu->D==X2_COOP_BODY) {
    if(at==0x089430)++coop_crystal_rider_native.entries[seat];else ++coop_crystal_rider_native.controllers[seat];
    return;
  }
  if(cpu->D!=coop_crystal_rider_slot)return;
  if(at==0x018dd4){++coop_crystal_rider_native.parent;return;}
  if((pc&65535)==0xcce7) {
    ++coop_crystal_rider_top[seat];
    if(coop_crystal_rider_stock)coop_crystal_original_contact_top=(int)coop_word(g_ram+X2_COOP_BODY+8)-(int)coop_word(g_ram+cpu->D+8);
  }
  if((pc&65535)==0xcd2e)++coop_crystal_rider_carry[seat];
  if(at==0x08cd49) {
    /* CCE7 precedes CCEC..CD25's penetration correction. CD49 follows
     * both actual carry-position writes, before CD4C can restore another
     * projected caller. Use this resolved native height, not the incoming
     * overlap, and do not count an entry redirected past the carry body. */
    ++coop_crystal_rider_native.resolved[seat];
    if(coop_crystal_rider_stock)coop_crystal_original_top=(int)coop_word(g_ram+X2_COOP_BODY+8)-(int)coop_word(g_ram+cpu->D+8);
  }
}
static bool coop_crystal_support_settled(const uint8_t *p,unsigned enemy) {
  /* 01:8EA1 first lands/bounces phase4->6; 8ED8 lands phase6->8.
   * Phase8 (8EFC) omits D919, so its residual VY is no longer integrated.
   * Require that native floor transition and a completed stationary update,
   * rather than trying to retain a rider on the initial falling block. */
  return p[0] && p[10]==7 && p[1]==8 && p[2]==8 && (p[0x2b]&4) &&
      coop_word(p+5)==coop_word(p+0x22) && coop_word(p+8)==coop_word(p+0x24) &&
      coop_word(p+0x38)==enemy && g_ram[enemy] && g_ram[enemy+1]==6;
}
static void coop_crystal_standing(unsigned seat,bool stock) {
  const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
  check(b[1]==2 && !b[2] && b[3]==2 && ((b[0x2b]|b[0x2c])&4) && !coop_word(b+0x1c),
      "retained native Crystal support reaches genuine grounded idle and zero vertical motion");
  if(!stock && coop_context.players[seat].character==X2_COOP_ZERO) {
    X2ZeroAnimation expected;const X2ZeroAnimation *actual=&coop_context.players[seat].zero_animation;
    unsigned sequence=(b[0x6f]+b[0x73])&255;bool found=false;
    check(X2ZeroAnimationStart(&coop_zero_map,coop_zero_assets,sequence,&expected),"standing native idle resolves to an original Zero graph");
    for(unsigned record=0;record<64 && !found;++record) {
      found=actual->valid && actual->offset==expected.offset && actual->pose==expected.pose &&
          actual->flags==expected.flags && actual->timer && actual->timer<=expected.timer;
      expected.timer=1;if(!X2ZeroAnimationAdvance(coop_zero_assets,&expected))break;
    }
    check(found,"the actual retained Zero standing pose and timer belong to its original native-idle graph");
  }
}
static bool coop_crystal_refuses(const uint8_t *b) {
  return b[2]==0x24 || b[2]==0x26 || b[2]==0x28 || b[2]==0x2a;
}
static void coop_crystal_rider_hooks(void) {
  const uint32_t pcs[]={0x08cce7,0x08cd2e,0x08cd49,0x018dd4,0x089430,0x0894c1,0x00ce73,0x00cf4e,0x00daff,0x00d1cd,0x00d1f1};
  for(unsigned i=0;i<sizeof(pcs)/sizeof(pcs[0]);++i)
    check(interp_bridge_add_pre_opcode_hook(pcs[i],coop_crystal_rider_observe),"Crystal qualification observes native support, resolved carry, allocation and once-per-world updates");
  check(interp_bridge_add_pre_opcode_hook(0x089430,coop_crystal_approach_guard) &&
      interp_bridge_add_pre_opcode_hook(0x0894c1,coop_crystal_approach_guard),"Crystal approach observes actual initialized controller readiness");
}
static void coop_crystal_private_check(const X2CoopContext *expected,unsigned lives) {
  X2CoopContext actual=coop_context;X2CoopContextCapture(&actual,g_ram);
  for(unsigned seat=0;seat<2;++seat)check((actual.players[seat].body[0x27]&127)==(expected->players[seat].body[0x27]&127) &&
      !memcmp(actual.players[seat].energy,expected->players[seat].energy,X2_COOP_ENERGY_BYTES),
      "native Crystal caller setup preserves both private HP and all18 energy bytes apart from each actual Fire debit");
  check(g_ram[0x1fb3]==lives,"native Crystal caller setup preserves team lives");
}
static void coop_crystal_occupied_cuts(unsigned caster,unsigned block,bool caller) {
  unsigned other=caster^1;coop_crystal_finite_owner=caster;
  uint8_t *shot=coop_hurt_owned_shot(other,block);
  check(!shot[0],"the actual counterpart pool offers the matching unoccupied slot before native Fire");
  check(X2CoopContextSelect(&coop_context,g_ram,other),"occupied-pool prerequisite selects its actual firing inventory");
  g_ram[X2_COOP_BODY+0x33]=2;g_ram[X2_COOP_BODY+0x67]=g_snes->cart->rom[0x32f57];
  check(X2CoopContextSelect(&coop_context,g_ram,coop_context.anchor),"occupied-pool prerequisite restores world ownership");
  X2CoopContext resources=coop_context;X2CoopContextCapture(&resources,g_ram);unsigned lives=g_ram[0x1fb3];
  unsigned reserve=coop_crystal_energy(other,false);coop_crystal_pool_owner=other;coop_crystal_pool_allocations=coop_crystal_pool_returns=0;coop_crystal_pool_active=1;
  /* Measure the empty-to-live slot transition after real Fire. An interior
   * DAFF callback is additional evidence, not a required execution backend. */
  for(unsigned tick=0;tick<8 && !coop_crystal_pool_allocations;++tick) {
    frame(tick?0:SNES_PAD_Y<<(other*12));
    coop_crystal_pool_allocations=coop_hurt_owned_shot(other,block)[0]!=0;
  }
  coop_crystal_pool_active=0;shot=coop_hurt_owned_shot(other,block);
  printf("Crystal native occupied counterpart: roster=%u creator=%u other=%u slot=%04x allocations=%u gateway_returns=%u live=%u class=%02x mode=%02x/%02x reserve=%04x->%04x\n",
      coop_context.players[0].character,caster,other,block,coop_crystal_pool_allocations,coop_crystal_pool_returns,shot[0],shot[10],shot[1],shot[2],reserve,coop_crystal_energy(other,false));fflush(stdout);
  check(coop_crystal_pool_allocations==1 && shot[0] && shot[10]==7 && coop_crystal_energy(other,false)+256==reserve,
      "actual native counterpart Fire supplies a distinct live allocated shot and its own original energy debit");
  X2CoopContext fired=coop_context;X2CoopContextCapture(&fired,g_ram);--resources.players[other].energy[1];
  for(unsigned seat=0;seat<2;++seat)check((fired.players[seat].body[0x27]&127)==(resources.players[seat].body[0x27]&127) &&
      !memcmp(fired.players[seat].energy,resources.players[seat].energy,X2_COOP_ENERGY_BYTES),"genuine occupied-slot Fire changes only its original personal Crystal energy debit");
  check(g_ram[0x1fb3]==lives,"genuine occupied-slot Fire preserves team lives");
  if(caller) {
    check(coop_crystal_refuses(coop_hurt_body(caster)),"genuine creator ladder refusal survives the counterpart's actual Fire");
    coop_crystal_standing(other,false);
    coop_native_suspend_source_check(4);return;
  }
  coop_native_suspend_source_check(3);
  /* 08:9730..973F needs Up and C418's actual ladder12 at X/X+8/X-8.
   * No terrain/action/result is supplied merely to manufacture caller8F77. */
  const uint8_t *b=coop_hurt_body(caster);int x=coop_word(b+5),y=coop_word(b+8);
  int tile[3]={X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x,y),
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x+8,y),
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x-8,y)};
  if(tile[0]==0x12 || tile[1]==0x12 || tile[2]==0x12) {
    unsigned tick=0;for(;tick<8;++tick){frame(SNES_PAD_UP<<(caster*12));b=coop_hurt_body(caster);if(b[2]==0x24 || b[2]==0x26 || b[2]==0x28 || b[2]==0x2a)break;}
    check(tick<8,"actual Up and native ladder terrain enter the creator's own support-refusal action");
    coop_native_suspend_source_check(4);
  } else {
    coop_crystal_caller_unready|=1u<<coop_context.players[0].character;
    printf("Crystal caller qualification UNVERIFIED: roster=%u creator=%u XY=%d,%d actual_C418_classes=%02x/%02x/%02x required=12; native Up-ladder prerequisite unavailable at this support footprint\n",
        coop_context.players[0].character,caster,x,y,tile[0],tile[1],tile[2]);fflush(stdout);
  }
  for(unsigned tick=0;tick<90;++tick)frame(SNES_PAD_SELECT<<(other*12));frame(0);
  check(coop_context.players[other].status==X2_COOP_ABSENT && coop_context.anchor==caster,
      "actual Select withdrawal removes the counterpart from native Crystal riding");
  shot=coop_hurt_owned_shot(caster,block);
  check(shot[0] && shot[10]==7 && shot[1]==8,"absence comparison retains the actual live native frozen support");
  unsigned absent_x=coop_word(coop_context.players[other].body+5),absent_y=coop_word(coop_context.players[other].body+8);
  memset(coop_crystal_rider_top,0,sizeof(coop_crystal_rider_top));memset(coop_crystal_rider_carry,0,sizeof(coop_crystal_rider_carry));
  coop_crystal_rider_active=1;for(unsigned tick=0;tick<8;++tick)frame(0);coop_crystal_rider_active=0;
  check(!coop_crystal_rider_top[other] && !coop_crystal_rider_carry[other] &&
      coop_word(coop_context.players[other].body+5)==absent_x && coop_word(coop_context.players[other].body+8)==absent_y,
      "an actually withdrawn counterpart receives no Crystal contact, carry or body movement");
  X2CoopContext absent=coop_context;X2CoopContextCapture(&absent,g_ram);
  for(unsigned seat=0;seat<2;++seat)check((absent.players[seat].body[0x27]&127)==(fired.players[seat].body[0x27]&127) &&
      !memcmp(absent.players[seat].energy,fired.players[seat].energy,X2_COOP_ENERGY_BYTES),"native finite support and actual withdrawal preserve both private HP and all18 energy bytes");
  check(g_ram[0x1fb3]==lives,"native finite support and actual withdrawal preserve lives");
}
static void coop_crystal_caller_finish(unsigned caster,unsigned enemy,unsigned owner,bool independent) {
  unsigned other=caster^1;const unsigned lx=3448,ly=1080;
  /* The original source has only approached an unconsumed authored enemy.
   * Reattach before Fire: the actual creator must acquire its own native
   * frozen-weapon lock, rather than importing an already frozen stock shot. */
  X2CoopContextCapture(&coop_context,g_ram);coop_place(coop_hurt_body(other),lx,ly);
  check(X2CoopContextSelect(&coop_context,g_ram,owner),"caller fixture restores the configured world owner before actual co-op Fire");
  coop_context.anchor=(uint8_t)owner;X2CoopViewsConfigure(independent);
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"authored unfrozen target returns to both actual initialized player contexts");
  coop_crystal_rider_hooks();coop_crystal_fire_stock=false;coop_crystal_fire_caster=caster;
  for(unsigned seat=0;seat<2;++seat) {
    check(X2CoopContextSelect(&coop_context,g_ram,seat),"caller Crystal prerequisite selects each actual inventory");
    for(unsigned i=0;i<16;i+=2){g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;}
  }
  check(X2CoopContextSelect(&coop_context,g_ram,caster),"caller prerequisite selects actual X Crystal Hunter");
  g_ram[X2_COOP_BODY+0x33]=2;g_ram[X2_COOP_BODY+0x67]=g_snes->cart->rom[0x32f57];
  check(X2CoopContextSelect(&coop_context,g_ram,owner),"caller prerequisite restores actual world ownership");
  X2CoopContext resources=coop_context;X2CoopContextCapture(&resources,g_ram);unsigned lives=g_ram[0x1fb3];
  coop_crystal_recovered_controller=false;coop_crystal_ready_action=~0u;unsigned recovery=0;
  for(;recovery<160;++recovery) {
    for(unsigned seat=0;seat<2;++seat)coop_place(coop_hurt_body(seat),lx,ly);
    coop_place(g_ram+enemy,3496,1080);frame(0);
    const uint8_t *b=coop_hurt_body(caster);
    if(coop_crystal_recovered_controller && b[2]==coop_crystal_ready_action && coop_crystal_fire_ready(b))break;
  }
  coop_crystal_fire_state("ladder-native-recovery",recovery);
  check(recovery<160,"actual X reaches a recovered native Fire controller beside the authored ladder");
  coop_crystal_private_check(&resources,lives);
  unsigned reserve=coop_crystal_energy(caster,false),block=0,emitted=0,creation=0;
  check(g_ram[enemy] && g_ram[enemy+1]==2 && (g_ram[enemy+0x27]&127)==4,"authored target retains native unfrozen eligibility before the real Crystal contact");
  for(;creation<120 && !block;++creation) {
    /* Explicit position-only approach/aim bypass until real native freeze.
     * Preserve body28: the reused aim helper's protection is unnecessary
     * here, and neither action, velocity, ground nor health is assigned. */
    coop_place(g_ram+enemy,3496,1080);
    uint8_t prior28[2]={coop_hurt_body(0)[0x28],coop_hurt_body(1)[0x28]};
    coop_hit_place(enemy,false,true);
    for(unsigned seat=0;seat<2;++seat){coop_place(coop_hurt_body(seat),lx,ly);coop_hurt_body(seat)[0x28]=prior28[seat];}
    frame(emitted?0:SNES_PAD_Y<<(caster*12));
    for(unsigned i=0;i<9;++i) {
      const uint8_t *p=coop_hurt_owned_shot(caster,X2_COOP_SHOTS+i*64);
      if(p[0] && p[10]==7)emitted=1;
      if(p[0] && p[10]==7 && p[1]==8 && coop_word(p+0x38)==enemy)block=X2_COOP_SHOTS+i*64;
    }
  }
  printf("Crystal ladder actual freeze: roster=%u creator=%u world_owner=%u recovery=%u creation=%u emitted=%u block=%04x enemy=%04x HP=%u reserve=%04x->%04x weapon_lock=%u\n",
      coop_context.players[0].character,caster,owner,recovery,creation,emitted,block,enemy,g_ram[enemy+0x27]&127,reserve,coop_crystal_energy(caster,false),coop_context.players[caster].weapon_lock);fflush(stdout);
  check(block && emitted && (g_ram[enemy+0x27]&127)==3 && coop_crystal_energy(caster,false)+256==reserve,
      "actual native Crystal Fire and contact freeze the authored target with its original HP reaction and personal256 debit");
  --resources.players[caster].energy[1];coop_crystal_private_check(&resources,lives);
  uint8_t *p=coop_hurt_owned_shot(caster,block);unsigned settling=0;
  while(creation<120 && p[0] && p[10]==7 && p[1]==8 && !coop_crystal_support_settled(p,enemy)) {
    for(unsigned seat=0;seat<2;++seat)coop_place(coop_hurt_body(seat),lx,ly);
    frame(0);++creation;++settling;p=coop_hurt_owned_shot(caster,block);
  }
  printf("Crystal ladder native settled support: roster=%u creator=%u ticks=%u settle=%u mode=%02x/%02x/%02x XY=%u,%u prior=%u,%u floor=%02x link=%04x parent=%02x/%02x HP=%u\n",
      coop_context.players[0].character,caster,creation,settling,p[1],p[2],p[3],coop_word(p+5),coop_word(p+8),coop_word(p+0x22),coop_word(p+0x24),p[0x2b],coop_word(p+0x38),g_ram[enemy+1],g_ram[enemy+2],g_ram[enemy+0x27]&127);fflush(stdout);
  check(coop_crystal_support_settled(p,enemy),"actual native fall and bounce settle the linked support beside the authored ladder");
  coop_crystal_private_check(&resources,lives);
  coop_crystal_rider_slot=block;coop_crystal_rider_enemy=enemy;coop_crystal_rider_stock=0;
  memset(&coop_crystal_rider_native,0,sizeof(coop_crystal_rider_native));
  memset(coop_crystal_rider_top,0,sizeof(coop_crystal_rider_top));memset(coop_crystal_rider_carry,0,sizeof(coop_crystal_rider_carry));
  /* Only the pre-contact body XY approach is bypassed. The accepted original
   * resolved top is -34; fall, catch, subsequent standing and all support
   * flags/velocities/poses remain native, including the imported Zero graph. */
  coop_place(coop_hurt_body(other),coop_word(p+5),coop_word(p+8)-80);
  coop_crystal_rider_active=1;unsigned landed=0,retained=0;
  for(unsigned tick=0;tick<80;++tick) {
    coop_place(coop_hurt_body(caster),lx,ly);frame(0);p=coop_hurt_owned_shot(caster,block);
    const uint8_t *b=coop_hurt_body(other);int dy=(int)coop_word(b+8)-(int)coop_word(p+8);
    if(coop_crystal_rider_top[other] && !landed)landed=tick+1;
    if(landed){retained+=abs(dy+34)<=2 && ((b[0x2b]|b[0x2c])&4);if(tick+1>=landed+12)break;}
    if(!coop_crystal_support_settled(p,enemy))break;
  }
  printf("Crystal ladder real teammate: roster=%u creator=%u rider=%u landed=%u retained=%u top=%u/%u carry=%u/%u resolved=%u/%u body=%02x/%02x/%02x XY=%u,%u relativeY=%d\n",
      coop_context.players[0].character,caster,other,landed,retained,coop_crystal_rider_top[0],coop_crystal_rider_top[1],coop_crystal_rider_carry[0],coop_crystal_rider_carry[1],coop_crystal_rider_native.resolved[0],coop_crystal_rider_native.resolved[1],
      coop_hurt_body(other)[1],coop_hurt_body(other)[2],coop_hurt_body(other)[3],coop_word(coop_hurt_body(other)+5),coop_word(coop_hurt_body(other)+8),(int)coop_word(coop_hurt_body(other)+8)-(int)coop_word(p+8));fflush(stdout);
  check(landed && retained>=8 && coop_crystal_rider_native.resolved[other] && !coop_crystal_rider_top[caster] && !coop_crystal_rider_carry[caster],
      "the eligible teammate genuinely catches and retains native Crystal support while the separated creator receives no contact");
  coop_crystal_standing(other,false);
  /* Freeze and genuine teammate standing precede the actual creator Up.
   * Native24 initializes its own animation and naturally transitions to2A;
   * no authored action, phase, terrain or support result is supplied. */
  coop_place(coop_hurt_body(caster),lx,ly);unsigned up=0;
  for(;up<8;++up){frame(SNES_PAD_UP<<(caster*12));if(coop_crystal_refuses(coop_hurt_body(caster)))break;}
  unsigned initialize=0;
  for(;initialize<80 && (coop_hurt_body(caster)[2]!=0x2a || !coop_hurt_body(caster)[3]);++initialize)frame(0);
  unsigned resolved=coop_crystal_rider_native.resolved[other],refused_retained=0;
  for(unsigned tick=0;tick<12;++tick) {
    frame(0);p=coop_hurt_owned_shot(caster,block);const uint8_t *b=coop_hurt_body(other);
    refused_retained+=coop_crystal_refuses(coop_hurt_body(caster)) && abs((int)coop_word(b+8)-(int)coop_word(p+8)+34)<=2 && ((b[0x2b]|b[0x2c])&4);
  }
  coop_crystal_rider_active=0;const uint8_t *creator=coop_hurt_body(caster);
  printf("Crystal native caller-refusal decision: roster=%u creator=%u other=%u Up=%u initialize=%u action=%02x/%02x/%02x XY=%u,%u held=%04x edge=%04x retained=%u resolved=%u worlds=%u/%u block_updates=%u parent_updates=%u controllers=%u/%u owner_lock=%u\n",
      coop_context.players[0].character,caster,other,up,initialize,creator[1],creator[2],creator[3],coop_word(creator+5),coop_word(creator+8),coop_word(creator+0x36),coop_word(creator+0x3a),refused_retained,coop_crystal_rider_native.resolved[other]-resolved,
      coop_crystal_rider_native.worlds,coop_crystal_rider_native.completed,coop_crystal_rider_native.parent,coop_crystal_rider_native.enemy,coop_crystal_rider_native.controllers[0],coop_crystal_rider_native.controllers[1],coop_context.players[caster].weapon_lock);fflush(stdout);
  check(up<8 && initialize<80 && creator[1]==2 && creator[2]==0x2a && creator[3] && refused_retained>=8 &&
      coop_crystal_rider_native.resolved[other]-resolved>=8 && !coop_crystal_rider_top[caster] && !coop_crystal_rider_carry[caster],
      "actual creator Up enters its native support refusal while the independently eligible teammate retains genuine native carry");
  check(coop_crystal_rider_native.worlds==coop_crystal_rider_native.completed &&
      coop_crystal_rider_native.parent==coop_crystal_rider_native.completed && coop_crystal_rider_native.enemy==coop_crystal_rider_native.completed &&
      coop_crystal_rider_native.controllers[0]==coop_crystal_rider_native.completed && coop_crystal_rider_native.controllers[1]==coop_crystal_rider_native.completed,
      "ladder refusal preserves exactly one native block, shared parent and each player's controller update per completed world");
  for(unsigned seat=0;seat<2;++seat)check(coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase,
      "genuine caller refusal retains both ordinary living seats without a transport bypass");
  coop_crystal_standing(other,false);coop_crystal_private_check(&resources,lives);
  coop_crystal_approach_protection=false;for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x88]&=127;
  coop_crystal_occupied_cuts(caster,block,true);
  coop_crystal_caller_seen|=1u<<coop_context.players[0].character;
  printf("Crystal genuine ladder caller COMPLETE: roster=%u creator=%u eligible_teammate=%u native8F77/pass2 occupied_private_pools canonical/PCM/pictures/save/rollback\n",coop_context.players[0].character,caster,other);fflush(stdout);
}
static void coop_crystal_ladder_source(void) {
  /* One original lower-room candidate. Native checkpoint3 at06:A4C5+$20C
   * owns X3328..4096/Y1024..1536; checkpoint2 still owns upper Y256. */
  bool caller=getenv("MMX2_CRYSTAL_CALLER_PROBE")!=NULL;
  if(!caller && coop_context.players[0].character!=X2_COOP_X)return;
  unsigned caster=coop_context.players[0].character==X2_COOP_X?0:1,owner=coop_context.anchor;
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"original ladder candidate preserves its caller");
  size_t sn=RtlSaveSnapshotToMemory(saved,cap);check(sn,"original ladder candidate saves its active source");
  bool independent=X2CoopViewsIndependent();
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist) &&
      interp_bridge_add_pre_opcode_hook(0x00dd95,coop_crystal_rider_observe) &&
      interp_bridge_add_pre_opcode_hook(0x089430,coop_crystal_approach_guard) &&
      interp_bridge_add_pre_opcode_hook(0x0894c1,coop_crystal_approach_guard),"original lower-room candidate reuses native checkpoint, birth and protection boundaries");
  coop_crystal_fire_stock=false;coop_crystal_fire_caster=0;coop_crystal_approach_protection=true;
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
  g_ram[0x1fad]=1;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=3;
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned ready=0;for(;ready<3000;++ready){frame(0);if(coop_checkpoint<0 && coop_native_idle_ready() && !g_ram[0xa1])break;}
  printf("Crystal authored lower-room readiness: ticks=%u bodies=%u,%u/%u,%u camera=%u,%u limits=%u/%u/%u/%u\n",ready,
      coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+5),coop_word(coop_hurt_body(1)+8),
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c));fflush(stdout);
  check(ready<3000,"unmodified checkpoint3 genuinely initializes both ordinary living grounded controls");
  check(coop_context.anchor==owner,"original ladder candidate retains its initialized configured world owner");
  for(;ready<3000 && !X2CoopRuntimeDetach();++ready)frame(0);
  check(ready<3000,"ladder candidate reaches a quiescent original X source within the existing initialization budget");
  if(caller){check(X2CoopContextSelect(&coop_context,g_ram,caster),"authored original prerequisite selects its actual X reference seat");coop_context.anchor=(uint8_t)caster;}
  X2CoopControllerSetRoutingEnabled(true);X2CoopViewsConfigure(true);coop_crystal_fire_stock=true;
  coop_crystal_ladder_flag=0;coop_crystal_ladder_slot=coop_crystal_ladder_births=0;
  for(unsigned col=0;col<256;++col) {
    unsigned first=coop_word(g_ram+0xf800+col*2),end=coop_word(g_ram+0xf802+col*2);
    if(first<0xfa02 || end>0xfffc || end<first || (end-first)%5)continue;
    for(unsigned flag=first;flag<end;flag+=5)if(coop_word(g_ram+flag+3)==0xd911) {
      check(!coop_crystal_ladder_flag,"authored D911 has one native stream binding");coop_crystal_ladder_flag=flag;
    }
  }
  check(coop_crystal_ladder_flag && !g_ram[coop_crystal_ladder_flag],"authored D911 is genuinely unconsumed before its native lower-room view entry");
  coop_crystal_ladder_active=1;unsigned approach=0;
  for(;approach<320;++approach) {
    /* Position-only approach/hover bypass. Native camera, limits, stream,
     * enemy initialization and every later input result remain unsupplied. */
    coop_place(g_ram+X2_COOP_BODY,3664+96,1136);frame(0);
    unsigned d=coop_crystal_ladder_slot;
    if(d && g_ram[d] && g_ram[d+1]==2 && (g_ram[d+0x27]&127)==4 && g_ram[d+14] &&
        coop_word(g_ram+0x1e60)>=1024 && coop_word(g_ram+0x1e60)<1136 &&
        coop_word(g_ram+0x1e5d)<3664 && coop_word(g_ram+0x1e5d)+256>3664)break;
  }
  coop_crystal_ladder_active=0;unsigned d=coop_crystal_ladder_slot;
  printf("Crystal authored native target: approach=%u births=%u slot=%04x flag=%04x/%02x HP=%u XY=%u,%u camera=%u,%u\n",approach,
      coop_crystal_ladder_births,d,coop_crystal_ladder_flag,g_ram[coop_crystal_ladder_flag],d?(g_ram[d+0x27]&127):0,d?coop_word(g_ram+d+5):0,d?coop_word(g_ram+d+8):0,
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));fflush(stdout);
  check(approach<320 && coop_crystal_ladder_births==1,"original native camera follow and admission expose the real initialized D911 target without supplied bounds or flags");
  /* One confirmed authored ladder to the left of the rejected viewport:
   * E88D screen36 ->2800 definition706E=0147 ->16:E4EB raw12 at3448/1080.
   * C418/C327/CB5C/CB60/CC3C use this same persistent native tile lookup.
   * The one adjacent clear target point3496/1080 has solid3B atY1120. */
  const unsigned lx=3448,ly=1080,px=3496,py=1080;unsigned follow=0;bool moved=false;
  unsigned screen=g_ram[0xe88d],definition=coop_word(g_ram+0x706e);
  unsigned collision=coop_word(g_ram+0x9c2)|((unsigned)g_ram[0x9c4]<<16);
  unsigned collision_address=collision+definition;
  unsigned collision_offset=((collision_address>>16)&127)*32768+(collision_address&32767);
  unsigned raw=g_snes->cart->rom[collision_offset];
  printf("Crystal confirmed authored ladder: point=%u,%u screen=%u definition=%04x collision=%06x raw=%02x adjacent=%d floor=%d\n",lx,ly,screen,definition,collision+definition,raw,
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,px,py),X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,px,1120));fflush(stdout);
  check(screen==36 && definition==0x147 && raw==0x12 &&
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,lx,ly)==0x12 &&
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,px,py)==0 &&
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,px,1120)==0x3b,
      "the original lower room retains the exact authored ladder and its adjacent clear/floor source");
  unsigned native_x=coop_word(g_ram+d+5),native_y=coop_word(g_ram+d+8);
  for(;approach<320;++approach) {
    coop_place(g_ram+X2_COOP_BODY,lx,ly);
    /* Explicit pre-freeze movement bypass at the actual acquired position;
     * native AI, HP, action, flags and update cadence are never assigned. */
    if(!moved)coop_place(g_ram+d,native_x,native_y);
    unsigned cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60);
    /* Original class10 returns through D859. Move the still-unfrozen target
     * only after its new point is fully inside the actual native view. */
    if(!moved && cx+16<=px && px+16<cx+256 && cy+24<=py && py+24<cy+224) {
      check(g_ram[d] && g_ram[d+1]==2 && (g_ram[d+0x27]&127)==4,"actual authored target stays eligible before the position-only approach bypass");
      coop_place(g_ram+d,px,py);moved=true;
    }
    frame(0);++follow;
    if(moved && coop_word(g_ram+0x1e5d)+16<=lx && coop_word(g_ram+0x1e60)+24<=ly)break;
  }
  printf("Crystal native ladder approach: steps=%u original_actor_XY_hold=1 moved_bodyXY_only=%u camera=%u,%u player=%u,%u target=%u,%u HP=%u flags7E=%02x\n",follow,moved,
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),
      coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram[d+0x27]&127,g_ram[X2_COOP_BODY+0x7e]);fflush(stdout);
  check(approach<320 && moved && g_ram[d] && g_ram[d+1]==2 && (g_ram[d+0x27]&127)==4 && !(g_ram[X2_COOP_BODY+0x7e]&16),
      "native camera follow preserves the authored eligible target beside the authentic C418 ladder within the original approach budget");
  if(caller) {
    coop_crystal_caller_finish(caster,d,owner,independent);
    check(RtlLoadSnapshotFromMemory(saved,sn),"genuine Crystal caller restores its untouched source gameplay");X2CoopViewsConfigure(independent);free(saved);return;
  }
  coop_place(g_ram+X2_COOP_BODY,lx,ly);unsigned up=0;
  for(;up<8;++up){frame(SNES_PAD_UP);unsigned action=g_ram[X2_COOP_BODY+2];if(action==0x24 || action==0x26 || action==0x28 || action==0x2a)break;}
  printf("Crystal genuine lower-room Up: ticks=%u player=%02x/%02x/%02x XY=%u,%u target=%04x/%02x HP=%u flags7E=%02x held=%04x edge=%04x\n",up,g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+3],
      coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),d,g_ram[d+10],g_ram[d+0x27]&127,g_ram[X2_COOP_BODY+0x7e],coop_word(g_ram+X2_COOP_BODY+0x36),coop_word(g_ram+X2_COOP_BODY+0x3a));fflush(stdout);
  check(up<8 && g_ram[d] && g_ram[d+10]==0x10 && (g_ram[d+0x27]&127)==4,
      "actual Up enters native support-refusal control while the authored eligible Crystal target stays alive and untouched");
  const char *export_path=getenv("MMX2_CRYSTAL_LADDER_EXPORT");if(export_path)check(RtlSaveSnapshot(export_path),"genuine original lower-room ladder and target source exports");
  printf("Crystal lower-room original prerequisite ONLY; native freeze, eligible teammate, occupied pools and caller11 remain UNVERIFIED\n");
  coop_crystal_approach_protection=false;g_ram[X2_COOP_BODY+0x88]&=127;
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original ladder prerequisite restores its co-op attachment");
  check(RtlLoadSnapshotFromMemory(saved,sn),"original ladder prerequisite restores untouched source gameplay");X2CoopViewsConfigure(independent);free(saved);
}
static void coop_crystal_rider_check(const void *ready,size_t n,unsigned enemy) {
  if(getenv("MMX2_CRYSTAL_LADDER_SOURCE") || getenv("MMX2_CRYSTAL_CALLER_PROBE")){coop_crystal_ladder_source();return;}
  coop_crystal_rider_hooks();
  bool diagnostic=getenv("MMX2_CRYSTAL_FIRE_DIAGNOSTIC")!=NULL;
  if(diagnostic)check(interp_bridge_add_pre_opcode_hook(0x08b79a,coop_crystal_fire_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08b6e7,coop_crystal_fire_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00daff,coop_crystal_fire_observe),"Crystal emission diagnostic observes existing native fire and allocation gateways");
  /* Reuse the accepted platform fixture's native descriptor initialization
   * in the already active scene. The authored class10/sub00 descriptor is
   *29:D911; only approach/placement is bypassed. Native code supplies HP,
   * reaction table, graphics, projectile creation and every support result. */
  const uint8_t *rom=g_snes->cart->rom,*record=rom+0x29u*32768u+(0xd911u&32767u);
  check(record[0]==3 && record[3]==0x10 && !record[4],"Crystal target descriptor comes from the original stage1 event data");
  unsigned original_enemy=enemy;
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  bool finite=getenv("MMX2_CRYSTAL_FINITE_PROBE")!=NULL;
  for(unsigned lane=0;lane<(finite?6u:5u);++lane) {
    bool stock=!lane,both=lane==5;if(stock && coop_context.players[0].character!=X2_COOP_X)continue;
    unsigned caster=stock?x:both?x:(lane-1)/2,rider=stock?0:both?caster:((lane-1)&1?caster^1:caster);
    check(RtlLoadSnapshotFromMemory(ready,n),"native Crystal rider case restores the actual active scene");
    coop_crystal_approach_protection=true;
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x88]|=128;
    enemy=0;for(unsigned d=0xd18;d<0x10d8;d+=64)if(!g_ram[d]){enemy=d;break;}
    check(enemy && coop_word(g_ram+original_enemy+5)>160,"Crystal fixture has an empty native world slot and bounded placement");
    unsigned px=coop_word(g_ram+original_enemy+5)-112,py=coop_word(g_ram+original_enemy+8);
    memset(g_ram+enemy,0,64);g_ram[enemy]=1;g_ram[enemy+10]=record[3];g_ram[enemy+11]=record[4];coop_place(g_ram+enemy,px,py);
    for(unsigned tick=0;tick<16 && (g_ram[enemy+1]!=2 || !g_ram[enemy+14]);++tick) {
      for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
      frame(0);
    }
    printf("Native Crystal target initialization: roster=%u lane=%u descriptor=29:D911 slot=%04x class=%02x HP=%u row=%u visible=%02x seats=%u/%u\n",coop_context.players[0].character,lane,enemy,g_ram[enemy+10],g_ram[enemy+0x27]&127,g_ram[enemy+0x28],g_ram[enemy+14],coop_context.players[0].status,coop_context.players[1].status);
    check(g_ram[enemy] && g_ram[enemy+10]==0x10 && (g_ram[enemy+0x27]&127)>1 && g_ram[enemy+0x28]==1 && g_ram[enemy+14],
        "original class10 initialization creates a visible vulnerable enemy without supplied HP or reaction results");
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"Crystal prerequisite projects the native inventory");
      for(unsigned i=0;i<16;i+=2){g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;}
    }
    /* Reuse the accepted weapon fixture's selection prerequisite. This
     * criterion tests the resulting support, not shoulder-button cycling. */
    check(X2CoopContextSelect(&coop_context,g_ram,caster),"Crystal prerequisite selects its caster context");
    g_ram[X2_COOP_BODY+0x33]=2;g_ram[X2_COOP_BODY+0x67]=rom[0x32f57];
    check(X2CoopContextSelect(&coop_context,g_ram,coop_context.anchor),"Crystal prerequisite restores the native world owner");
    if(stock){
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"original Crystal control selects native X");coop_context.anchor=(uint8_t)caster;
      check(X2CoopRuntimeDetach(),"Crystal support control runs original single-player code");
      /* As in the detached pit/capsule controls, use original ISA while
       * retaining the same contact observers at compiled boundaries. */
      X2CoopControllerSetRoutingEnabled(true);
    }
    /* Action0E dispatches to99CD/9A1A: hurt consumes the incoming native
     * edge without a Fire call. Wait only for actual recovery into an
     * initialized Fire path, with Y released, which remains in that path
     * through controller completion. Idle additionally needs actual post-
     * terrain support, so its next input cannot be spent onBA25's fall. */
    coop_crystal_fire_stock=stock;coop_crystal_fire_caster=caster;coop_crystal_recovered_controller=false;coop_crystal_ready_action=~0u;
    uint8_t recovery_hp[2];uint16_t recovery_energy[2][9];unsigned recovery_lives=g_ram[0x1fb3],recovery=0;
    for(unsigned seat=0;seat<2;++seat) {
      recovery_hp[seat]=coop_hurt_body(seat)[0x27]&127;
      const uint8_t *energy=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      for(unsigned i=0;i<9;++i)recovery_energy[seat][i]=(uint16_t)(coop_word(energy+i*2)&0x3fff);
    }
    bool recovered=false;
    do {
      coop_hit_frame(enemy,0,stock,false);++recovery;
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      recovered=coop_crystal_recovered_controller && b[2]==coop_crystal_ready_action && coop_crystal_fire_ready(b);
    } while(!recovered && recovery<160);
    printf("Native Crystal recovered Fire source: roster=%u stock=%u caster=%u neutral_frames=%u action=%02x/%02x/%02x held=%04x edge=%04x stable_action=%02x support5E=%02x support_now=%02x\n",
        coop_context.players[0].character,stock,caster,recovery,coop_hurt_body(caster)[1],coop_hurt_body(caster)[2],coop_hurt_body(caster)[3],
        coop_word(coop_hurt_body(caster)+0x36),coop_word(coop_hurt_body(caster)+0x3a),coop_crystal_ready_action,coop_hurt_body(caster)[0x5e],coop_hurt_body(caster)[0x2b]|coop_hurt_body(caster)[0x2c]);
    check(recovered,"Crystal Fire begins after actual native hurt recovery and neutral input, without supplied action or health");
    for(unsigned seat=0;seat<2;++seat) {
      bool unchanged=(coop_hurt_body(seat)[0x27]&127)==recovery_hp[seat];
      const uint8_t *energy=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      for(unsigned i=0;i<9;++i)unchanged&=(coop_word(energy+i*2)&0x3fff)==recovery_energy[seat][i];
      check(unchanged,"native Crystal approach recovery preserves private HP and all nine meter/fraction pairs");
    }
    check(g_ram[0x1fb3]==recovery_lives,"native Crystal approach recovery preserves team lives");
    unsigned block=0,emitted=0,reserve=coop_crystal_energy(caster,stock),initial_hp=g_ram[enemy+0x27]&127;
    coop_crystal_fire_stock=stock;coop_crystal_fire_caster=caster;coop_crystal_fire_entries=coop_crystal_fire_allocations=0;coop_crystal_fire_diagnostic=diagnostic;
    if(diagnostic)coop_crystal_fire_state("before-input",0);
    unsigned creation_ticks=0;
    for(;creation_ticks<120 && !block;++creation_ticks) {
      unsigned tick=creation_ticks;
      coop_hit_frame(enemy,!emitted?SNES_PAD_Y<<(stock?0:caster*12):0,stock,true);
      if(diagnostic && tick<8 && !emitted)coop_crystal_fire_state("after-input",tick);
      for(unsigned i=0;i<9;++i) {
        const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+i*64);
        if(p[0] && p[10]==7)emitted=1;
        if(p[0] && p[10]==7 && (tick<8 || tick==31 || tick==63 || tick==119))
          printf("Crystal actual freeze prerequisite: stock=%u roster=%u caster=%u tick=%u slot=%04x mode=%u/%u/%u link=%04x enemy=%04x live=%u HP=%u\n",stock,coop_context.players[0].character,caster,tick,X2_COOP_SHOTS+i*64,p[1],p[2],p[3],coop_word(p+0x38),enemy,g_ram[enemy],g_ram[enemy+0x27]&127);
        if(p[0] && p[10]==7 && p[1]==8 && coop_word(p+0x38)==enemy)block=X2_COOP_SHOTS+i*64;
      }
    }
    if(diagnostic && !emitted)coop_crystal_fire_state("failure",120);
    coop_crystal_fire_diagnostic=false;
    printf("Native Crystal creation: stock=%u roster=%u caster=%u emitted=%u block=%04x reserve=%04x->%04x enemyHP=%u->%u\n",stock,coop_context.players[0].character,caster,emitted,block,reserve,coop_crystal_energy(caster,stock),initial_hp,g_ram[enemy+0x27]&127);
    if(!emitted) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      printf("Native Crystal input prerequisite: movie=%02x state=%02x/%02x player=%02x/%02x/%02x weapon=%02x dispatch=%02x held=%04x edge=%04x locks=%02x/%02x/%02x/%02x/%02x/%02x masks=%02x/%02x/%02x/%02x/%02x/%02x reserve=%04x\n",g_ram[0x1f63],g_ram[0xd1],g_ram[0xd2],b[1],b[2],b[3],b[0x33],b[0x67],coop_word(b+0x36),coop_word(b+0x3a),b[0x35],b[0x6e],b[0x7e],b[0xab],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0xffc0],g_ram[0xffc1],g_ram[0xffc2],g_ram[0xffc3],g_ram[0xffc4],g_ram[0xffc5],coop_crystal_energy(caster,stock));
    }
    check(emitted && coop_crystal_energy(caster,stock)<reserve,"real native Fire creates class07 and spends its caster reserve");
    check(block,"real original Crystal contact creates its linked frozen-enemy support without supplied result flags");
    uint8_t *p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);unsigned settling=0;
    /* Share the existing120 creation budget. Once frozen, stop aiming or
     * positioning any projectile; floor contact and the bounce run natively. */
    while(creation_ticks<120 && p[0] && p[10]==7 && p[1]==8 && !coop_crystal_support_settled(p,enemy)) {
      frame(0);++creation_ticks;++settling;p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);
    }
    printf("Native Crystal settled source: stock=%u roster=%u caster=%u creation_ticks=%u neutral_settle=%u mode=%02x/%02x/%02x floor=%02x VY=%d xy=%u,%u prior=%u,%u link=%04x parent_mode=%02x/%02x/%02x\n",
        stock,coop_context.players[0].character,caster,creation_ticks,settling,p[1],p[2],p[3],p[0x2b],(int16_t)coop_word(p+0x1c),coop_word(p+5),coop_word(p+8),coop_word(p+0x22),coop_word(p+0x24),coop_word(p+0x38),g_ram[enemy+1],g_ram[enemy+2],g_ram[enemy+3]);fflush(stdout);
    check(coop_crystal_support_settled(p,enemy),"actual native Crystal floor contacts and bounce settle the original linked support before rider approach");
    coop_crystal_approach_protection=false;
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x88]&=127;
    X2CoopContext support_source=coop_context;X2CoopContextCapture(&support_source,g_ram);unsigned support_lives=g_ram[0x1fb3];
    unsigned bx=coop_word(p+5),by=coop_word(p+8);
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      coop_place(b,both || seat==rider?bx:bx-80,both || seat==rider?by-80:coop_word(b+8));
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);
    }
    coop_crystal_rider_slot=block;coop_crystal_rider_enemy=enemy;coop_crystal_rider_stock=stock;coop_crystal_rider_active=1;
    memset(&coop_crystal_rider_native,0,sizeof(coop_crystal_rider_native));
    memset(coop_crystal_rider_top,0,sizeof(coop_crystal_rider_top));memset(coop_crystal_rider_carry,0,sizeof(coop_crystal_rider_carry));
    unsigned eligible=0,landed=0,retained=0,landed_world=0;int min_dy=999,max_dy=-999;unsigned start_x=0,block_x=0;
    for(unsigned tick=0;tick<80;++tick) {
      p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);
      if(!p[0] || p[10]!=7 || p[1]!=8)break;
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(rider);
      /* Horizontal approach only, until the first actual top contact. The
       * fall and every subsequent carry update remain entirely native. */
      if(!landed){b[5]=p[5];b[6]=p[6];memcpy(b+0x22,b+5,2);}
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      frame(0);p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(rider);
      int dy=(int)coop_word(b+8)-(int)coop_word(p+8);if(dy<min_dy)min_dy=dy;if(dy>max_dy)max_dy=dy;
      eligible+=abs((int)coop_word(b+5)-(int)coop_word(p+5))<=8 && abs(dy-coop_crystal_original_top)<=10;
      if(coop_crystal_rider_top[rider] && !landed){landed=tick+1;landed_world=coop_crystal_rider_native.completed;start_x=coop_word(b+5);block_x=coop_word(p+5);}
      if(landed) {
        /* Native CD29 sets absolute0A04 (body2C) for actor support;
         * ordinary terrain uses2B. The next9436 fold reads their union. */
        retained+=abs(dy-coop_crystal_original_top)<=2 && ((b[0x2b]|b[0x2c])&4);
        if(tick+1>=landed+12)break;
      }
    }
    coop_crystal_rider_active=0;p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);
    const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(rider);
    printf("Native Crystal rider decision: stock=%u roster=%u caster=%u rider=%u block=%04x top=%u/%u carry=%u/%u landed=%u retained=%u eligible=%u relativeY=%d..%d original_top=%d delta=%d/%d\n",stock,coop_context.players[0].character,caster,rider,block,coop_crystal_rider_top[0],coop_crystal_rider_top[1],coop_crystal_rider_carry[0],coop_crystal_rider_carry[1],landed,retained,eligible,min_dy,max_dy,coop_crystal_original_top,landed?(int)coop_word(b+5)-(int)start_x:0,landed?(int)coop_word(p+5)-(int)block_x:0);
    if(!landed || retained<8 || !coop_crystal_rider_top[rider] || !coop_crystal_rider_native.resolved[rider]) {
      unsigned parent=coop_word(p+0x38);bool valid_parent=parent>=0xd18 && parent<0x10d8 && !((parent-0xd18)%64);
      printf("Native Crystal retention failure: stock=%u caster=%u rider=%u current=%u anchor=%u worlds=%u completed=%u after_landing=%u block_updates=%u controller_entries=%u/%u controller_ends=%u/%u resolved_carry=%u/%u body=%02x/%02x/%02x HP=%u VY=%d support2B/2C/5E=%02x/%02x/%02x flags30/6E/A3=%02x/%02x/%02x shared1F24/1F2B/1F45/1F63=%02x/%02x/%02x/%02x final_relativeY=%d contact_top=%d resolved_top=%d\n",
          stock,caster,rider,coop_context.current,coop_context.anchor,coop_crystal_rider_native.worlds,coop_crystal_rider_native.completed,
          landed?coop_crystal_rider_native.completed-landed_world:0,coop_crystal_rider_native.parent,coop_crystal_rider_native.entries[0],coop_crystal_rider_native.entries[1],
          coop_crystal_rider_native.controllers[0],coop_crystal_rider_native.controllers[1],coop_crystal_rider_native.resolved[0],coop_crystal_rider_native.resolved[1],
          b[1],b[2],b[3],b[0x27]&127,(int16_t)coop_word(b+0x1c),b[0x2b],b[0x2c],b[0x5e],b[0x30],b[0x6e],b[0xa3],
          g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f45],g_ram[0x1f63],(int)coop_word(b+8)-(int)coop_word(p+8),coop_crystal_original_contact_top,coop_crystal_original_top);
      printf("Native Crystal retention block: mode=%02x/%02x/%02x visible=%02x support=%02x VY=%d xy=%u,%u prior=%u,%u link=%04x valid_parent=%u parent_mode=%02x/%02x/%02x parent_HP=%u parent_xy=%u,%u\n",
          p[1],p[2],p[3],p[0xe],p[0x2c],(int16_t)coop_word(p+0x1c),coop_word(p+5),coop_word(p+8),coop_word(p+0x22),coop_word(p+0x24),parent,valid_parent,
          valid_parent?g_ram[parent+1]:0,valid_parent?g_ram[parent+2]:0,valid_parent?g_ram[parent+3]:0,valid_parent?(g_ram[parent+0x27]&127):0,
          valid_parent?coop_word(g_ram+parent+5):0,valid_parent?coop_word(g_ram+parent+8):0);fflush(stdout);
    }
    X2CoopContext support_after=coop_context;X2CoopContextCapture(&support_after,g_ram);
    for(unsigned seat=0;seat<(stock?1u:2u);++seat)check((support_after.players[seat].body[0x27]&127)==(support_source.players[seat].body[0x27]&127) &&
        !memcmp(support_after.players[seat].energy,support_source.players[seat].energy,X2_COOP_ENERGY_BYTES),"native Crystal riding preserves private HP and all18 energy bytes");
    check(g_ram[0x1fb3]==support_lives && coop_crystal_rider_native.worlds==coop_crystal_rider_native.completed &&
        coop_crystal_rider_native.parent==coop_crystal_rider_native.completed && coop_crystal_rider_native.enemy==coop_crystal_rider_native.completed,
        "native Crystal support preserves lives and advances its block and actual shared parent once per completed world");
    if(stock) {
      check(landed && retained>=8 && coop_crystal_rider_top[0] && coop_crystal_rider_native.resolved[0],"original native Crystal support genuinely catches and retains its falling rider");
      coop_crystal_standing(0,true);
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original Crystal support control restores co-op attachment");
    } else {
      check(eligible,"co-op rider genuinely crosses the original support height within its native horizontal footprint");
      if(!both && (!landed || retained<8 || !coop_crystal_rider_top[rider] || !coop_crystal_rider_native.resolved[rider]))coop_crystal_rider_missing|=1u<<(coop_context.players[0].character*4+lane-1);
      coop_crystal_standing(rider,false);
      if(both) {
        check(landed && retained>=8 && coop_crystal_rider_top[0] && coop_crystal_rider_top[1] && coop_crystal_rider_native.resolved[0] && coop_crystal_rider_native.resolved[1],
            "the actual native frozen support simultaneously catches and carries both real riders");
        coop_crystal_standing(rider^1,false);coop_crystal_occupied_cuts(caster,block,false);
      } else check(!coop_crystal_rider_top[rider^1] && !coop_crystal_rider_carry[rider^1],"the separated living nonrider receives no native Crystal contact or carry");
      coop_combat_replay("actual frozen enemy support and rider ownership survive rollback");
    }
  }
  if(finite)printf("Crystal finite qualification scope: roster=%u helper_cuts=CC7F/pass2,CD2E/pass2 caller_refusal_unverified_rosters=%u\n",coop_context.players[0].character,coop_crystal_caller_unready);
  check(RtlLoadSnapshotFromMemory(ready,n),"Crystal support comparison restores its unfrozen source");
}

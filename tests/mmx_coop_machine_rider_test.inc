/* OBJ-008: earn the original Serges machine's stationary standable ledge.
 * The initial DB5B body moves after partial cannon destruction but does not
 * call support. Only the final native cannon defeat changes it to DB5F and
 * stationary phase4 (03:D308..D33D -> D362 RTS). Never manufacture a moving
 * standable phase. Approach/protection/cannon HP1 and hit alignment are
 * prerequisites; actual shots, deaths/count, ledge, landing and carry stay
 * native. This tests this authored caller, not all boss/enemy applicability. */
static unsigned coop_machine_slot,coop_machine_active,coop_machine_stock;
static unsigned coop_machine_top[2],coop_machine_aligned[2],coop_machine_carry[2],coop_machine_moved[2],coop_machine_bad;
static unsigned coop_machine_pending[2],coop_machine_expected[2][2],coop_machine_top_pending[2];
static unsigned coop_machine_seen,coop_machine_updates,coop_machine_last_world,coop_machine_duplicate;
static void coop_machine_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_machine_active || cpu->D!=coop_machine_slot)return;
  unsigned seat=coop_machine_stock?0:coop_context.current;
  unsigned at=pc&65535;
  if(at==0xcce7) {++coop_machine_top[seat];coop_machine_top_pending[seat]=1;}
  if(at==0xcd2e) {
    ++coop_machine_carry[seat];coop_machine_pending[seat]=1;
    int dx=(int16_t)(coop_word(g_ram+cpu->D+5)-coop_word(g_ram+cpu->D+0x22));
    int dy=(int16_t)(coop_word(g_ram+cpu->D+8)-coop_word(g_ram+cpu->D+0x24));
    coop_machine_moved[seat]+=dx!=0 || dy!=0;
    coop_machine_expected[seat][0]=(uint16_t)(coop_word(g_ram+X2_COOP_BODY+5)+dx);
    coop_machine_expected[seat][1]=(uint16_t)(coop_word(g_ram+X2_COOP_BODY+8)+dy);
  }
  if(at==0xd1d0 || at==0xd1f4) {
    /* Shared helper returns can redirect to the second rider before later
     * hooks run. The existing native parent return is after both completed
     * helpers; read each actual entry's body, including private copies. */
    if(coop_machine_updates && coop_machine_last_world==coop_world_updates)++coop_machine_duplicate;
    coop_machine_last_world=coop_world_updates;++coop_machine_updates;
    int top=(int)coop_word(g_ram+cpu->D+8)+(g_ram[cpu->D+0x11]&128?-84:84)-8;
    for(seat=0;seat<(coop_machine_stock?1u:2u);++seat) {
      const uint8_t *b=coop_machine_stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(coop_machine_top_pending[seat]) {
        coop_machine_aligned[seat]+=abs((int)coop_word(b+8)+13-top)<=2;
        coop_machine_top_pending[seat]=0;
      }
      if(coop_machine_pending[seat]) {
        check(coop_word(b+5)==coop_machine_expected[seat][0] && coop_word(b+8)==coop_machine_expected[seat][1],
            "completed native parent retains each actual rider's exact current-minus-previous displacement");
        coop_machine_pending[seat]=0;
      }
    }
  }
}
static void coop_machine_earn_ledge(bool stock,unsigned machine) {
  unsigned shooter=coop_context.players[0].character==X2_COOP_X?0:1;
  unsigned approach=0;
  /* Source phase6 has a real240-update countdown after camera reaches0A80.
   * Move toward that right boundary, then allow its native intro to finish.
   * This does not yet select DB5F: four real cannon defeats are required. */
  for(;approach<512 && g_ram[machine+1]!=2;++approach) {
    for(unsigned s=0;s<(stock?1u:2u);++s)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(s))[0x28]=128;
    coop_charged_native_frame(SNES_PAD_RIGHT|(stock?0:SNES_PAD_RIGHT<<12),8);
  }
  printf("Native machine intro prerequisite: roster=%u stock=%u updates=%u mode=%u/%u camera=%u,%u count=%u box=%04x\n",
      coop_context.players[0].character,stock,approach,g_ram[machine+1],g_ram[machine+2],
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[0x1f53],coop_word(g_ram+machine+0x20));fflush(stdout);
  check(approach<512 && g_ram[machine] && g_ram[machine+1]==2 && g_ram[0x1f53]==4 &&
      coop_word(g_ram+machine+0x20)==0xdb5b,"native intro finishes with four genuinely live cannons and the original nonstandable body");
  uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(shooter);
  check(body[0x33]==0,"machine prerequisite uses the actual selected free Buster");
  for(unsigned part=0;part<4;++part) {
    unsigned gun=0;
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x61 && g_ram[d+11]==2 &&
        coop_word(g_ram+d+0x34)==machine && g_ram[d+0x36]==part*2)gun=d;
    check(gun && g_ram[gun+1]==2 && (g_ram[gun+0x27]&127)==32,
        "original parent actually owns the next initialized full-HP cannon");
    unsigned before=g_ram[0x1f53],killed=0,tick=0;
    g_ram[gun+0x27]=1; /* Killing-hit prerequisite only. */
    for(;tick<512 && g_ram[0x1f53]==before;++tick) {
      unsigned old=g_ram[gun+0x27]&127;
      /* Reuse the accepted actual-projectile alignment; supply no actor,
       * projectile, immunity, death, count or parent phase/result. */
      unsigned pad=tick%12==0?SNES_PAD_Y:0;
      coop_hit_place(gun,stock,true);
      coop_charged_native_frame(pad<<((stock?0:shooter)*12),8);
      if(g_ram[gun] && g_ram[gun+10]==0x61 && g_ram[gun+11]==2)
        killed+=old==1 && !(g_ram[gun+0x27]&127);
    }
    printf("Native machine earned cannon: roster=%u stock=%u part=%u slot=%04x updates=%u actual_kill=%u count=%u/%u phase=%u/%u box=%04x\n",
        coop_context.players[0].character,stock,part,gun,tick,killed,g_ram[0x1f53],before,g_ram[machine+1],g_ram[machine+2],coop_word(g_ram+machine+0x20));fflush(stdout);
    check(tick<512 && killed && g_ram[0x1f53]+1==before,
        "genuine native Buster killing hit retires exactly one cannon through its original count transition");
  }
  unsigned settled=0;
  for(;settled<128 && (g_ram[machine+2]!=4 || coop_word(g_ram+machine+0x20)!=0xdb5f);++settled) {
    for(unsigned s=0;s<(stock?1u:2u);++s)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(s))[0x28]=128;
    coop_charged_native_frame(0,8);
  }
  check(settled<128 && !g_ram[0x1f53] && g_ram[machine+1]==2 && g_ram[machine+2]==4 &&
      coop_word(g_ram+machine+0x20)==0xdb5f,"four actual cannon defeats earn the original stationary standable ledge");
}
static void coop_machine_rider_check(const void *source,size_t n,unsigned machine) {
  check(interp_bridge_add_pre_opcode_hook(0x08cce7,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08cd2e,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00d1d0,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00d1f4,coop_machine_observe),"machine check observes existing top/carry entries and actual completed parent returns");
  check(g_ram[0x1fad]==10 && g_ram[0x1fae]==1 && g_ram[0x1fb4]==1 &&
      g_ram[machine] && g_ram[machine+10]==0x61 && !g_ram[machine+11],
      "authored fortress checkpoint allocated the original Serges parent");
  check(X2Display_SetFixedAspect("native"),"earned machine controls use the actual native room width");
  for(unsigned lane=0;lane<6;++lane) {
    check(RtlLoadSnapshotFromMemory(source,n),"machine rider restores the same native encounter");
    bool stock=lane<2;unsigned mask=stock?1:lane==2?1:lane==3?2:lane==4?3:0;
    X2ZeroGeometry shape={0};
    if(stock) {
      check(X2CoopRuntimeDetach(),"machine positive control uses detached original execution");
      check(X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) &&
          X2ZeroGeometrySelect(&shape,lane==1),"machine positive selects original X or verified X3 Zero geometry");
      X2CoopControllerSetRoutingEnabled(true);
    }
    coop_machine_earn_ledge(stock,machine);
    for(unsigned settle=0;settle<8;++settle) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)
        (stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(0,8);
    }
    unsigned mx=coop_word(g_ram+machine+5),my=coop_word(g_ram+machine+8);
    printf("Native machine prerequisite: roster=%u lane=%u mask=%u machine=%04x state=%u/%u box=%04x xy=%u,%u camera=%u,%u\n",
        coop_context.players[0].character,lane,mask,machine,g_ram[machine+1],g_ram[machine+2],coop_word(g_ram+machine+0x20),mx,my,
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
    check(coop_word(g_ram+machine+0x20)==0xdb5f,"native living machine actually selects its authored standable ledge path");
    unsigned lives=g_ram[0x1fb3],old_probe=coop_item_probe_slot;
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];unsigned start_body[2][2];
    if(!stock)X2CoopContextCapture(&coop_context,g_ram);
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(!stock)memcpy(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
      b[0x27]=(uint8_t)(128|(seat?9:5));b[0x28]=128;
      if(mask&(1u<<seat)) {
        /* DB8B is {0,+84,53,8}; native feet=bodyY+13. Respect the
         * actual actor's vertical orientation when finding its top.
         * Start six pixels above that surface, with no support/ground seed. */
        int top=(int)my+(g_ram[machine+0x11]&128?-84:84)-8;
        coop_place(b,mx+(seat?4:-4),(unsigned)(top-19));memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        memset(b+0x1a,0,4);b[4]=b[7]=0;
      } else {
        uint16_t px,py;
        check(X2CoopFindLandingNear(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
            coop_context.players[seat].character,(int)coop_word(g_ram+0x1e5d)+24,383,&px,&py) && abs((int)px-(int)mx)>=80,
            "native terrain supplies a separated clear non-rider floor");
        coop_place(b,px,py);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);
      }
      start_body[seat][0]=coop_word(b+5);start_body[seat][1]=coop_word(b+8);
    }
    memset(coop_machine_top,0,sizeof(coop_machine_top));memset(coop_machine_carry,0,sizeof(coop_machine_carry));
    memset(coop_machine_aligned,0,sizeof(coop_machine_aligned));memset(coop_machine_moved,0,sizeof(coop_machine_moved));
    memset(coop_machine_pending,0,sizeof(coop_machine_pending));memset(coop_machine_top_pending,0,sizeof(coop_machine_top_pending));
    /* Real neutral controllers establish ground/support after the one
     * formation placement, rather than supplying those result flags. */
    for(unsigned tick=0;tick<8;++tick) {
      for(unsigned s=0;s<(stock?1u:2u);++s)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(s))[0x28]=128;
      coop_charged_native_frame(0,8);
    }
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(!(mask&(1u<<seat)))check((b[0x2b]&4) && !b[2],"actual neutral control settles the non-rider on clear static terrain");
      start_body[seat][0]=coop_word(b+5);start_body[seat][1]=coop_word(b+8);
    }
    coop_machine_slot=machine;coop_machine_stock=stock;coop_machine_active=1;coop_item_probe_slot=machine;
    coop_machine_updates=coop_machine_duplicate=0;coop_machine_last_world=~0u;
    unsigned world=coop_world_updates,start_x=mx,start_y=my;
    for(unsigned tick=0;tick<240 && coop_machine_updates<96;++tick) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      frame(0);
    }
    coop_machine_active=0;coop_item_probe_slot=old_probe;
    if(!stock)X2CoopContextCapture(&coop_context,g_ram);
    unsigned updates=coop_machine_updates,starts=coop_world_updates-world;
    bool bad=updates!=96 || starts<95 || starts>97 || coop_machine_duplicate || g_ram[0x1fb3]!=lives || !g_ram[machine];
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      bool rider=(mask&(1u<<seat))!=0;
      if(rider?(coop_machine_top[seat]<16 || coop_machine_aligned[seat]<16 || coop_machine_carry[seat]<16):
          (coop_machine_top[seat] || coop_machine_carry[seat] || coop_word(b+5)!=start_body[seat][0] || coop_word(b+8)!=start_body[seat][1]))bad=true;
      if(coop_machine_moved[seat] || coop_word(g_ram+machine+5)!=start_x || coop_word(g_ram+machine+8)!=start_y)bad=true;
      if((b[0x27]&127)!=(seat?9:5) || (!stock && (coop_context.players[seat].status!=X2_COOP_ALIVE || memcmp(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES))))bad=true;
      printf("Native machine rider: roster=%u lane=%u mask=%u seat=%u completed=%u world_starts=%u duplicate=%u top=%u aligned=%u carry=%u moving_carry=%u machine_delta=%d,%d body=%u,%u HP=%u lives=%u/%u\n",
          coop_context.players[0].character,lane,mask,seat,updates,starts,coop_machine_duplicate,coop_machine_top[seat],coop_machine_aligned[seat],coop_machine_carry[seat],coop_machine_moved[seat],
          (int)coop_word(g_ram+machine+5)-(int)start_x,(int)coop_word(g_ram+machine+8)-(int)start_y,
          coop_word(b+5),coop_word(b+8),b[0x27]&127,g_ram[0x1fb3],lives);
    }
    if(stock) {
      check(!bad,"original X and Zero positively land on the earned stationary ledge and retain its exact zero carry");
      check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"machine reference restores co-op attachment");
    } else {
      if(bad)coop_machine_bad|=1u<<(coop_context.players[0].character*4+lane-2);
      coop_combat_replay("actual machine rider ownership and native motion retain canonical rollback");
    }
  }
  coop_machine_seen|=1u<<coop_context.players[0].character;
  printf("Native earned machine decision: roster=%u seen=%u; DB5F phase4 has native zero displacement, not a moving-platform claim\n",coop_context.players[0].character,coop_machine_seen);
  check(X2Display_SetFixedAspect(NULL),"earned machine restores adaptive offline aspect");
  check(RtlLoadSnapshotFromMemory(source,n),"machine rider restores the original encounter");
}

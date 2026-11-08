/* OBJ-008: use the original fortress loader and living Serges machine.
 * One placement above its actual ledge bypasses approach only. Native
 * collision, gravity, machine motion and carry supply every measured result. */
static unsigned coop_machine_slot,coop_machine_active,coop_machine_stock;
static unsigned coop_machine_top[2],coop_machine_aligned[2],coop_machine_carry[2],coop_machine_moved[2],coop_machine_bad;
static unsigned coop_machine_pending[2],coop_machine_expected[2][2],coop_machine_top_pending[2];
static unsigned coop_machine_motion_complete;
static void coop_machine_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_machine_active || cpu->D!=coop_machine_slot)return;
  unsigned seat=coop_machine_stock?0:coop_context.current;
  unsigned at=pc&65535;
  if(at==0xcce7) {++coop_machine_top[seat];coop_machine_top_pending[seat]=1;}
  if(at==0xcd28 && coop_machine_top_pending[seat]) {
    coop_machine_top_pending[seat]=0;
    int top=(int)coop_word(g_ram+cpu->D+8)+(g_ram[cpu->D+0x11]&128?-84:84)-8;
    coop_machine_aligned[seat]+=abs((int)coop_word(g_ram+X2_COOP_BODY+8)+13-top)<=2;
  }
  if(at==0xcd2e) {
    ++coop_machine_carry[seat];coop_machine_pending[seat]=1;
    int dx=(int16_t)(coop_word(g_ram+cpu->D+5)-coop_word(g_ram+cpu->D+0x22));
    int dy=(int16_t)(coop_word(g_ram+cpu->D+8)-coop_word(g_ram+cpu->D+0x24));
    coop_machine_moved[seat]+=dx!=0 || dy!=0;
    coop_machine_expected[seat][0]=(uint16_t)(coop_word(g_ram+X2_COOP_BODY+5)+dx);
    coop_machine_expected[seat][1]=(uint16_t)(coop_word(g_ram+X2_COOP_BODY+8)+dy);
  }
  if(at==0xcd49) {
    check(coop_machine_pending[seat] && coop_word(g_ram+X2_COOP_BODY+5)==coop_machine_expected[seat][0] &&
        coop_word(g_ram+X2_COOP_BODY+8)==coop_machine_expected[seat][1],"machine carries its actual rider by exactly its native current-minus-previous displacement");
    coop_machine_pending[seat]=0;
  }
}
static void coop_machine_rider_check(const void *source,size_t n,unsigned machine) {
  check(interp_bridge_add_pre_opcode_hook(0x08cce7,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08cd28,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08cd2e,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08cd49,coop_machine_observe),"machine check observes real native support and completed body/carry writes");
  check(g_ram[0x1fad]==10 && g_ram[0x1fae]==1 && g_ram[0x1fb4]==1 &&
      g_ram[machine] && g_ram[machine+10]==0x61 && !g_ram[machine+11],
      "authored fortress checkpoint allocated the original Serges parent");
  bool motion=true;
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
    /* Original03:D240 waits for cameraX0A80 before native phase6 and its
     * movement/countdown enter the living controller. Use actual approach
     * input to reach that camera bound; never assign its phase or camera. */
    unsigned approach=0;
    for(;approach<256;++approach) {
      if(g_ram[machine+1]==2 && coop_word(g_ram+machine+0x20)==0xdb5f)break;
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)
        (stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(SNES_PAD_LEFT|(stock?0:SNES_PAD_LEFT<<12),8);
    }
    printf("Native machine authored entry: roster=%u lane=%u updates=%u mode=%u/%u box=%04x camera=%u,%u player=%u,%u\n",
        coop_context.players[0].character,lane,approach,g_ram[machine+1],g_ram[machine+2],coop_word(g_ram+machine+0x20),
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8));fflush(stdout);
    check(approach<256,"original camera-bound approach reaches native living machine before rider qualification");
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
      } else check(abs((int)coop_word(b+5)-(int)mx)>=80 && (b[0x2b]&4) && b[2]==0,
          "native checkpoint provides an actually grounded idle separated non-rider without supplied support");
      start_body[seat][0]=coop_word(b+5);start_body[seat][1]=coop_word(b+8);
    }
    memset(coop_machine_top,0,sizeof(coop_machine_top));memset(coop_machine_carry,0,sizeof(coop_machine_carry));
    memset(coop_machine_aligned,0,sizeof(coop_machine_aligned));memset(coop_machine_moved,0,sizeof(coop_machine_moved));
    memset(coop_machine_pending,0,sizeof(coop_machine_pending));memset(coop_machine_top_pending,0,sizeof(coop_machine_top_pending));
    coop_machine_slot=machine;coop_machine_stock=stock;coop_machine_active=1;coop_item_probe_slot=machine;
    unsigned world=coop_world_updates,start_x=mx,start_y=my;
    for(unsigned tick=0;tick<240 && coop_world_updates-world<96;++tick) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      frame(0);
    }
    coop_machine_active=0;coop_item_probe_slot=old_probe;
    if(!stock)X2CoopContextCapture(&coop_context,g_ram);
    unsigned updates=coop_world_updates-world;bool bad=updates!=96 || g_ram[0x1fb3]!=lives || !g_ram[machine];
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      bool rider=(mask&(1u<<seat))!=0;
      if(rider?(coop_machine_top[seat]<16 || coop_machine_aligned[seat]<16 || coop_machine_carry[seat]<16):
          (coop_machine_top[seat] || coop_machine_carry[seat] || coop_word(b+5)!=start_body[seat][0] || coop_word(b+8)!=start_body[seat][1]))bad=true;
      if(rider && coop_machine_moved[seat]<8)motion=false;
      if((b[0x27]&127)!=(seat?9:5) || (!stock && memcmp(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES)))bad=true;
      printf("Native machine rider: roster=%u lane=%u mask=%u seat=%u updates=%u top=%u aligned=%u carry=%u moving_carry=%u machine_delta=%d,%d body=%u,%u HP=%u lives=%u/%u\n",
          coop_context.players[0].character,lane,mask,seat,updates,coop_machine_top[seat],coop_machine_aligned[seat],coop_machine_carry[seat],coop_machine_moved[seat],
          (int)coop_word(g_ram+machine+5)-(int)start_x,(int)coop_word(g_ram+machine+8)-(int)start_y,
          coop_word(b+5),coop_word(b+8),b[0x27]&127,g_ram[0x1fb3],lives);
    }
    if(stock) {
      check(!bad,"original X and Zero positively land and remain supported by the genuine machine");
      check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"machine reference restores co-op attachment");
    } else {
      if(bad)coop_machine_bad|=1u<<(coop_context.players[0].character*4+lane-2);
      coop_combat_replay("actual machine rider ownership and native motion retain canonical rollback");
    }
  }
  if(motion)coop_machine_motion_complete|=1u<<coop_context.players[0].character;
  printf("Native machine moving-carry prerequisite: roster=%u complete=%u; stationary support alone does not qualify moving carry\n",coop_context.players[0].character,motion);
  check(RtlLoadSnapshotFromMemory(source,n),"machine rider restores the original encounter");
}

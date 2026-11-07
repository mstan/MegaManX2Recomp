/* OBJ-005: E95 already qualifies generic airborne landing. Exercise the
 * distinct late class45 helper through real Jump input and natural descent. */
static unsigned coop_height_active,coop_height_floor,coop_height_stock,coop_height_target,coop_height_air;
static unsigned coop_height_landed[2],coop_height_bad;
static void coop_height_landing_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;if(!coop_height_active || cpu->D!=coop_height_floor)return;
  unsigned seat=coop_height_stock?coop_height_target:coop_context.current;
  if(seat!=coop_height_target || !(coop_height_air&(1u<<seat)))return;
  /* 05:87C8 is after the native Y write, before its original STA support04.
   * Unlike87CB it precedes the adapter's owner/return swap. */
  const uint8_t *b=g_ram+X2_COOP_BODY;
  ++coop_height_landed[seat];coop_height_bad+=b[8]!=(uint8_t)(g_ram[2]-16);
}
static void coop_height_landing_check(const void *ready,size_t n) {
  check(interp_bridge_add_pre_opcode_hook(0x0587c8,coop_height_landing_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"late landing observes the actual native response and existing world boundary");
  for(unsigned scenario=0;scenario<3;++scenario) {
    bool stock=scenario==0;unsigned seat=stock?(coop_context.players[0].character==X2_COOP_X?0:1):scenario-1;
    check(RtlLoadSnapshotFromMemory(ready,n),"late landing restores the established living arena");
    unsigned floor=0;for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x45)floor=d;
    check(floor,"authored class45 floor is initialized without supplied support results");
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"original height-floor Jump projects X");coop_context.anchor=(uint8_t)seat;
      check(X2CoopRuntimeDetach(),"late landing reference runs the original single-player helper");
      /* Reuse E100's original-code routing switch so an interior opcode
       * observer can run; co-op remains detached and no response is replaced. */
      X2CoopControllerSetRoutingEnabled(true);
    }
    unsigned prior=coop_item_probe_slot;coop_item_probe_slot=~0u;
    unsigned settled=0;
    for(;settled<120;++settled) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(b[0x2c]&4)break;
      for(unsigned p=0;p<(stock?1u:2u);++p)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(p))[0x28]=128;
      coop_charged_native_frame(0,1);
    }
    const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    check(settled<120 && (b[0x2c]&4),"late landing Jump starts from actual native height-map support");
    unsigned start_y=coop_word(b+8),min_y=start_y,phase=g_ram[0x1f57],progress=0,rising=0,lives=g_ram[0x1fb3],ticks=0;
    coop_height_floor=floor;coop_height_stock=stock;coop_height_target=seat;coop_height_air=0;
    coop_height_landed[0]=coop_height_landed[1]=coop_height_bad=0;coop_height_active=1;
    for(;ticks<180;++ticks) {
      for(unsigned p=0;p<(stock?1u:2u);++p)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(p))[0x28]=128;
      coop_charged_native_frame(ticks<20?SNES_PAD_B<<(stock?0:seat*12):0,1);
      b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);unsigned y=coop_word(b+8);
      if(y<min_y)min_y=y;
      rising+=(int16_t)coop_word(b+0x1c)<0;
      if(y+8<start_y)coop_height_air|=1u<<seat;
      progress+=g_ram[0x1f57]!=phase;phase=g_ram[0x1f57];
      if(coop_height_landed[seat] && (b[0x2c]&4)){++ticks;break;}
    }
    coop_height_active=0;coop_item_probe_slot=prior;
    printf("Native height-map landing: roster=%u stock=%u seat=%u class45=%04x settled=%u ticks=%u Y_start/min/end=%u/%u/%u rising=%u airborne=%u native_contacts=%u bad=%u support=%02x floor_progress=%u lives=%u/%u\n",coop_context.players[0].character,stock,seat,floor,settled,ticks,start_y,min_y,coop_word(b+8),rising,!!(coop_height_air&(1u<<seat)),coop_height_landed[seat],coop_height_bad,b[0x2c],progress,g_ram[0x1fb3],lives);
    check(rising && min_y+8<start_y && coop_height_landed[seat] && !coop_height_bad && (b[0x2c]&4) && progress && g_ram[floor] && g_ram[0x1fb3]==lives,"actual Jump rises and naturally lands through the native late helper while the shared floor continues");
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original late landing restores co-op attachment");
    else coop_combat_replay("actual late height-map landing and shared floor future survive rollback");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"late landing restores original gameplay");
}

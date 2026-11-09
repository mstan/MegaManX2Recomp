/* WPN-007: native charged time effect/recast, not a content-location audit. */
static unsigned coop_crystal_energy(unsigned seat,bool stock) {
  return coop_word(stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy)&0x3fff;
}
#include "mmx_coop_crystal_field_test.inc"
static void coop_crystal_time_check(const void *ready,size_t n,unsigned enemy) {
  const char *selected=getenv("MMX2_CRYSTAL_TIME_ROSTER");
  if(selected && (unsigned)atoi(selected)!=coop_context.players[0].character)return;
  bool fidelity=getenv("MMX2_CRYSTAL_FIELD_FIDELITY")!=NULL;
  const char *source_aspect=X2Display_GetFixedAspect();
  if(fidelity)check(X2Display_SetFixedAspect("native"),"matched Crystal field raster uses the original native-width view");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1,reference_frames=0;
  CoopCrystalFieldSample *reference=fidelity?calloc(COOP_CRYSTAL_FIELD_LIMIT,sizeof(*reference)):NULL;
  if(fidelity)check(reference && interp_bridge_add_pre_opcode_hook(0x089430,coop_crystal_field_r_observe) &&
      interp_bridge_add_pre_opcode_hook(0x0894c1,coop_crystal_field_r_observe),"Crystal fidelity observes actual R input and selection across existing controller boundaries");
  unsigned failed=0;
  for(unsigned lane=0;lane<5;++lane) {
    if(fidelity && lane!=0 && lane!=x+1)continue;
    check(RtlLoadSnapshotFromMemory(ready,n),"Crystal time case restores its real native encounter");
    bool stock=lane==0,dual=lane>=3;unsigned first=lane==2 || lane==4?1:0;
    if(fidelity){first=x;dual=false;}
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"Crystal prerequisites project each native inventory");
      for(unsigned i=0;i<16;i+=2) {g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;}
      g_ram[X2_COOP_BODY+0x28]=128;
    }
    check(X2CoopContextSelect(&coop_context,g_ram,0),"Crystal prerequisites restore the native world owner");
    g_ram[0x1fd0]|=2;
    for(unsigned tick=0;tick<120;++tick)coop_hurt_charge_prepare_frame(enemy,first,0);
    frame(SNES_PAD_R|(SNES_PAD_R<<12));for(unsigned tick=0;tick<40;++tick)coop_hurt_charge_prepare_frame(enemy,first,0);
    check(coop_hurt_body(0)[0x33]==2 && coop_hurt_body(1)[0x33]==2,
        "actual native shoulder input selects Crystal Hunter for both players");
    printf("Crystal native selection: roster=%u lane=%u commands=%02x/%02x table=%02x\n",
        coop_context.players[0].character,lane,coop_hurt_body(0)[0x67],coop_hurt_body(1)[0x67],g_snes->cart->rom[0x32f57]);
    if(stock && !fidelity)check(X2CoopRuntimeDetach(),"Crystal baseline runs the original single-player controller");
    frame(stock && !fidelity?SNES_PAD_LEFT:SNES_PAD_LEFT|(SNES_PAD_LEFT<<12));frame(0);
    unsigned held=stock && !fidelity?SNES_PAD_Y:dual?SNES_PAD_Y|(SNES_PAD_Y<<12):SNES_PAD_Y<<(first*12);
    for(unsigned tick=0;tick<201;++tick) {
      g_ram[X2_COOP_BODY+0x28]=128;if(!stock || fidelity)coop_hurt_body(1)[0x28]=128;frame(held);
    }
    check((stock && !fidelity?g_ram+X2_COOP_BODY:coop_hurt_body(first))[0x57]>=192,
        "actual native held input reaches full charged Crystal readiness");
    if(dual)check(coop_hurt_body(first^1)[0x57]>=192,"both real controllers hold full native Crystal charge");
    if(fidelity) {
      /* Both lanes earn the same charge under identical native co-op inputs,
       * world/RNG and camera. Reuse the charged-art gate's actual grounded
       * owner location for both bodies; only placement is bypassed. The
       * original lane then detaches BEFORE any class10 release/allocation. */
      unsigned bx=coop_word(g_ram+X2_COOP_BODY+5),by=coop_word(g_ram+X2_COOP_BODY+8);
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=coop_hurt_body(seat);coop_place(b,bx,by);
        memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);
      }
      if(stock) {
        check(X2CoopContextSelect(&coop_context,g_ram,x),"Crystal original fidelity projects the matching prepared X caster");coop_context.anchor=(uint8_t)x;
        check(X2CoopRuntimeDetach(),"Crystal field release and complete raster controller use original single-player code");
        X2CoopControllerSetRoutingEnabled(true);
      }
      coop_crystal_field_lane(reference,&reference_frames,first,stock);
      if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Crystal original field fidelity restores co-op attachment");
      continue;
    }
    unsigned before[2]={coop_crystal_energy(0,stock),stock?0:coop_crystal_energy(1,false)},activated[2]={0},last[2]={before[0],before[1]};
    unsigned max_hold=0,hold_ticks=0,last_hold=0,world_start=0,ended=0,first_tick=0;
    coop_item_probe_slot=~0u;coop_world_updates=0;
    for(unsigned tick=0;tick<1200;++tick) {
      unsigned input=dual && (!activated[first] || tick<first_tick+30)?SNES_PAD_Y<<((first^1)*12):0;
      g_ram[X2_COOP_BODY+0x28]=128;if(!stock)coop_hurt_body(1)[0x28]=128;
      frame(input);
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        unsigned energy=coop_crystal_energy(seat,stock);
        if(!activated[seat] && energy<before[seat]) {
          activated[seat]=1;if(seat==first)first_tick=tick;
          printf("Crystal actual activation: roster=%u lane=%u seat=%u tick=%u world=%u energy=%04x->%04x action=%02x/%02x gates=%u/%u time=%02x/%02x\n",
              coop_context.players[0].character,lane,seat,tick,coop_world_updates,before[seat],energy,
              (stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[2],(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[3],
              g_ram[0x1f2b],g_ram[0x1f4f],g_ram[0x1f44],g_ram[0x1f4e]);
          if(!stock) {
            unsigned observed_world=coop_world_updates;
            coop_combat_replay("native charged Crystal activation and shared time state survive rollback");
            coop_world_updates=observed_world;
          }
        }
        last[seat]=energy;
      }
      unsigned hold=g_ram[0x1f2b];hold_ticks+=hold!=0;
      if(hold>max_hold)max_hold=hold;
      if(tick==0 || tick==30 || tick==120 || tick==300 || tick==600 || tick==1199 || hold!=last_hold) {
        printf("Crystal native time: roster=%u lane=%u tick=%u world=%u gates=%u/%u timer=%02x/%02x action=%02x/%02x energy=%04x/%04x\n",
            coop_context.players[0].character,lane,tick,coop_world_updates,g_ram[0x1f2b],g_ram[0x1f4f],g_ram[0x1f44],g_ram[0x1f4e],
            g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+3],last[0],last[1]);
      }
      last_hold=hold;
      if(activated[first] && (!dual || activated[first^1]) && !g_ram[0x1f2b] && !g_ram[0x1f4f] && tick>first_tick+60) {
        ended=tick+1;break;
      }
    }
    world_start=coop_world_updates;coop_item_probe_slot=0;
    printf("Crystal time decision: roster=%u lane=%u stock=%u dual=%u first=%u activated=%u/%u ended=%u world=%u hold_samples=%u max_hold=%u final_gates=%u/%u\n",
        coop_context.players[0].character,lane,stock,dual,first,activated[0],activated[1],ended,world_start,hold_ticks,max_hold,g_ram[0x1f2b],g_ram[0x1f4f]);
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Crystal original baseline restores co-op attachment");
    check(activated[first],"first real charged Crystal request activates through the native firing path");
    if(dual && !activated[first^1])puts("Crystal second request remains native-blocked while the first world hold is active");
    if(!ended)failed|=1u<<lane;
    if(!stock && ended)coop_combat_replay("expired native Crystal effect and both personal inventories survive rollback");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"Crystal time comparison restores its unchanged source encounter");
  printf("Crystal failed expiry lanes: roster=%u mask=%02x\n",coop_context.players[0].character,failed);
  check(!failed,"accepted native Crystal casts expire for either owner without a permanent co-op world hold");
  free(reference);
  if(fidelity)check(X2Display_SetFixedAspect(source_aspect),"Crystal field fidelity restores its caller's presentation view");
}

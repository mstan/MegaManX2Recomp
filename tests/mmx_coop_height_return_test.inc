/* OBJ-012: actual voluntary returns onto the native live class45 floor.
 * Reuse the E118 arena/reference; do not supply support or arrival results. */
static unsigned coop_height_return_active,coop_height_return_floor,coop_height_return_seat;
static unsigned coop_height_return_contacts,coop_height_return_bad;
static void coop_height_return_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(!coop_height_return_active || cpu->D!=coop_height_return_floor || coop_context.current!=coop_height_return_seat)return;
  ++coop_height_return_contacts;coop_height_return_bad+=g_ram[X2_COOP_BODY+8]!=(uint8_t)(g_ram[2]-16);
}
static void coop_height_return_guard(bool stock) {
  /* Isolate the return from unrelated live boss/projectile contact. Keep
   * native controllers/timers, the class45 actor/map and all result fields. */
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]!=0x45 && g_ram[d+0x26] && !(g_ram[d+0x26]&128))coop_place(g_ram+d,6000,coop_word(g_ram+d+8));
  for(unsigned d=0x1318;d<0x1518;d+=64)if(g_ram[d])coop_place(g_ram+d,6000,coop_word(g_ram+d+8));
  for(unsigned p=0;p<(stock?1u:2u);++p)if(stock || coop_context.players[p].status==X2_COOP_ALIVE)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(p))[0x28]=128;
}
static void coop_height_return_frame(unsigned input) {
  coop_height_return_guard(false);frame(input);
}
static void coop_height_return_check(const void *ready,size_t n) {
  check(interp_bridge_add_pre_opcode_hook(0x0587c8,coop_height_return_observe) && interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"moving-floor return observes actual native support and the existing world boundary");
  const size_t cap=2u*1024u*1024u;uint8_t *control=malloc(cap);check(control!=NULL,"returned floor control comparison allocates");
  for(unsigned seat=0;seat<2;++seat) {
    check(RtlLoadSnapshotFromMemory(ready,n),"moving-floor return restores both living arena bodies");
    unsigned floor=0;for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x45)floor=d;
    check(floor,"moving-floor return has an actual initialized class45 actor");
    uint8_t reserves[2][X2_COOP_ENERGY_BYTES];unsigned hp[2],lives=g_ram[0x1fb3],owner=coop_context.current;
    for(unsigned p=0;p<2;++p) {
      check(X2CoopContextSelect(&coop_context,g_ram,p),"moving-floor return captures each native personal reserve");
      g_ram[X2_COOP_BODY+0x27]=(uint8_t)(p?9:5);g_ram[X2_COOP_BODY+0x28]=128;X2CoopContextCapture(&coop_context,g_ram);
      hp[p]=coop_hurt_body(p)[0x27]&127;memcpy(reserves[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);
    }
    check(X2CoopContextSelect(&coop_context,g_ram,owner),"moving-floor return restores source ownership");
    for(unsigned i=0;i<8;++i)coop_height_return_frame(0);
    check((coop_hurt_body(0)[0x2c]&4) && (coop_hurt_body(1)[0x2c]&4),"both bodies stand on actual native height-map support before withdrawing");
    unsigned held=0,phase=g_ram[0x1f57],progress=0;
    for(;held<180 && coop_context.players[seat].status==X2_COOP_ALIVE;++held){coop_height_return_frame(SNES_PAD_SELECT<<(seat*12));progress+=g_ram[0x1f57]!=phase;phase=g_ram[0x1f57];}
    check(held<180 && coop_context.players[seat].status==X2_COOP_ABSENT,"actual Select withdraws either native moving-floor rider");
    unsigned departure=0;for(;departure<180 && coop_context.players[seat].transport.phase;++departure)coop_height_return_frame(0);
    check(departure<180,"native moving-floor departure beam finishes");
    coop_height_return_frame(0);coop_height_return_frame(0);
    unsigned attempt=0,witness=0;uint16_t wx=0,wy=0;
    for(;attempt<360 && coop_context.players[seat].status==X2_COOP_ABSENT;++attempt) {
      witness+=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy);
      coop_height_return_frame(SNES_PAD_SELECT<<(seat*12));progress+=g_ram[0x1f57]!=phase;phase=g_ram[0x1f57];
    }
    printf("Native height-floor return admission: roster=%u seat=%u character=%u held=%u departure=%u requests=%u witness=%u last_candidate=%u,%u status=%u phase=%u floor=%04x\n",coop_context.players[0].character,seat,coop_context.players[seat].character,held,departure,attempt,witness,wx,wy,coop_context.players[seat].status,coop_context.players[seat].transport.phase,floor);
    check(attempt<360 && coop_context.players[seat].status==X2_COOP_ALIVE && coop_context.players[seat].transport.phase==4,"actual Select safely starts a return over the native moving height field");
    coop_combat_replay("actual moving-floor arrival beam survives rollback");
    unsigned beam=0;for(;beam<180 && coop_context.players[seat].transport.phase;++beam)coop_height_return_frame(0);
    check(beam<180 && coop_context.players[seat].status==X2_COOP_ALIVE && coop_hurt_body(seat)[0xe],"actual moving-floor return completes visibly");
    coop_height_return_floor=floor;coop_height_return_seat=seat;coop_height_return_contacts=coop_height_return_bad=0;coop_height_return_active=1;
    for(unsigned tick=0;tick<16;++tick) {
      coop_height_return_guard(false);
      coop_charged_native_frame(0,1);progress+=g_ram[0x1f57]!=phase;phase=g_ram[0x1f57];
    }
    coop_height_return_active=0;
    check(coop_height_return_contacts && !coop_height_return_bad && (coop_hurt_body(seat)[0x2c]&4) && progress && g_ram[floor],"returned body receives real native support while the original shared floor keeps moving");
    size_t cn=RtlSaveSnapshotToMemory(control,cap);check(cn,"returned floor control saves its actual native position");
    check(X2CoopContextSelect(&coop_context,g_ram,seat),"original returned-floor control projects the same body");coop_context.anchor=(uint8_t)seat;
    check(X2CoopRuntimeDetach(),"returned-floor collision reference runs original single-player code");X2CoopControllerSetRoutingEnabled(true);
    unsigned original_start=coop_word(g_ram+X2_COOP_BODY+5);
    for(unsigned tick=0;tick<16;++tick){coop_height_return_guard(true);coop_charged_native_frame(SNES_PAD_RIGHT,1);}
    unsigned original_end=coop_word(g_ram+X2_COOP_BODY+5);
    check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(control,cn),"returned floor comparison restores the same co-op source");
    unsigned start=coop_word(coop_hurt_body(seat)+5);
    for(unsigned tick=0;tick<16;++tick) {
      coop_height_return_guard(false);
      coop_charged_native_frame(SNES_PAD_RIGHT<<(seat*12),1);
    }
    unsigned end=coop_word(coop_hurt_body(seat)+5);
    printf("Native returned-floor control: roster=%u seat=%u original_right=%u->%u coop_right=%u->%u action=%02x/%02x ground=%02x/%02x locks=%02x/%02x/%02x\n",coop_context.players[0].character,seat,original_start,original_end,start,end,coop_hurt_body(seat)[2],coop_hurt_body(seat)[3],coop_hurt_body(seat)[0x2b],coop_hurt_body(seat)[0x2c],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63]);
    check((int)end-(int)start==(int)original_end-(int)original_start,"returned rider retains the original native Right collision result");
    check(end>start && coop_hurt_body(seat)[2]!=0x0e,"returned rider resumes actual native movement without hurt knockback");
    for(unsigned p=0;p<2;++p) {
      unsigned differing=0;for(unsigned i=0;i<X2_COOP_ENERGY_BYTES;++i)differing+=reserves[p][i]!=coop_context.players[p].energy[i];
      printf("Native height-floor return resource: roster=%u returned=%u seat=%u status=%u HP=%u/%u reserve_differences=%u\n",coop_context.players[0].character,seat,p,coop_context.players[p].status,coop_hurt_body(p)[0x27]&127,hp[p],differing);
      check(coop_context.players[p].status==X2_COOP_ALIVE && (coop_hurt_body(p)[0x27]&127)==hp[p] && !memcmp(reserves[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES),"moving-floor return preserves each living actor's injured HP and personal reserves");
    }
    check(g_ram[0x1fb3]==lives,"moving-floor withdrawal and return never spends a team life");
    printf("Native height-floor return result: roster=%u seat=%u beam=%u support=%02x contacts=%u bad=%u floor_progress=%u X=%u->%u HP=%u/%u lives=%u/%u\n",coop_context.players[0].character,seat,beam,coop_hurt_body(seat)[0x2c],coop_height_return_contacts,coop_height_return_bad,progress,start,end,coop_hurt_body(0)[0x27]&127,coop_hurt_body(1)[0x27]&127,g_ram[0x1fb3],lives);
    coop_combat_replay("returned moving-floor control and ongoing floor motion survive rollback");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"moving-floor return restores the original live arena");free(control);
}

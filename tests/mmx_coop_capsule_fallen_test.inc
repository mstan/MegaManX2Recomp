/* SCN-016: use the accepted arm-room gap for a real fatality, then the
 * already loaded actual capsule. No HP0/status/grant/script result is set. */
static bool coop_capsule_fallen_check(unsigned x,unsigned zero,bool fallen_x,
    unsigned pod_x,unsigned pod_y,unsigned grant_address,uint8_t out_energy[X2_COOP_ENERGY_BYTES]) {
  unsigned victim=fallen_x?x:zero,survivor=victim^1,lives=g_ram[0x1fb3],grant=g_ram[grant_address],pod=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4d && g_ram[d+2]==2)pod=d;
  check(pod,"fallen-role check starts with the actual waiting native capsule");
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *energy=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    energy[0]=(uint8_t)(19+seat*18);energy[1]=(uint8_t)((energy[1]&192)|(seat==zero?7:9));
    coop_pit_position(seat,seat==victim?1392:1439,seat==victim?616:687);
  }
  X2CoopContextCapture(&coop_context,g_ram);
  memcpy(out_energy,coop_context.players[victim].energy,X2_COOP_ENERGY_BYTES);
  unsigned fatal=0;
  for(;fatal<180 && coop_context.players[victim].status==X2_COOP_ALIVE;++fatal) {
    coop_hurt_body(survivor)[0x28]=128;frame(0);
  }
  const uint8_t *dead=coop_hurt_body(victim);
  printf("capsule native fallen prerequisite: roster=%u victim=%u role=%s ticks=%u Y=%u HP=%u status=%u/%u owner=%u lives=%u/%u\n",coop_context.players[0].character,victim,fallen_x?"X":"Zero",fatal,coop_word(dead+8),dead[0x27]&127,coop_context.players[0].status,coop_context.players[1].status,coop_context.anchor,g_ram[0x1fb3],lives);
  check(fatal<180 && !(dead[0x27]&127) && coop_word(dead+8)==coop_word(g_ram+0x1e6c)+256 && coop_context.players[victim].status==X2_COOP_FALLEN && coop_context.players[survivor].status==X2_COOP_ALIVE && coop_context.anchor==survivor && g_ram[0x1fb3]==lives,"real native pit death makes only the selected role unavailable beside the untouched capsule");
  coop_combat_replay("native fatal role and capsule eligibility survive actual rollback");
  if(!fallen_x)return true; /* Continue the existing real acquisition/demo driver with living X. */
  uint8_t *z=coop_hurt_body(zero);coop_place(z,pod_x,pod_y);memcpy(z+0x22,z+5,2);memcpy(z+0x24,z+8,2);memset(z+0x1a,0,4);z[4]=z[7]=0;
  unsigned active_death=0,settled=0,grants=capsule_grant_calls,wrong=0;
  for(unsigned tick=0;tick<320;++tick) {
    coop_hurt_body(zero)[0x28]=128;frame(SNES_PAD_SELECT<<(x*12));
    dead=coop_hurt_body(x);active_death+=dead[0xe]!=0;settled+=!dead[0xe];
    wrong+=coop_context.players[x].status!=X2_COOP_FALLEN || (dead[0x27]&127) || coop_context.players[zero].status!=X2_COOP_ALIVE || coop_context.anchor!=zero || g_ram[grant_address]!=grant || g_ram[0x1f63] || g_ram[0x1fb3]!=lives || !g_ram[pod] || g_ram[pod+2]!=2;
    if(tick==64 || tick==296)coop_combat_replay("Zero-only capsule refusal preserves an actually fallen X across rollback");
  }
  z=coop_hurt_body(zero);unsigned before=coop_word(z+5);
  for(unsigned tick=0;tick<8;++tick) {coop_hurt_body(zero)[0x28]=128;frame((SNES_PAD_LEFT<<(zero*12))|(SNES_PAD_SELECT<<(x*12)));}
  z=coop_hurt_body(zero);X2CoopContextCapture(&coop_context,g_ram);
  printf("capsule fallen-X refusal: roster=%u active_death=%u settled=%u wrong=%u pod=%u grants=%u->%u upgrades=%02x/%02x ZeroX=%u->%u status=%u/%u owner=%u lives=%u/%u\n",coop_context.players[0].character,active_death,settled,wrong,g_ram[pod+2],grants,capsule_grant_calls,grant,g_ram[grant_address],before,coop_word(z+5),coop_context.players[0].status,coop_context.players[1].status,coop_context.anchor,g_ram[0x1fb3],lives);
  check(active_death && settled && !wrong && capsule_grant_calls==grants && coop_word(z+5)<before && coop_context.players[x].status==X2_COOP_FALLEN && coop_context.players[zero].status==X2_COOP_ALIVE && coop_context.anchor==zero && g_ram[0x1fb3]==lives && !memcmp(out_energy,coop_context.players[x].energy,X2_COOP_ENERGY_BYTES),"actual Zero capsule contact and fallen-X Select cannot grant, revive, steal roles, lock the survivor or spend a life");
  coop_combat_replay("settled fallen-X capsule refusal and continuing Zero survive rollback");
  return false;
}

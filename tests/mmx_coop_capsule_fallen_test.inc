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

/* One native hazard placement during actual capsule ownership. No native
 * scene, lock, HP, death, grant or recovery result is supplied. */
static unsigned coop_capsule_interrupt_bad;
static void coop_capsule_interrupt_check(unsigned x,unsigned zero,unsigned grant_address,bool movie,const uint8_t native_mapping[6]) {
  size_t bytes=X2CoopRuntimeStateSize();uint8_t *state=malloc(bytes);
  check(state && X2CoopRuntimeStateSave(state,bytes)==bytes && bytes>X2CoopContextSize()+180,"actual capsule ownership serializes before the interruption");
  unsigned scene=state[X2CoopContextSize()+180];free(state);
  unsigned lives=g_ram[0x1fb3],grant=g_ram[grant_address],zero_hp=coop_hurt_body(zero)[0x27]&127;
  uint8_t mapping[6];memcpy(mapping,g_ram+(movie?0x1f008:0xffc0),sizeof(mapping));
  unsigned pod=0;
  if(movie)for(unsigned d=0xd18;d<0x10d8;d+=64)
    if(g_ram[d] && g_ram[d+10]==0x4d && g_ram[d+1]==2 && g_ram[d+2]==8 && g_ram[d+3]==14)pod=d;
  X2CoopContextCapture(&coop_context,g_ram);uint8_t energy[2][X2_COOP_ENERGY_BYTES];
  for(unsigned seat=0;seat<2;++seat)memcpy(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
  /* Native29:9647 saves the actual six-byte action map, and29:9654
   * installs06:F1F9 for the recorded demonstration. The transient1F45
   * animation/weapon lock is already zero during genuine phase8/14. */
  bool movie_mapping=g_snes->cart->romImageSize>=0x371ff &&
      !memcmp(g_ram+0xffc0,g_snes->cart->rom+0x371f9,6);
  printf("capsule fatal ownership prerequisite: roster=%u movie=%u scene=%02x owner=%u current=%u X=%u pod=%04x phase=%u/%u gates=%02x/%02x/%02x recorded=%u action=%02x/%02x\n",
      coop_context.players[0].character,movie,scene,coop_context.anchor,coop_context.current,x,pod,
      pod?g_ram[pod+2]:0,pod?g_ram[pod+3]:0,g_ram[0x1f63],g_ram[0x1f45],g_ram[0x1f4f],
      capsule_demo_calls,coop_hurt_body(x)[2],coop_hurt_body(x)[3]);fflush(stdout);
  check((scene&32) && !(scene&128) && coop_context.anchor==x &&
      (movie?(pod && g_ram[0x1f63] && g_ram[0x1f4f] && capsule_demo_calls && movie_mapping):coop_hurt_body(x)[2]==0x1e),
      "selected actual capsule dialogue or recorded phase8/14 really owns X before the hazard placement");
  check(!memcmp(mapping,native_mapping,sizeof(mapping)),"native saved pre-demo mapping matches the actual mapping observed before capsule entry");
  printf("capsule fatal phase prerequisite: roster=%u movie=%u pod=%04x phase=%u/%u mapping_changed=%u demo_entries=%u grants=%u earned=%02x gates=%02x/%02x/%02x\n",
      coop_context.players[0].character,movie,pod,pod?g_ram[pod+2]:0,pod?g_ram[pod+3]:0,memcmp(mapping,g_ram+0xffc0,sizeof(mapping))!=0,
      capsule_demo_calls,capsule_grant_calls,grant,g_ram[0x1f63],g_ram[0x1f45],g_ram[0x1f4f]);
  coop_combat_replay("genuine native capsule ownership before a fatal interruption survives rollback");
  uint8_t *b=coop_hurt_body(x);unsigned y=coop_word(g_ram+0x1e6c)+256;
  coop_place(b,1392,y);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
  unsigned fatal=0;
  for(;fatal<180 && (coop_hurt_body(x)[0x27]&127);++fatal) {
    coop_hurt_body(zero)[0x28]=128;frame(0);
  }
  printf("capsule actual script fatal: roster=%u X=%u scene=%02x ticks=%u placedY=%u HP=%u status=%u/%u owner=%u mode=%u/%u grant=%02x/%02x lives=%u/%u\n",coop_context.players[0].character,x,scene,fatal,y,coop_hurt_body(x)[0x27]&127,coop_context.players[0].status,coop_context.players[1].status,coop_context.anchor,g_ram[0xd1],g_ram[0xd2],grant,g_ram[grant_address],g_ram[0x1fb3],lives);
  printf("capsule fatal survivor witness: roster=%u ZeroHP=%u/%u flags=%02x/%02x/%02x Xaction=%02x/%02x Zeroaction=%02x/%02x\n",coop_context.players[0].character,zero_hp,coop_hurt_body(zero)[0x27]&127,g_ram[0x1f24],g_ram[0x1f36],g_ram[0x1f63],coop_hurt_body(x)[2],coop_hurt_body(x)[3],coop_hurt_body(zero)[2],coop_hurt_body(zero)[3]);
  check(fatal<180 && !(coop_hurt_body(x)[0x27]&127),"the actual native pit boundary kills X during the selected active capsule phase; failure rejects this single prerequisite");
  unsigned wrong=0,before=0,after=0;
  /* Reuse the existing capsule driver's3000-frame budget and normal text
   * confirmation inputs before judging a lock; brief dialogue is expected. */
  for(unsigned tick=0;tick<3000;++tick) {
    coop_hurt_body(zero)[0x28]=128;
    if(tick==2800)before=coop_word(coop_hurt_body(zero)+5);
    unsigned input=((tick%30)<2?SNES_PAD_Y:0)|(tick>=2800 && tick<2816?SNES_PAD_LEFT:0);
    frame(input<<(zero*12));
    if(tick==2815)after=coop_word(coop_hurt_body(zero)+5);
    wrong+=(tick>=8 && (coop_context.players[x].status!=X2_COOP_FALLEN || (coop_hurt_body(x)[0x27]&127) || coop_context.players[zero].status!=X2_COOP_ALIVE || !(coop_hurt_body(zero)[0x27]&127) || coop_context.anchor!=zero)) || g_ram[0x1fb3]!=lives || g_ram[grant_address]!=grant;
  }
  X2CoopContextCapture(&coop_context,g_ram);
  bool resources=(coop_hurt_body(zero)[0x27]&127)==zero_hp;
  for(unsigned seat=0;seat<2;++seat)resources=resources && !memcmp(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
  printf("capsule fatal resource witness: roster=%u retained=%u ZeroHP=%u/%u\n",coop_context.players[0].character,resources,zero_hp,coop_hurt_body(zero)[0x27]&127);
  bool mapping_restored=!memcmp(mapping,g_ram+0xffc0,sizeof(mapping));
  bool controls=mapping_restored && !g_ram[0x1f45] && !g_ram[0x1f4f];
  printf("capsule fatal mapping witness: roster=%u movie=%u saved_before_demo=%u pools=%02x/%02x\n",
      coop_context.players[0].character,movie,mapping_restored,g_ram[0x1f45],g_ram[0x1f4f]);
  bool good=!wrong && resources && controls && after<before && g_ram[0xd1]==4 && g_ram[0xd2]==4 && !g_ram[0x1f63] && !g_ram[0x1f24] && !g_ram[0x1f2b];
  printf("capsule script fatal recovery: roster=%u wrong=%u ZeroX=%u/%u status=%u/%u owner=%u mode=%u/%u locks=%02x/%02x/%02x grant=%02x/%02x lives=%u/%u good=%u\n",coop_context.players[0].character,wrong,before,after,coop_context.players[0].status,coop_context.players[1].status,coop_context.anchor,g_ram[0xd1],g_ram[0xd2],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63],grant,g_ram[grant_address],g_ram[0x1fb3],lives,good);
  if(!good)coop_capsule_interrupt_bad|=1u<<coop_context.players[0].character;
  coop_combat_replay("native capsule fatal-interruption outcome survives actual rollback");
}

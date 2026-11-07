/* VIS-010: actual native dash flame, never a supplied effect/result flag. */
static unsigned coop_dash_missing,coop_dash_drawing,coop_dash_flame_draws;
static void coop_dash_draw_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;if(!coop_dash_drawing)return;unsigned d=(cpu->D+cpu->X)&65535;
  if(d>=0x1818 && d<0x1d18 && !((d-0x1818)%32) && g_ram[d] && g_ram[d+10]==0x0b)++coop_dash_flame_draws;
}
static void coop_dash_art_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"native dash source allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"native dash source saves");
  check(interp_bridge_add_pre_opcode_hook(0x00d42a,coop_dash_draw_observe),"native flame draw observation registers");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1,reference=0;
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(saved,n),"native dash lane restores original ground");bool stock=!lane;unsigned caster=lane?lane-1:x;
    if(stock) {check(X2CoopContextSelect(&coop_context,g_ram,x),"native dash reference projects X");coop_context.anchor=(uint8_t)x;check(X2CoopRuntimeDetach(),"dash reference runs original single-player code");}
    coop_dash_drawing=1;coop_dash_flame_draws=0;unsigned dashes=0,flames=0,visible=0,last=0,creator_samples=0;
    for(unsigned tick=0;tick<80;++tick) {
      if(stock)g_ram[X2_COOP_BODY+0x28]=128;else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
      frame(tick<12?(SNES_PAD_A|SNES_PAD_RIGHT)<<(stock?0:caster*12):0);
      const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);dashes+=(body[0x2b]&4) && abs((int16_t)coop_word(body+0x1a))>=0x300;
      last=0;
      for(unsigned d=0x1818;d<0x1d18;d+=32)if(g_ram[d] && g_ram[d+10]==0x0b) {
        ++flames;++last;visible+=g_ram[d+14]!=0;
        creator_samples+=abs((int)coop_word(g_ram+d+5)-(int)coop_word(body+5))<=32 && abs((int)coop_word(g_ram+d+8)-(int)coop_word(body+8))<=24;
        if(tick==9)printf("Native dash flame witness: roster=%u stock=%u caster=%u slot=%04x visible=%02x group=%02x pose=%02x xy=%u,%u body=%u,%u\n",coop_context.players[0].character,stock,caster,d,g_ram[d+14],g_ram[d+22],g_ram[d+23],coop_word(g_ram+d+5),coop_word(g_ram+d+8),coop_word(body+5),coop_word(body+8));
      }
      if(tick==9) {
        const char *prefix=getenv("MMX2_DASH_ART_PICTURE");if(prefix) {char path[1024];snprintf(path,sizeof(path),"%s.r%u-l%u.ppm",prefix,coop_context.players[0].character,lane);coop_vehicle_picture(path);}
        if(!stock) {unsigned draws=coop_dash_flame_draws;coop_combat_replay("actual active dash and flame ownership survive rollback");coop_dash_flame_draws=draws;}
      }
    }
    coop_dash_drawing=0;
    printf("Native dash flame decision: roster=%u stock=%u caster=%u dash_samples=%u flame_samples=%u visible_samples=%u near_creator=%u draw_calls=%u retained=%u\n",coop_context.players[0].character,stock,caster,dashes,flames,visible,creator_samples,coop_dash_flame_draws,last);
    check(dashes,"real native controls perform a grounded dash");
    if(stock) {check(flames && visible && creator_samples,"original native dash supplies its actual visible flame at the creator");reference=flames;check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"native dash reference restores co-op attachment");}
    else {
      check(reference,"native flame reference precedes co-op decisions");
      if(!flames || !visible || !creator_samples || !coop_dash_flame_draws)coop_dash_missing|=1u<<(coop_context.players[0].character*2+caster);
      coop_combat_replay("actual native dash effect retirement survives rollback");
    }
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native dash returns to its untouched source");free(saved);
}

/* VIS-010 native dash prerequisite: observe real auxiliary draw requests. */
static unsigned coop_dash_drawing,coop_dash_calls[2][15];
static uint8_t coop_dash_seen_draw[8192];
static void coop_dash_draw_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;if(!coop_dash_drawing)return;unsigned d=(cpu->D+cpu->X)&65535;
  if(d>=0x900 && d<0x1fa0 && !coop_dash_seen_draw[d]) {coop_dash_seen_draw[d]=1;printf("Native dash drawn object: owner=%u DP=%04x X=%04x effective=%04x class=%02x state=%02x/%02x/%02x/%02x group=%02x pose=%02x tile=%02x xy=%u,%u\n",X2CoopRuntimeAttached()?coop_context.current:0,cpu->D,cpu->X,d,g_ram[d+10],g_ram[d],g_ram[d+1],g_ram[d+2],g_ram[d+3],g_ram[d+22],g_ram[d+23],g_ram[d+24],coop_word(g_ram+d+5),coop_word(g_ram+d+8));}
  if(d<X2_COOP_AUX || d>=X2_COOP_AUX+X2_COOP_AUX_BYTES || (d-X2_COOP_AUX)%32)return;
  unsigned seat=X2CoopRuntimeAttached()?coop_context.current:0;
  ++coop_dash_calls[seat][(d-X2_COOP_AUX)/32];
}
static void coop_dash_art_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"native dash source allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"native dash source saves");
  check(interp_bridge_add_pre_opcode_hook(0x00d42a,coop_dash_draw_observe),"native auxiliary draw observation registers");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(saved,n),"native dash lane restores original ground");bool stock=!lane;unsigned caster=lane?lane-1:x;
    if(stock) {check(X2CoopContextSelect(&coop_context,g_ram,x),"native dash reference projects X");coop_context.anchor=(uint8_t)x;check(X2CoopRuntimeDetach(),"dash reference runs original single-player code");}
    memset(coop_dash_calls,0,sizeof(coop_dash_calls));memset(coop_dash_seen_draw,0,sizeof(coop_dash_seen_draw));coop_dash_drawing=1;
    unsigned seen=0,visible=0,dashes=0,last=0;
    for(unsigned tick=0;tick<80;++tick) {
      if(stock)g_ram[X2_COOP_BODY+0x28]=128;else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
      frame(tick<12?(SNES_PAD_A|SNES_PAD_RIGHT)<<(stock?0:caster*12):0);
      const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);dashes+=(body[0x2b]&4) && abs((int16_t)coop_word(body+0x1a))>=0x300;
      const uint8_t *aux=stock || caster==coop_context.current?g_ram+X2_COOP_AUX:coop_context.players[caster].auxiliaries;
      unsigned mask=0;
      for(unsigned i=3;i<15;++i)if(aux[i*32]) {
        mask|=1u<<i;seen|=1u<<i;visible+=aux[i*32+14]!=0;
        if(!(last&(1u<<i)))printf("Native dash auxiliary: roster=%u stock=%u caster=%u tick=%u slot=%u state=%02x/%02x/%02x/%02x class=%02x group=%02x pose=%02x tile=%02x xy=%u,%u body=%u,%u\n",coop_context.players[0].character,stock,caster,tick,i,aux[i*32],aux[i*32+1],aux[i*32+2],aux[i*32+3],aux[i*32+10],aux[i*32+22],aux[i*32+23],aux[i*32+24],coop_word(aux+i*32+5),coop_word(aux+i*32+8),coop_word(body+5),coop_word(body+8));
      }
      last=mask;
    }
    coop_dash_drawing=0;unsigned calls=0;for(unsigned i=3;i<15;++i)calls+=coop_dash_calls[stock?0:caster][i];
    printf("Native dash draw decision: roster=%u stock=%u caster=%u dash_samples=%u auxiliary_mask=%04x visible_samples=%u draw_calls=%u retained=%04x\n",coop_context.players[0].character,stock,caster,dashes,seen,visible,calls,last);
    check(dashes,"real native controls perform a grounded dash");
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"native dash reference restores co-op attachment");
    else coop_combat_replay("actual native dash and auxiliary retirement survive rollback");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native dash returns to its untouched source");free(saved);
}

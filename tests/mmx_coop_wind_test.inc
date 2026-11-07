/* Ready-to-test follow-up: native cocoon personal-force prerequisite only.
 * Include beside the existing boss helpers; call after its ready snapshot
 * when MMX2_WIND_PROBE is set, then goto restore_source. No pass credit from
 * this observation alone: identify a genuine original force phase first. */
static void coop_wind_phase_probe(const void *ready,size_t n,unsigned boss) {
  check(g_ram[boss+10]==0x3b,"wind probe reuses the actual native cocoon");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,n),"wind lane restores the same original boss state");
    unsigned px=coop_word(coop_hurt_body(0)+5),py=coop_word(coop_hurt_body(0)+8),owner=lane?lane-1:x;bool stock=!lane;
    check(X2CoopContextSelect(&coop_context,g_ram,owner),"wind lane projects its actual owner");coop_context.anchor=(uint8_t)owner;
    if(stock)check(X2CoopRuntimeDetach(),"wind reference uses the native original simulation");
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);coop_place(b,px,py);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
    }
    unsigned drift[2]={0},hurt[2]={0},air[2]={0},updates=0;
    for(unsigned tick=0;tick<600;++tick) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      frame(0);++updates;
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);unsigned d=abs((int)coop_word(b+5)-(int)px);if(d>drift[seat])drift[seat]=d;hurt[seat]+=b[2]==0x0e;air[seat]+=!(b[0x2b]&4);
      }
      if(!(tick%60))printf("Native force prerequisite: stock=%u roster=%u owner=%u tick=%u boss=%02x/%02x/%02x timer=%u xy=%u,%u / %u,%u drift=%u/%u hurt=%u/%u air=%u/%u\n",stock,coop_context.players[0].character,owner,tick,g_ram[boss+1],g_ram[boss+2],g_ram[boss+3],g_ram[boss+0x1f],coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),stock?0:coop_word(coop_hurt_body(owner^1)+5),stock?0:coop_word(coop_hurt_body(owner^1)+8),drift[0],drift[1],hurt[0],hurt[1],air[0],air[1]);
    }
    printf("Native force prerequisite summary: stock=%u owner=%u updates=%u drift=%u/%u hurt=%u/%u\n",stock,owner,updates,drift[0],drift[1],hurt[0],hurt[1]);
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"wind reference restores its co-op attachment");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"wind probe restores its original ready state");
}

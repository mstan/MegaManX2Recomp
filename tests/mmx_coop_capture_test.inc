/* Native class34 capture: supply only an encounter and player positions.
 * 04:B5F4 calls 08:DBAC, then pins the native victim. Never seed the grab
 * bit, forced action, capture timer, release or result. */
static void coop_capture_check(const void *ready,size_t n,unsigned boss) {
  for(unsigned scenario=0;scenario<3;++scenario) {
    bool stock=scenario==0;unsigned victim=stock?0:scenario-1;
    if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"capture case restores native co-op attachment");
    check(RtlLoadSnapshotFromMemory(ready,n),"capture case restores the same live encounter");
    if(stock)check(X2CoopRuntimeDetach(),"capture prerequisite has a detached original control");
    unsigned elapsed=0,captured=0,other_captured=0,phase=~0u;
    for(;elapsed<3600 && !captured && !other_captured;++elapsed) {
      unsigned bx=coop_word(g_ram+boss+5),by=coop_word(g_ram+boss+8);
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        /* Contact victim overlaps the genuine moving parent; the partner
         * stays96px away. Clear ordinary hurt immunity, never capture state. */
        /* 04:B26D calls the native Cx4 distance helper04:B5B9;
         * capture requires distance<8, so ordinary hurt-box overlap atY+14
         * is insufficient. Use the actual parent center. */
        unsigned x=bx-(seat==victim?0:96),y=by;
        coop_place(b,x,y);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        b[0x27]=(uint8_t)((b[0x27]&128)|g_ram[0x1fd1]);b[0x28]=0;
      }
      frame(0);
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        if((g_ram[boss+0x36]&1) && (b[2]==0x16 || b[0xa3]==0x96)) {
          if(seat==victim)captured=elapsed+1;else other_captured=elapsed+1;
        }
      }
      unsigned now=g_ram[boss+2]|(unsigned)g_ram[boss+3]<<8;
      if(now!=phase && elapsed<900) {
        phase=now;printf("native capture phase: stock=%u roster=%u victim=%u tick=%u phase=%04x grab=%02x player=%02x/%02x forced=%02x boss_xy=%u,%u\n",
          stock,coop_context.players[0].character,victim,elapsed,phase,g_ram[boss+0x36],g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+3],g_ram[X2_COOP_BODY+0xa3],bx,by);
      }
    }
    printf("native capture acquisition: stock=%u roster=%u victim=%u ticks=%u captured=%u other=%u boss=%02x/%02x grab=%02x action=%02x/%02x forced=%02x/%02x\n",
      stock,coop_context.players[0].character,victim,elapsed,captured,other_captured,g_ram[boss+2],g_ram[boss+3],g_ram[boss+0x36],
      g_ram[X2_COOP_BODY+2],stock?0:coop_hurt_body(1)[2],g_ram[X2_COOP_BODY+0xa3],stock?0:coop_hurt_body(1)[0xa3]);
    check(captured && !other_captured,"native capture actually acquires the overlapping victim before ownership qualification");
    if(!stock)coop_combat_replay("active native capture preserves its victim and exact future across rollback");
    unsigned release=0,pinned=0,stolen=0;
    for(unsigned tick=0;tick<480;++tick) {
      if(!stock) {
        uint8_t *partner=coop_hurt_body(victim^1);
        /* Approach beside the actual captive after acquisition. */
        coop_place(partner,coop_word(g_ram+boss+5)+8,coop_word(g_ram+boss+8)+14);
        memcpy(partner+0x22,partner+5,2);memcpy(partner+0x24,partner+8,2);
        partner[0x27]=(uint8_t)((partner[0x27]&128)|g_ram[0x1fd1]);partner[0x28]=128;
      }
      frame(0);
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(victim);
      if(g_ram[boss+0x36]&1) {
        pinned+=b[2]==0x16 || b[0xa3]==0x96;
        if(!stock) {const uint8_t *other=coop_hurt_body(victim^1);stolen+=other[2]==0x16 || other[0xa3]==0x96;}
      } else {release=tick+1;break;}
    }
    printf("native capture ownership: stock=%u roster=%u victim=%u pinned=%u stolen=%u release=%u lives=%u\n",
      stock,coop_context.players[0].character,victim,pinned,stolen,release,g_ram[0x1fb3]);
    check(pinned && !stolen && release,"actual native grab retains its victim through partner approach and naturally releases");
    if(!stock)coop_combat_replay("actual capture release preserves its two player future across rollback");
  }
  if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original capture control restores co-op");
  check(RtlLoadSnapshotFromMemory(ready,n),"capture qualification restores the living source encounter");
}

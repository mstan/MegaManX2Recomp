/* WPN-004: reach the original firing limit with real shots, then exercise
 * the other owner and native retirement/reallocation. Positions alone keep
 * genuine shots visible; no live flags, counters or allocator results set. */
static unsigned coop_pool_mask(unsigned seat,bool stock) {
  unsigned mask=0;
  for(unsigned slot=0;slot<9;++slot) {
    const uint8_t *b=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+slot*64);
    if(b[0])mask|=1u<<slot;
  }
  return mask;
}
static unsigned coop_pool_count(unsigned mask) {
  unsigned n=0;for(;mask;mask>>=1)n+=mask&1;return n;
}
static void coop_pool_frame(unsigned input,unsigned retire,bool stock) {
  unsigned x=coop_word(g_ram+0x1e5d),y=coop_word(g_ram+X2_COOP_BODY+8)-16;
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    (stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
    for(unsigned slot=0;slot<9;++slot) {
      uint8_t *b=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+slot*64);
      if(b[0])coop_place(b,x+((retire&(1u<<seat))?600:64),y);
    }
  }
  frame(input);
}
static void coop_pool_pressure_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native pool pressure source allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n,"native pool pressure source saves");unsigned native_cap=0;
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(saved,n),"native pool case restores genuinely unused shots");
    bool stock=lane==0;unsigned first=lane==2?1:0,other=first^1;
    check(!coop_pool_mask(0,false) && !coop_pool_mask(1,false),"both original native pools start unused");
    if(stock)check(X2CoopRuntimeDetach(),"pool capacity reference runs the original single-player allocator");
    unsigned high=0;
    for(unsigned tick=0;tick<100;++tick) {
      coop_pool_frame((tick&1)?0:SNES_PAD_Y<<(first*12),0,stock);
      unsigned count=coop_pool_count(coop_pool_mask(first,stock));if(count>high)high=count;
    }
    unsigned full=coop_pool_mask(first,stock),count=coop_pool_count(full);
    printf("native pool firing ceiling: roster=%u stock=%u first=%u maximum=%u retained=%u mask=%03x counter=%u\n",
        coop_context.players[0].character,stock,first,high,count,full,(stock?g_ram+X2_COOP_BODY:coop_hurt_body(first))[0x35]);
    check(high && count==high,"actual repeated fire reaches and retains the original live-shot ceiling");
    if(stock) {
      native_cap=count;check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original pool reference restores co-op attachment");continue;
    }
    check(count==native_cap && !coop_pool_mask(other,false),"one full private pool matches the native limit without creating counterpart shots");
    for(unsigned tick=0;tick<40 && !coop_pool_mask(other,false);++tick)
      coop_pool_frame((tick&1)?0:SNES_PAD_Y<<(other*12),0,false);
    unsigned other_mask=coop_pool_mask(other,false);
    check(other_mask && coop_pool_mask(first,false)==full,"other player fires while the first native pool remains full");
    coop_combat_replay("both genuine private shot pools under pressure survive rollback");
    for(unsigned tick=0;tick<30 && coop_pool_mask(first,false);++tick)coop_pool_frame(0,1u<<first,false);
    check(!coop_pool_mask(first,false) && !coop_hurt_body(first)[0x35] && coop_pool_mask(other,false)==other_mask,
        "native offscreen retirement clears only its owner's pool and counter");
    for(unsigned tick=0;tick<30 && !coop_pool_mask(first,false);++tick)
      coop_pool_frame((tick&1)?0:SNES_PAD_Y<<(first*12),0,false);
    printf("native pool reallocation: roster=%u first=%u new_mask=%03x counterpart=%03x/%03x\n",
        coop_context.players[0].character,first,coop_pool_mask(first,false),coop_pool_mask(other,false),other_mask);
    check(coop_pool_mask(first,false) && coop_pool_mask(other,false)==other_mask,
        "retired owner reallocates a native shot without starving or replacing the counterpart");
    for(unsigned tick=0;tick<60 && (coop_pool_mask(0,false) || coop_pool_mask(1,false));++tick)coop_pool_frame(0,3,false);
    for(unsigned tick=0;tick<32;++tick)frame(0);
    check(!coop_pool_mask(0,false) && !coop_pool_mask(1,false) && !coop_hurt_body(0)[0x35] && !coop_hurt_body(1)[0x35],
        "native retirement leaves no resurrected shot or stale counter in either owner");
    coop_combat_replay("both retired private pools remain empty through current rollback");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"pool pressure restores the untouched native source");free(saved);
}

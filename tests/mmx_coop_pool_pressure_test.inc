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
/* NET-028: one authored stage1 union exceeds the actual15-slot large pool.
 * E149's ten blocks plus west D6AA/D6B2 and east D739/D74F/D757/D75F/D785
 * are17 kind3 records. Hold only living bodies' approach positions/velocity;
 * original camera, admission, allocation, constructors and culling decide. */
static struct {
  bool active;unsigned refused,record,reallocated,failures,births,bad_live,retired,release;
  uint16_t column[15];
} coop_shared_pool;
static unsigned coop_shared_pool_live(void) {
  unsigned n=0;for(unsigned d=0xd18;d<0x10d8;d+=64)n+=g_ram[d]!=0;return n;
}
static void coop_shared_pool_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_shared_pool.active)return;
  unsigned at=pc&0x7fffff;
  if(at==0x089428 || (at==0x0894c3 && cpu->D==X2_COOP_BODY && !X2CoopRuntimeController()->pass)) {
    /* Same native88 bracket as the qualified raster approaches: no healing,
     * and943C folds the cleared approach bit before native input/Fire. */
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=coop_hurt_body(seat);
      if(at==0x089428)b[0x88]&=127;else b[0x88]|=128;
    }
    return;
  }
  unsigned caller=g_ram[(cpu->S+1)&65535]|(unsigned)g_ram[(cpu->S+2)&65535]<<8|
      (unsigned)g_ram[(cpu->S+3)&65535]<<16;
  if(at==0x00daff && cpu->X>=0xd18 && cpu->X<0x10d8 && !((cpu->X-0xd18)%64)) {
    ++coop_shared_pool.births;coop_shared_pool.bad_live+=g_ram[cpu->X]!=0;
    unsigned old_x=coop_shared_pool.column[(cpu->X-0xd18)/64];
    if(coop_shared_pool.release && old_x) {
      X2CoopView a=X2CoopViewsForPlayer(g_ram,&coop_context,0,false),b=X2CoopViewsForPlayer(g_ram,&coop_context,1,false);
      check(a.x-(int)old_x>64 && b.x-(int)old_x>64,"a real former column slot becomes free only after leaving both native culling rectangles");
      ++coop_shared_pool.retired;
    }
    if(coop_shared_pool.release && coop_shared_pool.refused && (caller&0x7fffff)==0x00dd54 && coop_word(g_ram+0x14)==coop_shared_pool.refused &&
        coop_word(g_ram+0x18)==coop_shared_pool.record && !g_ram[coop_shared_pool.refused])coop_shared_pool.reallocated=cpu->X;
  } else if(at==0x00dafe && (caller&0x7fffff)==0x00dd54) {
    ++coop_shared_pool.failures;
    check((cpu->A&255)==1 && cpu->X==0x10d8 && coop_shared_pool_live()==15,
        "actual native large-actor allocation refuses only after all fifteen real slots are live");
    unsigned flag=coop_word(g_ram+0x14),record=coop_word(g_ram+0x18);
    if(coop_shared_pool.refused || (record!=0xd739 && record!=0xd74f && record!=0xd757 && record!=0xd75f && record!=0xd785))return;
    check(flag>=0xfa00 && flag<=0xfffb && !g_ram[flag] && coop_word(g_ram+flag+3)==record,
        "native refusal leaves its real authored east record unconsumed");
    coop_shared_pool.refused=flag;coop_shared_pool.record=record;
    printf("Native shared pool refusal: roster=%u live=%u record=29:%04x flag=%04x value=%02x caller=%06x births=%u\n",
        coop_context.players[0].character,coop_shared_pool_live(),record,flag,g_ram[flag],caller,coop_shared_pool.births);
  }
}
static void coop_shared_pool_step(bool release) {
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *b=coop_hurt_body(seat);unsigned x=seat || release?1776:1248;
    coop_place(b,x,895);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
  }
  frame(0);
  for(unsigned seat=0;seat<2;++seat)check(coop_context.players[seat].status==X2_COOP_ALIVE && coop_hurt_body(seat)[1]==2 &&
      coop_hurt_body(seat)[2]!=0x0c && (coop_hurt_body(seat)[0x27]&127),"position-only pool approach retains actual living native controllers");
}
static void coop_shared_pool_replay(const char *name) {
  uint8_t observer[sizeof(coop_shared_pool)];memcpy(observer,&coop_shared_pool,sizeof(observer));
  coop_combat_replay(name);memcpy(&coop_shared_pool,observer,sizeof(observer));
}
static void coop_shared_pool_pressure_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);
  check(source!=NULL,"one native shared-pool source allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native shared-pool source saves");
  check(g_ram[0x1fad]==1 && coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "finite shared pressure starts in the existing living stage1 source");
  bool independent=X2CoopViewsIndependent();
  check(X2Display_SetFixedAspect("native"),"finite shared pressure uses the qualified native view geometry");X2CoopViewsConfigure(true);
  for(unsigned seat=0;seat<2;++seat) {
    unsigned x=seat?1776:1248;bool clear=true;
    for(int dy=-18;dy<=16;++dy)for(int dx=-6;dx<=6;dx+=6) {
      int tile=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x+dx,895+dy);
      clear&=tile>=0 && tile<0x33;
    }
    printf("Native shared pool approach clearance: roster=%u seat=%u xy=%u,895 clear=%u\n",coop_context.players[0].character,seat,x,clear);
    check(clear,"the one source-derived distant-view approach has genuine native body clearance");
  }
  uint8_t hp[2],energy[2][X2_COOP_ENERGY_BYTES];unsigned lives=g_ram[0x1fb3];
  for(unsigned seat=0;seat<2;++seat) {hp[seat]=coop_hurt_body(seat)[0x27]&127;memcpy(energy[seat],seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,sizeof(energy[seat]));}
  memset(&coop_shared_pool,0,sizeof(coop_shared_pool));coop_shared_pool.active=true;
  check(interp_bridge_add_pre_opcode_hook(0x00daff,coop_shared_pool_observe) && interp_bridge_add_pre_opcode_hook(0x00dafe,coop_shared_pool_observe) &&
      interp_bridge_add_pre_opcode_hook(0x089428,coop_shared_pool_observe) && interp_bridge_add_pre_opcode_hook(0x0894c3,coop_shared_pool_observe),
      "finite shared pressure reuses routed native allocation and completed-controller boundaries");
  unsigned tick=0;
  for(;tick<320 && !coop_shared_pool.refused;++tick)coop_shared_pool_step(false);
  X2CoopView west=X2CoopViewsForPlayer(g_ram,&coop_context,0,false),east=X2CoopViewsForPlayer(g_ram,&coop_context,1,false);
  unsigned blocks=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x64 && g_ram[d+11]==0x1e &&
      (coop_word(g_ram+d+5)==1384 || coop_word(g_ram+d+5)==1400) && coop_word(g_ram+d+8)>=920 && coop_word(g_ram+d+8)<=984) {
    ++blocks;coop_shared_pool.column[(d-0xd18)/64]=(uint16_t)coop_word(g_ram+d+5);
  }
  printf("Native shared pool pressure: roster=%u ticks=%u blocks=%u live=%u failures=%u views=%d,%d/%d,%d pending=%04x/%02x record=%04x\n",
      coop_context.players[0].character,tick,blocks,coop_shared_pool_live(),coop_shared_pool.failures,west.x,west.y,east.x,east.y,
      coop_shared_pool.refused,coop_shared_pool.refused?g_ram[coop_shared_pool.refused]:255,coop_shared_pool.record);
  check(coop_shared_pool.refused && blocks==10 && coop_shared_pool_live()==15 && east.x-west.x>=384 && west.y==east.y &&
      !g_ram[coop_shared_pool.refused] && !coop_shared_pool.bad_live,
      "two genuinely distant native views retain ten authored blocks at the finite ceiling with an unconsumed real east record");
  coop_shared_pool_replay("full shared native pool and its pending authored record retain the exact canonical future");
  coop_shared_pool.release=1;
  for(tick=0;tick<180 && !coop_shared_pool.reallocated;++tick)coop_shared_pool_step(true);
  unsigned d=coop_shared_pool.reallocated;
  west=X2CoopViewsForPlayer(g_ram,&coop_context,0,false);east=X2CoopViewsForPlayer(g_ram,&coop_context,1,false);
  printf("Native shared pool capacity return: roster=%u ticks=%u former_column_reused=%u target=%04x flag=%04x/%02x live=%u views=%d,%d/%d,%d\n",
      coop_context.players[0].character,tick,coop_shared_pool.retired,d,coop_shared_pool.refused,g_ram[coop_shared_pool.refused],coop_shared_pool_live(),west.x,west.y,east.x,east.y);
  const uint8_t *recipe=g_snes->cart->rom+0x29u*32768u+(coop_shared_pool.record&32767u);
  check(d && coop_shared_pool.retired && !coop_shared_pool.bad_live && g_ram[d] && (g_ram[coop_shared_pool.refused]&1) &&
      g_ram[d+10]==recipe[3] && g_ram[d+11]==recipe[4] && coop_word(g_ram+d+12)==coop_shared_pool.refused && coop_shared_pool_live()<=15,
      "native all-view block retirement frees capacity and the same previously refused real record genuinely constructs");
  coop_shared_pool_replay("native shared capacity return and the newly admitted record retain the exact canonical future");
  for(unsigned seat=0;seat<2;++seat)check(coop_context.players[seat].status==X2_COOP_ALIVE && (coop_hurt_body(seat)[0x27]&127)==hp[seat] &&
      !memcmp(energy[seat],seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,sizeof(energy[seat])) && g_ram[0x1fb3]==lives,
      "finite shared pressure preserves each actual living controller, private HP, every weapon meter and shared lives");
  coop_shared_pool.active=false;X2CoopViewsConfigure(independent);
  check(RtlLoadSnapshotFromMemory(source,n),"finite shared pressure restores untouched source gameplay");
  check(X2Display_SetFixedAspect(NULL),"finite shared pressure restores adaptive aspect");free(source);
}
static void coop_pool_pressure_check(void) {
  if(getenv("MMX2_SHARED_POOL_PRESSURE_PROBE")) {coop_shared_pool_pressure_check();return;}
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

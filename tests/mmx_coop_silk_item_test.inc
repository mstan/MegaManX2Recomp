/* WPN-013: native01:A15E/A19E caches room material1F1B;5/6 use distinct
 * refill branches. Room selection is a content prerequisite, never a result. */
typedef struct CoopSilkSample {
  uint8_t shots[9][64],items[16][48],energy[X2_COOP_ENERGY_BYTES],hp,tanks[4],unlocks[X2_COOP_ENERGY_BYTES/2];
} CoopSilkSample;
static CoopSilkSample coop_silk_sample(unsigned caster,bool stock) {
  CoopSilkSample s={0};
  const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
  const uint8_t *e=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
  s.hp=body[0x27]&127;memcpy(s.energy,e,sizeof(s.energy));memcpy(s.tanks,g_ram+0x1fb6,4);
  /* X2CoopContextCapture keeps personal reserves canonical, without shared
   * C0 bits. Native00:D624..D68F uses80 only for HUD redraw. Keep shared40
   * unlocks separately; never compare that redraw request as personal ammo. */
  for(unsigned i=1;i<sizeof(s.energy);i+=2) {
    s.unlocks[i/2]=g_ram[X2_COOP_ENERGY+i]&64;s.energy[i]&=63;
  }
  for(unsigned slot=0;slot<9;++slot) {
    const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+slot*64);
    if(p[0])memcpy(s.shots[slot],p,64);
  }
  for(unsigned i=0;i<16;++i)if(g_ram[0x1518+i*48])memcpy(s.items[i],g_ram+0x1518+i*48,48);
  return s;
}
static void coop_silk_item_check(void) {
  enum { TICKS=512 };
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);
  CoopSilkSample *expected=calloc(TICKS,sizeof(*expected));
  check(source && expected,"Silk collector comparison allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);
  check(n,"Silk source saves the actual grounded native world");
  for(unsigned material=5;material<=6;++material)for(unsigned caster=0;caster<2;++caster)for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(source,n),"Silk lane restores identical original ground and RNG");
    unsigned anchor=coop_context.anchor;
    check(X2CoopContextSelect(&coop_context,g_ram,caster),"Silk prerequisite projects its native inventory");
    coop_charged_native_inventory(6);coop_charged_native_armor();
    /* Leave another native weapon injured for the original refill selector. */
    g_ram[X2_COOP_ENERGY]=0;g_ram[X2_COOP_ENERGY+1]=0xc4;
    check(X2CoopContextSelect(&coop_context,g_ram,anchor),"Silk setup restores original world ownership");
    coop_charged_native_select(6,caster,false);
    unsigned x=coop_word(coop_hurt_body(0)+5),y=coop_word(coop_hurt_body(0)+8);
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=coop_hurt_body(seat);coop_place(b,seat==caster?x:x-64,y);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[0x27]=(uint8_t)(128|(seat==caster?8:5));b[0x28]=128;
    }
    g_ram[0x1f1b]=(uint8_t)material;
    bool stock=!lane && coop_context.players[caster].character==X2_COOP_X;
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"Silk original control projects the same X owner");coop_context.anchor=(uint8_t)caster;
      check(X2CoopRuntimeDetach(),"Silk collector control uses detached original gameplay");
    }
    unsigned shift=stock?0:caster*12;
    /* Observe from the first held Fire. Native collectors already create
     * pieces/refill before an ordinary201-update charge sample would start. */
    CoopSilkSample previous=coop_silk_sample(caster,stock);
    unsigned initial_hp=previous.hp,initial_first=coop_word(previous.energy)&0x3fff;
    unsigned lives=g_ram[0x1fb3],peak=0,pieces=0,gains=0,mismatch=0,replayed=0;
    uint8_t other_energy[X2_COOP_ENERGY_BYTES];
    if(!stock) {
      CoopSilkSample other=coop_silk_sample(caster^1,false);memcpy(other_energy,other.energy,sizeof(other_energy));
    }
    for(unsigned tick=0;tick<TICKS;++tick) {
      unsigned input=SNES_PAD_Y<<shift;
      if(lane)input|=(tick<128?SNES_PAD_UP:SNES_PAD_DOWN)<<((caster^1)*12);
      coop_charged_native_frame(input,6);
      CoopSilkSample actual=coop_silk_sample(caster,stock);unsigned count=0;
      for(unsigned slot=0;slot<9;++slot)if(actual.shots[slot][0] && actual.shots[slot][10]==0x12 && actual.shots[slot][0x38]==material)++count;
      if(count>peak)peak=count;pieces+=count;
      if(tick>16) {
        gains+=actual.hp>previous.hp;
        for(unsigned w=0;w<X2_COOP_ENERGY_BYTES;w+=2)gains+=(coop_word(actual.energy+w)&0x3fff)>(coop_word(previous.energy+w)&0x3fff);
      }
      if(!lane)expected[tick]=actual;
      else if(memcmp(expected+tick,&actual,sizeof(actual))) {
        if(!mismatch) {
          printf("Silk collector first mismatch: roster=%u material=%u caster=%u tick=%u HP=%u/%u current=%u\n",coop_context.players[0].character,material,caster,tick,actual.hp,expected[tick].hp,coop_context.current);
          const uint8_t *a=(const uint8_t *)&actual,*e=(const uint8_t *)(expected+tick);unsigned shown=0;
          for(unsigned i=0;i<sizeof(actual) && shown<8;++i)if(a[i]!=e[i]){printf("Silk collector model difference: offset=%u original=%02x private=%02x\n",i,e[i],a[i]);++shown;}
        }
        ++mismatch;
      }
      if(tick==0 || tick==31 || tick==127 || tick==255 || tick==511)printf("Silk native collector sample: roster=%u material=%u caster=%u original=%u tick=%u pieces=%u HP=%u energy=%04x/%04x\n",coop_context.players[0].character,material,caster,stock,tick,count,actual.hp,coop_word(actual.energy)&0x3fff,coop_word(actual.energy+4)&0x3fff);
      previous=actual;
      if(lane && (tick==16 || tick==64)) {
        unsigned observed=coop_world_updates;coop_combat_replay("native Silk pieces, refill ownership and resources retain actual rollback");coop_world_updates=observed;++replayed;
      }
    }
    printf("Silk native collector decision: roster=%u material=%u caster=%u original=%u lane=%u peak=%u piece_samples=%u gains=%u HP=%u mismatch=%u replayed=%u lives=%u/%u\n",coop_context.players[0].character,material,caster,stock,lane,peak,pieces,gains,previous.hp,mismatch,replayed,lives,g_ram[0x1fb3]);
    check(peak>=2 && (material==5?previous.hp>initial_hp:(coop_word(previous.energy)&0x3fff)>initial_first),"original Silk produces its actual material pieces and collector-specific rewards");
    check(!mismatch && g_ram[0x1fb3]==lives,"Silk collector models and actual refill history match without a life change");
    if(!stock) {
      CoopSilkSample other=coop_silk_sample(caster^1,false);
      check(other.hp==5 && !memcmp(other_energy,other.energy,sizeof(other_energy)),"Silk collection preserves the noncollector HP and every private reserve");
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Silk original reference restores co-op");
  }
  check(RtlLoadSnapshotFromMemory(source,n),"Silk comparison restores untouched source");free(source);free(expected);
}

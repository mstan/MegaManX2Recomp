/* WPN-013: native01:A15E/A19E caches room material1F1B;5/6 use distinct
 * refill branches. Room selection is a content prerequisite, never a result. */
typedef struct CoopSilkSample {
  uint8_t shots[9][64],items[16][48],energy[X2_COOP_ENERGY_BYTES],hp,tanks[4],unlocks[X2_COOP_ENERGY_BYTES/2],xy[4];
} CoopSilkSample;
static CoopSilkSample coop_silk_sample(unsigned caster,bool stock) {
  CoopSilkSample s={0};
  const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
  const uint8_t *e=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
  s.hp=body[0x27]&127;memcpy(s.energy,e,sizeof(s.energy));memcpy(s.tanks,g_ram+0x1fb6,4);
  memcpy(s.xy,body+5,2);memcpy(s.xy+2,body+8,2);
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
  CoopSilkSample *references=calloc(2*TICKS,sizeof(*references));
  CoopSilkSample single_final[2];
  check(source && references,"Silk collector comparison allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);
  check(n,"Silk source saves the actual grounded native world");
  const unsigned materials[]={0,5,6};
  for(unsigned mi=0;mi<3;++mi)for(unsigned lane=0;lane<(materials[mi]?3u:4u);++lane)for(unsigned caster=0;caster<2;++caster) {
    CoopSilkSample *expected=references+caster*TICKS;
    unsigned material=materials[mi];bool dual=lane>=2,dual_control=!material && lane==2;
    check(RtlLoadSnapshotFromMemory(source,n),"Silk lane restores identical original ground and RNG");
    unsigned anchor=coop_context.anchor;
    /* Every lane performs the same real inventory selections, including the
     * quiet counterpart. Extra dual-only setup frames would change the
     * native initial-shot animation clock before the comparison starts. */
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"Silk prerequisite projects its native inventory");
      coop_charged_native_inventory(6);coop_charged_native_armor();
      /* Native earlier unlocks and empty reserves give one complete refill
       * wave headroom. A saturated meter could conceal duplicate grants. */
      for(unsigned w=0;w<16;w+=2){g_ram[X2_COOP_ENERGY+w]=0;g_ram[X2_COOP_ENERGY+w+1]=0xc0;}
      g_ram[X2_COOP_ENERGY+1]=0xc4;g_ram[X2_COOP_ENERGY+5]=0xdc;
      check(X2CoopContextSelect(&coop_context,g_ram,anchor),"Silk setup restores original world ownership");
      coop_charged_native_select(6,seat,false);
    }
    unsigned x=coop_word(coop_hurt_body(0)+5),y=coop_word(coop_hurt_body(0)+8);
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=coop_hurt_body(seat);coop_place(b,seat==caster?x:x-64,y);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[0x27]=(uint8_t)(128|((dual || seat==caster)?8:5));b[0x28]=128;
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
    uint8_t caster_start[X2_COOP_ENERGY_BYTES];memcpy(caster_start,previous.energy,sizeof(caster_start));
    unsigned initial_hp=previous.hp,initial_first=coop_word(previous.energy)&0x3fff;
    unsigned lives=g_ram[0x1fb3],peak=0,pieces=0,gains=0,mismatch=0,replayed=0,other_peak=0,held_after_release=0,flight=0,retired=0,air=0,hold=0,other_hold=0;
    uint8_t other_energy[X2_COOP_ENERGY_BYTES];
    if(!stock) {
      CoopSilkSample other=coop_silk_sample(caster^1,false);memcpy(other_energy,other.energy,sizeof(other_energy));
    }
    for(unsigned tick=0;tick<TICKS;++tick) {
      /* Stop held collector input after its real eight-piece allocation,
       * then let the entire native refill finish without creating new waves. */
      unsigned input=(material?peak<8:tick<240)?SNES_PAD_Y<<shift:0;
      if(!material && tick==144)input|=SNES_PAD_B<<shift;
      if(dual) {
        if(material?other_peak<8:tick<(lane==3?200u:240u))input|=SNES_PAD_Y<<((caster^1)*12);
        if(!material && tick==164)input|=SNES_PAD_B<<((caster^1)*12);
      } else if(lane)input|=(tick<128?SNES_PAD_UP:SNES_PAD_DOWN)<<((caster^1)*12);
      hold+=(input&(SNES_PAD_Y<<shift))!=0;
      if(dual)other_hold+=(input&(SNES_PAD_Y<<((caster^1)*12)))!=0;
      coop_charged_native_frame(input,6);
      CoopSilkSample actual=coop_silk_sample(caster,stock);unsigned count=0;
      for(unsigned slot=0;slot<9;++slot)if(actual.shots[slot][0] && actual.shots[slot][10]==0x12 && actual.shots[slot][0x38]==material)++count;
      if(count>peak)peak=count;pieces+=count;
      if(!material) {
        const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);air+=count && coop_word(body+8)+8<y;
        for(unsigned slot=0;slot<9;++slot)flight+=tick>200 && actual.shots[slot][0] && actual.shots[slot][2]==6;
        if(tick>=448)retired+=!memcmp(actual.shots,(uint8_t[9][64]){{0}},sizeof(actual.shots));
      }
      if(dual) {
        CoopSilkSample other=coop_silk_sample(caster^1,false);unsigned nc=0;
        for(unsigned slot=0;slot<9;++slot)if(other.shots[slot][0] && other.shots[slot][0x38]==material)++nc;
        if(!material && tick>200 && tick<224)held_after_release+=count;
        if(nc>other_peak)other_peak=nc;
      }
      if(tick>16) {
        gains+=actual.hp>previous.hp;
        for(unsigned w=0;w<X2_COOP_ENERGY_BYTES;w+=2)gains+=(coop_word(actual.energy+w)&0x3fff)>(coop_word(previous.energy+w)&0x3fff);
      }
      /* Normal Silk initialization consumes shared RNG at01:9220. A dual
       * release comparison needs a dual reference with the same two initial
       * shots, not the random frame selected by a single-caster prelude. */
      if(!lane || dual_control)expected[tick]=actual;
      else if((!dual && memcmp(expected+tick,&actual,sizeof(actual))) ||
          (dual && !material && tick<240 && (memcmp(expected[tick].shots,actual.shots,sizeof(actual.shots)) ||
           memcmp(expected[tick].energy,actual.energy,sizeof(actual.energy)) || expected[tick].hp!=actual.hp ||
           memcmp(expected[tick].xy,actual.xy,sizeof(actual.xy))))) {
        if(!mismatch) {
          printf("Silk collector first mismatch: roster=%u material=%u caster=%u tick=%u HP=%u/%u current=%u\n",coop_context.players[0].character,material,caster,tick,actual.hp,expected[tick].hp,coop_context.current);
          const uint8_t *a=(const uint8_t *)&actual,*e=(const uint8_t *)(expected+tick);unsigned shown=0;
          for(unsigned i=0;i<sizeof(actual) && shown<8;++i)if(a[i]!=e[i]){printf("Silk collector model difference: offset=%u original=%02x private=%02x\n",i,e[i],a[i]);++shown;}
        }
        ++mismatch;
      }
      if(tick==0 || tick==31 || tick==127 || tick==255 || tick==511)printf("Silk native collector sample: roster=%u material=%u caster=%u original=%u tick=%u pieces=%u HP=%u energy=%04x/%04x\n",coop_context.players[0].character,material,caster,stock,tick,count,actual.hp,coop_word(actual.energy)&0x3fff,coop_word(actual.energy+4)&0x3fff);
      previous=actual;
      if(lane && ((!replayed && count==8) || tick==256)) {
        if(!replayed)check(count,"Silk rollback checkpoint contains actual native collector pieces");
        unsigned observed=coop_world_updates;coop_combat_replay("native Silk pieces, refill ownership and resources retain actual rollback");coop_world_updates=observed;++replayed;
      }
    }
    printf("Silk native collector decision: roster=%u material=%u caster=%u original=%u lane=%u peak=%u piece_samples=%u gains=%u HP=%u mismatch=%u replayed=%u lives=%u/%u other_peak=%u protected_samples=%u flight=%u retired=%u air=%u hold=%u/%u\n",coop_context.players[0].character,material,caster,stock,lane,peak,pieces,gains,previous.hp,mismatch,replayed,lives,g_ram[0x1fb3],other_peak,held_after_release,flight,retired,air,hold,other_hold);
    /* A collection-time Jump attempt is retained in the exact native body/
     * piece comparison; the original blocks it. Do not demand an ascent. */
    check(peak==8 && (!material?(flight && retired):material==5?previous.hp>initial_hp:(coop_word(previous.energy)&0x3fff)>initial_first),"original Silk produces eight material pieces and the real attack or collector result");
    check(!mismatch && g_ram[0x1fb3]==lives,"Silk collector models and actual refill history match without a life change");
    if(material)check(!memcmp(previous.shots,(uint8_t[9][64]){{0}},sizeof(previous.shots)) && !g_ram[0x1f2b],"native Silk refill comparison ends with no remaining pieces or pending refill");
    if(lane==1)single_final[caster]=previous;
    if(!stock) {
      CoopSilkSample other=coop_silk_sample(caster^1,false);
      if(dual) {
        check(other_peak==8 && (material || held_after_release),"both real Silk collectors coexist and either first release preserves the counterpart's native future");
        if(material)check(!memcmp(other.shots,(uint8_t[9][64]){{0}},sizeof(other.shots)),"both simultaneous native Silk refill waves actually finish");
        const CoopSilkSample *final=single_final+caster,*other_final=single_final+(caster^1);
        if(material==6) {
          unsigned live0=0,live1=0;for(unsigned slot=0;slot<9;++slot){live0+=previous.shots[slot][0]!=0;live1+=other.shots[slot][0]!=0;}
          printf("Silk dual refill state: caster=%u active=%u/%u lock=%u current=%u\n",caster,live0,live1,g_ram[0x1f2b],coop_context.current);
          for(unsigned w=0;w<X2_COOP_ENERGY_BYTES;w+=2)printf("Silk dual refill meter: caster=%u meter=%u initial=%04x/%04x actual=%04x/%04x reference=%04x/%04x\n",caster,w/2,coop_word(caster_start+w),coop_word(other_energy+w),coop_word(previous.energy+w),coop_word(other.energy+w),coop_word(final->energy+w),coop_word(other_final->energy+w));
        }
        check(previous.hp==final->hp && other.hp==other_final->hp &&
            !memcmp(previous.energy,final->energy,sizeof(previous.energy)) && !memcmp(other.energy,other_final->energy,sizeof(other.energy)),
            "simultaneous Silk attack/refill retains each caster's native final private resources");
      } else check(other.hp==5 && !memcmp(other_energy,other.energy,sizeof(other_energy)),"Silk collection preserves the noncollector HP and every private reserve");
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Silk original reference restores co-op");
  }
  check(RtlLoadSnapshotFromMemory(source,n),"Silk comparison restores untouched source");free(source);free(references);
}

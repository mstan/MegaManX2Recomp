/* WPN-013: actual held Silk and a normal uninitialized native drop.
 * Inventory, positions and the drop descriptor are prerequisites only. */
static void coop_silk_item_check(void) {
  enum { TICKS=256 };
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);
  check(source!=NULL,"Silk item comparison allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);
  check(n,"Silk source saves the actual grounded native world");
  uint8_t expected[TICKS][48],hp_expected[TICKS];unsigned updates_expected=0;
  for(unsigned caster=0;caster<2;++caster)for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(source,n),"Silk lane restores identical original ground and RNG");
    unsigned anchor=coop_context.anchor;
    check(X2CoopContextSelect(&coop_context,g_ram,caster),"Silk prerequisite projects its own native inventory");
    coop_charged_native_inventory(6);coop_charged_native_armor();
    check(X2CoopContextSelect(&coop_context,g_ram,anchor),"Silk setup restores original world ownership");
    coop_charged_native_select(6,caster,false);
    unsigned x=coop_word(coop_hurt_body(0)+5),y=coop_word(coop_hurt_body(0)+8);
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=coop_hurt_body(seat);coop_place(b,seat==caster?x:x-64,y);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[0x27]=(uint8_t)(128|(seat==caster?8:5));b[0x28]=128;
    }
    bool stock=!lane && coop_context.players[caster].character==X2_COOP_X;
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"Silk original control projects the same X owner");coop_context.anchor=(uint8_t)caster;
      check(X2CoopRuntimeDetach(),"Silk item control uses detached original gameplay");
    }
    unsigned shift=stock?0:caster*12;
    for(unsigned tick=0;tick<201;++tick)coop_charged_native_frame(SNES_PAD_Y<<shift,6);
    const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    x=coop_word(body+5);y=coop_word(body+8);
    unsigned drop=0x1518;while(drop<0x1818 && g_ram[drop])drop+=48;
    check(drop<0x1818,"Silk uses one free original drop slot");
    memset(g_ram+drop,0,48);g_ram[drop]=1;g_ram[drop+10]=2;g_ram[drop+11]=129;
    coop_place(g_ram+drop,x+64,y-12);
    unsigned hp=body[0x27]&127,lives=g_ram[0x1fb3],initial_dx=64,min_dx=64,collected=0,mismatch=0;
    uint8_t other_energy[X2_COOP_ENERGY_BYTES];
    if(!stock) {
      const uint8_t *e=(caster^1)==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster^1].energy;
      memcpy(other_energy,e,sizeof(other_energy));
    }
    for(unsigned tick=0;tick<TICKS;++tick) {
      unsigned input=SNES_PAD_Y<<shift;
      if(lane)input|=(tick<128?SNES_PAD_UP:SNES_PAD_DOWN)<<((caster^1)*12);
      coop_charged_native_frame(input,6);
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      unsigned dx=(unsigned)abs((int)coop_word(g_ram+drop+5)-(int)coop_word(body+5));
      if(g_ram[drop] && dx<min_dx)min_dx=dx;
      if(!g_ram[drop] && !collected)collected=tick+1;
      if(!lane){memcpy(expected[tick],g_ram+drop,48);hp_expected[tick]=(uint8_t)(body[0x27]&127);}
      else if(memcmp(expected[tick],g_ram+drop,48) || hp_expected[tick]!=(body[0x27]&127)) {
        if(!mismatch)printf("Silk item first mismatch: roster=%u caster=%u tick=%u item=%u/%u HP=%u/%u\n",coop_context.players[0].character,caster,tick,g_ram[drop],expected[tick][0],body[0x27]&127,hp_expected[tick]);
        ++mismatch;
      }
      if(tick==0 || tick==31 || tick==127 || tick==255)printf("Silk native item sample: roster=%u caster=%u original=%u tick=%u item=%u/%u xy=%u,%u body=%u,%u charge=%u/%u HP=%u\n",coop_context.players[0].character,caster,stock,tick,g_ram[drop],g_ram[drop+1],coop_word(g_ram+drop+5),coop_word(g_ram+drop+8),coop_word(body+5),coop_word(body+8),body[0x57],body[0x58],body[0x27]&127);
      if(lane && tick==16) {
        unsigned observed=coop_world_updates;coop_combat_replay("Silk attraction and native collector state retain actual rollback");coop_world_updates=observed;
      }
    }
    printf("Silk native item decision: roster=%u caster=%u original=%u lane=%u initial_dx=%u min_dx=%u collected=%u HP=%u/%u mismatch=%u lives=%u/%u\n",coop_context.players[0].character,caster,stock,lane,initial_dx,min_dx,collected,hp,body[0x27]&127,mismatch,lives,g_ram[0x1fb3]);
    check(min_dx<initial_dx-24 && collected && (body[0x27]&127)==hp+2,"original held Silk positively attracts and collects a nonoverlapping native health drop");
    check(!mismatch && g_ram[0x1fb3]==lives,"Silk pull and collector history match the original without a life change");
    if(!lane)updates_expected=collected;else check(collected==updates_expected,"Silk attraction is not advanced again for the other controller");
    if(!stock) {
      const uint8_t *other=coop_hurt_body(caster^1),*e=(caster^1)==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster^1].energy;
      check((other[0x27]&127)==5 && !memcmp(other_energy,e,sizeof(other_energy)),"Silk collection preserves the noncollector HP and every private reserve");
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Silk original reference restores co-op");
  }
  check(RtlLoadSnapshotFromMemory(source,n),"Silk comparison restores untouched source");free(source);
}

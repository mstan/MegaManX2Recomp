/* WPN-006: class10 owns a native BG1 HDMA field, not OBJ growth/flight.
 * Reuse the qualified Crystal charge source below; no new scene or emitter. */
/* Raster3C=B4 runs before the qualified181-frame shared hold releases.
 * 9EAE then loads F0;98D6..98EB's80/01 slow mask admits every other world.
 * Include its240 updates, next mode0C cleanup and four boundary slots. */
enum { COOP_CRYSTAL_FIELD_LIMIT=4+0xb4+2*(0xf0+1),COOP_CRYSTAL_FIELD_PIXELS=256*224 };
typedef struct CoopCrystalFieldSample {
  uint8_t shots[9][32],globals[30],tables[0x3c0];
  uint16_t colors[128];
  uint32_t pixels[COOP_CRYSTAL_FIELD_PIXELS];
} CoopCrystalFieldSample;
static const unsigned coop_crystal_field_fields[]={0,1,2,3,4,5,6,7,8,9,10,11,0x11,0x16,0x17,0x18,0x1a,0x1b,0x1c,0x1d,0x20,0x21,0x30,0x31,0x32,0x37,0x38,0x39,0x3a,0x3b,0x3c,0x3d};
static const unsigned coop_crystal_field_globals[]={0x8d1,0x8d2,0x8d3,0x8d4,0x8d5,0x8d6,0x8d7,
    0x952,0x953,0x954,0x955,0x956,0x957,0x958,0x959,0x95a,0x95b,
    0x1f25,0x1f26,0x1f27,0x1f28,0x1f29,0x1f2a,0x1f2b,0x1f32,0x1f33,0x1f44,0x1f45,0x1f4e,0x1f4f};
static void coop_crystal_field_picture(uint32_t *pixels);
static bool coop_crystal_field_observing,coop_crystal_field_stock;
static unsigned coop_crystal_field_owner,coop_crystal_field_r_reads,coop_crystal_field_r_tick;
static unsigned coop_crystal_field_cost[9];
static const uint8_t *coop_crystal_field_body(unsigned owner,bool stock) {
  return stock?g_ram+X2_COOP_BODY:coop_hurt_body(owner);
}
static unsigned coop_crystal_field_lock(unsigned owner,bool stock) {
  /* Runtime weapon_latch preserves the original global scene/capture gate
   * and ORs the selected player's private weapon-only INC/DEC counter at
   * native BEE8. Compare that effective native read, not the raw shared byte. */
  return g_ram[0x1f45]|(stock?0:coop_context.players[owner].weapon_lock);
}
static void coop_crystal_field_r_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_crystal_field_observing || cpu->D!=X2_COOP_BODY || (pc&65535)!=0x94c3)return;
  /* Core94C3 precedes this observer. Its first completion projects the
   * partner and redirects, skipping later hooks. Its final completion saves
   * that body and restores the primary with pass=0. Read the completed
   * owner's actual native/saved body, regardless of which one is projected.
   * This also avoids assuming the compiled94C1 interior is a hook gateway. */
  if(!coop_crystal_field_stock && (!X2CoopRuntimeActive() || X2CoopRuntimeController()->pass))return;
  const uint8_t *b=coop_crystal_field_body(coop_crystal_field_owner,coop_crystal_field_stock);
  unsigned lock=coop_crystal_field_lock(coop_crystal_field_owner,coop_crystal_field_stock);
  bool active=lock && !g_ram[0x1f2b] && !g_ram[0x1f4f];
  if(active && (coop_word(b+0x36)&0x10) && (coop_word(b+0x3a)&0x10)) {
    printf("Native Crystal completed R refusal: stock=%u owner=%u current=%u selected=%u held=%04x edge=%04x field=%u gates=%u/%u\n",
        coop_crystal_field_stock,coop_crystal_field_owner,coop_context.current,b[0x33],
        coop_word(b+0x36),coop_word(b+0x3a),lock,g_ram[0x1f2b],g_ram[0x1f4f]);
    check(b[0x33]==2,
        "actual native controller reads active R and retains Crystal through its field refusal");
    ++coop_crystal_field_r_reads;
  }
}
static const uint8_t *coop_crystal_field_slot(unsigned owner,bool stock,unsigned i) {
  return stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(owner,X2_COOP_SHOTS+i*64);
}
static unsigned coop_crystal_field_live(unsigned owner,bool stock,unsigned *mode) {
  unsigned count=0;
  for(unsigned i=0;i<9;++i) {
    const uint8_t *p=coop_crystal_field_slot(owner,stock,i);
    if(p[0] && p[10]==0x10){++count;if(mode)*mode=p[1];}
  }
  return count;
}
static void coop_crystal_field_sample(CoopCrystalFieldSample *out,unsigned owner,bool stock) {
  memset(out,0,sizeof(*out));
  for(unsigned i=0;i<9;++i) {
    const uint8_t *p=coop_crystal_field_slot(owner,stock,i);
    for(unsigned f=0;f<sizeof(coop_crystal_field_fields)/sizeof(coop_crystal_field_fields[0]);++f)out->shots[i][f]=p[coop_crystal_field_fields[f]];
  }
  for(unsigned i=0;i<sizeof(coop_crystal_field_globals)/sizeof(coop_crystal_field_globals[0]);++i) {
    unsigned address=coop_crystal_field_globals[i];
    out->globals[i]=address==0x1f45?coop_crystal_field_lock(owner,stock):g_ram[address];
  }
  memcpy(out->tables,g_ram+0x1c640,sizeof(out->tables));
  memcpy(out->colors,g_ppu->cgram,sizeof(out->colors));
  coop_crystal_field_picture(out->pixels);
}
static unsigned coop_crystal_field_difference(const CoopCrystalFieldSample *expected,const CoopCrystalFieldSample *actual,unsigned tick,unsigned reported) {
  unsigned count=0,first=0;
  if(!(reported&1))for(unsigned i=0;i<9*32;++i)if(expected->shots[i/32][i%32]!=actual->shots[i/32][i%32]){if(!count)first=i;++count;}
  if(count){reported|=1;printf("Native Crystal first mismatch: tick=%u category=shots differences=%u slot=%04x field=%02x expected=%02x actual=%02x\n",
      tick,count,X2_COOP_SHOTS+(first/32)*64,coop_crystal_field_fields[first%32],expected->shots[first/32][first%32],actual->shots[first/32][first%32]);}
  count=0;
  if(!(reported&2))for(unsigned i=0;i<sizeof(actual->globals);++i)if(expected->globals[i]!=actual->globals[i]){if(!count)first=i;++count;}
  if(count){reported|=2;printf("Native Crystal first mismatch: tick=%u category=globals differences=%u WRAM=%04x expected=%02x actual=%02x\n",
      tick,count,coop_crystal_field_globals[first],expected->globals[first],actual->globals[first]);}
  count=0;
  if(!(reported&4))for(unsigned i=0;i<sizeof(actual->tables);++i)if(expected->tables[i]!=actual->tables[i]){if(!count)first=i;++count;}
  if(count){reported|=4;printf("Native Crystal first mismatch: tick=%u category=HDMA differences=%u WRAM=%06x expected=%02x actual=%02x\n",
      tick,count,0x7fc640+first,expected->tables[first],actual->tables[first]);}
  count=0;
  if(!(reported&8))for(unsigned i=0;i<128;++i)if(expected->colors[i]!=actual->colors[i]){if(!count)first=i;++count;}
  if(count){reported|=8;printf("Native Crystal first mismatch: tick=%u category=palette differences=%u CGRAM=%u expected=%04x actual=%04x\n",
      tick,count,first,expected->colors[first],actual->colors[first]);}
  count=0;
  if(!(reported&16))for(unsigned i=0;i<COOP_CRYSTAL_FIELD_PIXELS;++i)if(expected->pixels[i]!=actual->pixels[i]){if(!count)first=i;++count;}
  if(count){reported|=16;printf("Native Crystal first mismatch: tick=%u category=BG1 differences=%u pixel=%u,%u expected=%08x actual=%08x\n",
      tick,count,first%256,first/256,(unsigned)expected->pixels[first],(unsigned)actual->pixels[first]);}
  return reported;
}
static void coop_crystal_field_lane(CoopCrystalFieldSample *reference,unsigned *reference_frames,unsigned owner,bool stock) {
  CoopCrystalFieldSample *actual=malloc(sizeof(*actual));uint32_t *quiet=malloc(COOP_CRYSTAL_FIELD_PIXELS*4);
  check(actual && quiet,"native Crystal field comparison allocates bounded raster samples");
  coop_crystal_field_picture(quiet);
  uint8_t hp[2];uint16_t energy[2][9];unsigned lives=g_ram[0x1fb3];
  for(unsigned seat=0;seat<2;++seat) {
    hp[seat]=coop_hurt_body(seat)[0x27]&127;
    const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    for(unsigned i=0;i<9;++i)energy[seat][i]=(uint16_t)(coop_word(e+i*2)&0x3fff);
  }
  coop_crystal_field_stock=stock;coop_crystal_field_owner=owner;coop_crystal_field_r_reads=0;coop_crystal_field_observing=true;
  if(stock)coop_crystal_field_r_tick=~0u;
  unsigned seen=0,active=0,raster=0,geometry=0,retired=0,mismatches=0,first_bad=~0u,frames=0,live_frames=0,non_attacking=0,difference_categories=0;
  bool active_replay=false;
  for(;frames<COOP_CRYSTAL_FIELD_LIMIT;++frames) {
    unsigned mode=0,live=coop_crystal_field_live(owner,stock,&mode);
    if(stock && coop_crystal_field_r_tick==~0u && live==1 && mode==4 && !g_ram[0x1f2b] && !g_ram[0x1f4f])coop_crystal_field_r_tick=frames;
    /* The first mode4 hardware frame can be a native slow-mask skip. Hold
     * the real button only until an actual controller completes its R read. */
    frame(frames>=coop_crystal_field_r_tick && !coop_crystal_field_r_reads?SNES_PAD_R<<((stock?0:owner)*12):0);
    live=coop_crystal_field_live(owner,stock,&mode);seen|=live!=0;active+=mode==2 && live==1;
    check(live<=1,"one charged Crystal cast occupies one finite native field controller");
    live_frames+=live;
    /* 9CEE initializes+30=6; the field never decrements it. The ordinary
     * enemy scanD7B6..D7B9 skips such a shot before any overlap/damage call. */
    for(unsigned i=0;i<9;++i){const uint8_t *p=coop_crystal_field_slot(owner,stock,i);if(p[0] && p[10]==0x10)non_attacking+=p[0x30]!=0;}
    coop_crystal_field_sample(actual,owner,stock);
    if(live==1 && mode==2 && g_ram[0x8d1]) {
      ++raster;geometry+=memcmp(quiet,actual->pixels,COOP_CRYSTAL_FIELD_PIXELS*4)!=0;
    }
    if(stock)reference[frames]=*actual;
    else {
      check(frames<*reference_frames,"co-op field remains within the actual original allocation lifetime");
      if(memcmp(actual,reference+frames,sizeof(*actual))) {
        if(first_bad==~0u)first_bad=frames;
        difference_categories=coop_crystal_field_difference(reference+frames,actual,frames,difference_categories);
        ++mismatches;
      }
      if(mode==2 && live==1 && !active_replay) {
        coop_combat_replay("active native Crystal raster field and both personal contexts survive rollback");active_replay=true;
      }
    }
    if(seen && !live){retired=frames+1;++frames;break;}
  }
  coop_crystal_field_observing=false;
  printf("Native charged Crystal field: roster=%u stock=%u owner=%u frames=%u active=%u raster=%u changed_BG1=%u R_tick=%u actual_R_reads=%u retired=%u mismatches=%u first=%u\n",
      coop_context.players[0].character,stock,owner,frames,active,raster,geometry,coop_crystal_field_r_tick,coop_crystal_field_r_reads,retired,mismatches,first_bad);
  unsigned final_mode=0,final_timer=0;
  for(unsigned i=0;i<9;++i){const uint8_t *p=coop_crystal_field_slot(owner,stock,i);if(p[0] && p[10]==0x10){final_mode=p[1];final_timer=p[0x3c];}}
  const uint8_t *final_body=coop_crystal_field_body(owner,stock);
  printf("Native Crystal final field state: roster=%u stock=%u mode=%02x counter3C=%02x slow=%02x/%02x selected=%u held=%04x edge=%04x\n",
      coop_context.players[0].character,stock,final_mode,final_timer,g_ram[0x1f32],g_ram[0x1f33],final_body[0x33],coop_word(final_body+0x36),coop_word(final_body+0x3a));
  check(seen && active && raster && geometry && retired && coop_crystal_field_r_reads,
      "actual original field supplies native raster geometry, a controller-read active R refusal and full natural retirement");
  check(live_frames && non_attacking==live_frames,"the native field retains its source-defined non-attacking scan filter throughout allocation");
  check(coop_crystal_field_body(owner,stock)[0x33]==2 && !g_ram[0x1f32] && !coop_crystal_field_lock(owner,stock) && !g_ram[0x1f2b] && !g_ram[0x1f4f],
      "real active R retains Crystal until its native controller and shared field flags retire");
  for(unsigned seat=0;seat<2;++seat) {
    check((coop_hurt_body(seat)[0x27]&127)==hp[seat],"native Crystal field preserves each player's HP");
    const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    for(unsigned i=0;i<9;++i) {
      unsigned now=coop_word(e+i*2)&0x3fff;
      if(seat!=owner)check(now==energy[seat][i],"charged Crystal cannot spend the counterpart's native inventory");
      else if(stock){check(energy[seat][i]>=now,"original Crystal reserve cannot grow while casting");coop_crystal_field_cost[i]=energy[seat][i]-now;}
      else check(energy[seat][i]>=now && energy[seat][i]-now==coop_crystal_field_cost[i],"charged Crystal retains the original nine-meter/fraction debit");
    }
  }
  check(g_ram[0x1fb3]==lives,"charged Crystal retains shared team lives");
  if(stock){check(coop_crystal_field_cost[0]>0,"actual original charged field spends its native Crystal reserve");*reference_frames=frames;}
  else {check(frames==*reference_frames && !mismatches && active_replay,"co-op field matches every original descriptor, HDMA table, BG palette and native BG1 picture through retirement");coop_combat_replay("naturally retired Crystal field and private resources survive rollback");}
  frame(0);unsigned switched=0;
  for(;switched<4 && coop_crystal_field_body(owner,stock)[0x33]==2;++switched)
    frame(SNES_PAD_R<<((stock?0:owner)*12));
  printf("Native Crystal retired R control: roster=%u stock=%u owner=%u input_frames=%u selected=%u\n",
      coop_context.players[0].character,stock,owner,switched,coop_crystal_field_body(owner,stock)[0x33]);
  check(coop_crystal_field_body(owner,stock)[0x33]==4,
      "actual R positively selects the next native weapon after full field retirement");
  bool preserved=g_ram[0x1fb3]==lives;
  for(unsigned seat=0;seat<2;++seat) {
    preserved&=(coop_hurt_body(seat)[0x27]&127)==hp[seat];
    const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    for(unsigned i=0;i<9;++i)preserved&=(coop_word(e+i*2)&0x3fff)==energy[seat][i]-(seat==owner?coop_crystal_field_cost[i]:0);
  }
  check(preserved && (stock || coop_hurt_body(owner^1)[0x33]==2),
      "post-retirement R preserves both private inventories, HP, lives and the counterpart's selection");
  free(actual);free(quiet);
}

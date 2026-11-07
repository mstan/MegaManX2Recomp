/* WPN-016: reuse the original body-capsule area's unmodified terrain.
 * No projectile, collision tile, destruction flag or retirement is supplied. */
enum { COOP_WHEEL_CELLS=8*12 };
static unsigned coop_wheel_hold_y;
static void coop_wheel_map(uint8_t out[COOP_WHEEL_CELLS]) {
  for(unsigned y=0;y<12;++y)for(unsigned x=0;x<8;++x)
    out[y*8+x]=(uint8_t)X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1536+x*16,1024+y*16);
}
static void coop_wheel_float(unsigned caster,bool stock) {
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    coop_place(b,seat==(stock?0:caster)?1568:1504,coop_wheel_hold_y);
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
  }
}
static void coop_wheel_terrain_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);
  check(source!=NULL,"Wheel terrain source allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"actual native body-room terrain saves");
  unsigned caster=coop_context.players[0].character==X2_COOP_X?0:1;
  uint8_t initial[COOP_WHEEL_CELLS],native_final[COOP_WHEEL_CELLS];unsigned native_cost=0;
  for(unsigned lane=0;lane<3;++lane) {
    bool stock=lane<2;check(RtlLoadSnapshotFromMemory(source,n),"Wheel terrain lanes restore unmodified native content");
    unsigned anchor=coop_context.anchor;
    check(X2CoopContextSelect(&coop_context,g_ram,caster),"Wheel setup projects X's own native inventory");
    coop_charged_native_inventory(8);
    if(stock) {coop_context.anchor=(uint8_t)caster;check(X2CoopRuntimeDetach(),"Wheel terrain control runs detached original X");}
    else {check(X2CoopContextSelect(&coop_context,g_ram,anchor),"Wheel setup restores actual world ownership");X2CoopRuntimeStateLoaded();}
    coop_charged_native_select(8,caster,stock);
    coop_wheel_hold_y=994;
    coop_wheel_float(caster,stock);coop_charged_native_frame(SNES_PAD_RIGHT<<((stock?0:caster)*12),8);
    coop_wheel_float(caster,stock);coop_charged_native_frame(0,8);
    unsigned settled=0;const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    for(;settled<120 && !(body[0x2b]&4);++settled) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(0,8);body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    }
    coop_wheel_hold_y=coop_word(body+8);
    printf("Native Wheel ground prerequisite: stock=%u roster=%u lane=%u settled=%u action=%02x/%02x ground=%02x xy=%u,%u foot_class=%02x\n",stock,coop_context.players[0].character,lane,settled,body[2],body[3],body[0x2b],coop_word(body+5),coop_wheel_hold_y,X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(body+5),coop_wheel_hold_y+17));
    check(settled<120 && (body[0x2b]&4) && coop_wheel_hold_y<1056,"original player genuinely lands above the target hidden-floor area before Wheel input");
    uint8_t start[COOP_WHEEL_CELLS],after[COOP_WHEEL_CELLS];coop_wheel_map(start);
    if(!lane) {
      memcpy(initial,start,sizeof(initial));
      for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && abs((int)coop_word(g_ram+d+5)-1600)<256 && coop_word(g_ram+d+8)>=800 && coop_word(g_ram+d+8)<1250)
        printf("Native Wheel area actor: slot=%04x class=%02x subtype=%02x modes=%u/%u xy=%u,%u HP=%u\n",d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram[d+0x27]&127);
      for(unsigned y=0;y<12;++y) {printf("Native Wheel source row: y=%u",1024+y*16);for(unsigned x=0;x<8;++x)printf(" %02x",start[y*8+x]);puts("");}
    } else check(!memcmp(initial,start,sizeof(initial)),"Wheel firing starts from the identical original collision cells");
    const uint8_t *energy=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
    unsigned before=coop_word(energy+6)&0x3fff,lives=g_ram[0x1fb3],active=0,retired=0,first=0,opened=0,changed=0;
    uint64_t classes=0;
    for(unsigned tick=0;tick<512;++tick) {
      coop_wheel_float(caster,stock);coop_charged_native_frame(lane && !tick?SNES_PAD_Y<<((stock?0:caster)*12):0,8);
      unsigned live=0;
      for(unsigned slot=0;slot<9;++slot) {
        const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+slot*64);
        if(p[0]) {++live;if(p[10]<64)classes|=1ull<<p[10];}
      }
      active+=live!=0;retired+=tick>=448 && !live;
      coop_wheel_map(after);unsigned differences=0,air=0;
      for(unsigned i=0;i<COOP_WHEEL_CELLS;++i) {differences+=after[i]!=start[i];air+=start[i] && start[i]!=255 && !after[i];}
      if(differences && !first) {first=tick+1;for(unsigned i=0;i<COOP_WHEEL_CELLS;++i)if(after[i]!=start[i])printf("Native Wheel first terrain change: stock=%u roster=%u lane=%u tick=%u xy=%u,%u class=%02x/%02x\n",stock,coop_context.players[0].character,lane,tick+1,1536+(i%8)*16,1024+(i/8)*16,start[i],after[i]);}
      if(air>opened)opened=air;if(differences>changed)changed=differences;
      if(!stock && (tick==32 || tick==256)) {unsigned world=coop_world_updates;coop_combat_replay("actual Wheel terrain interaction and owned projectile retain canonical rollback");coop_world_updates=world;}
    }
    unsigned remaining=coop_word(energy+6)&0x3fff;
    printf("Native Wheel terrain decision: stock=%u roster=%u caster=%u lane=%u active=%u classes=%016llx first=%u changed=%u opened=%u retired=%u reserve=%04x/%04x lives=%u/%u locks=%02x/%02x\n",stock,coop_context.players[0].character,caster,lane,active,(unsigned long long)classes,first,changed,opened,retired,before,remaining,g_ram[0x1fb3],lives,g_ram[0x1f24],g_ram[0x1f63]);
    if(!lane)check(!changed && !active,"neutral original control leaves the target terrain intact");
    else {
      check(active && (classes&(1ull<<10)),"actual native Fire emits the ordinary Spin Wheel without a supplied shot");
      check(opened && first && retired && before>remaining,"original Wheel genuinely opens the terrain and retires with real reserve debit");
      if(stock) {memcpy(native_final,after,sizeof(native_final));native_cost=before-remaining;}
      else check(!memcmp(native_final,after,sizeof(native_final)) && before-remaining==native_cost && g_ram[0x1fb3]==lives,"co-op Wheel retains original opened terrain, retirement, reserve and team lives");
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Wheel original reference restores co-op attachment");
  }
  check(RtlLoadSnapshotFromMemory(source,n),"Wheel terrain comparison restores the untouched original room");free(source);
}

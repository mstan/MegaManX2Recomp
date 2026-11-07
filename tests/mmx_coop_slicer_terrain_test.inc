/* WPN-019: reuse the native grounded host and nine-slot ownership model.
 * Actual Fire and authored terrain supply projectile allocation/reactions. */
static bool coop_slicer_observing;
static unsigned coop_slicer_queries,coop_slicer_solid;
static void coop_slicer_query(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(!coop_slicer_observing || cpu->D<X2_COOP_SHOTS || cpu->D>=X2_COOP_SHOTS+X2_COOP_SHOT_BYTES ||
      (cpu->D-X2_COOP_SHOTS)%64 || !g_ram[cpu->D] || (g_ram[cpu->D+10]!=9 && g_ram[cpu->D+10]!=10))return;
  ++coop_slicer_queries;
  if((cpu->A&63)!=0)++coop_slicer_solid;
}
static void coop_slicer_terrain_check(void) {
  enum { TICKS=256 };
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);
  check(source!=NULL,"Slicer terrain source allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);
  check(n && interp_bridge_add_pre_opcode_hook(0x08cb5f,coop_slicer_query),"Slicer observes the existing native terrain lookup");
  CoopMineSample expected[TICKS];
  for(unsigned caster=0;caster<2;++caster)for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(source,n),"Slicer lane restores identical original ground and world");
    unsigned anchor=coop_context.anchor;
    check(X2CoopContextSelect(&coop_context,g_ram,caster),"Slicer inventory prerequisite projects its actual owner");
    coop_charged_native_inventory(10);
    check(X2CoopContextSelect(&coop_context,g_ram,anchor),"Slicer preparation restores the world owner");
    coop_charged_native_select(10,caster,false);
    unsigned x=coop_word(coop_hurt_body(0)+5),y=coop_word(coop_hurt_body(0)+8);
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *body=coop_hurt_body(seat);coop_place(body,seat==caster?x:x-64,y);
      memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);body[0x28]=128;
    }
    bool stock=!lane && coop_context.players[caster].character==X2_COOP_X;
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"original Slicer projects the same X owner");coop_context.anchor=(uint8_t)caster;
      check(X2CoopRuntimeDetach(),"Slicer wall control runs detached original gameplay");X2CoopControllerSetRoutingEnabled(true);
    }
    unsigned shift=stock?0:caster*12;
    coop_charged_native_frame(SNES_PAD_RIGHT<<shift,10);coop_charged_native_frame(0,10);
    coop_slicer_queries=coop_slicer_solid=0;coop_slicer_observing=true;
    unsigned live=0,reflected=0,split=0,families=0,mismatch=0,replayed=0;
    CoopMineSample previous={0};
    for(unsigned tick=0;tick<TICKS;++tick) {
      unsigned input=tick?0:SNES_PAD_Y<<shift;
      if(lane && tick<64)input|=(tick<32?SNES_PAD_UP:SNES_PAD_DOWN)<<((caster^1)*12);
      coop_charged_native_frame(input,10);
      CoopMineSample actual=coop_mine_sample(caster,stock);
      const uint8_t *energy=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
      actual.energy=(uint16_t)(coop_word(energy+8)&0x3fff);live+=actual.mask!=0;
      unsigned count=0;
      for(unsigned slot=0;slot<9;++slot)if(actual.mask&(1u<<slot)) {
        ++count;unsigned kind=actual.shot[slot][10];if(kind<32)families|=1u<<kind;
        if((previous.mask&(1u<<slot)) && kind==previous.shot[slot][10])for(unsigned v=13;v<=15;v+=2) {
          int a=(int16_t)(actual.shot[slot][v]|(unsigned)actual.shot[slot][v+1]<<8);
          int b=(int16_t)(previous.shot[slot][v]|(unsigned)previous.shot[slot][v+1]<<8);
          reflected+=a && b && ((a<0)!=(b<0));
        }
      }
      split+=count>=2;
      if(!lane)expected[tick]=actual;
      else if(memcmp(&actual,&expected[tick],sizeof(actual))) {
        if(!mismatch)printf("Slicer terrain first mismatch: roster=%u caster=%u tick=%u mask=%03x/%03x energy=%04x/%04x\n",coop_context.players[0].character,caster,tick,actual.mask,expected[tick].mask,actual.energy,expected[tick].energy);
        ++mismatch;
      }
      previous=actual;
      if(lane && (tick==16 || tick==64)) {
        coop_slicer_observing=false;unsigned observed=coop_world_updates;
        coop_combat_replay("native Slicer wall response and child ownership retain actual rollback");coop_world_updates=observed;coop_slicer_observing=true;++replayed;
      }
    }
    coop_slicer_observing=false;
    printf("Native Slicer terrain decision: roster=%u caster=%u original=%u lane=%u live=%u families=%08x queries=%u solid=%u reflections=%u multiple=%u mismatch=%u replayed=%u\n",coop_context.players[0].character,caster,stock,lane,live,families,coop_slicer_queries,coop_slicer_solid,reflected,split,mismatch,replayed);
    check(live && coop_slicer_solid && reflected && split,"original Slicer workload reaches actual terrain response and multiple native blades");
    check(!mismatch,"Slicer terrain responses and child models retain their actual creator despite counterpart input");
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original Slicer control restores co-op");
  }
  check(RtlLoadSnapshotFromMemory(source,n),"Slicer terrain restores untouched source");free(source);
}

/* WPN-025: actual charged Speed Burner movement stays with its creator. */
typedef struct CoopBurnerSample {
  uint16_t energy,mask;
  uint8_t body[27],shot[9][20];
} CoopBurnerSample;
static unsigned coop_burner_owner_bad;
static CoopBurnerSample coop_burner_sample(unsigned seat,bool stock) {
  CoopBurnerSample s={0};
  static const unsigned body_fields[]={1,2,3,4,5,6,7,8,9,0x1a,0x1b,0x1c,0x1d,0x20,0x21,0x2b,0x33,0x55,0x57,0x58,0x59,0x5a,0x5b,0x69,0x6e,0x7d,0x7e};
  static const unsigned shot_fields[]={0,1,2,3,4,5,6,7,8,9,10,0x11,0x17,0x1a,0x1b,0x1c,0x1d,0x20,0x21,0x30};
  const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
  const uint8_t *energy=stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
  s.energy=(uint16_t)(coop_word(energy+14)&0x3fff);
  for(unsigned i=0;i<sizeof(body_fields)/sizeof(body_fields[0]);++i)s.body[i]=body[body_fields[i]];
  for(unsigned slot=0;slot<9;++slot) {
    const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+slot*64);
    if(!p[0])continue;s.mask|=(uint16_t)(1u<<slot);
    for(unsigned i=0;i<sizeof(shot_fields)/sizeof(shot_fields[0]);++i)s.shot[slot][i]=p[shot_fields[i]];
  }
  return s;
}
static void coop_burner_owner_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  CoopBurnerSample (*expected)[329]=calloc(2,sizeof(*expected));
  check(saved && expected,"charged Burner comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n,"charged Burner source saves its actual safe ground");
  for(unsigned facing=0;facing<2;++facing)for(unsigned lane=0;lane<5;++lane) {
    check(RtlLoadSnapshotFromMemory(saved,n),"charged Burner lane restores the same original ground");
    bool dual=lane==4;unsigned caster=dual?0:lane/2;
    bool stock=!dual && !(lane&1) && coop_context.players[caster].character==X2_COOP_X;
    unsigned anchor=coop_context.anchor;
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"charged Burner prerequisite projects its actual owner inventory");
      g_ram[X2_COOP_ENERGY+14]=0;g_ram[X2_COOP_ENERGY+15]=0xdc;
      g_ram[X2_COOP_BODY+0x33]=16;g_ram[X2_COOP_BODY+0x67]=g_snes->cart->rom[0x32f56+8];
      g_ram[X2_COOP_BODY+0x28]=128;
    }
    check(X2CoopContextSelect(&coop_context,g_ram,anchor),"charged Burner prerequisite restores world ownership");g_ram[0x1fd0]|=2;
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"original Burner reference projects its identical X owner");coop_context.anchor=(uint8_t)caster;
      check(X2CoopRuntimeDetach(),"charged Burner reference runs the original single-player controller");
    }
    unsigned direction=facing?SNES_PAD_LEFT:SNES_PAD_RIGHT;
    frame(stock?direction:direction|(direction<<12));frame(0);
    unsigned origin[2]={0},peak[2]={0},travel[2]={0},charged[2]={0},trails[2]={0},mismatch[2]={0},replayed=0;
    for(unsigned seat=0;seat<(stock?1u:2u);++seat)origin[seat]=coop_word((stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))+5);
    coop_item_probe_slot=~0u;coop_world_updates=0;
    for(unsigned tick=0;tick<329;++tick) {
      unsigned input=tick<201?(stock?SNES_PAD_Y:dual?SNES_PAD_Y|(SNES_PAD_Y<<12):SNES_PAD_Y<<(caster*12)):0;
      unsigned world=coop_world_updates;do {frame(input);}while(coop_world_updates==world);
      check(coop_world_updates==world+1,"charged Burner samples advance one actual native world update");
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)if(stock || dual || seat==caster) {
        unsigned owner=stock?caster:seat;CoopBurnerSample actual=coop_burner_sample(owner,stock);
        const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(owner);
        unsigned vx=(unsigned)abs((int16_t)coop_word(body+0x1a)),dx=(unsigned)abs((int)coop_word(body+5)-(int)origin[seat]);
        if(vx>peak[owner])peak[owner]=vx;if(dx>travel[owner])travel[owner]=dx;
        charged[owner]+=tick==200 && body[0x57]>=192;
        for(unsigned slot=0;slot<9;++slot)if((actual.mask&(1u<<slot)) && actual.shot[slot][10]==0x17)++trails[owner];
        bool reference=!dual && !(lane&1);
        if(reference)expected[owner][tick]=actual;
        else {
          const CoopBurnerSample *e=&expected[owner][tick];
          if(memcmp(&actual,e,sizeof(actual))) {
            if(!mismatch[owner]) {
              printf("Native Burner first mismatch: roster=%u facing=%u lane=%u owner=%u world=%u energy=%04x/%04x mask=%03x/%03x body_expected/actual:",coop_context.players[0].character,facing,lane,owner,tick+1,actual.energy,e->energy,actual.mask,e->mask);
              for(unsigned i=0;i<27;++i)printf(" %02x/%02x",e->body[i],actual.body[i]);puts("");
            }
            ++mismatch[owner];
          }
          if(!dual)expected[owner][tick]=actual; /* Quiet native owner controls the dual comparison. */
        }
      }
      if(!stock && (tick==200 || tick==208 || tick==224)) {
        unsigned observed=coop_world_updates;coop_combat_replay("actual charged Burner readiness, movement and trails survive rollback");coop_world_updates=observed;++replayed;
      }
    }
    for(unsigned owner=0;owner<2;++owner)if(dual || owner==caster) {
      printf("Native Burner owner decision: roster=%u facing=%u lane=%u owner=%u original=%u dual=%u charged=%u peak_speed=%04x travel=%u trail_samples=%u mismatch=%u replayed=%u\n",coop_context.players[0].character,facing,lane,owner,stock,dual,charged[owner],peak[owner],travel[owner],trails[owner],mismatch[owner],replayed);
      check(charged[owner] && peak[owner]>=0x400 && travel[owner]>24 && trails[owner],"real held Fire and release produce a charged native Burner dash and trail");
      if(mismatch[owner])coop_burner_owner_bad|=1u<<(coop_context.players[0].character*2+owner);
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original charged Burner reference restores co-op attachment");
  }
  coop_item_probe_slot=0;check(RtlLoadSnapshotFromMemory(saved,n),"charged Burner comparison restores untouched source");free(saved);free(expected);
}

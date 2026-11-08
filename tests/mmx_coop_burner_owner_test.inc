/* WPN-025: actual charged Speed Burner movement stays with its creator. */
typedef struct CoopBurnerSample {
  uint16_t energy,mask;
  uint8_t body[28],shot[9][20];
} CoopBurnerSample;
static unsigned coop_burner_owner_bad,coop_burner_wall_positive;
static CoopBurnerSample coop_burner_sample(unsigned seat,bool stock) {
  CoopBurnerSample s={0};
  static const unsigned body_fields[]={1,2,3,4,5,6,7,8,9,0x1a,0x1b,0x1c,0x1d,0x20,0x21,0x2b,0x33,0x55,0x57,0x58,0x59,0x5a,0x5b,0x69,0x6e,0x7d,0x7e,0x5e};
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
  size_t rs=X2CoopRuntimeStateSize();uint8_t *continuation=getenv("MMX2_BURNER_CONTINUATION_PROBE")?malloc(rs):NULL;
  check(!getenv("MMX2_BURNER_CONTINUATION_PROBE") || continuation,"actual native continuation observation allocates");
  CoopBurnerSample (*expected)[2][329]=calloc(2,sizeof(*expected));
  check(saved && expected,"charged Burner comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n,"charged Burner source saves its actual safe ground");
  for(unsigned facing=0;facing<2;++facing)for(unsigned lane=0;lane<12;++lane) {
    check(RtlLoadSnapshotFromMemory(saved,n),"charged Burner lane restores the same original ground");
    bool dual=lane>=8;unsigned caster=dual?0:(lane%4)/2,cancel_mask=dual?lane-8:lane>=4?1u<<caster:0;
    bool reference=!dual && !(lane&1),stock=reference && coop_context.players[caster].character==X2_COOP_X;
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
    unsigned direction=facing?SNES_PAD_LEFT:SNES_PAD_RIGHT,reverse=facing?SNES_PAD_RIGHT:SNES_PAD_LEFT;
    frame(stock?direction:direction|(direction<<12));frame(0);
    unsigned origin[2]={0},peak[2]={0},travel[2]={0},charged[2]={0},trails[2]={0},mismatch[2]={0};
    unsigned dash[2]={0},ended[2]={0},wall[2]={0},bound[2]={0},foreign=0,replayed=0;
    for(unsigned seat=0;seat<2;++seat)origin[seat]=coop_word((stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))+5);
    coop_item_probe_slot=~0u;coop_world_updates=0;
    for(unsigned tick=0;tick<329;++tick) {
      unsigned input=tick<201?(stock?SNES_PAD_Y:dual?SNES_PAD_Y|(SNES_PAD_Y<<12):SNES_PAD_Y<<(caster*12)):0;
      if(tick==209)input=stock?(cancel_mask?reverse:0):(cancel_mask&1?reverse:0)|(cancel_mask&2?reverse<<12:0);
      unsigned world=coop_world_updates;do {frame(input);if(!stock)coop_continuation_sample(continuation,rs,tick,lane);}while(coop_world_updates==world);
      check(coop_world_updates==world+1,"charged Burner samples advance one actual native world update");
      for(unsigned owner=0;owner<2;++owner)if(dual || owner==caster) {
        unsigned cancel=(cancel_mask>>owner)&1;CoopBurnerSample actual=coop_burner_sample(owner,stock);
        const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(owner);
        if(tick>=201) {
          unsigned vx=(unsigned)abs((int16_t)coop_word(body+0x1a)),dx=(unsigned)abs((int)coop_word(body+5)-(int)origin[owner]);
          if(vx>peak[owner])peak[owner]=vx;if(dx>travel[owner])travel[owner]=dx;
          bool active=body[2]==0x5c || body[2]==0x5e;
          if(active)++dash[owner];else if(dash[owner] && !ended[owner])ended[owner]=tick+1;
          wall[owner]+=((body[0x5e]|body[0x2b])&3)!=0;
          for(unsigned slot=0;slot<9;++slot)if((actual.mask&(1u<<slot)) && actual.shot[slot][10]==0x17)++trails[owner];
        }
        charged[owner]+=tick==200 && body[0x57]>=192;
        if(reference)expected[cancel][owner][tick]=actual;
        else {
          const CoopBurnerSample *e=&expected[cancel][owner][tick];
          /* Ordinary initial class0E fire is outside WPN-025. At full charge
           * readiness/reserve and every charged phase remain mandatory. The
           * qualified shared-screen world bound intentionally clears VX and
           * fractional X; original parity ends there, quiet-owner parity does not. */
          unsigned original_x=e->body[4]|(unsigned)e->body[5]<<8;
          bool constrained=!dual && coop_context.players[owner].character==X2_COOP_X && (original_x<=8 || coop_word(body+5)<=8);
          if(tick>=200 && constrained)++bound[owner];
          if(tick>=200 && !constrained && memcmp(&actual,e,sizeof(actual))) {
            if(!mismatch[owner]) {
              printf("Native Burner charged mismatch: roster=%u facing=%u lane=%u owner=%u cancel_mask=%u world=%u energy=%04x/%04x mask=%03x/%03x body_expected/actual:",coop_context.players[0].character,facing,lane,owner,cancel_mask,tick+1,actual.energy,e->energy,actual.mask,e->mask);
              for(unsigned i=0;i<28;++i)printf(" %02x/%02x",e->body[i],actual.body[i]);puts("");
            }
            ++mismatch[owner];
          }
          if(!dual)expected[cancel][owner][tick]=actual;
        }
      }
      if(!stock && !dual && tick>=201) {
        const uint8_t *other=coop_hurt_body(caster^1);foreign+=other[2]==0x5c || other[2]==0x5e;
        for(unsigned slot=0;slot<9;++slot) {const uint8_t *shot=coop_hurt_owned_shot(caster^1,X2_COOP_SHOTS+slot*64);foreign+=shot[0] && shot[10]==0x17;}
      }
      if(!stock && (tick==200 || tick==208 || tick==212)) {
        unsigned observed=coop_world_updates;coop_combat_replay("actual charged Burner readiness, personal cancellation and trails survive rollback");coop_world_updates=observed;++replayed;
      }
      if(getenv("MMX2_BURNER_FINITE_PROBE") && !facing && lane==8 && tick==32) {
        /* E103's five natural identities came from this same dual-held Fire
         * lane at25..34, before release. Require real objects in both native
         * owned loops; an empty pass or an arbitrary wait is insufficient. */
        for(unsigned owner=0;owner<2;++owner) {
          const uint8_t *body=coop_hurt_body(owner);unsigned auxiliaries=0,shots=0;
          for(unsigned d=0xb48;d<0xcc8;d+=32) {
            const uint8_t *p=owner==coop_context.current?g_ram+d:coop_context.players[owner].auxiliaries+d-X2_COOP_AUX;
            auxiliaries+=p[0]!=0;
          }
          for(unsigned slot=0;slot<9;++slot) {const uint8_t *p=coop_hurt_owned_shot(owner,X2_COOP_SHOTS+slot*64);shots+=p[0] && p[10]==0x0e;}
          printf("Finite Burner real source: roster=%u owner=%u world=%u weapon=%u charge=%u/%u held=%02x auxiliaries=%u normal_flames=%u\n",
              coop_context.players[0].character,owner,tick+1,body[0x33],body[0x57],body[0x58],body[0x37],auxiliaries,shots);
          check(coop_context.players[owner].status==X2_COOP_ALIVE && body[0x33]==16 && body[0x57]>=20 &&
              (body[0x37]&64) && auxiliaries && shots,"E103 held Fire genuinely supplies both live owned auxiliary and normal Burner pools before finite cuts");
        }
        unsigned observed=coop_world_updates;coop_native_suspend_source_check(2);coop_world_updates=observed;
      }
    }
    for(unsigned owner=0;owner<2;++owner)if(dual || owner==caster) {
      unsigned cancel=(cancel_mask>>owner)&1;
      printf("Native Burner owner decision: roster=%u facing=%u lane=%u owner=%u original=%u dual=%u cancel_mask=%u charged=%u peak_speed=%04x travel=%u dash_samples=%u ended_world=%u wall_samples=%u trail_samples=%u mismatch=%u bound_samples=%u foreign=%u replayed=%u\n",coop_context.players[0].character,facing,lane,owner,stock,dual,cancel_mask,charged[owner],peak[owner],travel[owner],dash[owner],ended[owner],wall[owner],trails[owner],mismatch[owner],bound[owner],foreign,replayed);
      check(charged[owner] && peak[owner]>=0x400 && travel[owner]>24 && trails[owner] && dash[owner] && ended[owner],"real held Fire and release produce a native charged dash, trail and termination");
      if(cancel)check(ended[owner]<=214,"actual opposite-direction input terminates the original charged dash early");
      check(!foreign,"charged movement and trails never transfer to a quiet counterpart");
      if(wall[owner])coop_burner_wall_positive|=stock?1:2;
      if(mismatch[owner])coop_burner_owner_bad|=1u<<(coop_context.players[0].character*2+owner);
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original charged Burner reference restores co-op attachment");
  }
  if(continuation) {
    unsigned roster=coop_context.players[0].character;const unsigned *o=coop_continuation_observed[roster];
    printf("Native Burner continuation coverage: roster=%u distinct=%u controller=%u terrain=%u owned=%u contact=%u draw=%u solid=%u item=%u\n",roster,coop_continuation_distinct[roster],o[0],o[1],o[2],o[3],o[4],o[5],o[6]);
  }
  coop_item_probe_slot=0;check(RtlLoadSnapshotFromMemory(saved,n),"charged Burner comparison restores untouched source");free(saved);free(expected);free(continuation);
}

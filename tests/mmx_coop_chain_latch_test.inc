/* WPN-022: actual native wall contact must enter chain phase6 before
 * any owner/pull/release claim. Reuse the established stage1 wall/ground. */
typedef struct CoopChainSample {
  CoopBurnerSample motion;
  uint8_t latch[9][5];
} CoopChainSample;
static unsigned coop_chain_owner_bad;
static CoopChainSample coop_chain_sample(unsigned caster,bool stock) {
  CoopChainSample s={0};s.motion=coop_burner_sample(caster,stock);
  const uint8_t *energy=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
  s.motion.energy=(uint16_t)(coop_word(energy+10)&0x3fff);
  static const unsigned fields[]={0x2b,0x2d,0x37,0x38,0x3f};
  for(unsigned i=0;i<9;++i) {
    const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+i*64);
    if(p[0])for(unsigned k=0;k<5;++k)s.latch[i][k]=p[fields[k]];
  }
  return s;
}
static void coop_chain_latch_check(void) {
  enum { TICKS=160 };const size_t cap=2u*1024u*1024u;
  uint8_t *saved=malloc(cap),*ready=malloc(cap);CoopChainSample *expected=calloc(TICKS,sizeof(*expected));
  check(saved && ready && expected,"native Chain comparison reuses bounded snapshot/model storage");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"native Chain source saves initialized stage1 ground");
  for(unsigned charged=0;charged<2;++charged)for(unsigned caster=0;caster<2;++caster) {
    check(RtlLoadSnapshotFromMemory(saved,n),"Chain restores the same source ground");
    unsigned anchor=coop_context.anchor;
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"Chain prerequisite projects its native owner inventory");
      g_ram[X2_COOP_ENERGY+10]=0;g_ram[X2_COOP_ENERGY+11]=0xdc;
      g_ram[X2_COOP_BODY+0x33]=12;g_ram[X2_COOP_BODY+0x67]=g_snes->cart->rom[0x32f56+6];g_ram[X2_COOP_BODY+0x28]=128;
    }
    check(X2CoopContextSelect(&coop_context,g_ram,anchor),"Chain prerequisite restores world ownership");
    coop_charged_native_armor();coop_charged_native_inventory(12);
    coop_charged_native_frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12),12);coop_charged_native_frame(0,12);
    if(charged) {
      unsigned held=0;
      while(held<600 && !coop_charged_native_ready(coop_hurt_body(caster),12)) {
        coop_hurt_body(0)[0x28]=coop_hurt_body(1)[0x28]=128;
        coop_charged_native_frame(SNES_PAD_Y<<(caster*12),12);++held;
      }
      check(coop_charged_native_ready(coop_hurt_body(caster),12),"actual held Fire prepares charged Chain without supplied clocks");
    }
    /* The normal chain reaches64px beyond its muzzle; use clear ground
     * nearer the wall already reached by E102. Neither contact nor latch is set. */
    unsigned y=coop_word(coop_hurt_body(0)+8);
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=coop_hurt_body(seat);coop_place(b,seat==caster?144:128,y);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
    }
    check(X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,144,(int)y+16)>0,"Chain starts over original solid floor");
    size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"actual charged/normal Chain prerequisite saves");
    for(unsigned lane=0;lane<2;++lane) {
      check(RtlLoadSnapshotFromMemory(ready,rn),"Chain lanes restore identical player/world prerequisites");
      bool stock=!lane && coop_context.players[caster].character==X2_COOP_X;
      if(stock) {
        check(X2CoopContextSelect(&coop_context,g_ram,caster),"original Chain projects the same X owner");coop_context.anchor=(uint8_t)caster;
        check(X2CoopRuntimeDetach(),"Chain reference runs detached original single-player code");
      }
      unsigned origin=coop_word((stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster))+5),other_origin=stock?0:coop_word(coop_hurt_body(caster^1)+5);
      unsigned latch=0,first=~0u,pull=0,live=0,retired=0,mismatch=0,foreign=0,replayed=0,kind=charged?0x15:0x0c;
      for(unsigned tick=0;tick<TICKS;++tick) {
        unsigned input=!charged?SNES_PAD_Y<<(stock?0:caster*12):0;
        if(lane && tick<24)input|=SNES_PAD_LEFT<<((caster^1)*12);
        for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
        coop_charged_native_frame(input,12);CoopChainSample actual=coop_chain_sample(caster,stock);
        const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
        if(!lane && tick<6)for(unsigned slot=0;slot<9;++slot)if(actual.motion.mask&(1u<<slot)) {
          const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+slot*64);
          printf("Native Chain collision prerequisite: roster=%u caster=%u charged=%u tick=%u slot=%u class=%02x mode=%u/%u collision=%02x tile=%02x visible=%02x xy=%u,%u held=%02x\n",coop_context.players[0].character,caster,charged,tick,slot,p[10],p[1],p[2],p[0x2b],p[0x2d],p[0x0e],coop_word(p+5),coop_word(p+8),b[0x37]);
        }
        live+=actual.motion.mask!=0;retired+=tick>=120 && !actual.motion.mask;
        for(unsigned slot=0;slot<9;++slot)if((actual.motion.mask&(1u<<slot)) && actual.motion.shot[slot][10]==kind && actual.motion.shot[slot][2]==6) {
          ++latch;if(first==~0u)first=tick;pull+=coop_word(b+5)>origin;
        }
        if(!lane)expected[tick]=actual;
        else if(memcmp(&actual,&expected[tick],sizeof(actual))) {
          if(!mismatch)printf("Native Chain owner mismatch: roster=%u caster=%u charged=%u world=%u mask=%03x/%03x energy=%04x/%04x bodyXY=%u,%u expectedXY=%u,%u\n",coop_context.players[0].character,caster,charged,tick+1,actual.motion.mask,expected[tick].motion.mask,actual.motion.energy,expected[tick].motion.energy,coop_word(b+5),coop_word(b+8),expected[tick].motion.body[4]|(unsigned)expected[tick].motion.body[5]<<8,expected[tick].motion.body[7]|(unsigned)expected[tick].motion.body[8]<<8);
          ++mismatch;
        }
        if(!stock) {
          const uint8_t *other=coop_hurt_body(caster^1);
          foreign+=coop_word(other+5)>other_origin;
          for(unsigned slot=0;slot<9;++slot) {const uint8_t *p=coop_hurt_owned_shot(caster^1,X2_COOP_SHOTS+slot*64);foreign+=p[0] && (p[10]==0x0c || p[10]==0x15);}
          if(lane && latch && !replayed) {unsigned observed=coop_world_updates;coop_combat_replay("actual native latched Chain and creator pull survive rollback");coop_world_updates=observed;++replayed;}
        }
      }
      printf("Native Chain latch decision: roster=%u caster=%u charged=%u lane=%u original=%u live=%u latched=%u first=%u pull=%u retired=%u mismatch=%u foreign=%u replayed=%u ownerX=%u->%u\n",coop_context.players[0].character,caster,charged,lane,stock,live,latch,first,pull,retired,mismatch,foreign,replayed,origin,coop_word((stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster))+5));
      check(live && latch && pull && retired,"actual native Chain contacts the wall, pulls its creator and retires without supplied latch state");
      check(!foreign,"latched Chain neither pulls nor emits from the quiet/oppositely moving counterpart");
      if(mismatch)coop_chain_owner_bad|=1u<<(coop_context.players[0].character*4+caster*2+charged);
      if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original Chain control restores co-op attachment");
    }
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"Chain qualification restores untouched source gameplay");free(expected);free(ready);free(saved);
}

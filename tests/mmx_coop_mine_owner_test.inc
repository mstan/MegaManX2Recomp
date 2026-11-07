/* WPN-028: actual Mine steering, with no projectile placement during flight. */
typedef struct CoopMineSample {
  uint16_t mask,energy;
  uint8_t shot[9][22];
} CoopMineSample;
static CoopMineSample coop_mine_sample(unsigned seat,bool stock) {
  CoopMineSample s={0};
  static const unsigned fields[]={0,1,2,3,4,5,6,7,8,9,10,0x11,0x17,0x1a,0x1b,0x1c,0x1d,0x20,0x21,0x2c,0x2d,0x30};
  const uint8_t *energy=stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
  s.energy=(uint16_t)(coop_word(energy+12)&0x3fff);
  for(unsigned i=0;i<9;++i) {
    const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+i*64);
    if(!p[0])continue;s.mask|=(uint16_t)(1u<<i);
    for(unsigned k=0;k<sizeof(fields)/sizeof(fields[0]);++k)s.shot[i][k]=p[fields[k]];
  }
  return s;
}
static unsigned coop_mine_pad(unsigned seat,unsigned tick) {
  if(tick<8 || tick>=40)return 0;
  return ((tick<24)^seat)?SNES_PAD_UP:SNES_PAD_DOWN;
}
static unsigned coop_mine_owner_bad;
static void coop_mine_owner_check(const void *source,size_t n,unsigned enemy) {
  CoopMineSample expected[2][64];
  for(unsigned caster=0;caster<2;++caster)for(unsigned lane=0;lane<4;++lane) {
    check(RtlLoadSnapshotFromMemory(source,n),"Mine lane restores the same initialized original hostile");
    unsigned anchor=coop_context.anchor;
    unsigned safe_x=coop_word(coop_hurt_body(0)+5),safe_y=coop_word(coop_hurt_body(0)+8);
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"Mine prerequisite projects its owner's native inventory");
      g_ram[X2_COOP_ENERGY+12]=0;g_ram[X2_COOP_ENERGY+13]=0xdc;
      g_ram[X2_COOP_BODY+0x33]=14;g_ram[X2_COOP_BODY+0x67]=g_snes->cart->rom[0x32f56+7];
      g_ram[X2_COOP_BODY+0x69]&=191;g_ram[X2_COOP_BODY+0x28]=128;
      /* Reuse the already grounded primary position; the contact fixture's
       * secondary body overlaps the hostile and cannot be a flight control. */
      coop_place(g_ram+X2_COOP_BODY,safe_x,safe_y);
      memcpy(g_ram+X2_COOP_BODY+0x22,g_ram+X2_COOP_BODY+5,2);memcpy(g_ram+X2_COOP_BODY+0x24,g_ram+X2_COOP_BODY+8,2);
      memset(g_ram+X2_COOP_BODY+0x1a,0,4);
    }
    check(X2CoopContextSelect(&coop_context,g_ram,anchor),"Mine prerequisite restores world ownership");
    bool stock=(lane==0 || lane==3) && coop_context.players[caster].character==X2_COOP_X;
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"original Mine reference projects the identical X owner");
      coop_context.anchor=(uint8_t)caster;check(X2CoopRuntimeDetach(),"Mine control runs the original single-player controller");
    }
    coop_item_probe_slot=~0u;coop_world_updates=0;
    unsigned live=0,steered=0,classes=0,hit=0,initial=g_ram[enemy+0x27]&127,replayed=0,mismatch=0;
    for(unsigned tick=0;tick<64;++tick) {
      unsigned pad=(tick==0?SNES_PAD_Y:0)|(lane==3?0:coop_mine_pad(caster,tick));
      unsigned input=stock?pad:pad<<(caster*12);
      if(!stock && lane>=2)input|=coop_mine_pad(caster^1,tick)<<((caster^1)*12);
      unsigned world=coop_world_updates;
      do {frame(input);}while(coop_world_updates==world);
      check(coop_world_updates==world+1,"Mine samples advance one actual native world update");
      CoopMineSample s=coop_mine_sample(caster,stock);live+=s.mask!=0;
      for(unsigned i=0;i<9;++i)if(s.mask&(1u<<i)) {
        unsigned kind=s.shot[i][10];if(kind<32)classes|=1u<<kind;
        if(kind==13 && (s.shot[i][15] || s.shot[i][16]))++steered;
      }
      if(!lane)expected[caster][tick]=s;
      else if(lane<3 && (lane==2 || tick<32) && memcmp(&s,&expected[caster][tick],sizeof(s))) {
        if(!mismatch)printf("Mine owner mismatch: roster=%u caster=%u lane=%u world=%u mask=%03x/%03x energy=%04x/%04x\n",coop_context.players[0].character,caster,lane,tick+1,s.mask,expected[caster][tick].mask,s.energy,expected[caster][tick].energy);
        if(!mismatch) {
          printf("Mine first slot expected/actual:");for(unsigned k=0;k<22;++k)printf(" %02x/%02x",expected[caster][tick].shot[0][k],s.shot[0][k]);puts("");
          printf("Mine native view: roster=%u caster=%u lane=%u world=%u camera=%u,%u body=%u,%u\n",coop_context.players[0].character,caster,lane,tick+1,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(coop_hurt_body(caster)+5),coop_word(coop_hurt_body(caster)+8));
        }
        ++mismatch;
      }
      if(lane==1)expected[caster][tick]=s;
      if(lane==3 && tick==16) {
        check(s.mask && expected[caster][tick].mask && (s.shot[0][15]!=expected[caster][tick].shot[0][15] || s.shot[0][16]!=expected[caster][tick].shot[0][16]),"native owner direction positively changes an actually emitted Mine");
      }
      if(tick==8 || tick==16 || tick==32)printf("Mine native flight: roster=%u caster=%u lane=%u world=%u live=%03x mode=%u/%u xy=%u,%u velocity=%04x/%04x pad=%03x\n",coop_context.players[0].character,caster,lane,tick+1,s.mask,s.shot[0][1],s.shot[0][2],s.shot[0][5]|(unsigned)s.shot[0][6]<<8,s.shot[0][8]|(unsigned)s.shot[0][9]<<8,s.shot[0][13]|(unsigned)s.shot[0][14]<<8,s.shot[0][15]|(unsigned)s.shot[0][16]<<8,pad);
      hit+=g_ram[enemy] && (g_ram[enemy+0x27]&127)<initial;
      if(!stock && lane==2 && tick==16) {
        unsigned observed=coop_world_updates;coop_combat_replay("active steered Mine and opposing counterpart input survive actual rollback");coop_world_updates=observed;replayed=1;
      }
    }
    printf("Native Mine owner decision: roster=%u caster=%u lane=%u original=%u active=%u classes=%08x vertical_samples=%u mismatch=%u hostile_hit_samples=%u replayed=%u\n",coop_context.players[0].character,caster,lane,stock,live,classes,steered,mismatch,hit,replayed);
    check(live && (classes&(1u<<13)),"actual Fire emits the native class0D Mine without supplied projectile state");
    if(mismatch)coop_mine_owner_bad|=1u<<(coop_context.players[0].character*2+caster);
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original Mine reference restores co-op attachment");
  }
  coop_item_probe_slot=0;check(RtlLoadSnapshotFromMemory(source,n),"Mine comparison restores its untouched original source");
}

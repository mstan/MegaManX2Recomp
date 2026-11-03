/* Real native movement comparisons; included by the existing ROM host. */
static void coop_player_overlap_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"player overlap comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"player overlap comparison saves its native ground");
  unsigned previous_probe=coop_item_probe_slot;coop_item_probe_slot=X2_COOP_BODY;
  uint16_t solo[2][3][2][32][5]={{{{{0}}}}};
  unsigned origin=coop_word(g_ram+X2_COOP_BODY+5),y[2];
  for(unsigned seat=0;seat<2;++seat) {
    const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;y[seat]=coop_word(b+8);
  }
  for(unsigned actors=0;actors<2;++actors)for(unsigned motion=0;motion<3;++motion)for(unsigned facing=0;facing<2;++facing) {
    uint16_t reference[32][2][5]={{{0}}};uint8_t sampled[32]={0};unsigned travelled[2]={0},raised[2]={0},dashes[2]={0};
    for(unsigned overlap=0;overlap<2;++overlap) {
      check(RtlLoadSnapshotFromMemory(saved,n),"native overlap lane restores the identical original world");
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        coop_place(b,origin+(seat!=actors && !overlap?80:0),y[seat]);
        memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
      }
      unsigned base=coop_world_updates;
      for(unsigned tick=0;tick<96 && coop_world_updates-base<24;++tick) {
        unsigned direction=facing?SNES_PAD_LEFT:SNES_PAD_RIGHT;
        unsigned step=coop_world_updates-base,pad=direction;
        if(motion==1 && step<12)pad|=SNES_PAD_B;
        if(motion==2 && step<12)pad|=SNES_PAD_A;
        frame(pad<<(actors*12));
        step=coop_world_updates-base;check(step<32,"native overlap movement stays within its sample budget");
        for(unsigned seat=0;seat<2;++seat) {
          if(seat!=actors)continue;
          const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
          uint16_t sample[]={(uint16_t)coop_word(b+5),coop_word(b+8),coop_word(b+0x1a),coop_word(b+0x1c),coop_word(b+2)};
          if(!overlap) {memcpy(reference[step][seat],sample,sizeof(sample));memcpy(solo[actors][motion][facing][step],sample,sizeof(sample));}
          else check(sampled[step] && !memcmp(reference[step][seat],sample,sizeof(sample)),
              "overlapping teammate cannot change native player motion, velocity or action");
          unsigned distance=(unsigned)abs((int)sample[0]-(int)origin);if(distance>travelled[seat])travelled[seat]=distance;
          if(sample[1]<y[seat]) {unsigned height=y[seat]-sample[1];if(height>raised[seat])raised[seat]=height;}
          dashes[seat]+=(b[0x2b]&4) && abs((int16_t)coop_word(b+0x1a))>=0x300;
          check(coop_context.players[seat].status==X2_COOP_ALIVE,"native overlap movement retains its living players");
        }
        sampled[step]=1;
      }
      check(coop_world_updates-base==24,"native overlap input actually advances twenty-four world updates");
      if(overlap)coop_combat_replay("actual overlapping native movement survives rollback");
    }
    for(unsigned seat=0;seat<2;++seat)if(seat==actors) {
      printf("native player overlap: roster=%u actors=%u motion=%u facing=%u seat=%u distance=%u rise=%u dash_updates=%u\n",
          coop_context.players[0].character,actors,motion,facing,seat,travelled[seat],raised[seat],dashes[seat]);
      check(travelled[seat]>8 && (motion!=1 || raised[seat]>16) && (motion!=2 || dashes[seat]),
          "native overlap comparison actually exercises walking, jumping and dashing in either direction");
    }
  }
  for(unsigned motion=0;motion<3;++motion)for(unsigned pair=0;pair<3;++pair) {
    check(RtlLoadSnapshotFromMemory(saved,n),"simultaneous native overlap restores its original world");
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      coop_place(b,origin,y[seat]);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
      memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
    }
    unsigned base=coop_world_updates;
    for(unsigned tick=0;tick<96 && coop_world_updates-base<24;++tick) {
      unsigned step=coop_world_updates-base,pads=0;
      for(unsigned seat=0;seat<2;++seat) {
        unsigned facing=pair==2 || (pair==1 && !seat),pad=facing?SNES_PAD_LEFT:SNES_PAD_RIGHT;
        if(motion==1 && step<12)pad|=SNES_PAD_B;
        if(motion==2 && step<12)pad|=SNES_PAD_A;
        pads|=pad<<(seat*12);
      }
      frame(pads);step=coop_world_updates-base;check(step<32,"simultaneous native overlap stays in its original sample budget");
      for(unsigned seat=0;seat<2;++seat) {
        unsigned facing=pair==2 || (pair==1 && !seat);
        const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        uint16_t sample[]={(uint16_t)coop_word(b+5),coop_word(b+8),coop_word(b+0x1a),coop_word(b+0x1c),coop_word(b+2)};
        check(!memcmp(solo[seat][motion][facing][step],sample,sizeof(sample)),
            "both overlapping controllers retain each player's independently measured native trajectory");
      }
    }
    check(coop_world_updates-base==24,"both overlapping controllers actually advance twenty-four native world updates");
    printf("native simultaneous player overlap: roster=%u motion=%u facings=%u steps=24\n",coop_context.players[0].character,motion,pair);
    coop_combat_replay("simultaneous overlapping controllers retain actual rollback");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native player overlap restores its original ground");coop_item_probe_slot=previous_probe;free(saved);
}

/* LIF-008: the actual native P2 Chaser pilot retains ownership while P1
 * withdraws/returns. Inputs and a read-only landing query prepare the case. */
static unsigned coop_chaser_rejoin_fail,coop_chaser_rejoin_x,coop_chaser_rejoin_y;
static void coop_chaser_rejoin_frame(unsigned input) {
  /* A single known native floor is enough for an ownership/return check.
   * Only existing vehicle XY is held; physics, pilot and return results run. */
  coop_place(g_ram+0xcc8,coop_chaser_rejoin_x,coop_chaser_rejoin_y);
  for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x28]=128;
  frame(input);
}
static void coop_chaser_rejoin_check(unsigned seat,const void *mounted,size_t n) {
  if(seat!=1)return;
  check(RtlLoadSnapshotFromMemory(mounted,n),"P1 rejoin restores the genuinely boarded P2 Chaser");
  unsigned lives=g_ram[0x1fb3],held=0,landing_steps=0,beam=0;
  coop_chaser_rejoin_x=coop_word(g_ram+0xccd);coop_chaser_rejoin_y=coop_word(g_ram+0xcd0);
  uint16_t witness_x=0,witness_y=0;
  check(X2CoopFindLandingNear(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[0].character,
      coop_chaser_rejoin_x,coop_chaser_rejoin_y,&witness_x,&witness_y),"unshifted native Chaser floor has a cleared standing candidate");
  uint8_t *p1=coop_hurt_body(0);coop_place(p1,witness_x,witness_y);memcpy(p1+0x22,p1+5,2);memcpy(p1+0x24,p1+8,2);memset(p1+0x1a,0,4);
  for(unsigned tick=0;tick<20;++tick)coop_chaser_rejoin_frame(SNES_PAD_LEFT<<12);
  p1=coop_hurt_body(0);
  check(coop_context.players[0].status==X2_COOP_ALIVE && (p1[0x2b]&4) && p1[2]!=0x2c &&
      coop_context.anchor==1 && coop_hurt_body(1)[2]==0x2c,"living P1 really stands on that native floor beside the P2 pilot");
  printf("Native Chaser floor witness: roster=%u query=%u,%u actual=%u,%u ground=%02x pilot=%u,%u\n",
      coop_context.players[0].character,witness_x,witness_y,coop_word(p1+5),coop_word(p1+8),p1[0x2b],coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0));
  for(;held<180 && coop_context.players[0].status==X2_COOP_ALIVE;++held) {
    coop_chaser_rejoin_frame(SNES_PAD_SELECT|(SNES_PAD_LEFT<<12));
  }
  check(coop_context.players[0].status==X2_COOP_ABSENT && coop_context.anchor==1,
      "P1 really withdraws while P2 keeps its native Chaser saddle");
  for(unsigned tick=0;tick<120 && coop_context.players[0].transport.phase;++tick)coop_chaser_rejoin_frame(SNES_PAD_LEFT<<12);
  uint16_t x=0,y=0;
  bool shifted=X2CoopFindLandingNear(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
      coop_context.players[0].character,coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0)+32,&x,&y);
  bool native_floor=X2CoopFindLandingNear(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
      coop_context.players[0].character,coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),&witness_x,&witness_y);
  if(!shifted && native_floor) {
    coop_chaser_rejoin_frame(SNES_PAD_LEFT<<12);unsigned blocked=0;
    for(unsigned tick=0;tick<120;++tick) {
      coop_chaser_rejoin_frame(SNES_PAD_SELECT|(SNES_PAD_LEFT<<12));blocked+=coop_context.players[0].status==X2_COOP_ABSENT;
      if(coop_context.anchor!=1 || coop_hurt_body(1)[2]!=0x2c || !(g_ram[0xcd8]&64) || g_ram[0x1fb3]!=lives)
        check(false,"failed P1 return requests retain the actual native P2 Chaser pilot");
    }
    printf("Native Chaser return decision: roster=%u shifted=%u native_floor=%u actual_requests=%u absent=%u source=%u,%u clear_ground=%u,%u owner=%u lives=%u/%u\n",
        coop_context.players[0].character,shifted,native_floor,120u,blocked,coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),witness_x,witness_y,coop_context.anchor,g_ram[0x1fb3],lives);
    if(blocked==120)coop_chaser_rejoin_fail|=1u<<coop_context.players[0].character;
    coop_combat_replay("actual blocked P1 Chaser return preserves native state through rollback");
    check(RtlLoadSnapshotFromMemory(mounted,n),"blocked Chaser return restores its real mounted source");return;
  }
  check(shifted,"native Chaser source provides the exact runtime return prerequisite");
  coop_chaser_rejoin_frame(SNES_PAD_LEFT<<12);coop_chaser_rejoin_frame(SNES_PAD_SELECT|(SNES_PAD_LEFT<<12));
  check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[0].transport.phase==4,
      "actual P1 Select starts the native safe arrival without assigning an enrollment result");
  coop_combat_replay("P1 arrival beside the native P2 Chaser pilot survives actual rollback");
  for(;beam<180 && coop_context.players[0].transport.phase;++beam) {
    coop_chaser_rejoin_frame(SNES_PAD_LEFT<<12);
    if(coop_context.anchor!=1 || coop_hurt_body(1)[2]!=0x2c || !(g_ram[0xcd8]&64) || g_ram[0x1fb3]!=lives)
      check(false,"P1 return cannot steal P2's native pilot or world projection");
  }
  check(beam<180 && coop_context.players[0].status==X2_COOP_ALIVE && coop_hurt_body(0)[0xe],
      "P1 completes its actual visible return beside the living pilot");
  const size_t cap=2u*1024u*1024u;uint8_t *joined=malloc(cap);unsigned reference[16][3];
  check(joined!=NULL,"joined Chaser control comparison allocates");size_t jn=RtlSaveSnapshotToMemory(joined,cap);
  check(jn,"joined Chaser control source saves");unsigned pilot_x=0;
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(joined,jn),"joined Chaser input lane restores the same native machine");
    for(unsigned tick=0;tick<16;++tick) {
      unsigned input=lane==2?SNES_PAD_RIGHT<<12:(SNES_PAD_LEFT<<12)|(lane?SNES_PAD_RIGHT:0);
      coop_hurt_body(0)[0x28]=coop_hurt_body(1)[0x28]=128;frame(input);
      unsigned sample[3]={coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),coop_word(g_ram+0xce2)};
      if(!lane)memcpy(reference[tick],sample,sizeof(sample));
      if(lane==1 && memcmp(reference[tick],sample,sizeof(sample)))check(false,"returning P1 input cannot drive the native P2 Chaser");
      if(coop_context.anchor!=1 || coop_hurt_body(1)[2]!=0x2c || !(g_ram[0xcd8]&64))check(false,"native P2 pilot stays assigned after P1 returns");
      pilot_x=sample[0];
    }
  }
  check(pilot_x>reference[15][0]+8,"P2 still drives its actual Chaser after P1's completed return");
  coop_combat_replay("rejoined P1 and P2-owned Chaser controls retain actual rollback");
  printf("Native P1 Chaser return: roster=%u withdrawal=%u landing_steps=%u ground=%u,%u beam=%u owner=%u braked_x=%u pilot_x=%u lives=%u/%u\n",
      coop_context.players[0].character,held,landing_steps,x,y,beam,coop_context.anchor,reference[15][0],pilot_x,g_ram[0x1fb3],lives);
  check(RtlLoadSnapshotFromMemory(mounted,n),"P1 Chaser return restores its untouched native source");free(joined);
}

/* LIF-005: actual simultaneous Select requests, offscreen returns, and
 * genuine contact death. Only positions, damage protection and fatal HP
 * prerequisites are assisted; no roster/death/transport outcome is assigned. */
static unsigned coop_guard_living(void) {
  unsigned alive=0;for(unsigned seat=0;seat<2;++seat)
    alive+=coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase &&
        coop_hurt_body(seat)[1]==2 && coop_hurt_body(seat)[0x0e] && (coop_hurt_body(seat)[0x27]&127)!=0;
  return alive;
}
static void coop_lifecycle_guard_check(const void *ready,size_t n,unsigned enemy) {
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,n),"Select guard restores both actual living seats");
    unsigned lives=g_ram[0x1fb3],offscreen=0,departed=0;
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *body=coop_hurt_body(seat);unsigned x=lane?(seat==lane-1?96:400):128+seat*7;
      coop_place(body,x,943);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);body[0x28]=128;
    }
    if(!lane)for(unsigned i=0;i<32;++i)frame(0);
    for(unsigned tick=0;tick<240;++tick) {
      int left=(int)coop_word(g_ram+0x1e5d)-g_ws_extra,right=(int)coop_word(g_ram+0x1e5d)+256+g_ws_extra;
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *body=coop_hurt_body(seat);body[0x28]=128;
        int x=(int)coop_word(body+5);offscreen+=coop_context.players[seat].status==X2_COOP_ALIVE && (x+16<left || x-16>=right);
      }
      frame(SNES_PAD_SELECT|(SNES_PAD_SELECT<<12));
      if(!coop_guard_living() || g_ram[0x1fb3]!=lives)check(false,"simultaneous Select cannot remove the last living playable actor or spend a team life");
      departed+=coop_context.players[0].status==X2_COOP_ABSENT || coop_context.players[1].status==X2_COOP_ABSENT;
      if(tick==120)coop_combat_replay("simultaneous Select and negative return guards retain actual rollback");
    }
    if(!lane)check(coop_context.players[0].status==X2_COOP_ABSENT && coop_context.players[1].status==X2_COOP_ALIVE,
        "simultaneous eligible withdrawals resolve once and retain the other playable seat");
    else check(offscreen,"negative Select case includes an actual offscreen living body in the adaptive viewport");
    printf("Native Select guard: roster=%u lane=%u offscreen_samples=%u absent_samples=%u statuses=%u/%u owner=%u lives=%u/%u\n",
        coop_context.players[0].character,lane,offscreen,departed,coop_context.players[0].status,coop_context.players[1].status,coop_context.anchor,g_ram[0x1fb3],lives);
  }
  for(unsigned victim=0;victim<2;++victim) {
    check(RtlLoadSnapshotFromMemory(ready,n),"fallen Select guard restores its actual damaging enemy");
    unsigned survivor=victim^1,lives=g_ram[0x1fb3],ex=coop_word(g_ram+enemy+5),ey=coop_word(g_ram+enemy+8);
    uint8_t *body=coop_hurt_body(victim);body[0x27]=1;body[0x28]=0;coop_place(body,ex,ey);
    coop_place(coop_hurt_body(survivor),ex-80,ey);coop_hurt_body(survivor)[0x28]=128;
    unsigned waited=0;for(;waited<64 && coop_context.players[victim].status==X2_COOP_ALIVE;++waited)frame(0);
    check(coop_context.players[victim].status==X2_COOP_FALLEN && coop_context.players[survivor].status==X2_COOP_ALIVE,
        "real original enemy contact supplies a fallen teammate without a death/result assignment");
    unsigned dying=0,finished=0;
    for(unsigned tick=0;tick<180;++tick) {
      coop_hurt_body(survivor)[0x28]=128;body=coop_hurt_body(victim);
      dying+=body[2]==0x0c && body[0x0e]!=0;finished+=body[2]==0x0c && body[0x0e]==0;
      frame(SNES_PAD_SELECT|(SNES_PAD_SELECT<<12));
      if(coop_context.players[victim].status!=X2_COOP_FALLEN || coop_context.players[survivor].status!=X2_COOP_ALIVE ||
          coop_context.anchor!=survivor || !coop_guard_living() || g_ram[0x1fb3]!=lives)
        check(false,"fallen/dying Select cannot revive a victim or withdraw its sole survivor");
      if(tick==8 || tick==120)coop_combat_replay("native dying/fallen request guards preserve actual rollback");
    }
    printf("Native fallen Select guard: roster=%u victim=%u death_updates=%u dying_samples=%u finished_samples=%u owner=%u lives=%u/%u final_body=%02x/%02x/%u\n",
        coop_context.players[0].character,victim,waited,dying,finished,coop_context.anchor,g_ram[0x1fb3],lives,body[2],body[3],body[0x0e]);
    check(dying && finished,"request guards cover both the actual death presentation and its completed fallen state");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"Select guard restores its untouched original encounter");
}

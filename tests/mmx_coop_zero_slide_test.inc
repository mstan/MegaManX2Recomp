/* ZER-025/026: original room walls and actual held dash/turn inputs. */
static void coop_zero_slide_check(const void *ready,size_t n,unsigned boss) {
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1,failed=0;
  for(unsigned wall=0;wall<2;++wall)for(unsigned left=0;left<2;++left) {
    check(RtlLoadSnapshotFromMemory(ready,n),"slide case restores the original living boss room");
    for(unsigned tick=0;tick<180;++tick) {
      uint8_t *b=coop_hurt_body(zero);if((b[0x2b]&4) && !b[2])break;
      coop_hurt_charge_prepare_frame(boss,zero,0);
    }
    uint8_t *b=coop_hurt_body(zero);
    check((b[0x2b]&4) && !b[2],"slide starts from actual native ground and idle");
    unsigned camera=coop_word(g_ram+0x1e5d),y=coop_word(b+8),direction=left?SNES_PAD_LEFT:SNES_PAD_RIGHT;
    unsigned start=camera+(wall?(left?18:238):128);
    coop_place(b,start,y);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
    uint8_t *other=coop_hurt_body(zero^1);coop_place(other,camera+96,y);other[0x28]=128;b[0x28]=128;
    frame(direction<<(zero*12));frame(0);
    unsigned dash=0,stopped=0,prior_x=coop_word(coop_hurt_body(zero)+5),stable=0;
    for(unsigned tick=0;tick<24;++tick) {
      for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
      frame((direction|SNES_PAD_A)<<(zero*12));b=coop_hurt_body(zero);
      int vx=(int16_t)coop_word(b+0x1a);unsigned x=coop_word(b+5);
      dash+=abs(vx)>=0x300;
      stable=x==prior_x?stable+1:0;prior_x=x;
      if(!wall && dash)break;
      if(wall && dash && stable>=2 && !vx && (b[0x2b]&4)) {stopped=1;break;}
    }
    printf("Zero slide prerequisite: roster=%u seat=%u wall=%u left=%u dash_samples=%u stopped=%u xy=%u,%u action=%02x/%02x vx=%d face=%02x ground=%02x/%02x\n",
        coop_context.players[0].character,zero,wall,left,dash,stopped,coop_word(b+5),coop_word(b+8),b[2],b[3],
        (int16_t)coop_word(b+0x1a),b[0x69],b[0x2b],b[0x2c]);
    check(dash && (!wall || stopped),"real native dash reaches the required moving or wall-stopped state");
    if(wall) {
      /* Move the real stopped body to clear original floor, retaining its
       * action/timer/input. Do not supply a resumed velocity or pose. */
      coop_place(b,coop_word(b+5)+(left?32:-32),coop_word(b+8));
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
      unsigned before=coop_word(b+5);
      for(unsigned tick=0;tick<4;++tick)frame((direction|SNES_PAD_A)<<(zero*12));
      b=coop_hurt_body(zero);int vx=(int16_t)coop_word(b+0x1a),delta=(int)coop_word(b+5)-(int)before;
      bool resumed=(left?vx<=-0x300:vx>=0x300) && (left?delta<0:delta>0);
      printf("Zero wall slide resume: roster=%u left=%u delta=%d vx=%d action=%02x/%02x face=%02x accepted=%u\n",
          coop_context.players[0].character,left,delta,vx,b[2],b[3],b[0x69],resumed);
      if(!resumed)failed|=1;
    }
    unsigned before=coop_word(b+5),turn=left?SNES_PAD_RIGHT:SNES_PAD_LEFT;
    for(unsigned tick=0;tick<4;++tick)frame((turn|SNES_PAD_A)<<(zero*12));
    b=coop_hurt_body(zero);int vx=(int16_t)coop_word(b+0x1a),delta=(int)coop_word(b+5)-(int)before;
    bool turned=(left?vx>=0x300:vx<=-0x300) && (left?delta>0:delta<0) && !!(b[0x69]&64)==!left;
    printf("Zero actual slide turn: roster=%u wall=%u initially_left=%u delta=%d vx=%d face=%02x action=%02x/%02x accepted=%u\n",
        coop_context.players[0].character,wall,left,delta,vx,b[0x69],b[2],b[3],turned);
    if(!turned)failed|=2;
    coop_combat_replay("actual slide input, signed native speed and original Zero pose survive rollback");
  }
  printf("Zero slide decisions: roster=%u stopped_resume_failed=%u turnaround_failed=%u\n",
      coop_context.players[0].character,!!(failed&1),!!(failed&2));
  check(!failed,"actual Zero slide resume and turn satisfy the frozen X1 contracts");
  check(RtlLoadSnapshotFromMemory(ready,n),"slide evaluation restores the actual original encounter");
}

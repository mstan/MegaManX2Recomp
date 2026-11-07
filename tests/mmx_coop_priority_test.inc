/* VIS-016: real stage11 class59 priority transition, before its first OAM. */
static unsigned coop_priority_seen,coop_priority_draw,coop_priority_missing;
static unsigned coop_priority_ram[2],coop_priority_oam[2],coop_priority_actor,coop_priority_owner;
static void coop_priority_observe(CpuState *cpu,uint32_t pc) {
  if(!getenv("MMX2_STAGE_PRIORITY_PROBE"))return;
  if(pc==0x15f02e) {
    unsigned d=cpu->D,link=coop_word(g_ram+d+12);
    if(d<0xd18 || d>=0x10d8 || g_ram[d+10]!=0x59 || link<0xfa00 || coop_word(g_ram+link+3)!=0xfd28)return;
    ++coop_priority_seen;coop_priority_actor=d;coop_priority_owner=coop_context.current;
  } else if(pc==0x00d2aa && coop_priority_seen && !coop_priority_draw) {
    if(((coop_hurt_body(coop_priority_owner)[0x11]>>4)&3)!=3)return;
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *body=coop_hurt_body(seat);coop_priority_ram[seat]=body[0xa2];coop_priority_oam[seat]=(body[0x11]>>4)&3;
    }
    coop_priority_draw=1;
  }
}
static void coop_stage_priority_check(void) {
  check(g_ram[0x1fad]==11 && coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "authored priority check starts with both naturally enrolled stage11 players");
  unsigned entry=0;
  for(unsigned col=0;col<256;++col) {
    unsigned begin=coop_word(g_ram+0xf800+col*2),end=coop_word(g_ram+0xf802+col*2);
    if(begin<0xfa00 || end<begin || end>0xffff || (end-begin)%5)continue;
    for(unsigned p=begin;p+5<=end;p+=5)if(coop_word(g_ram+p+3)==0xfd28)entry=p;
  }
  check(entry && !g_ram[entry],"actual29:FD28 class59 record is still pending before its native frontier");
  coop_priority_seen=coop_priority_draw=coop_priority_actor=0;
  check(interp_bridge_add_pre_opcode_hook(0x15f02e,coop_priority_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00d2aa,coop_priority_observe),"native priority store and completed original OAM observation register");
  /* Reuse the original checkpoint2 view/limits as a location assist after
   * enrollment. No actor/live flag, priority, capture or script result is set. */
  const uint8_t *cp=g_snes->cart->rom+6u*32768u+((0xa4c5u+0x6e4u)&32767u);
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *body=coop_hurt_body(seat);check(body[0xa2]==0x20,"native stage11 initializes each actor at priority20");
    coop_place(body,coop_word(cp+4)-16-seat*32,coop_word(cp+6));memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);
    memset(body+0x1a,0,4);body[4]=body[7]=0;body[0x28]=128;
  }
  memcpy(g_ram+0x1e5d,cp+8,2);memcpy(g_ram+0x1e60,cp+10,2);
  for(unsigned i=0;i<4;++i)memcpy(g_ram+0x1e66+i*2,cp+16+i*2,2);
  unsigned elapsed=0;
  for(;elapsed<360 && !coop_priority_draw;++elapsed)frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
  printf("Native stage priority: roster=%u elapsed=%u writes=%u draw=%u actor=%04x RAM=%02x/%02x OAM=%u/%u seats=%u/%u current=%u anchor=%u\n",
      coop_context.players[0].character,elapsed,coop_priority_seen,coop_priority_draw,coop_priority_actor,coop_priority_ram[0],coop_priority_ram[1],
      coop_priority_oam[0],coop_priority_oam[1],coop_context.players[0].status,coop_context.players[1].status,coop_context.current,coop_context.anchor);
  check(coop_priority_seen && coop_priority_draw,"actual authored controller writes priority before the original completed OAM");
  check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,"both priority-test actors remain alive at the actual transition");
  if(coop_priority_ram[0]!=0x30 || coop_priority_ram[1]!=0x30 || coop_priority_oam[0]!=3 || coop_priority_oam[1]!=3)
    coop_priority_missing|=1u<<coop_context.players[0].character;
}

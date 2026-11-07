/* VIS-016: real stage11 class59 priority transition, before its first OAM. */
static unsigned coop_priority_seen,coop_priority_draw,coop_priority_missing;
static unsigned coop_priority_ram[2],coop_priority_oam[2],coop_priority_actor,coop_priority_owner,coop_priority_entry,coop_priority_oam_calls;
static void coop_priority_observe(CpuState *cpu,uint32_t pc) {
  if(!getenv("MMX2_STAGE_PRIORITY_PROBE"))return;
  (void)cpu;if((pc&0x7fffff)!=0x00d2aa)return;++coop_priority_oam_calls;
  /* The class59 initializer is compiled. Observe its native RAM write at
   * the existing original OAM boundary rather than adding a fake opcode
   * observation to an instruction that does not run in the interpreter. */
  if(!coop_priority_seen && g_ram[coop_priority_entry])for(unsigned d=0xd18;d<0x10d8;d+=64) {
    if(!g_ram[d] || g_ram[d+10]!=0x59)continue;
    for(unsigned seat=0;seat<2;++seat)if(coop_hurt_body(seat)[0xa2]==0x30) {
      coop_priority_seen=1;coop_priority_actor=d;coop_priority_owner=seat;
    }
  }
  if(coop_priority_seen && !coop_priority_draw) {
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
  coop_priority_seen=coop_priority_draw=coop_priority_actor=coop_priority_oam_calls=0;coop_priority_entry=entry;
  check(interp_bridge_add_pre_opcode_hook(0x00d2aa,coop_priority_observe),"completed original OAM observes the actual compiled priority transition");
  /* Reuse the original checkpoint2 view/limits as a location assist after
   * enrollment. No actor/live flag, priority, capture or script result is set. */
  const uint8_t *cp=g_snes->cart->rom+6u*32768u+((0xa4c5u+0x6e4u)&32767u);
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *body=coop_hurt_body(seat);check(body[0xa2]==0x20,"native stage11 initializes each actor at priority20");
    coop_place(body,coop_word(cp+4)+seat*32,coop_word(cp+6));memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);
    memset(body+0x1a,0,4);body[4]=body[7]=0;body[0x28]=128;
  }
  memcpy(g_ram+0x1e5d,cp+8,2);memcpy(g_ram+0x1e60,cp+10,2);
  for(unsigned i=0;i<4;++i)memcpy(g_ram+0x1e66+i*2,cp+16+i*2,2);
  unsigned elapsed=0;
  for(;elapsed<360 && !coop_priority_draw;++elapsed)frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
  printf("Native stage priority: roster=%u elapsed=%u transition=%u draw=%u actor=%04x RAM=%02x/%02x OAM=%u/%u seats=%u/%u current=%u anchor=%u\n",
      coop_context.players[0].character,elapsed,coop_priority_seen,coop_priority_draw,coop_priority_actor,coop_priority_ram[0],coop_priority_ram[1],
      coop_priority_oam[0],coop_priority_oam[1],coop_context.players[0].status,coop_context.players[1].status,coop_context.current,coop_context.anchor);
  printf("Native priority prerequisite: entry=%04x/%u OAM_calls=%u xy=%u,%u/%u,%u camera=%u,%u current_priority=%02x/%02x\n",entry,g_ram[entry],coop_priority_oam_calls,
      coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+5),coop_word(coop_hurt_body(1)+8),
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_hurt_body(0)[0xa2],coop_hurt_body(1)[0xa2]);
  check(coop_priority_seen && coop_priority_draw,"actual authored controller writes priority before the original completed OAM");
  check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,"both priority-test actors remain alive at the actual transition");
  if(coop_priority_ram[0]!=0x30 || coop_priority_ram[1]!=0x30 || coop_priority_oam[0]!=3 || coop_priority_oam[1]!=3)
    coop_priority_missing|=1u<<coop_context.players[0].character;
}

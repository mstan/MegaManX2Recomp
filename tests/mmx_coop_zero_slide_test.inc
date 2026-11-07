/* ZER-011/025/026: reuse the native Wire Sponge upper-room loader. */
static void coop_zero_slide_check(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);check(source!=NULL,"Zero constrained-slide source allocates");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"Zero constrained-slide source saves");
  uint8_t *table=g_snes->cart->rom+6u*32768u+(0xa4c5u&32767u);
  unsigned record=coop_word(table+coop_word(table+4));uint8_t *cp=table+record,original[31];memcpy(original,cp,31);
  unsigned x=2088,y=580,cx=2008;
  cp[4]=x;cp[5]=x>>8;cp[6]=y;cp[7]=y>>8;cp[8]=cx;cp[9]=cx>>8;
  cp[10]=cp[20]=0;cp[11]=cp[21]=2;cp[22]=0xf8;cp[23]=2;
  /* Pre-earned SubTank avoids an unrelated pickup/freeze; native terrain,
   * body action, clearance and input results are never supplied. */
  g_ram[0x1fd0]|=0x40;memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
  g_ram[0x1fad]=2;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"Zero constrained-slide uses the native checkpoint loader");
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned tick=0;for(;tick<3000;++tick){frame(0);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
  memcpy(cp,original,31);check(tick<3000,"Zero constrained-slide reaches its native room");
  for(tick=0;tick<120;++tick){for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;frame(0);}
  printf("Zero slide room: roster=%u seat=%u status=%u/%u xy=%u,%u/%u,%u camera=%u,%u\n",coop_context.players[0].character,zero,coop_context.players[0].status,coop_context.players[1].status,coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+5),coop_word(coop_hurt_body(1)+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
  for(int py=496;py<=672;py+=16){printf("Zero slide local terrain y=%d:",py);for(int px=1968;px<=2304;px+=16)printf(" %02x",X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,px,py));puts("");}
  const char *picture=getenv("MMX2_ZERO_SLIDE_PICTURE");if(picture){char path[1024];snprintf(path,sizeof(path),"%s.r%u.ppm",picture,coop_context.players[0].character);coop_vehicle_picture(path);}
  check(RtlLoadSnapshotFromMemory(source,n),"Zero constrained-slide restores original source");free(source);
}

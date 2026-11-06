/* Authored optional Hunter room: reuse the existing native checkpoint loader.
 * The first TCP attempts were rejected position/tether prerequisites. Do not
 * write a door, arena, encounter, victory or earned-part result here. */
static void coop_hunter_probe(void) {
  const size_t cap=2u*1024u*1024u;
  uint8_t *saved=malloc(cap),*ready=malloc(cap);
  check(saved && ready,"authored Hunter setup allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"Hunter source scene saves");
  uint8_t *table=g_snes->cart->rom+6u*32768u+(0xa4c5u&32767u);
  unsigned record=coop_word(table+coop_word(table+2));
  uint8_t *cp=table+record,original[31];memcpy(original,cp,sizeof(original));
  const unsigned offsets[]={4,6,8,10,12,14,16,18,20,22};
  const unsigned values[]={4776,1967,4608,1808,2304,904,4608,4608,1808,1808};
  for(unsigned i=0;i<10;++i) {cp[offsets[i]]=(uint8_t)values[i];cp[offsets[i]+1]=(uint8_t)(values[i]>>8);}
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
  g_ram[0x1fad]=1;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;
  g_ram[0x1fd6]=1;g_ram[0x1fd7]=g_ram[0x1fd8]=0;coop_checkpoint=0;
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"Hunter uses original native checkpoint loader");
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned elapsed=0;
  for(;elapsed<3000;++elapsed) {frame(0);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
  check(elapsed<3000,"Hunter positioned stage loader completes");
  for(unsigned tick=0;tick<120;++tick) {
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      b[0x27]=(uint8_t)(128|g_ram[0x1fd1]);b[0x28]=128;
    }
    frame(0);
  }
  memcpy(cp,original,sizeof(original));
  unsigned door=0;
  for(unsigned d=0x1518;d<0x1818;d+=48)
    if(g_ram[d] && g_ram[d+10]==7 && !g_ram[d+11] && coop_word(g_ram+d+5)==4856)door=d;
  printf("Hunter native prerequisite: roster=%u door=%04x owner=%u P1=%u,%u/%u P2=%u,%u/%u camera=%u,%u bounds=%u..%u/%u..%u parts=%02x/%02x/%02x\n",
      coop_context.players[0].character,door,coop_context.current,
      coop_word((coop_context.current==0?g_ram+X2_COOP_BODY:coop_context.players[0].body)+5),
      coop_word((coop_context.current==0?g_ram+X2_COOP_BODY:coop_context.players[0].body)+8),coop_context.players[0].status,
      coop_word((coop_context.current==1?g_ram+X2_COOP_BODY:coop_context.players[1].body)+5),
      coop_word((coop_context.current==1?g_ram+X2_COOP_BODY:coop_context.players[1].body)+8),coop_context.players[1].status,
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),
      coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c),g_ram[0x1fd6],g_ram[0x1fd7],g_ram[0x1fd8]);
  check(door && coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "original optional door loads with both actual living players");
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"actual pre-door Hunter scene saves");
  for(unsigned entrant=0;entrant<2;++entrant) {
    check(RtlLoadSnapshotFromMemory(ready,rn),"Hunter entry restores unearned actual room");
    unsigned boss=0;
    for(unsigned tick=0;tick<1200;++tick) {
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        b[0x27]=(uint8_t)(128|g_ram[0x1fd1]);b[0x28]=128;
      }
      unsigned input=(SNES_PAD_RIGHT|(tick>240 && tick%60<6?SNES_PAD_B:0))<<(entrant*12);
      frame(input);
      for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && (g_ram[d+0x27]&127)==32)boss=d;
      if(tick%120==0 || (boss && tick%30==0))
        printf("Hunter original entry: roster=%u entrant=%u tick=%u boss=%04x id=%02x state=%02x/%02x/%02x action=%02x player=%u,%u camera=%u,%u parts=%02x\n",
            coop_context.players[0].character,entrant,tick,boss,boss?g_ram[boss+10]:0,boss?g_ram[boss+1]:0,
            boss?g_ram[boss+2]:0,boss?g_ram[boss+3]:0,g_ram[0x9da],coop_word(g_ram+0x9dd),coop_word(g_ram+0x9e0),
            coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[0x1fd6]);
      if(tick%240==0)for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d])
        printf("Hunter native actor: slot=%04x id=%02x state=%02x/%02x/%02x hp=%02x xy=%u,%u\n",
            d,g_ram[d+10],g_ram[d+1],g_ram[d+2],g_ram[d+3],g_ram[d+0x27],coop_word(g_ram+d+5),coop_word(g_ram+d+8));
      if(boss && g_ram[0x9da]<0x1c)break;
    }
    check(boss && g_ram[0x9da]<0x1c,"actual optional room reaches its original live Hunter");
    check(!(g_ram[0x1fd6]&128),"room entry does not supply the Zero part");
    coop_combat_replay("native optional-room live Hunter survives actual rollback");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"Hunter entry restores source scene");free(saved);free(ready);
}

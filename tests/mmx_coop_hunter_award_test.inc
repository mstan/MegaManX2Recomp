/* STY-009: authored conditional Hunter stream, actual native defeat/award.
 * Only location availability, checkpoint position, protection and kill HP
 * are assists. No actor, encounter phase or acquired-part result is supplied. */
static void coop_hunter_award_frame(unsigned input,bool stock) {
  if(stock)g_ram[X2_COOP_BODY+0x28]=128;
  else for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x28]=128;
  frame(input);
}
static void coop_hunter_award_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*ready=malloc(cap);
  check(source && ready,"native Hunter award sources allocate");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native Hunter source saves");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  for(unsigned lane=0;lane<3;++lane) {
    bool stock=!lane;if(stock && x)continue;unsigned seat=stock?0:lane-1;
    check(RtlLoadSnapshotFromMemory(source,n),"Hunter award lane restores original source");
    check(X2Display_SetFixedAspect("native"),"Hunter award uses one native-width room");
    if(stock) {check(X2CoopContextSelect(&coop_context,g_ram,x),"Hunter reference selects native X");coop_context.anchor=(uint8_t)x;check(X2CoopRuntimeDetach(),"Hunter reference runs original single-player world");}
    /* Class36 ->00:FD68 ->04:B793 calls04:BE69, matching the low
     * nibble of1FD6..8 to this stage. Location1 selects original Violen;
     * the C0 acquired bits stay clear until04:BAA6 executes after defeat.
     * Actual stream29:D989 is type3/class36/sub0 at3968,560. */
    memset(g_ram+0x1f00,0,0x50);g_ram[0x1fd6]=1;g_ram[0x1fd7]=2;g_ram[0x1fd8]=3;
    g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=1;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
    check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"Hunter uses the original checkpoint loader");
    uint8_t *table=g_snes->cart->rom+6u*32768u+(0xa4c5u&32767u);
    unsigned record=coop_word(table+coop_word(table+2));uint8_t *cp=table+record,original[31];memcpy(original,cp,31);
    const unsigned offsets[]={4,6,8,10,12,14,16,18,20,22};
    const unsigned values[]={3888,559,3840,512,1920,256,3840,3840,512,512};
    for(unsigned i=0;i<10;++i){cp[offsets[i]]=(uint8_t)values[i];cp[offsets[i]+1]=(uint8_t)(values[i]>>8);}
    g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
    unsigned elapsed=0,boss=0;
    for(;elapsed<3000;++elapsed){coop_hunter_award_frame(0,stock);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
    memcpy(cp,original,31);check(elapsed<3000,"original loader acquires the authored conditional Hunter room");
    for(elapsed=0;elapsed<900;++elapsed) {
      coop_hunter_award_frame(elapsed%12==0?SNES_PAD_B|(stock?0:SNES_PAD_B<<12):0,stock);
      for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x36 && !g_ram[d+11] && (g_ram[d+0x27]&127)==32 && g_ram[d+1]==2)boss=d;
      if(boss && !g_ram[0x1f45] && !g_ram[0x1f63] && g_ram[X2_COOP_BODY+1]==2 && !g_ram[X2_COOP_BODY+2])break;
    }
    printf("Native Hunter prerequisite: stock=%u roster=%u seat=%u frame=%u actor=%04x class=%02x mode=%u/%u hp=%u parts=%02x/%02x/%02x player=%u,%u camera=%u,%u status=%u/%u\n",stock,coop_context.players[0].character,seat,elapsed,boss,g_ram[boss+10],g_ram[boss+1],g_ram[boss+2],g_ram[boss+0x27]&127,g_ram[0x1fd6],g_ram[0x1fd7],g_ram[0x1fd8],coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_context.players[0].status,coop_context.players[1].status);
    check(boss && elapsed<900 && (g_ram[0x1fd6]&0xdf)==1 && g_ram[0x1fd7]==2 && g_ram[0x1fd8]==3,"real full-HP Violen is playable before any native part award");
    unsigned link=coop_word(g_ram+boss+12),stream=link>=0xf800?coop_word(g_ram+link+3):0;
    printf("Native Hunter stream: flag=%04x record=29:%04x\n",link,stream);
    check(stream==0xd989,"actual native Hunter actor retains its authored conditional stream identity");
    if(!stock) {
      /* The intro leaves the owner on an offscreen upper ledge. Use the
       * existing native terrain resolver at the live Hunter, rather than
       * forcing a joined status or tuning arbitrary room coordinates. */
      uint16_t px,py;
      check(X2CoopFindLandingNear(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,X2_COOP_ZERO,
          coop_word(g_ram+boss+5),coop_word(g_ram+boss+8),&px,&py),"native Hunter has a clear full-height enrollment floor");
      printf("Native Hunter enrollment floor: from=%u,%u to=%u,%u boss=%u,%u\n",coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),px,py,coop_word(g_ram+boss+5),coop_word(g_ram+boss+8));
      uint8_t *body=g_ram+X2_COOP_BODY;coop_place(body,px,py);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);
      for(unsigned wait=0;wait<180 && coop_context.players[1].status!=X2_COOP_ALIVE;++wait)coop_hunter_award_frame(0,false);
      check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE &&
          g_ram[boss] && (g_ram[boss+0x27]&127)==32 && !(g_ram[0x1fd6]&0xc0),"both players naturally enroll before the actual native Hunter killing blow");
    }
    size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"actual live Hunter source saves");
    printf("Native Hunter live: control=%02x locks=%02x/%02x actor=%u/%u hp=%u\n",g_ram[0x9da],g_ram[0x1f45],g_ram[0x1f63],g_ram[boss+1],g_ram[boss+2],g_ram[boss+0x27]&127);
    g_ram[boss+0x27]=1;unsigned killed=0,lives=g_ram[0x1fb3],award_changes=0,old_part=g_ram[0x1fd6];
    for(elapsed=0;elapsed<1200 && !(g_ram[0x1fd6]&0xc0);++elapsed) {
      if(g_ram[boss] && g_ram[boss+10]==0x36 && (g_ram[boss+0x27]&127)) {
        unsigned bx=coop_word(g_ram+boss+5),by=coop_word(g_ram+boss+8);
        for(unsigned player=0;player<(stock?1u:2u);++player) {
          uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(player);
          unsigned px=bx-(player==seat?64:112),py=by+14;if(px<3864)px=3864;if(px>4048)px=4048;if(py<536)py=536;if(py>720)py=720;
          coop_place(b,px,py);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);b[0x27]=(uint8_t)((b[0x27]&128)|g_ram[0x1fd1]);
        }
      }
      unsigned hp=g_ram[boss+0x27]&127;
      unsigned pad=elapsed%12==0?SNES_PAD_RIGHT:elapsed%12==1?SNES_PAD_Y:0;
      coop_hunter_award_frame(pad<<(seat*12),stock);
      killed+=hp==1 && g_ram[boss] && g_ram[boss+10]==0x36 && !(g_ram[boss+0x27]&127);
      award_changes+=g_ram[0x1fd6]!=old_part;old_part=g_ram[0x1fd6];
    }
    printf("Native Hunter award: stock=%u roster=%u seat=%u elapsed=%u killed=%u parts=%02x/%02x/%02x changes=%u life=%u/%u actor=%u/%u/%u hp=%u player=%u/%u\n",stock,coop_context.players[0].character,seat,elapsed,killed,g_ram[0x1fd6],g_ram[0x1fd7],g_ram[0x1fd8],award_changes,g_ram[0x1fb3],lives,g_ram[boss],g_ram[boss+1],g_ram[boss+2],g_ram[boss+0x27]&127,g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2]);
    check(killed && elapsed<1200 && award_changes==1 && g_ram[0x1fd6]==0xc1 && g_ram[0x1fd7]==2 && g_ram[0x1fd8]==3 && g_ram[0x1fb3]==lives,"actual native projectile defeat awards only the shared Violen part once without spending a life");
    if(!stock)coop_combat_replay("actual acquired Hunter progress and both private owners survive rollback");
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Hunter reference restores co-op attachment");
  }
  check(X2Display_SetFixedAspect(NULL),"Hunter award restores the configured adaptive view");
  check(RtlLoadSnapshotFromMemory(source,n),"Hunter award restores the earlier scene and progression");free(source);free(ready);
}

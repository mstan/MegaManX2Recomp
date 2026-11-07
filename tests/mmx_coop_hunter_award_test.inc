/* STY-009..011: authored conditional Hunter stream, actual native defeat/award.
 * Only location availability, checkpoint position, protection and kill HP
 * are assists. No actor, encounter phase or acquired-part result is supplied. */
static void coop_hunter_award_frame(unsigned input,bool stock) {
  if(stock)g_ram[X2_COOP_BODY+0x28]=128;
  else for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x28]=128;
  frame(input);
}
static unsigned coop_hunter_parts_mask(void) {
  unsigned mask=0;for(unsigned i=0;i<3;++i)if(g_ram[0x1fd6+i]&128)mask|=1u<<i;return mask;
}
static unsigned coop_hunter_password_entry,coop_hunter_password_result;
static void coop_hunter_password_redirect(CpuState *cpu,uint32_t pc) {
  (void)cpu;
  if((pc&65535)==0x9bc8 && coop_hunter_password_result) {
    printf("Native password navigation prerequisite: result=%02x target=%s\n",g_ram[0x1f36],coop_hunter_password_entry?"input":"display");
    g_ram[0x1f36]|=128;coop_hunter_password_result=0;return;
  }
  if((pc&65535)==0xef41 && coop_hunter_password_entry) {
    coop_hunter_password_entry=0;
    /* Navigation assist only: both native modal routines have the same
     * PHP/PHD/RTS caller contract. Encode/validate/decode stay original. */
    interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xedcb);
  }
}
static void coop_hunter_password_pad(unsigned input) {
  frame(input);frame(input);frame(0);frame(0);
}
static void coop_hunter_password_check(bool stock,unsigned expected) {
  /* This is the original result/password boundary, not a victory check.
   * Earlier native victory/navigation is bypassed; no password/output or
   * restored part bit is supplied by the test. Native4/10/8 +1F36:80
   * is the completed-effect prerequisite before9BE1 calls EF41. */
  check(interp_bridge_add_pre_opcode_hook(0x009bc8,coop_hunter_password_redirect),"password navigation supplies its earlier result-effect prerequisite at the original wait");
  memset(g_ram+0x1e58,0,0x48);coop_hunter_password_result=1;
  g_ram[0xd0]=2;g_ram[0xd1]=4;g_ram[0xd2]=10;g_ram[0xd3]=8;
  unsigned elapsed=0;
  for(;elapsed<2400;++elapsed) {
    frame(!g_ram[0x1e58] && elapsed%12==0?SNES_PAD_B:0);
    if(g_ram[0x1e58] && g_ram[0x1e59]==4)break;
  }
  printf("Native part password display: stock=%u roster=%u elapsed=%u mode=%u/%u/%u modal=%u/%u mask=%u/%u\n",stock,coop_context.players[0].character,elapsed,g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x1e58],g_ram[0x1e59],coop_hunter_parts_mask(),expected);
  check(elapsed<2400 && coop_hunter_parts_mask()==expected,"original native password display encodes the acquired part inventory");
  uint8_t code[16];memcpy(code,g_ram+0xffcb,16);
  for(unsigned i=0;i<16;++i)check(code[i]<8,"native password digit has original keypad range");
  printf("Native part password code:");for(unsigned i=0;i<16;++i)printf("%u",code[i]);puts("");
  coop_hunter_password_pad(SNES_PAD_START);
  for(elapsed=0;elapsed<240 && (g_ram[0x1e58] || g_ram[0xd1] || g_ram[0xd2]);++elapsed)frame(0);
  check(elapsed<240 && !g_ram[0x1e58] && !g_ram[0xd1] && !g_ram[0xd2],"normal Start fully returns from the native password modal caller");
  frame(0);frame(0);
  /* Discard inventory and the game's cached password. The transcript must
   * be re-entered with native buttons, and the native decoder must supply
   * the restored parts. Original user saves/settings are isolated. */
  memset(g_ram+0x1fd6,0,3);memset(g_ram+0xffcb,0,16);memset(g_ram+0x1e58,0,0x48);
  coop_hunter_password_entry=1;
  check(interp_bridge_add_pre_opcode_hook(0x00ef41,coop_hunter_password_redirect),"password navigation uses the original input modal");
  coop_hunter_password_result=1;g_ram[0xd0]=2;g_ram[0xd1]=4;g_ram[0xd2]=10;g_ram[0xd3]=8;
  for(elapsed=0;elapsed<2400;++elapsed) {frame(0);if(!coop_hunter_password_entry && g_ram[0x1e58] && g_ram[0x1e59]==4)break;}
  printf("Native part password input: stock=%u roster=%u elapsed=%u modal=%u/%u cursor=%u,%u mask=%u entry=%u mode=%u/%u/%u\n",stock,coop_context.players[0].character,elapsed,g_ram[0x1e58],g_ram[0x1e59],g_ram[0x1e5c],g_ram[0x1e5f],coop_hunter_parts_mask(),coop_hunter_password_entry,g_ram[0xd1],g_ram[0xd2],g_ram[0xd3]);
  check(elapsed<2400 && !coop_hunter_parts_mask() && !g_ram[0x1e5c] && !g_ram[0x1e5f],"native password entry starts with discarded progress and its original first cell");
  for(unsigned i=0;i<16;++i) {
    check(g_ram[0x1e5c]==i%4 && g_ram[0x1e5f]==i/4,"native cursor owns the requested password cell");
    for(unsigned digit=0;digit<code[i];++digit)coop_hunter_password_pad(SNES_PAD_Y);
    check(g_ram[0x1e74+i]==code[i],"native keypad buttons reproduce the generated password cell");
    if(i<15) {
      coop_hunter_password_pad(SNES_PAD_RIGHT);
      if(i%4==3)coop_hunter_password_pad(SNES_PAD_DOWN);
    }
  }
  check(!coop_hunter_parts_mask(),"entering digits alone never supplies acquired progress");
  coop_hunter_password_pad(SNES_PAD_START);
  for(elapsed=0;elapsed<120 && g_ram[0x1e59]!=6 && g_ram[0x1e59]!=10;++elapsed)frame(0);
  printf("Native part password restore: stock=%u roster=%u elapsed=%u modal=%u/%u message=%u parts=%02x/%02x/%02x mask=%u/%u\n",stock,coop_context.players[0].character,elapsed,g_ram[0x1e58],g_ram[0x1e59],g_ram[0x1e98],g_ram[0x1fd6],g_ram[0x1fd7],g_ram[0x1fd8],coop_hunter_parts_mask(),expected);
  check(g_ram[0x1e59]==6 && g_ram[0x1e98]==8 && coop_hunter_parts_mask()==expected,
      "original password validation/decoder restores exactly the acquired Zero parts");
  if(!stock)coop_combat_replay("native password acceptance and restored shared progress survive actual rollback");
}
static void coop_hunter_persist_check(bool stock,unsigned boss,unsigned expected) {
  /* Test persistence from an actual earned award, not a supplied result.
   * Earlier parts in the all-parts lane are inventory prerequisites. */
  unsigned elapsed=0;
  for(;elapsed<1800;++elapsed) {
    coop_hunter_award_frame(elapsed%12==0?SNES_PAD_B|(stock?0:SNES_PAD_B<<12):0,stock);
    if((!g_ram[boss] || g_ram[boss+10]!=0x36) && !g_ram[0x1f25] && !g_ram[0x1f26] && !g_ram[0x1f2b] &&
        !g_ram[0x1f45] && !g_ram[0x1f63] && g_ram[X2_COOP_BODY+1]==2 && !g_ram[X2_COOP_BODY+2])break;
  }
  printf("Native Hunter post-award: stock=%u roster=%u elapsed=%u mask=%u actor=%u/%u/%u locks=%02x/%02x/%02x/%02x/%02x body=%u/%u\n",stock,coop_context.players[0].character,elapsed,coop_hunter_parts_mask(),g_ram[boss],g_ram[boss+1],g_ram[boss+2],g_ram[0x1f25],g_ram[0x1f26],g_ram[0x1f2b],g_ram[0x1f45],g_ram[0x1f63],g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2]);
  check(elapsed<1800 && coop_hunter_parts_mask()==expected,"actual Hunter dialogue/escape releases control without losing acquired progress");
  const size_t cap=2u*1024u*1024u;uint8_t *earned=malloc(cap);check(earned!=NULL,"earned native progress allocates");
  size_t n=RtlSaveSnapshotToMemory(earned,cap);check(n,"actual post-award native progress saves");
  for(unsigned path=0;path<2;++path) {
    check(RtlLoadSnapshotFromMemory(earned,n),"persistence lane restores actual acquired progress");
    unsigned lives=g_ram[0x1fb3],stage=path?2:g_ram[0x1fad];
    if(path) {
      /* Reuse the accepted native stage-loader prerequisite. No part bit,
       * save value, life decrement or loaded-body result is supplied. */
      g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=(uint8_t)stage;g_ram[0x1fae]=0;
      g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
      check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"part persistence uses original checkpoint loading");
      g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
    } else {
      coop_checkpoint=-1;
      if(stock)g_ram[X2_COOP_BODY+0x27]=0;
      else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x27]=0;
    }
    for(elapsed=0;elapsed<2400;++elapsed) {
      frame(0);bool ready=g_ram[0x1fad]==stage && g_ram[0xd1]==4 && g_ram[0xd2]==4 &&
          (path || g_ram[0x1fb3]+1==lives);
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        ready&=body[1]==2 && (body[0x27]&127) && !body[2] && (body[0x2b]&4) &&
            (stock || (coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase));
      }
      if(ready)break;
    }
    printf("Native Hunter persistence: stock=%u roster=%u path=%u elapsed=%u stage=%u mask=%u/%u parts=%02x/%02x/%02x lives=%u/%u mode=%u/%u body=%u/%u\n",stock,coop_context.players[0].character,path,elapsed,stage,coop_hunter_parts_mask(),expected,g_ram[0x1fd6],g_ram[0x1fd7],g_ram[0x1fd8],g_ram[0x1fb3],lives,g_ram[0xd1],g_ram[0xd2],g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2]);
    check(elapsed<2400 && coop_hunter_parts_mask()==expected && g_ram[0x1fb3]==lives-(path?0u:1u),
        "actual native retry/stage initialization preserves exactly the acquired parts and original life rule");
    if(!stock)coop_combat_replay("native part persistence and re-enrolled owners survive actual rollback");
  }
  if(getenv("MMX2_HUNTER_PASSWORD_PROBE")) {
    check(RtlLoadSnapshotFromMemory(earned,n),"password persistence starts from the actual earned source");
    coop_hunter_password_check(stock,expected);
  }
  check(RtlLoadSnapshotFromMemory(earned,n),"part persistence restores actual post-award source");free(earned);
}
static void coop_hunter_award_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*ready=malloc(cap);
  check(source && ready,"native Hunter award sources allocate");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native Hunter source saves");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  unsigned hunter=getenv("MMX2_HUNTER_KIND")?(unsigned)atoi(getenv("MMX2_HUNTER_KIND")):0;
  check(hunter<3,"native Hunter award selects a known conditional actor");
  const unsigned kinds[]={0x36,0x56,0x5a};unsigned kind=kinds[hunter],part=0x1fd6+hunter;
  uint8_t before[3]={1,2,3},after[3];before[0]=before[hunter];before[hunter]=1;memcpy(after,before,3);after[hunter]=0xc1;
  const char *persist=getenv("MMX2_HUNTER_PERSIST_PROBE");
  if(persist) {
    check(!hunter,"part persistence reuses the qualified Violen award");
    if(!strcmp(persist,"all"))before[1]=before[2]=128;
    memcpy(after,before,3);after[hunter]=0xc1;
  }

  for(unsigned lane=0;lane<3;++lane) {
    bool stock=!lane;if(stock && x)continue;unsigned seat=stock?0:lane-1;
    if(persist && lane==1)continue; /* Either shooter is already qualified. */
    check(RtlLoadSnapshotFromMemory(source,n),"Hunter award lane restores original source");
    check(X2Display_SetFixedAspect("native"),"Hunter award uses one native-width room");
    if(stock) {check(X2CoopContextSelect(&coop_context,g_ram,x),"Hunter reference selects native X");coop_context.anchor=(uint8_t)x;check(X2CoopRuntimeDetach(),"Hunter reference runs original single-player world");}
    /* Class36 ->00:FD68 ->04:B793 calls04:BE69, matching the low
     * nibble of1FD6..8 to this stage. Location1 selects original Violen;
     * the C0 acquired bits stay clear until04:BAA6/29:9D9A/29:A7A2.
     * Choices1/2 allocate native class56/5A children via04:B804/B80B.
     * Actual stream29:D989 is type3/class36/sub0 at3968,560. */
    memset(g_ram+0x1f00,0,0x50);memcpy(g_ram+0x1fd6,before,3);
    g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=1;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
    check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"Hunter uses the original checkpoint loader");
    uint8_t *table=g_snes->cart->rom+6u*32768u+(0xa4c5u&32767u);
    unsigned record=coop_word(table+coop_word(table+2));uint8_t *cp=table+record,original[31];memcpy(original,cp,31);
    const unsigned offsets[]={4,6,8,10,12,14,16,18,20,22};
    const unsigned values[]={3888,559,3840,512,1920,256,3840,3840,512,512};
    for(unsigned i=0;i<10;++i){cp[offsets[i]]=(uint8_t)values[i];cp[offsets[i]+1]=(uint8_t)(values[i]>>8);}
    g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
    unsigned elapsed=0,boss=0,ready_budget=hunter==1?1200:900;
    for(;elapsed<3000;++elapsed){coop_hunter_award_frame(0,stock);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
    memcpy(cp,original,31);check(elapsed<3000,"original loader acquires the authored conditional Hunter room");
    for(elapsed=0;elapsed<ready_budget;++elapsed) {
      coop_hunter_award_frame(elapsed%12==0?SNES_PAD_B|(stock?0:SNES_PAD_B<<12):0,stock);
      for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==kind && !g_ram[d+11] && (g_ram[d+0x27]&127)==32 && g_ram[d+1]==2)boss=d;
      if(boss && !g_ram[0x1f45] && !g_ram[0x1f63] && g_ram[X2_COOP_BODY+1]==2 && !g_ram[X2_COOP_BODY+2])break;
    }
    printf("Native Hunter prerequisite: hunter=%u stock=%u roster=%u seat=%u frame=%u actor=%04x class=%02x mode=%u/%u hp=%u parts=%02x/%02x/%02x player=%u,%u camera=%u,%u status=%u/%u\n",hunter,stock,coop_context.players[0].character,seat,elapsed,boss,g_ram[boss+10],g_ram[boss+1],g_ram[boss+2],g_ram[boss+0x27]&127,g_ram[0x1fd6],g_ram[0x1fd7],g_ram[0x1fd8],coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_context.players[0].status,coop_context.players[1].status);
    if(!boss)for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && (g_ram[d+10]==kind || g_ram[d+10]==0x36))
      printf("Native Hunter pending: slot=%04x class=%02x sub=%02x mode=%u/%u hp=%u xy=%u,%u flags=%02x timer=%u dialogue=%02x locks=%02x/%02x\n",d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],g_ram[d+0x27]&127,coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram[d+0x2b],g_ram[d+0x33],g_ram[0x1f3f],g_ram[0x1f45],g_ram[0x1f63]);
    check(boss && elapsed<ready_budget && (g_ram[part]&0xdf)==1,"the selected full-HP native Hunter is playable before any part award");
    unsigned parent=boss;
    if(hunter) {
      parent=0;for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x36 && coop_word(g_ram+d+0x38)==boss)parent=d;
      check(parent,"the authored conditional Hunter controller owns the selected native child");
    }
    unsigned link=coop_word(g_ram+parent+12),stream=link>=0xf800?coop_word(g_ram+link+3):0;
    printf("Native Hunter stream: flag=%04x record=29:%04x\n",link,stream);
    check(stream==0xd989,"actual native Hunter actor retains its authored conditional stream identity");
    if(!stock) {
      /* The intro leaves the owner on an offscreen upper ledge. Use the
       * existing native terrain resolver at the live Hunter, rather than
       * forcing a joined status or tuning arbitrary room coordinates. */
      uint16_t px,py;
      /* Serges is airborne on his native platform. Reuse the actual floor
       * reference already qualified for Violen/Agile in this same arena;
       * still require the native resolver to establish current clearance. */
      int floor_x=hunter==1?3984:coop_word(g_ram+boss+5),floor_y=hunter==1?688:coop_word(g_ram+boss+8);
      check(X2CoopFindLandingNear(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,X2_COOP_ZERO,
          floor_x,floor_y,&px,&py),"native Hunter has a clear full-height enrollment floor");
      printf("Native Hunter enrollment floor: from=%u,%u to=%u,%u boss=%u,%u\n",coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),px,py,coop_word(g_ram+boss+5),coop_word(g_ram+boss+8));
      uint8_t *body=g_ram+X2_COOP_BODY;coop_place(body,px,py);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);
      for(unsigned wait=0;wait<180 && coop_context.players[1].status!=X2_COOP_ALIVE;++wait)coop_hunter_award_frame(0,false);
      check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE &&
          g_ram[boss] && (g_ram[boss+0x27]&127)==32 && !(g_ram[part]&0xc0),"both players naturally enroll before the actual native Hunter killing blow");
    }
    size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"actual live Hunter source saves");
    printf("Native Hunter live: control=%02x locks=%02x/%02x actor=%u/%u hp=%u\n",g_ram[0x9da],g_ram[0x1f45],g_ram[0x1f63],g_ram[boss+1],g_ram[boss+2],g_ram[boss+0x27]&127);
    g_ram[boss+0x27]=1;unsigned killed=0,lives=g_ram[0x1fb3],award_changes=0,old_part=g_ram[part];
    for(elapsed=0;elapsed<1200 && !(g_ram[part]&0xc0);++elapsed) {
      if(g_ram[boss] && g_ram[boss+10]==kind && (g_ram[boss+0x27]&127)) {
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
      killed+=hp==1 && g_ram[boss] && g_ram[boss+10]==kind && !(g_ram[boss+0x27]&127);
      award_changes+=g_ram[part]!=old_part;old_part=g_ram[part];
    }
    printf("Native Hunter award: hunter=%u stock=%u roster=%u seat=%u elapsed=%u killed=%u parts=%02x/%02x/%02x changes=%u life=%u/%u actor=%u/%u/%u hp=%u player=%u/%u\n",hunter,stock,coop_context.players[0].character,seat,elapsed,killed,g_ram[0x1fd6],g_ram[0x1fd7],g_ram[0x1fd8],award_changes,g_ram[0x1fb3],lives,g_ram[boss],g_ram[boss+1],g_ram[boss+2],g_ram[boss+0x27]&127,g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2]);
    check(killed && elapsed<1200 && award_changes==1 && !memcmp(g_ram+0x1fd6,after,3) && g_ram[0x1fb3]==lives,"actual native projectile defeat awards only the selected shared Hunter part once without spending a life");
    if(!stock)coop_combat_replay("actual acquired Hunter progress and both private owners survive rollback");
    if(persist)coop_hunter_persist_check(stock,boss,!strcmp(persist,"all")?7:1);
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Hunter reference restores co-op attachment");
  }
  check(X2Display_SetFixedAspect(NULL),"Hunter award restores the configured adaptive view");
  check(RtlLoadSnapshotFromMemory(source,n),"Hunter award restores the earlier scene and progression");free(source);free(ready);
}

/* SCN-009: original stage0 checkpoint2, authored class0E parent/head,
 * genuine projectile defeat, original completion and next-stage selection. */
static unsigned coop_intro_parent(void) {
  unsigned found=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==14 && !g_ram[d+11]) {
    if(found)check(false,"intro owns only one authored boss controller");found=d;
  }
  return found;
}
static unsigned coop_intro_head(unsigned parent) {
  unsigned found=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==14 && g_ram[d+11]==10 && coop_word(g_ram+d+12)==parent) {
    if(found)check(false,"intro owns only one native vulnerable head");found=d;
  }
  return found;
}
static uint8_t *coop_intro_finish_ready;
static size_t coop_intro_finish_ready_size;
static bool coop_intro_finish_roster(unsigned lane) {
  for(unsigned seat=0;seat<2;++seat) {
    unsigned expected=lane<2 || seat==(lane==3?1u:0u)?X2_COOP_ALIVE:X2_COOP_ABSENT;
    if(coop_context.players[seat].status!=expected)return false;
  }
  return true;
}
static void coop_intro_finish_aim(unsigned head,unsigned shooter,bool stock) {
  unsigned hx=coop_word(g_ram+head+5),hy=coop_word(g_ram+head+8),cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60);
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    if(!stock && coop_context.players[seat].status!=X2_COOP_ALIVE)continue;
    uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    int px=(int)hx-(seat==shooter?64:112),py=(int)hy+14;
    if(px<(int)cx+24)px=(int)cx+24;if(px>(int)cx+208)px=(int)cx+208;
    if(py<(int)cy+24)py=(int)cy+24;if(py>(int)cy+208)py=(int)cy+208;
    coop_place(body,(unsigned)px,(unsigned)py);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);
  }
}
static void coop_intro_finish_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);check(source!=NULL,"intro completion source allocates");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"intro completion source saves");
  unsigned roster=coop_context.players[0].character,x=roster==X2_COOP_X?0:1;
  if(!coop_intro_finish_ready){coop_intro_finish_ready=malloc(cap);check(coop_intro_finish_ready!=NULL,"actual original intro arena snapshot allocates");}
  for(unsigned lane=0;lane<4;++lane) {
    bool stock=!lane;if(stock && x)continue;unsigned owner=lane==3?1:0,shooter=stock?0:lane==2?0:1;
    const char *selected=getenv("MMX2_INTRO_FINISH_CASE");
    if(!stock && selected && (unsigned)atoi(selected)!=roster*4+lane)continue;
    check(RtlLoadSnapshotFromMemory(source,n),"intro completion lane restores its original source");
    if(stock) {check(X2CoopContextSelect(&coop_context,g_ram,x),"original intro completion uses X");coop_context.anchor=(uint8_t)x;check(X2CoopRuntimeDetach(),"intro completion reference runs original single-player code");}
    unsigned elapsed=0,parent=0,head=0,approach=0;
    if(stock) {
    memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=0;g_ram[0x1fad]=0;g_ram[0x1fae]=0;
    g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=2;
    check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"intro completion selects original checkpoint2 without editing its records");
    g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
    for(;elapsed<3000;++elapsed) {coop_hunter_award_frame(0,stock);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
    check(elapsed<3000 && g_ram[0x1fb4]==2,"original intro loader acquires its authored final checkpoint");
    for(elapsed=0;elapsed<1800;++elapsed) {
      /* The automatic partner may join on the upper ledge beside the
       * authored shaft. Use actual directional input for both players to
       * follow checkpoint2's original X7304 drop, rather than requiring
       * a stationary partner to fall from its safely resolved ledge. */
      unsigned input=0;
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        if(!stock && coop_context.players[seat].status!=X2_COOP_ALIVE)continue;
        const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);unsigned px=coop_word(body+5);
        if(px>7306)input|=SNES_PAD_LEFT<<(seat*12);else if(px<7302)input|=SNES_PAD_RIGHT<<(seat*12);
      }
      approach+=input!=0;coop_hunter_award_frame(input,stock);parent=coop_intro_parent();head=parent?coop_intro_head(parent):0;
      bool ready=parent && head && (g_ram[head+0x27]&127)==32 && !g_ram[0x1f24] && !g_ram[0x1f45] && !g_ram[0x1f63] &&
          g_ram[X2_COOP_BODY+1]==2 && !g_ram[X2_COOP_BODY+2];
      if(!stock)ready&=coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE;
      if(ready)break;
    }
    } else {
      /* Reuse the genuinely initialized original full-HP arena. This
       * bypasses the earlier shaft approach; it never supplies an actor,
       * linked head, victory, completion award or next-stage result. */
      check(coop_intro_finish_ready_size && X2CoopRuntimeDetach(),"co-op arena setup detaches before loading the original world");
      check(RtlLoadSnapshotFromMemory(coop_intro_finish_ready,coop_intro_finish_ready_size),"co-op arena setup restores the original live full-HP encounter");
      check(X2CoopContextInit(&coop_context,g_ram,roster) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"existing activation initializes the selected roster in the live native arena");
      for(elapsed=0;elapsed<180;++elapsed) {
        coop_hunter_award_frame(0,false);parent=coop_intro_parent();head=parent?coop_intro_head(parent):0;
        if(parent && head && (g_ram[head+0x27]&127)==32 && coop_context.players[0].status==X2_COOP_ALIVE &&
            coop_context.players[1].status==X2_COOP_ALIVE && !coop_context.players[0].transport.phase && !coop_context.players[1].transport.phase)break;
      }
    }
    printf("Native intro completion prerequisite: stock=%u roster=%u lane=%u elapsed=%u parent=%04x/%u/%u head=%04x/%u/%u hp=%u xy=%u,%u camera=%u,%u body=%u/%u flags=%02x/%02x/%02x seats=%u/%u complete=%u\n",stock,coop_context.players[0].character,lane,elapsed,parent,g_ram[parent+1],g_ram[parent+2],head,g_ram[head+1],g_ram[head+2],g_ram[head+0x27]&127,coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2],g_ram[0x1f24],g_ram[0x1f45],g_ram[0x1f63],coop_context.players[0].status,coop_context.players[1].status,g_ram[0x1fd2]);
    printf("Native intro approach: frames=%u current=%u anchor=%u actors=%u,%u/%u,%u\n",approach,coop_context.current,coop_context.anchor,coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+5),coop_word(coop_hurt_body(1)+8));
    check(parent && head && elapsed<(stock?1800u:180u) && !g_ram[0x1fd2] &&
        (stock || (coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE)),
        "authored full32HP intro head is playable with the required live roster before any completion award");
    unsigned link=coop_word(g_ram+parent+12),record=link>=0xf800?coop_word(g_ram+link+3):0;
    check(record==0xd616,"intro completion owns the actual original29:D616 parent record");
    if(stock) {
      coop_intro_finish_ready_size=RtlSaveSnapshotToMemory(coop_intro_finish_ready,cap);
      check(coop_intro_finish_ready_size,"original pre-kill full-HP arena saves for actual co-op activation");
    }
    unsigned lives=g_ram[0x1fb3];
    if(lane>=2) {
      unsigned withdrawn=owner^1,held=0,old_probe=coop_item_probe_slot,world=coop_world_updates,release=0;
      /* A hardware frame may be a native lag frame. Enrollment clears
       * Select arming; require actual neutral gameplay updates before
       * requesting a new withdrawal, rather than one unobserved NMI. */
      coop_item_probe_slot=1;
      for(;release<32 && coop_world_updates-world<2;++release) {
        coop_intro_finish_aim(head,shooter,false);coop_hunter_award_frame(0,false);
      }
      coop_item_probe_slot=old_probe;
      printf("Native intro Select release: roster=%u lane=%u hardware_frames=%u world_updates=%u\n",roster,lane,release,coop_world_updates-world);
      check(coop_world_updates-world>=2,"actual neutral gameplay releases Select after automatic enrollment");
      /* This check owns completion, not avoiding the boss during setup.
       * Reuse the accepted relative aiming/protection prerequisite while
       * actual Select and the native beam prepare the sole-player roster. */
      for(;held<240 && coop_context.players[withdrawn].status==X2_COOP_ALIVE;++held) {
        coop_intro_finish_aim(head,shooter,false);coop_hunter_award_frame(SNES_PAD_SELECT<<(withdrawn*12),false);
      }
      for(elapsed=0;elapsed<180 && coop_context.players[withdrawn].transport.phase;++elapsed) {
        coop_intro_finish_aim(head,shooter,false);coop_hunter_award_frame(0,false);
      }
      printf("Native intro sole prerequisite: roster=%u lane=%u held=%u transport_wait=%u withdrawn=%u status=%u phase=%u anchor=%u owner_status=%u lives=%u/%u hp=%u/%u actors=%u,%u/%u,%u locks=%02x/%02x/%02x action=%02x/%02x\n",roster,lane,held,elapsed,withdrawn,coop_context.players[withdrawn].status,coop_context.players[withdrawn].transport.phase,coop_context.anchor,coop_context.players[owner].status,g_ram[0x1fb3],lives,coop_hurt_body(0)[0x27]&127,coop_hurt_body(1)[0x27]&127,coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+5),coop_word(coop_hurt_body(1)+8),g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63],g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+0x6e]);
      check(held<240 && elapsed<180 && coop_context.players[withdrawn].status==X2_COOP_ABSENT && coop_context.anchor==owner &&
          coop_context.players[owner].status==X2_COOP_ALIVE && g_ram[0x1fb3]==lives,"real Select prepares the intro sole-survivor owner without a life charge");
    }
    check(g_ram[head] && g_ram[head+10]==14 && g_ram[head+11]==10 && (g_ram[head+0x27]&127)==32 && !g_ram[0x1f5a] && !g_ram[0x1fd2],"original intro remains alive and uncompleted before the final-hit prerequisite");
    if(!stock)coop_combat_replay("actual intro parent/head and roster ownership survive rollback");
    g_ram[head+0x27]=1;unsigned killed=0;
    for(elapsed=0;elapsed<900 && !killed;++elapsed) {
      coop_intro_finish_aim(head,shooter,stock);
      unsigned hp=g_ram[head+0x27]&127,pad=elapsed%12==0?SNES_PAD_RIGHT:elapsed%12==1?SNES_PAD_Y:0;
      coop_hunter_award_frame(pad<<(shooter*12),stock);
      killed=hp==1 && g_ram[head] && g_ram[head+10]==14 && g_ram[head+11]==10 && !(g_ram[head+0x27]&127);
    }
    printf("Native intro killing blow: stock=%u roster=%u lane=%u elapsed=%u killed=%u head=%u/%u/%u hp=%u result=%02x completion=%u lives=%u/%u\n",stock,coop_context.players[0].character,lane,elapsed,killed,g_ram[head],g_ram[head+1],g_ram[head+2],g_ram[head+0x27]&127,g_ram[0x1f36],g_ram[0x1fd2],g_ram[0x1fb3],lives);
    check(killed && g_ram[0x1fb3]==lives,"real native projectile supplies the authored intro head killing blow");
    if(!stock)check(coop_intro_finish_roster(lane),"actual killing blow retains the selected both-or-sole roster");
    unsigned awards=0,prior=g_ram[0x1fd2];
    for(elapsed=0;elapsed<3000;++elapsed) {
      coop_hunter_award_frame(elapsed%12==0?SNES_PAD_B:0,stock);
      awards+=!prior && g_ram[0x1fd2];prior=g_ram[0x1fd2];
      if(g_ram[0xd0]==2 && !g_ram[0xd1] && g_ram[0x1fd2])break;
    }
    printf("Native intro result: stock=%u roster=%u lane=%u elapsed=%u awards=%u flag=%u mode=%u/%u/%u stage=%u lives=%u/%u\n",stock,coop_context.players[0].character,lane,elapsed,awards,g_ram[0x1fd2],g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x1fad],g_ram[0x1fb3],lives);
    check(elapsed<3000 && awards==1 && g_ram[0x1fd2] && g_ram[0x1fb3]==lives,"native intro events award completion once and reach original stage selection");
    if(!stock)check(coop_intro_finish_roster(lane),"actual intro completion neither revives a withdrawn actor nor drops a living partner");
    if(!stock)coop_combat_replay("original intro completion and stage-selection continuation survive rollback");
    /* Select a real next stage through native menu input. No loader, stage,
     * result, completion or progression value is supplied after the hit. */
    for(unsigned tick=0;tick<240;++tick)frame(0);
    for(unsigned tick=0;tick<6;++tick)frame(SNES_PAD_UP);for(unsigned tick=0;tick<30;++tick)frame(0);
    for(unsigned tick=0;tick<6;++tick)frame(SNES_PAD_START);
    for(elapsed=0;elapsed<2400;++elapsed) {
      frame(0);bool ready=g_ram[0x1fad]>=1 && g_ram[0x1fad]<=8 && g_ram[0xd1]==4 && g_ram[0xd2]==4 &&
          g_ram[X2_COOP_BODY+1]==2 && !g_ram[X2_COOP_BODY+2];
      if(!stock)ready&=coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE;
      if(ready)break;
    }
    printf("Native intro next stage: stock=%u roster=%u lane=%u elapsed=%u stage=%u mode=%u/%u/%u completion=%u lives=%u/%u seats=%u/%u\n",stock,coop_context.players[0].character,lane,elapsed,g_ram[0x1fad],g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x1fd2],g_ram[0x1fb3],lives,coop_context.players[0].status,coop_context.players[1].status);
    check(elapsed<2400 && g_ram[0x1fd2] && g_ram[0x1fb3]==lives,"actual native menu choice enters a non-intro stage with retained completion and no extra life charge");
    if(!stock)coop_combat_replay("native next-stage ownership and intro completion survive actual rollback");
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"intro completion reference restores co-op attachment");
  }
  check(RtlLoadSnapshotFromMemory(source,n),"intro completion restores the original scene and progress");free(source);
  if(roster==X2_COOP_ZERO){free(coop_intro_finish_ready);coop_intro_finish_ready=NULL;coop_intro_finish_ready_size=0;}
}

/* Active-gameplay gate ported from frozen X1 8a1806c. Transport, lobby and
 * rollback are the real shared host; all prerequisites precede connection. */
#if defined(SNES_HAS_LOBBY_CLIENT) && defined(SNESRECOMP_NET_ROLLBACK)
static X2CoopContext pair_context(void) {
  size_t n=X2CoopRuntimeStateSize();uint8_t *data=malloc(n);X2CoopContext state;
  check(data && X2CoopRuntimeStateSave(data,n)==n &&
        X2CoopContextLoad(&state,data+8,X2CoopContextSize()),"pair context decodes");
  free(data);return state;
}
static bool pair_independent_probe;
static unsigned pair_x_seat,pair_independent_high,pair_independent_restored,pair_independent_protected;
static void pair_independent_protect(CpuState *cpu,uint32_t pc) {
  /* X2's D752 admission tests body88/8A and does not read body28. Keep
   * the native no-contact bit only between actual personal controllers:
   * 943C..9443 folds88 into8A, which also guards Fire. Clear it before that
   * fold and arm it after all controller/Fire work, before94C3 projects the
   * next seat. The native body owns this bracket across cuts and rollback;
   * no host-only pending state, HP, contact result or input is supplied. */
  if(pair_independent_probe && cpu->D==X2_COOP_BODY) {
    if(g_ram[X2_COOP_BODY+0x88]&127)
      check(false,"independent free-combat route does not replace a native invulnerable action");
    if((pc&65535)==0x9430)g_ram[X2_COOP_BODY+0x88]&=127;
    else {g_ram[X2_COOP_BODY+0x88]=128;++pair_independent_protected;}
  }
}
static void pair_independent_replay(uint32_t inputs,uint32_t tick) {
  const X2CoopViewState *v=X2CoopViewsState();
  if(tick>=320 && tick<pair_independent_high && v->valid==3 && v->camera_valid==3 &&
      abs((int)v->camera[0][0]-(int)v->camera[1][0])>=64) {
    check(X2CoopViewsIndependent(),"actual rollback restores independent simulation with its separated native histories");
    ++pair_independent_restored;
  }
  NetplayReplayFrame(inputs,tick);
}
static void pair_independent_picture(const X2CoopContext *state,unsigned tick,int seat) {
  int x[2],y[2];const X2CoopViewState *views=X2CoopViewsState();
  check(X2CoopViewsIndependent() && views->valid==3 && views->camera_valid==3 &&
      X2CoopRuntimePresentationView(0,&x[0],&y[0]) && X2CoopRuntimePresentationView(1,&x[1],&y[1]),
      "actual online native views have both authored histories");
  int distance=abs((int)coop_word(state->players[0].body+5)-(int)coop_word(state->players[1].body+5));
  printf("PAIR_VIEWS tick=%u seat=%d bodies=%u,%u views=%d,%d/%d,%d distance=%d\n",tick,seat,
      coop_word(state->players[0].body+5),coop_word(state->players[1].body+5),x[0],y[0],x[1],y[1],distance);fflush(stdout);
  check(distance>224 && abs(x[0]-x[1])>=64,"real online movement separates living native views beyond the couch tether");
  check(X2Display_PresentationSeat()==seat && seat==snes_netplay_local_slot(),"local presentation belongs to the actual network slot");
  const X2CoopContext *shown=X2CoopRuntimeVisibleContext();check(shown!=NULL,"online picture retains its actual completed native bodies");
  for(unsigned i=0;i<2;++i) {
    check(state->players[i].status==X2_COOP_ALIVE && shown->players[i].status==X2_COOP_ALIVE &&
        shown->players[i].body[0xe] && !state->players[i].transport.phase,
        "both separate online views contain actual living visible actors");
    int bx=(int)coop_word(shown->players[i].body+5)-x[i],by=(int)coop_word(shown->players[i].body+8)-y[i];
    check(bx>=0 && bx<256 && by>=0 && by<224,"each actual native actor belongs to its own local view");
  }
  uint8_t history[X2_COOP_VIEW_STATE_BYTES],after[X2_COOP_VIEW_STATE_BYTES];X2CoopViewsSave(history);
  const size_t cap=2u*1024u*1024u;uint8_t *before=malloc(cap),*actual=malloc(cap);
  check(before && actual,"online local picture comparison allocates");
  size_t n=RtlNetplaySnapshotToMemory(before,cap);check(n,"online local picture retains its canonical source");
  X2DrawPpuFrame();uint64_t local=coop_render_picture_hash();coop_vehicle_picture("independent-local.ppm");
  X2Display_SetPresentationSeat(seat^1);X2DrawPpuFrame();uint64_t other=coop_render_picture_hash();
  X2Display_SetPresentationSeat(seat);X2DrawPpuFrame();
  check(local!=other && coop_render_picture_hash()==local,"actual peer-local native pictures differ and repeat exactly");
  X2CoopViewsSave(after);check(!memcmp(history,after,sizeof(history)),"local peer rendering preserves all native camera and visit history");
  size_t an=RtlNetplaySnapshotToMemory(actual,cap);check(an,"online local picture captures its canonical result");
  same(before,RtlNetplaySnapshotHashedBytes(n),actual,RtlNetplaySnapshotHashedBytes(an),"peer picture selection preserves complete caller and simulation state");
  free(before);free(actual);
}
static uint16_t pair_pad(unsigned tick,int seat,unsigned door) {
  uint16_t movement=pair_independent_probe && seat==(int)pair_x_seat && tick<320?
      SNES_PAD_RIGHT|((tick%48)<16?SNES_PAD_B:0):0;
  if(door)return seat==((int)door-1) && tick<360?SNES_PAD_RIGHT:0;
  if(tick<40)return movement|(seat?SNES_PAD_RIGHT:0);
  if(tick<70)return movement|(seat?SNES_PAD_B:SNES_PAD_RIGHT);
  if(tick<100)return movement|(tick%12==0?SNES_PAD_Y:0);
  if(tick<301)return movement|SNES_PAD_Y;
  if(tick==320 || tick==350 || tick==410)return SNES_PAD_Y;
  if(tick==430 || tick==500)return seat?SNES_PAD_START:0;
  if(tick==570 || tick==640)return seat?0:SNES_PAD_START;
  return movement;
}
#include "mmx_netplay_teardown_test.inc"
#include "mmx_netplay_zero_scene_test.inc"
static void coop_netplay_pair(const char *rom) {
  const char *root=getenv("MMX2_NETPLAY_PAIR_ROOT"),*x3=getenv("MMX2_COOP_ZERO_ROM");
  const char *fixture=getenv("MMX2_NETPLAY_FIXTURE"),*coop="megaman-x2.coop";
  int guest=getenv("MMX2_NETPLAY_PAIR_GUEST")!=NULL;
  const char *teardown=getenv("MMX2_NETPLAY_TEARDOWN");bool cancel=teardown && !strcmp(teardown,"cancel");
  int leaver=getenv("MMX2_NETPLAY_LEAVER")?atoi(getenv("MMX2_NETPLAY_LEAVER")):0;
  check(!teardown || ((cancel || !strcmp(teardown,"disconnect")) && (leaver==0 || leaver==1)),"teardown chooses a real cancel/disconnect input and peer");
  if(teardown) {
    ConfigSetPadSeats(2);ParseConfigFile("personal.ini");
    g_active_config_file="personal.ini";g_launcher_config_path="personal.ini";
    check(g_config.autosave && !g_config.volume,"teardown loads its actual personal autosave/muted configuration before lobby callbacks");
  }
  const char *plan_gate=getenv("MMX2_NETPLAY_PLAN_GATE");
  bool refuse=plan_gate && !strcmp(plan_gate,"refuse");
  check(!plan_gate || refuse || !strcmp(plan_gate,"agree"),"peer plan gate is bounded");
  const char *expected=getenv("MMX2_NETPLAY_PAIR_ROSTER");if(!expected)expected="zero";
  const char *cameras=getenv("MMX2_NETPLAY_PAIR_CAMERAS");if(!cameras)cameras="unified";
  check(!strcmp(cameras,"unified") || !strcmp(cameras,"independent"),"peer camera policy is bounded");
  check(!strcmp(expected,"x") || !strcmp(expected,"zero"),"peer roster is one supported character assignment");
  unsigned roster=!strcmp(expected,"zero")?X2_COOP_ZERO:X2_COOP_X,zero=roster==X2_COOP_ZERO?0:1;
  unsigned door=getenv("MMX2_NETPLAY_PAIR_DOOR")?(unsigned)atoi(getenv("MMX2_NETPLAY_PAIR_DOOR")):0;
  check(door<=2,"peer doorway entrant is a real seat");
  unsigned zero_scene=getenv("MMX2_NETPLAY_ZERO_SCENE")?(unsigned)atoi(getenv("MMX2_NETPLAY_ZERO_SCENE")):0;
  pair_independent_probe=getenv("MMX2_NETPLAY_INDEPENDENT_PROBE")!=NULL;pair_x_seat=zero^1;
  pair_independent_high=pair_independent_restored=pair_independent_protected=0;
  check(!pair_independent_probe || (!strcmp(cameras,"independent") && !door && !zero_scene && !teardown && !plan_gate),
      "separate-view gameplay uses one host-agreed independent ordinary720-tick schedule");
  check(!zero_scene || (zero_scene<=2 && !door && !teardown && !plan_gate),"final-Zero peer check selects one distinct real scene entrant");
  check(root && x3 && (fixture || plan_gate || teardown) && snes_mod_runtime_initialize_c(root,"megaman-x2-us",
      "f3246755f608a1e1dc9c848b61da3b824c7853b29b3be40df6fc7f2793a887ed"),"pair catalog initializes");
  const RecompLauncherCModProvider *base=snes_mod_runtime_launcher_provider_c();
  if(plan_gate || teardown)check(base->feature_set_option(base->ctx,coop,"coop","player1",guest?(!strcmp(expected,"x")?"zero":"x"):expected) &&
      base->feature_set_option(base->ctx,coop,"coop","online-view","native"),
      "plan gate starts with genuinely conflicting guest roster and native view preferences");
  check(base->feature_resource_set_path(base->ctx,coop,"coop","x3-rom",x3) &&
        base->feature_enable(base->ctx,coop,"coop",0) &&
        base->feature_enable(base->ctx,"megaman-x2.enhancement.widescreen","widescreen",0) &&
        base->commit(base->ctx,rom),"pair offline plan commits");
  char offline[2048];snes_mod_runtime_effective_set_c(offline,sizeof(offline));
  PairProgress progress={0};if(teardown)progress=pair_teardown_progress();
  SnesDesktopHostGame game=*g_game;game.num_players=2;game.display_name="Mega Man X2";
  game.before_run_frame=X2NetplayBeforeFrame;g_game=&game;
  host_lobby_ensure_init();
  if(teardown) {
    const RecompLauncherCNetplayCallbacks *initial_net=snes_host_lobby_callbacks();
    initial_net->set_player_name(initial_net->ctx,guest?"GuestTest":"HostTest");
    pair_teardown_config_baseline();
  }
  RecompLauncherCGameInfo gi={.mods=base,.netplay=snes_host_lobby_callbacks(),.netplay_supported=1};
  X2NetplayConfigureLauncher(&gi);gi.netplay_mode_changed(1);
  const RecompLauncherCNetplayCallbacks *np=gi.netplay;
  const RecompLauncherCModProvider *mods=gi.mods;
  if(!guest)check(mods->feature_set_option(mods->ctx,coop,"coop","player1",expected) &&
      mods->feature_set_option(mods->ctx,coop,"coop","online-view","21:9") &&
      mods->feature_set_option(mods->ctx,coop,"coop","online-cameras",cameras),"host selects the requested roster, fixed view and camera policy");
  if(!teardown)np->set_player_name(np->ctx,guest?"GuestTest":"HostTest");
  int port=atoi(getenv("MMX2_NETPLAY_PAIR_PORT"));check(port>1024 && port<65534,"private pair port valid");
  const char *host=getenv("MMX2_NETPLAY_PAIR_HOST");if(!host || !*host)host="127.0.0.1";
  char endpoint[64],bind[64];
  check(snprintf(endpoint,sizeof(endpoint),"%s:%d",host,port)<(int)sizeof(endpoint),"pair uses the actual bounded host endpoint");
  snprintf(bind,sizeof(bind),"0.0.0.0:%d",port+1);
  RecompLauncherCSettings settings={0};
  if(!guest)check(np->create(np->ctx,"X2 private test",endpoint,"",&settings,1,2)==0,"host creates two-seat LAN room");
  else {
    char room[80];snprintf(room,sizeof(room),"lan:%s",endpoint);SDL_Delay(250);
    int joined=np->join(np->ctx,room,"",bind);
    if(joined)fprintf(stderr,"join error: %s\n",np->last_error(np->ctx));
    check(!joined,"guest joins LAN room");
  }
  RecompLauncherCNetplayLaunch launch={0};uint32_t started=SDL_GetTicks();int requested=0,met_both=0;
  while(SDL_GetTicks()-started<15000) {
    np->pump(np->ctx);RecompLauncherCNetplayMember member={0};
    int ready=np->member_get(np->ctx,1,&member) && member.ready && member.display_name[0];
    if(cancel) {
      if(ready && np->member_count(np->ctx)==2)met_both=1;
      if(met_both && ((guest==leaver && SDL_GetTicks()-started>1500) || !np->in_lobby(np->ctx) || !ready || np->member_count(np->ctx)<2)) {
        check(!snes_netplay_active() && !np->launch_pending(np->ctx),"waiting-room cancel precedes any gameplay launch");
        pair_teardown_finish(&gi,np,&progress,offline,x3,teardown,guest,leaver,0);return;
      }
    }
    if(!cancel && !guest && !requested && ready && SDL_GetTicks()-started>1000) {
      int rc=np->request_start(np->ctx,&settings);
      if(rc)fprintf(stderr,"start error: %s\n",np->last_error(np->ctx));
      check(!rc,"host starts agreed room");requested=1;
    }
    if(np->launch_pending(np->ctx) && np->fill_launch(np->ctx,&launch))break;
    SDL_Delay(2);
  }
  check(launch.enabled && launch.local_slot==guest && launch.max_slots==2,"lobby maps each peer to its own seat");
  char role[16],view[32],reason[256];
  char agreed_cameras[24];
  check(snes_mod_runtime_feature_option_value_c(coop,"coop","online-cameras",agreed_cameras,sizeof(agreed_cameras)) &&
        !strcmp(agreed_cameras,cameras),"real waiting room adopts host camera policy before frame0");
  check(snes_mod_runtime_feature_option_value_c(coop,"coop","player1",role,sizeof(role)) && !strcmp(role,expected) &&
        snes_mod_runtime_feature_option_value_c(coop,"coop","online-view",view,sizeof(view)) && !strcmp(view,"21:9"),
        "real waiting room adopts the host roster and view before commit");
  if(plan_gate && refuse && guest)check(mods->feature_set_option(mods->ctx,coop,"coop","online-view","native"),
      "stale guest plan changes a supported option after waiting-room agreement");
  check(mods->commit_netplay(mods->ctx,rom),"room plan validates before activation");
  if(teardown)RtlReset(1);
  snes_mod_runtime_activate_plugins_c();
  check(snes_mod_runtime_feature_option_value_c(coop,"coop","player1",role,sizeof(role)) && !strcmp(role,expected) &&
        snes_mod_runtime_feature_option_value_c(coop,"coop","online-view",view,sizeof(view)) && !strcmp(view,plan_gate && refuse && guest?"native":"21:9"),
        "guest adopts host roster and fixed view through real lobby");
  if(teardown) {
    check(X2NetplayApplyView(),"teardown uses the actual host-agreed fixed view");pair_teardown_stage();
    check(fixture!=NULL,"active teardown has one current-build shared prerequisite");
    if(!guest) {
      char temporary[4096];check(snprintf(temporary,sizeof(temporary),"%s.tmp",fixture)<(int)sizeof(temporary),"current peer state path fits");
      check(RtlSaveSnapshot(temporary) && !rename(temporary,fixture),"host publishes one complete current-build native co-op prerequisite");
    }
    uint32_t waiting=SDL_GetTicks();FILE *available=NULL;
    while(!(available=fopen(fixture,"rb")) && SDL_GetTicks()-waiting<15000){np->pump(np->ctx);SDL_Delay(2);}
    check(available!=NULL,"both peers receive the same actual current-build stage state");fclose(available);
    check(RtlLoadSnapshot(fixture),"active teardown loads the identical current-build prerequisite");
  }
  else if(!plan_gate)check(RtlLoadSnapshot(fixture),"same current-build gameplay fixture loads before connecting");
  if(pair_independent_probe) {
    /* The negotiated policy is host configuration, outside the300-byte
     * serialized history. Reassert the actual room policy after preparation;
     * Configure(true) preserves all restored camera and visit history. */
    check(X2NetplayApplyView() && X2CoopViewsIndependent(),"loaded peer fixture applies the host-agreed camera policy before frame0");
    check(g_ram[0x1fad]==1 && g_ram[0xd1]==4 && g_ram[0xd2]==4,"independent peer candidate reuses the qualified native stage1 route");
    check(interp_bridge_add_pre_opcode_hook(0x089430,pair_independent_protect) &&
        interp_bridge_add_pre_opcode_hook(0x0894c1,pair_independent_protect),"online native route uses matched replay-safe damage protection outside actual controller and Fire work");
  }
  check(X2NetplayReady(reason,sizeof(reason)),"actual capabilities prepare before frame0");
  X2CoopContext initial={0};if(!plan_gate)initial=pair_context();
  check(plan_gate || (initial.players[0].character==roster && initial.players[0].status==X2_COOP_ALIVE &&
      (zero_scene?initial.players[1].status==X2_COOP_ABSENT:initial.players[1].status==X2_COOP_ALIVE)),"agreed fixture has the native roster required by its real input sequence");
  if(zero_scene)pair_zero_prepare(zero_scene,&initial);
  SnesHostLaunchResult result;snes_host_app_apply_launch(&launch,&result);
  char plan[2048];snes_mod_runtime_effective_set_c(plan,sizeof(plan));
  snes_netplay_rb_set_modset(plan,snes_mod_runtime_check_set_c,snes_mod_runtime_adopt_set_c);
  snes_netplay_rb_set_replay_frame(zero_scene?pair_zero_replay:pair_independent_probe?pair_independent_replay:NetplayReplayFrame);
  check(!snes_netplay_start(&result.net_cfg),"real gameplay rollback session starts");
  if(teardown) {
    unsigned frames=pair_teardown_disconnect(guest,leaver,&initial);
    pair_teardown_finish(&gi,np,&progress,offline,x3,teardown,guest,leaver,frames);return;
  }
  if(plan_gate) {
    int admitted=0;started=SDL_GetTicks();
    while(SDL_GetTicks()-started<15000 && !snes_netplay_refusal() && !admitted) {
      if(snes_netplay_needs_local_sample())snes_netplay_stage_local(0);
      admitted=snes_netplay_poll_admit();if(!admitted)SDL_Delay(2);
    }
    const char *rejection=snes_netplay_refusal();
    printf("PLAN_RESULT roster=%s seat=%d case=%s admitted=%d tick=%u finished=%u refusal=%s view=%s\n",
        expected,guest,plan_gate,admitted,snes_netplay_sim_tick(),snes_netplay_frames_finished(),rejection?rejection:"none",view);
    check(!snes_netplay_sim_tick() && !snes_netplay_frames_finished(),"plan decision precedes actual simulation frame0");
    check(refuse?(!admitted && rejection && (!strcmp(rejection,"mod_set_not_agreed") || !strcmp(rejection,"mod_set_mismatch"))):
        (admitted && !rejection),"actual transport agrees the host plan or refuses the incompatible stale plan");
    char local_source[4096];
    check(snes_mod_runtime_resource_path_c(coop,"coop","x3-rom",local_source,sizeof(local_source)) && !strcmp(local_source,x3),
        "room agreement preserves this installation's own verified local source path");
    snes_netplay_shutdown();snes_host_lobby_shutdown();X2NetplayShutdown();gi.netplay_mode_changed(0);
    snes_mod_runtime_effective_set_c(plan,sizeof(plan));check(!strcmp(plan,offline),"plan gate restores each peer's own offline settings");
    puts("X2 NETPLAY PLAN CHECKS PASSED");return;
  }
  size_t state_size=X2CoopRuntimeStateSize();uint8_t *data=malloc(state_size);
  check(data!=NULL,"live pair inspection allocates");
  unsigned frames=0,charge=0,beams=0,saber=0,menu=0,limit=zero_scene?8400:720;int delayed=0;started=SDL_GetTicks();
  bool separated=false;unsigned initial_lives=g_ram[0x1fb3];
  while(snes_netplay_sim_tick()<limit && SDL_GetTicks()-started<(zero_scene?120000u:45000u)) {
    if(guest && frames==40 && !delayed) {SDL_Delay(110);delayed=1;}
    if(snes_netplay_needs_local_sample()) {
      if(zero_scene)pair_zero_delay(snes_netplay_sim_tick(),guest);
      snes_netplay_stage_local(zero_scene?pair_zero_pad(snes_netplay_sim_tick(),guest):pair_pad(snes_netplay_sim_tick(),guest,door));
    }
    if(snes_netplay_poll_admit()) {
      if(zero_scene)pair_zero_forward(snes_netplay_published_inputs()|snes_netplay_active_mask(),snes_netplay_sim_tick());
      else NetplayReplayFrame(snes_netplay_published_inputs()|snes_netplay_active_mask(),snes_netplay_sim_tick());
      snes_netplay_finish_frame();++frames;
      /* Observations only, never part of simulation or replay decisions. */
      X2CoopContext state;
      if(X2CoopRuntimeStateSave(data,state_size)!=state_size ||
          !X2CoopContextLoad(&state,data+8,X2CoopContextSize()))check(0,"live pair ownership decodes");
      X2ZeroCombat *z=&state.players[zero].zero_combat;
      if(z->charge>charge)charge=z->charge;
      beams|=z->shot_mask!=0;saber|=z->slash!=0;
      unsigned owner=X2CoopRuntimeMenuOwner();
      if(owner && owner<=2 && g_ram[0x1ed9]==2)menu|=1u<<(owner-1);
      unsigned tick=snes_netplay_sim_tick();
      if(pair_independent_probe) {
        check(X2CoopViewsIndependent() && X2Display_PresentationSeat()==snes_netplay_local_slot(),"every online forward frame retains agreed simulation and local presentation ownership");
        /* A native caller may remain projected at a hardware-frame cut;
         * the exact canonical before/after-render check preserves that caller. */
        if(tick>pair_independent_high)pair_independent_high=tick;
        if(tick==320) {pair_independent_picture(&state,tick,guest);separated=true;}
      }
      if(tick==431 || tick==451 || tick==471 || tick==491)
        printf("PAIR_MENU tick=%u owner=%u native=%u/%u anchor=%u zero_xy=%u,%u action=%u/%u inputs=%04x/%04x locks=%u/%u reject=%u/%02x/%02x hp=%u\n",
            tick,owner,g_ram[0x1ed9],g_ram[0x1eda],state.anchor,coop_word(state.players[zero].body+5),
            coop_word(state.players[zero].body+8),state.players[zero].body[2],state.players[zero].body[3],
            state.players[0].previous_actions,state.players[1].previous_actions,g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f4f],state.players[zero].body[0x7e],state.players[zero].body[0x3b],state.players[zero].body[0x27]&127);
    } else SDL_Delay(1);
    if(snes_netplay_refusal()) {fprintf(stderr,"pair refused: %s\n",snes_netplay_refusal());check(0,"gameplay remains admitted");}
    if(snes_netplay_rb_desync_count())break;
  }
  free(data);
  check(snes_netplay_sim_tick()==limit && !snes_netplay_rb_desync_count(),"two peers advance gameplay without digest fork");
  X2CoopContext state=pair_context();
  printf("PAIR_RESULT roster=%s seat=%d frames=%u confirmed=%u episodes=%u replay=%llu x=%u,%u hp=%u,%u charge=%u beams=%u saber=%u menu=%u\n",
      expected,guest,snes_netplay_sim_tick(),snes_netplay_rb_confirmed_through(),snes_netplay_rb_episode_count(),
      (unsigned long long)snes_netplay_rb_resim_ticks(),coop_word(state.players[0].body+5),coop_word(state.players[1].body+5),
      state.players[0].body[0x27]&127,state.players[1].body[0x27]&127,charge,beams,saber,menu);fflush(stdout);
  check(state.players[0].status==X2_COOP_ALIVE && state.players[1].status==X2_COOP_ALIVE,"both independent contexts remain alive");
  if(pair_independent_probe) {
    printf("PAIR_INDEPENDENT seat=%d restored_separated=%u protected_entries=%u\n",guest,pair_independent_restored,pair_independent_protected);fflush(stdout);
    check(separated && pair_independent_restored && pair_independent_protected && g_ram[0x1fb3]==initial_lives,
        "online independent views positively separate, restore actual history during rollback and preserve team lives");
    for(unsigned seat=0;seat<2;++seat)check((state.players[seat].body[0x27]&127)==(initial.players[seat].body[0x27]&127) &&
        !memcmp(state.players[seat].energy,initial.players[seat].energy,X2_COOP_ENERGY_BYTES),
        "online separate-view free combat preserves both private HP and all nine weapon reserves");
  }
  unsigned boss=0;
  if(zero_scene)pair_zero_finish(guest,&initial,&state);
  else if(door) {
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x23 && (g_ram[d+0x27]&127))boss=d;
    printf("PAIR_DOOR entrant=%u boss=%04x anchor=%u scene=%u/%u camera=%u,%u xy=%u,%u/%u,%u\n",door,boss,state.anchor,
        g_ram[0xd1],g_ram[0xd2],coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),
        coop_word(state.players[0].body+5),coop_word(state.players[0].body+8),
        coop_word(state.players[1].body+5),coop_word(state.players[1].body+8));
    check(boss && state.anchor==door-1,"online entrant opens the original doorway and streams its real boss");
    for(unsigned seat=0;seat<2;++seat) {
      unsigned x=coop_word(state.players[seat].body+5),left=coop_word(g_ram+0x1e5d);
      check(state.players[seat].body[0xe] && x>=left+12 && x+12<left+256,
          "online doorway returns both living players inside the original room");
    }
  } else {
    check(coop_word(state.players[1].body+5)>coop_word(initial.players[1].body+5),"remote seat moves its own native player");
    check(charge>=201 && beams && saber && menu==3,"online gameplay exercises original charge, beams, saber and both native menu owners");
    check(!X2CoopRuntimeMenuOwner() && !g_ram[0x1ed9] && state.anchor==initial.anchor,
        "both online native menus close and restore the original world owner");
  }
  snes_netplay_shutdown();snes_host_lobby_shutdown();X2NetplayShutdown();gi.netplay_mode_changed(0);
  pair_independent_probe=false;
  check(!X2CoopViewsIndependent() && X2Display_PresentationSeat()==-1,"online exit restores offline simulation and presentation policy");
  snes_mod_runtime_effective_set_c(plan,sizeof(plan));check(!strcmp(plan,offline),"peer restores its own offline plan");
  puts("X2 NETPLAY PAIR CHECKS PASSED");
}
#endif

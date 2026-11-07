/* NET-024: actual lobby/barrier teardown, a protected current-build offline
 * autosave, and a subsequent fresh desktop host (driven by the pair runner). */
typedef struct PairProgress {uint8_t *bytes;size_t n;char root[1024];} PairProgress;
static uint8_t *pair_progress_bytes(size_t *n) {
  FILE *f=fopen("saves/save0.sav","rb");check(f && !fseek(f,0,SEEK_END),"protected offline autosave opens");
  long length=ftell(f);check(length>0 && length<16*1024*1024 && !fseek(f,0,SEEK_SET),"protected offline autosave is bounded");
  uint8_t *p=malloc((size_t)length);check(p && fread(p,1,(size_t)length,f)==(size_t)length && !fclose(f),"protected offline autosave reads exactly");*n=(size_t)length;return p;
}
static void pair_teardown_config_baseline(void) {
  FILE *input=fopen("personal.ini","rb"),*output=fopen("personal-before.ini","wb");
  check(input && output,"original personal config baseline opens before entering netplay");
  uint8_t data[4096];size_t n;bool ok=true;
  while((n=fread(data,1,sizeof(data),input)))if(fwrite(data,1,n,output)!=n)ok=false;
  ok=ok && !ferror(input) && !ferror(output);ok=!fclose(input) && ok;ok=!fclose(output) && ok;
  check(ok,"original personal preferences capture exactly before temporary room changes");
}
static void pair_teardown_stage(void) {
  /* Same original boot/Start/stage-loader prerequisite as the accepted
   * launcher-startup checks. No controller, enrolment or movement result. */
  for(unsigned i=0;i<160;++i)frame(0);
  for(unsigned press=0;press<24 && (g_ram[0xd0]!=2 || g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++press) {
    for(unsigned i=0;i<6;++i)frame(SNES_PAD_START);for(unsigned i=0;i<120;++i)frame(0);
  }
  check(g_ram[0xd0]==2 && g_ram[0xd1]==4 && g_ram[0xd2]==4 && g_ram[0x9d9]==2,"teardown prerequisite enters native gameplay");
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=1;g_ram[0x1fae]=0;
  g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  for(unsigned i=0;i<3000 && (g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++i)frame(0);
  for(unsigned i=0;i<120;++i)frame(0);
  check(g_ram[0xd1]==4 && g_ram[0xd2]==4 && g_ram[0x9d9]==2 && (g_ram[0x9ff]&127),"teardown fixture has the real initialized stage1 player");
}
static PairProgress pair_teardown_progress(void) {
  PairProgress p={0};snprintf(p.root,sizeof(p.root),"%s",RtlSaveRoot());
  RtlReset(1);snes_mod_runtime_activate_plugins_c();check(!X2CoopSessionReady(),"offline baseline uses its saved disabled co-op choice");
  pair_teardown_stage();g_ram[X2_COOP_BODY+0x27]=(uint8_t)((g_ram[X2_COOP_BODY+0x27]&128)|7);
  check(RtlSaveSnapshot("saves/save0.sav"),"current native offline progress saves before entering the room");
  p.bytes=pair_progress_bytes(&p.n);
  printf("OFFLINE_BASELINE stage=%u x=%u y=%u hp=%u bytes=%zu\n",g_ram[0x1fad],coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),g_ram[X2_COOP_BODY+0x27]&127,p.n);fflush(stdout);return p;
}
static uint16_t pair_teardown_pad(void *ctx) {(void)ctx;return SNES_PAD_RIGHT;}
static void pair_teardown_escape(void *ctx,int *want_soft_exit) {if(*(int *)ctx)*want_soft_exit=1;}
static unsigned pair_teardown_disconnect(int guest,int leaver,const X2CoopContext *initial) {
  unsigned frames=0;int running=1,escape=0,saved=0;uint32_t began=SDL_GetTicks();
  SnesHostBarrierHooks hooks={0};hooks.capture_local_pad=pair_teardown_pad;hooks.poll_events=pair_teardown_escape;hooks.ctx=&escape;hooks.connect_timeout_ms=15000;
  while(running && SDL_GetTicks()-began<20000) {
    escape=guest==leaver && snes_netplay_sim_tick()>=64;
    if(snes_host_barrier_admit(1,&running,&hooks)) {
      NetplayReplayFrame(snes_netplay_published_inputs()|snes_netplay_active_mask(),snes_netplay_sim_tick());snes_netplay_finish_frame();++frames;
      if(!saved && frames>=32) {
        const char *expected=guest?"saves/netplay-x2-guest":"saves/netplay-x2-host";
        check(!strcmp(RtlSaveRoot(),expected),"actual title frame hook selects this peer's private save root");
        char path[1200];snprintf(path,sizeof(path),"%s/save0.sav",RtlSaveRoot());
        check(RtlSaveSnapshot(path),"actual online snapshot writes only under the title-selected private root");saved=1;
      }
    } else SDL_Delay(1);
    check(!snes_netplay_rb_desync_count(),"teardown gameplay has no digest fork");
  }
  check(!running && !snes_netplay_active() && snes_netplay_return_to_lobby_requested(),"real host barrier closes transport and requests return to lobby");
  X2CoopContext state=pair_context();
  check(frames>=24 && saved,"disconnect follows genuine active gameplay and a private current-state save");
  for(unsigned seat=0;seat<2;++seat)check(state.players[seat].status==X2_COOP_ALIVE &&
      coop_word(state.players[seat].body+5)>coop_word(initial->players[seat].body+5) &&
      (state.players[seat].previous_actions&0x100),"both actual native seats move and still hold online Right at disconnect");
  return frames;
}
static void pair_teardown_finish(RecompLauncherCGameInfo *gi,const RecompLauncherCNetplayCallbacks *np,
    PairProgress *progress,const char *offline,const char *x3,const char *kind,int guest,int leaver,unsigned frames) {
  if(np->in_lobby(np->ctx))check(!np->leave(np->ctx),"remaining waiting room leaves through its actual callback");
  snes_netplay_shutdown();snes_host_lobby_shutdown();X2NetplayShutdown();gi->netplay_mode_changed(0);
  check(!X2NetplayActive() && !snes_netplay_active() && !np->in_lobby(np->ctx),"offline return clears title, transport and waiting-room ownership");
  char plan[2048],source[4096];snes_mod_runtime_effective_set_c(plan,sizeof(plan));
  check(!strcmp(plan,offline),"teardown restores this peer's exact own offline plan");
  check(snes_mod_runtime_resource_path_c("megaman-x2.coop","coop","x3-rom",source,sizeof(source)) && !strcmp(source,x3),"teardown preserves the verified installation-local X3 path");
  check(!strcmp(RtlSaveRoot(),progress->root),"actual title shutdown restores the offline save root");
  size_t n=0;uint8_t *after=pair_progress_bytes(&n);
  check(n==progress->n && !memcmp(after,progress->bytes,n),"cancel/disconnect leaves the real offline autosave byte-identical");free(after);free(progress->bytes);
  printf("TEARDOWN_RESULT case=%s seat=%d leaver=%d frames=%u active=%d offline=restored save=unchanged source=local\n",kind,guest,leaver,frames,snes_netplay_active());
  puts("X2 NETPLAY TEARDOWN CHECKS PASSED");fflush(stdout);
}

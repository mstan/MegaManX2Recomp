/* NET-019: observe actual forward/replayed frames of the existing peer gate.
 * Observer state is never serialized or used to choose simulation inputs. */
static unsigned pair_zero_entrant,pair_zero_high,pair_zero_started,pair_zero_events[2],pair_zero_last;
static unsigned pair_zero_episode,pair_zero_loaded,pair_zero_lives;
static unsigned pair_zero_late[3],pair_zero_late_done;
static uint8_t *pair_zero_data;
static size_t pair_zero_size;
static uint16_t pair_zero_pad(unsigned tick,int seat) {
  /* Same native join/follower/Right and6-on/54-off B dialogue sequence as
   * test_zero_approach.py. No controller, actor or scene result is supplied. */
  uint16_t pad=0;
  if(tick<6)pad=seat==1?SNES_PAD_SELECT:0;
  else if(tick<96)pad=0;
  else if(tick<120)pad=pair_zero_entrant==2 && seat==0?SNES_PAD_RIGHT:0;
  else if(tick<480)pad=seat==(int)pair_zero_entrant-1?SNES_PAD_RIGHT:0;
  else if(tick<7680 && (tick-480)%60<6)pad=seat==(int)pair_zero_entrant-1?SNES_PAD_B:0;
  /* A short guest Select pulse is below the90-frame withdrawal hold and
   * is ignored during the native captured scene. Its true network row must
   * arrive late, so reconciliation restores the sampled scene phase. */
  if(seat==1)for(unsigned i=0;i<3;++i)
    if(pair_zero_late[i] && tick>=pair_zero_late[i] && tick<pair_zero_late[i]+3)pad|=SNES_PAD_SELECT;
  return pad;
}
static void pair_zero_delay(unsigned tick,int seat) {
  if(seat!=1)return;
  for(unsigned i=0;i<3;++i)if(pair_zero_late[i] && !(pair_zero_late_done&(1u<<i)) && tick>=pair_zero_late[i] && tick<pair_zero_late[i]+3) {
    pair_zero_late_done|=1u<<i;
    printf("PAIR_ZERO_DELAY peer=%d sample_tick=%u target=%u milliseconds=110\n",seat,tick,pair_zero_late[i]);fflush(stdout);
    SDL_Delay(110);
  }
}
static unsigned pair_zero_scene(X2CoopContext *state) {
  if(X2CoopRuntimeStateSave(pair_zero_data,pair_zero_size)!=pair_zero_size ||
      !X2CoopContextLoad(state,pair_zero_data+8,X2CoopContextSize()))check(false,"final-Zero peer observer decodes actual runtime state");
  return pair_zero_data[X2CoopContextSize()+180];
}
static void pair_zero_step(uint32_t inputs,uint32_t tick,bool replay) {
  X2CoopContext before,after;unsigned bs=pair_zero_scene(&before);
  if(replay && pair_zero_episode!=snes_netplay_rb_episode_count()) {
    pair_zero_episode=snes_netplay_rb_episode_count();
    unsigned loaded=0,owner=(bs&3)-1;
    bool rewind=pair_zero_started && tick<=pair_zero_high;
    if(rewind && owner+1==pair_zero_entrant && (bs&64)) {
      unsigned phase=before.players[owner^1].transport.phase;
      if(!(bs&128))loaded|=1;
      else loaded|=2;
      if(phase==4 || phase==5)loaded|=4;
    }
    if(rewind && !bs && ((pair_zero_events[0]|pair_zero_events[1])&8) && tick>pair_zero_last &&
        before.anchor==pair_zero_entrant-1 && before.players[0].status==X2_COOP_ALIVE &&
        before.players[1].status==X2_COOP_ALIVE && !before.players[0].transport.phase && !before.players[1].transport.phase)loaded|=8;
    pair_zero_loaded|=loaded;
    printf("PAIR_ZERO_LOAD episode=%u tick=%u previous_high=%u rewind=%u loaded=%u scene=%02x transports=%u/%u\n",pair_zero_episode,tick,pair_zero_high,rewind,loaded,bs,before.players[0].transport.phase,before.players[1].transport.phase);
  }
  NetplayReplayFrame(inputs,tick);
  unsigned as=pair_zero_scene(&after),scene=as?as:bs,event=0,owner=(scene&3)-1;
  if((as&64) && !(bs&64))event|=1;
  if((as&192)==192 && !(bs&128))event|=2;
  if(scene&64) {
    unsigned other=owner^1;
    if(owner<2 && after.players[other].transport.phase==4 && before.players[other].transport.phase!=4)event|=4;
    if((bs&64) && !as && owner<2 && !after.players[other].transport.phase)event|=8;
  }
  if(event) {
    printf("PAIR_ZERO_EVENT tick=%u replay=%u owner=%u events=%u scene=%02x/%02x transports=%u/%u HP=%u/%u\n",tick,replay,owner+1,event,bs,as,after.players[0].transport.phase,after.players[1].transport.phase,after.players[0].body[0x27]&127,after.players[1].body[0x27]&127);
    if(owner+1==pair_zero_entrant){pair_zero_events[replay]|=event;if(tick>pair_zero_last)pair_zero_last=tick;}
  }
  if(!pair_zero_started || tick>pair_zero_high)pair_zero_high=tick;
  pair_zero_started=1;
}
/* Only this entry point is registered with the actual RNet replay driver.
 * Replays can extend beyond the previously seen tick; callback identity,
 * rather than a tick maximum, determines transition attribution. */
static void pair_zero_replay(uint32_t inputs,uint32_t tick) {pair_zero_step(inputs,tick,true);}
static void pair_zero_forward(uint32_t inputs,uint32_t tick) {pair_zero_step(inputs,tick,false);}
static void pair_zero_prepare(unsigned entrant,const X2CoopContext *initial) {
  check(entrant>=1 && entrant<=2 && g_ram[0x1fad]==5 && g_ram[0x1fae]==4 &&
      g_ram[0xd1]==4 && g_ram[0xd2]==4 && initial->players[0].status==X2_COOP_ALIVE &&
      initial->players[1].status==X2_COOP_ABSENT,"final-Zero peers begin at the qualified pre-door native loader state");
  for(unsigned d=0xd18;d<0x10d8;d+=64)check(!g_ram[d] || (g_ram[d+10]!=8 && g_ram[d+10]!=0x68),"final-Zero peer fixture precedes actual encounter allocation");
  /* Earlier completed collection is the rescued-branch prerequisite, as in
   * the accepted offline route. Never write the scene/actor/return result. */
  memset(g_ram+0x1fd6,128,3);
  pair_zero_entrant=entrant;pair_zero_high=pair_zero_started=pair_zero_last=0;pair_zero_events[0]=pair_zero_events[1]=0;
  pair_zero_episode=~0u;pair_zero_loaded=0;pair_zero_lives=g_ram[0x1fb3];
  memset(pair_zero_late,0,sizeof(pair_zero_late));pair_zero_late_done=0;
  const char *late=getenv("MMX2_NETPLAY_ZERO_LATE");
  if(late)check(sscanf(late,"%u,%u,%u",pair_zero_late,pair_zero_late+1,pair_zero_late+2)==3 &&
      pair_zero_late[0]>120 && pair_zero_late[0]+8<pair_zero_late[1] && pair_zero_late[1]+8<pair_zero_late[2] && pair_zero_late[2]<7600,
      "final-Zero peer delays target three bounded input-sampling ticks");
  pair_zero_size=X2CoopRuntimeStateSize();pair_zero_data=malloc(pair_zero_size);check(pair_zero_data!=NULL,"final-Zero peer observer allocates");
  X2CoopContext state;check(!pair_zero_scene(&state),"final-Zero ownership starts unset before frame0");
}
static void pair_zero_finish(int guest,const X2CoopContext *initial,const X2CoopContext *state) {
  X2CoopContext current;unsigned scene=pair_zero_scene(&current),actor=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)actor+=g_ram[d] && g_ram[d+10]==0x68;
  printf("PAIR_ZERO_RESULT peer=%d entrant=%u forward=%u replayed=%u loaded=%u last=%u confirmed=%u scene=%u actor=%u status=%u/%u transport=%u/%u HP=%u/%u xy=%u,%u/%u,%u lives=%u/%u\n",guest,pair_zero_entrant,pair_zero_events[0],pair_zero_events[1],pair_zero_loaded,pair_zero_last,snes_netplay_rb_confirmed_through(),scene,actor,state->players[0].status,state->players[1].status,state->players[0].transport.phase,state->players[1].transport.phase,state->players[0].body[0x27]&127,state->players[1].body[0x27]&127,coop_word(state->players[0].body+5),coop_word(state->players[0].body+8),coop_word(state->players[1].body+5),coop_word(state->players[1].body+8),g_ram[0x1fb3],pair_zero_lives);
  check((pair_zero_events[0]|pair_zero_events[1])==15 && snes_netplay_rb_confirmed_through()>pair_zero_last,"peer confirms all final-Zero scene transitions; pair verifier requires restored-phase coverage");
  check(state->anchor==pair_zero_entrant-1 && !scene && !actor && !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63] && g_ram[0x1fb3]==pair_zero_lives,"final-Zero peers complete the native scene without an actor, control lock or lost life");
  for(unsigned p=0;p<2;++p)check(state->players[p].status==X2_COOP_ALIVE && !state->players[p].transport.phase &&
      state->players[p].body[0xe] && (state->players[p].body[0x27]&127)==(initial->players[p].body[0x27]&127) &&
      !memcmp(state->players[p].energy,initial->players[p].energy,X2_COOP_ENERGY_BYTES),"actual peer final-Zero return preserves both visible players and private HP/reserves");
  for(unsigned p=0;p<2;++p) {
    unsigned x=coop_word(state->players[p].body+5),left=coop_word(g_ram+0x1e5d);
    check(x>=left+12 && x+12<left+256,"final-Zero peer return retains both actors inside the original room");
  }
  free(pair_zero_data);pair_zero_data=NULL;
}

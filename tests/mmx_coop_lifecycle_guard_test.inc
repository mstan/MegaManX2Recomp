/* LIF-005: actual simultaneous Select requests, offscreen returns, and
 * genuine contact death. Only positions, damage protection and fatal HP
 * prerequisites are assisted; no roster/death/transport outcome is assigned. */
static unsigned coop_guard_living(void) {
  unsigned alive=0;for(unsigned seat=0;seat<2;++seat)
    alive+=coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase &&
        coop_hurt_body(seat)[1]==2 && coop_hurt_body(seat)[0x0e] && (coop_hurt_body(seat)[0x27]&127)!=0;
  return alive;
}
static unsigned coop_fallen_target_seen;
static struct {
  bool active,pending,nearer;unsigned enemy,kind,sub,record,victim,survivor,s,phase,closer;
  unsigned entries[2],reads[2],returns[2];
} coop_fallen_target;
static void coop_fallen_target_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_fallen_target.active || cpu->D!=coop_fallen_target.enemy)return;
  unsigned at=pc&0x7fffff,d=cpu->D;
  bool entry=at==0x00d1cd || at==0x00d1f1;
  bool ending=at==0x00d1d0 || at==0x00d1f4;
  if(!entry && !ending && at!=0x08d752)return;
  if(entry) {
    if(!g_ram[d] || g_ram[d+10]!=coop_fallen_target.kind || g_ram[d+11]!=coop_fallen_target.sub ||
        coop_word(g_ram+d+12)!=coop_fallen_target.record)return;
    const X2CoopViewState *views=X2CoopViewsState();unsigned bit=1u<<coop_fallen_target.survivor;
    if(!X2CoopViewsIndependent() || !X2CoopRuntimeActive() || X2CoopRuntimeMenuOwner() ||
        g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x1f24] || g_ram[0x1f63] || X2CoopRuntimeController()->pass ||
        !(views->valid&bit) || !(views->camera_valid&bit) || views->stage!=g_ram[0x1fad] ||
        g_ram[d+10]==0x4d || g_ram[d+10]==0x68 || (g_ram[d+10]==0x34 && g_ram[d+0x3f]))
      check(false,"actual native actor dispatch reaches the enabled independent AI wrapper outside script/menu/controller bypasses");
    const uint8_t *fallen=coop_hurt_body(coop_fallen_target.victim),*living=coop_hurt_body(coop_fallen_target.survivor);
    if(coop_context.players[coop_fallen_target.victim].status!=X2_COOP_FALLEN || (fallen[0x27]&127))
      check(false,"independent target exclusion starts from the actual native contact fatality");
    int64_t fx=(int)coop_word(fallen+5)-(int)coop_word(g_ram+d+5),fy=(int)coop_word(fallen+8)-(int)coop_word(g_ram+d+8);
    int64_t lx=(int)coop_word(living+5)-(int)coop_word(g_ram+d+5),ly=(int)coop_word(living+8)-(int)coop_word(g_ram+d+8);
    coop_fallen_target.nearer=fx*fx+fy*fy<lx*lx+ly*ly;
    coop_fallen_target.phase=!fallen[0xe];coop_fallen_target.s=cpu->S;coop_fallen_target.pending=true;
    ++coop_fallen_target.entries[coop_fallen_target.phase];
  } else if(!coop_fallen_target.pending || (ending && cpu->S!=coop_fallen_target.s))return;
  const uint8_t *body=g_ram+X2_COOP_BODY;unsigned survivor=coop_fallen_target.survivor;
  if(coop_context.current!=survivor || coop_context.anchor!=survivor ||
      coop_context.players[survivor].status!=X2_COOP_ALIVE || !(body[0x27]&127) || !body[0xe] ||
      body[0x30] || body[0x6e] || body[0xa3] || coop_context.players[survivor].transport.phase)
    check(false,"actual independent native hostile dispatch, player read and caller return use the eligible living survivor");
  if(at==0x08d752) {++coop_fallen_target.reads[coop_fallen_target.phase];coop_fallen_target.closer+=coop_fallen_target.nearer;}
  if(ending) {++coop_fallen_target.returns[coop_fallen_target.phase];coop_fallen_target.pending=false;}
}
static void coop_lifecycle_guard_check(const void *ready,size_t n,unsigned enemy) {
  bool targets=getenv("MMX2_INDEPENDENT_FALLEN_TARGET_PROBE")!=NULL,prior_independent=X2CoopViewsIndependent();
  if(targets) {
    const unsigned sites[]={0x00d1cd,0x00d1d0,0x00d1f1,0x00d1f4,0x08d752};
    for(unsigned i=0;i<sizeof(sites)/sizeof(sites[0]);++i)
      check(interp_bridge_add_pre_opcode_hook(sites[i],coop_fallen_target_observe),"fallen target gate observes existing native actor and player-read boundaries");
  }
  for(unsigned lane=0;!targets && lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,n),"Select guard restores both actual living seats");
    unsigned lives=g_ram[0x1fb3],offscreen=0,departed=0;
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *body=coop_hurt_body(seat);unsigned x=lane?(seat==lane-1?96:400):128+seat*7;
      coop_place(body,x,943);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);body[0x28]=128;
    }
    if(!lane)for(unsigned i=0;i<32;++i)frame(0);
    for(unsigned tick=0;tick<240;++tick) {
      int left=(int)coop_word(g_ram+0x1e5d)-g_ws_extra,right=(int)coop_word(g_ram+0x1e5d)+256+g_ws_extra;
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *body=coop_hurt_body(seat);body[0x28]=128;
        int x=(int)coop_word(body+5);offscreen+=coop_context.players[seat].status==X2_COOP_ALIVE && (x+16<left || x-16>=right);
      }
      frame(SNES_PAD_SELECT|(SNES_PAD_SELECT<<12));
      if(!coop_guard_living() || g_ram[0x1fb3]!=lives)check(false,"simultaneous Select cannot remove the last living playable actor or spend a team life");
      departed+=coop_context.players[0].status==X2_COOP_ABSENT || coop_context.players[1].status==X2_COOP_ABSENT;
      if(tick==120)coop_combat_replay("simultaneous Select and negative return guards retain actual rollback");
    }
    if(!lane)check(coop_context.players[0].status==X2_COOP_ABSENT && coop_context.players[1].status==X2_COOP_ALIVE,
        "simultaneous eligible withdrawals resolve once and retain the other playable seat");
    else check(offscreen,"negative Select case includes an actual offscreen living body in the adaptive viewport");
    printf("Native Select guard: roster=%u lane=%u offscreen_samples=%u absent_samples=%u statuses=%u/%u owner=%u lives=%u/%u\n",
        coop_context.players[0].character,lane,offscreen,departed,coop_context.players[0].status,coop_context.players[1].status,coop_context.anchor,g_ram[0x1fb3],lives);
  }
  for(unsigned victim=0;victim<2;++victim) {
    check(RtlLoadSnapshotFromMemory(ready,n),"fallen Select guard restores its actual damaging enemy");
    unsigned survivor=victim^1,lives=g_ram[0x1fb3],ex=coop_word(g_ram+enemy+5),ey=coop_word(g_ram+enemy+8);
    uint8_t *body=coop_hurt_body(victim);body[0x27]=1;body[0x28]=0;coop_place(body,ex,ey);
    coop_place(coop_hurt_body(survivor),ex-80,ey);coop_hurt_body(survivor)[0x28]=128;
    unsigned waited=0;for(;waited<64 && coop_context.players[victim].status==X2_COOP_ALIVE;++waited)frame(0);
    check(coop_context.players[victim].status==X2_COOP_FALLEN && coop_context.players[survivor].status==X2_COOP_ALIVE,
        "real original enemy contact supplies a fallen teammate without a death/result assignment");
    uint16_t energy_before[2][9]={{0}};unsigned survivor_hp=coop_hurt_body(survivor)[0x27]&127;
    if(targets) {
      X2CoopViewsConfigure(true);memset(&coop_fallen_target,0,sizeof(coop_fallen_target));
      unsigned initialized=0;
      for(;initialized<16;++initialized) {
        const X2CoopViewState *views=X2CoopViewsState();unsigned bit=1u<<survivor;
        if((views->valid&bit) && (views->camera_valid&bit))break;
        coop_hurt_body(survivor)[0x28]=128;frame(0);
      }
      check(initialized<16,"actual native updates initialize the surviving independent view before AI target observations");
      coop_fallen_target.enemy=enemy;coop_fallen_target.kind=g_ram[enemy+10];coop_fallen_target.sub=g_ram[enemy+11];
      coop_fallen_target.record=coop_word(g_ram+enemy+12);coop_fallen_target.victim=victim;coop_fallen_target.survivor=survivor;
      coop_fallen_target.active=true;
      check(g_ram[enemy] && (g_ram[enemy+0x27]&127),"same native fatal-contact hostile remains alive for independent AI decisions");
      for(unsigned seat=0;seat<2;++seat)for(unsigned w=0;w<9;++w) {
        const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
        energy_before[seat][w]=coop_word(e+w*2)&0x3fff;
      }
    }
    unsigned dying=0,finished=0;
    for(unsigned tick=0;tick<180;++tick) {
      coop_hurt_body(survivor)[0x28]=128;body=coop_hurt_body(victim);
      dying+=body[2]==0x0c && body[0x0e]!=0;finished+=body[2]==0x0c && body[0x0e]==0;
      frame(SNES_PAD_SELECT|(SNES_PAD_SELECT<<12));
      if(coop_context.players[victim].status!=X2_COOP_FALLEN || coop_context.players[survivor].status!=X2_COOP_ALIVE ||
          coop_context.anchor!=survivor || !coop_guard_living() || g_ram[0x1fb3]!=lives)
        check(false,"fallen/dying Select cannot revive a victim or withdraw its sole survivor");
      if(tick==8 || tick==120) {
        bool active=coop_fallen_target.active;coop_fallen_target.active=false;
        coop_combat_replay("native dying/fallen request guards preserve actual rollback");coop_fallen_target.active=active;
      }
    }
    printf("Native fallen Select guard: roster=%u victim=%u death_updates=%u dying_samples=%u finished_samples=%u owner=%u lives=%u/%u final_body=%02x/%02x/%u\n",
        coop_context.players[0].character,victim,waited,dying,finished,coop_context.anchor,g_ram[0x1fb3],lives,body[2],body[3],body[0x0e]);
    check(dying && finished,"request guards cover both the actual death presentation and its completed fallen state");
    if(targets) {
      unsigned completed=0;for(;completed<16 && coop_fallen_target.pending;++completed) {coop_hurt_body(survivor)[0x28]=128;frame(0);}
      coop_fallen_target.active=false;
      printf("Native independent fallen target: roster=%u victim=%u survivor=%u hostile=%04x class=%02x/%02x nearer_fallen=%u entries=%u/%u native_reads=%u/%u returns=%u/%u pending=%u owner=%u lives=%u/%u\n",
          coop_context.players[0].character,victim,survivor,enemy,coop_fallen_target.kind,coop_fallen_target.sub,coop_fallen_target.closer,
          coop_fallen_target.entries[0],coop_fallen_target.entries[1],coop_fallen_target.reads[0],coop_fallen_target.reads[1],
          coop_fallen_target.returns[0],coop_fallen_target.returns[1],coop_fallen_target.pending,coop_context.anchor,g_ram[0x1fb3],lives);
      check(coop_fallen_target.closer && coop_fallen_target.entries[0] && coop_fallen_target.entries[1] &&
          (coop_fallen_target.reads[0] || coop_fallen_target.reads[1]) &&
          !coop_fallen_target.pending && coop_fallen_target.entries[0]==coop_fallen_target.returns[0] &&
          coop_fallen_target.entries[1]==coop_fallen_target.returns[1] && g_ram[0x1fb3]==lives &&
          (coop_hurt_body(survivor)[0x27]&127)==survivor_hp && !(coop_hurt_body(victim)[0x27]&127),
          "actual native AI reads the living survivor with a nearer fallen body and dispatches/returns across visible and completed death states");
      for(unsigned seat=0;seat<2;++seat)for(unsigned w=0;w<9;++w) {
        const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
        check((coop_word(e+w*2)&0x3fff)==energy_before[seat][w],"native fallen-target decisions retain both private weapon reserves and fractions");
      }
      coop_fallen_target_seen|=1u<<(coop_context.players[0].character*2+victim);
      X2CoopViewsConfigure(prior_independent);
    }
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"Select guard restores its untouched original encounter");
}

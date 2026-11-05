/* DMG-005: native hurt with the same body and verified X3 Zero collision shape. */
#include "x2_zero_geometry.h"
typedef struct CoopHurtSample {
  uint8_t body[0x110];
  unsigned completed;
} CoopHurtSample;
static bool coop_hurt_observing,coop_hurt_stock;
static unsigned coop_hurt_victim,coop_hurt_completed,coop_hurt_onset,coop_hurt_initial_hp;
static CoopHurtSample *coop_hurt_samples;
static void coop_hurt_complete(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(coop_hurt_observing && cpu->D==X2_COOP_BODY &&
      (coop_hurt_stock || coop_context.current==coop_hurt_victim)) {
    if(coop_hurt_completed<160) {
      memcpy(coop_hurt_samples[coop_hurt_completed].body,g_ram+X2_COOP_BODY,0x110);
      coop_hurt_samples[coop_hurt_completed].completed=coop_hurt_completed+1;
    }
    if(!coop_hurt_onset && (g_ram[X2_COOP_BODY+0x27]&127)<coop_hurt_initial_hp)coop_hurt_onset=coop_hurt_completed+1;
    ++coop_hurt_completed;
  }
}
static uint8_t *coop_hurt_body(unsigned seat) {
  return seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
}
static void coop_hurt_check(const void *ready,size_t n,unsigned enemy) {
  check(interp_bridge_add_pre_opcode_hook(0x0894c1,coop_hurt_complete),"native hurt completion observation registers");
  const size_t cap=2u*1024u*1024u;uint8_t *prepared=malloc(cap);
  check(prepared!=NULL,"native hurt comparison snapshot allocates");
  /* Start with opposite contact sides, both seats, and actual teammate death.
   * No hurt action, immunity, knockback or visibility result is supplied. */
  for(unsigned victim=0;victim<2;++victim)for(unsigned fallen=0;fallen<4;++fallen)for(unsigned side=0;side<2;++side) {
    check(RtlLoadSnapshotFromMemory(ready,n),"native hurt case restores its loaded damaging enemy");
    unsigned other=victim^1,lives=g_ram[0x1fb3];
    for(unsigned tick=0;tick<32;++tick) {
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=coop_hurt_body(seat);coop_place(b,coop_word(g_ram+enemy+5)-80-seat*16,coop_word(g_ram+enemy+8));b[0x28]=128;
      }
      frame(0);
    }
    if(fallen==1) {
      coop_hurt_body(other)[0x27]=129;coop_hurt_body(other)[0x28]=0;
      unsigned tick=0;
      for(;tick<120 && coop_context.players[other].status==X2_COOP_ALIVE;++tick) {
        uint8_t *b=coop_hurt_body(other);coop_place(b,coop_word(g_ram+enemy+5),coop_word(g_ram+enemy+8));
        memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);frame(0);
      }
      check(tick<120 && coop_context.players[other].status==X2_COOP_FALLEN &&
          coop_context.players[victim].status==X2_COOP_ALIVE && g_ram[0x1fb3]==lives,
          "actual hostile contact supplies the teammate death before survivor hurt");
    }
    uint8_t *b=coop_hurt_body(victim);b[0x27]=(uint8_t)(128|g_ram[0x1fd1]);b[0x28]=0;
    coop_place(b,coop_word(g_ram+enemy+5)+(side?8:-8),coop_word(g_ram+enemy+8));
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
    X2CoopContextCapture(&coop_context,g_ram);
    uint8_t original_body[0x110];memcpy(original_body,b,sizeof(original_body));
    size_t size=RtlSaveSnapshotToMemory(prepared,cap);check(size!=0,"actual hurt prerequisite saves before contact");
    CoopHurtSample samples[2][160];unsigned start_hp=original_body[0x27]&127,hurt_at[2]={0},visible[2]={0},hidden[2]={0},motion[2]={0},hits[2]={0},frames[2]={0},onset[2]={0},post_hurt_states=0;
    /* 0=living peer,1=peer already dead,2/3=actual peer death requested
     * after8 recoil or40 protection updates of the victim's first hurt. */
    unsigned profile_steps=144,death_at=0,death_action=255,death_timer=0;
    bool peer_kill_armed=false;
    uint8_t native_energy[18];
    X2ZeroGeometry reference_shape={0};
    bool zero=coop_context.players[victim].character==X2_COOP_ZERO;
    unsigned initial_energy[2][18];for(unsigned seat=0;seat<2;++seat)for(unsigned i=0;i<18;++i)initial_energy[seat][i]=coop_context.players[seat].energy[i];
    for(unsigned lane=0;lane<2;++lane) {
      check(RtlLoadSnapshotFromMemory(prepared,size),"hurt lane restores the same pre-contact world");
      if(!lane) {
        check(X2CoopRuntimeDetach(),"hurt reference uses the original single-player controller");
        check(X2ZeroGeometryInit(&reference_shape,g_snes->cart->rom,g_snes->cart->romImageSize) &&
            X2ZeroGeometrySelect(&reference_shape,zero),
            "detached native hurt uses the same independently verified X3 Zero collision geometry");
        memcpy(g_ram+X2_COOP_BODY,original_body,sizeof(original_body));X2CoopControllerSetRoutingEnabled(true);
      }
      coop_hurt_stock=!lane;coop_hurt_victim=victim;coop_hurt_completed=coop_hurt_onset=0;coop_hurt_initial_hp=start_hp;coop_hurt_samples=samples[lane];coop_hurt_observing=true;
      bool replayed=false;
      for(;(!coop_hurt_onset || coop_hurt_completed<coop_hurt_onset+143) && frames[lane]<300;++frames[lane]) {
        b=lane?coop_hurt_body(victim):g_ram+X2_COOP_BODY;
        if(coop_hurt_onset && coop_hurt_completed>=coop_hurt_onset+99) {
          coop_place(b,coop_word(g_ram+enemy+5)+(side?8:-8),coop_word(g_ram+enemy+8));
          memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        }
        if(lane && fallen>=2 && coop_hurt_onset &&
            coop_hurt_completed>=coop_hurt_onset-1+(fallen==2?8u:40u) &&
            coop_context.players[other].status==X2_COOP_ALIVE) {
          uint8_t *peer=coop_hurt_body(other);
          if(!peer_kill_armed) {peer[0x27]=129;peer[0x28]=0;peer_kill_armed=true;}
          coop_place(peer,coop_word(g_ram+enemy+5),coop_word(g_ram+enemy+8));
          memcpy(peer+0x22,peer+5,2);memcpy(peer+0x24,peer+8,2);
        }
        frame(0);
        if(lane && fallen>=2 && !death_at && coop_context.players[other].status==X2_COOP_FALLEN) {
          b=coop_hurt_body(victim);death_at=coop_hurt_completed-coop_hurt_onset+1;
          death_action=b[2];death_timer=b[0x6b];
        }
        if(lane && coop_hurt_completed>=8 && !replayed && (fallen<2 || death_at)) {
          coop_hurt_observing=false;coop_combat_replay("actual hurt immunity and knockback survive rollback");coop_hurt_observing=true;replayed=true;
        }
      }
      coop_hurt_observing=false;
      onset[lane]=coop_hurt_onset;
      check(onset[lane] && onset[lane]<=16 && coop_hurt_completed>=onset[lane]+143,
          "actual contact supplies144 completed native hurt updates despite different geometry/contact onset and display-frame lag");
      if(!lane && fallen>=2) {
        /* Compare the entire original first reaction/protection interval.
         * Re-contact after the ownership handoff is required as an actual
         * second hit, independently of its contact-sampling phase. */
        for(unsigned tick=1;tick<100;++tick) {
          const uint8_t *q=samples[0][onset[0]-1+tick].body;
          if(q[2]!=0x0e && !q[0x28] && !q[0x30] && !q[0x6b]) {profile_steps=tick+1;break;}
        }
        check(profile_steps<100,"native reference reaches actual protection expiry before re-contact");
      }
      unsigned previous_hp=start_hp;
      for(unsigned tick=0;tick<144;++tick) {
        b=samples[lane][onset[lane]-1+tick].body;
        if(lane && tick<profile_steps) {
          static const unsigned fields[]={2,3,0x0e,0x27,0x28,0x30,0x6b,0x88,0x8a};
          const uint8_t *original=samples[0][onset[0]-1+tick].body;
          bool hurting=b[2]==0x0e || original[2]==0x0e;
          if(!hurting && (b[2]!=original[2] || b[3]!=original[3]))++post_hurt_states;
          /* Compare the native hurt phase, not later terrain-dependent
           * idle/air states. HP's high bit is HUD bookkeeping, not health. */
          for(unsigned i=0;i<sizeof(fields)/sizeof(*fields);++i) {
            if(fields[i]<=3 && !hurting)continue;
            if(((b[fields[i]]^original[fields[i]])&(fields[i]==0x27?127:255))!=0) {
            printf("native completed-hurt mismatch: roster=%u victim=%u fallen=%u side=%u update=%u field=%02x coop=%02x stock=%02x frames=%u/%u\n",
                coop_context.players[0].character,victim,fallen,side,tick+1,fields[i],b[fields[i]],samples[0][onset[0]-1+tick].body[fields[i]],frames[1],frames[0]);
            check(false,"co-op hurt phases, HP, immunity and flicker match completed native stock updates");
            }
          }
          if(hurting && memcmp(b+0x1a,original+0x1a,2))check(false,"every native recoil update retains its original signed horizontal knockback");
          if(tick<12 && memcmp(b+0x1a,samples[0][onset[0]-1+tick].body+0x1a,4))check(false,"initial co-op hurt knockback velocity matches native stock");
        }
        if((b[0x27]&127)<previous_hp) {++hits[lane];if(!hurt_at[lane])hurt_at[lane]=tick+1;}
        previous_hp=b[0x27]&127;
        if(tick<profile_steps && hurt_at[lane] && (b[0x28] || b[0x30] || b[0x6b])) {
          visible[lane]+=b[0xe]!=0;hidden[lane]+=b[0xe]==0;motion[lane]+=coop_word(b+0x1a)!=0;
        }
      }
      if(!lane) {
        memcpy(native_energy,g_ram+X2_COOP_ENERGY,sizeof(native_energy));
        check(X2ZeroGeometrySelect(&reference_shape,false),"native collision ROM tables restore before co-op reattachment");
        check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"hurt reference restores co-op attachment");
      }
    }
    if(fallen>=2)check(death_at && coop_context.players[other].status==X2_COOP_FALLEN &&
        (fallen==2?death_action==0x0e:death_action!=0x0e && death_timer!=0),
        "native contact actually kills the peer during the victim's recoil or protection blink");
    printf("native hurt continuity: roster=%u victim=%u kind=%u actual_death=%u action=%02x timer=%u compared_updates=%u\n",
        coop_context.players[0].character,victim,fallen,death_at,death_action,death_timer,profile_steps);
    printf("native hurt comparison: roster=%u victim=%u fallen=%u side=%u hit=%u/%u visible=%u/%u hidden=%u/%u motion=%u/%u hits=%u/%u frames=%u/%u contact_onset=%u/%u onset_y=%u/%u post_hurt_states=%u lives=%u/%u\n",
        coop_context.players[0].character,victim,fallen,side,hurt_at[0],hurt_at[1],visible[0],visible[1],hidden[0],hidden[1],motion[0],motion[1],hits[0],hits[1],frames[0],frames[1],onset[0],onset[1],coop_word(samples[0][onset[0]-1].body+8),coop_word(samples[1][onset[1]-1].body+8),post_hurt_states,g_ram[0x1fb3],lives);
    check(hurt_at[0] && hurt_at[0]==hurt_at[1] && visible[0] && hidden[0] && motion[0] &&
        visible[0]==visible[1] && hidden[0]==hidden[1] && motion[0]==motion[1] && hits[0]>=2 && hits[0]==hits[1] && g_ram[0x1fb3]==lives,
        "either native hurt direction retains immunity, visible flicker, knockback and team lives after teammate death");
    for(unsigned seat=0;seat<2;++seat)for(unsigned i=0;i<18;++i)
      if(coop_context.players[seat].energy[i]!=(seat==victim?native_energy[i]:initial_energy[seat][i]))
        check(false,"native hurt retains the original recipient's energy response and preserves the other inventory");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"hurt comparison restores the untouched source world");free(prepared);
}

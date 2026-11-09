/* Run the shared real-ROM state checks with the desktop timing contract. */
#define main MmxStateChecksMain
#ifndef MMX_SHARED_STATE_RUNTIME
#define MMX_SHARED_STATE_RUNTIME "../snesrecomp/runner/tests/mmx_state_runtime.c"
#endif
#include MMX_SHARED_STATE_RUNTIME
#undef main
#include "x2_coop_runtime.h"
#include "x2_coop_session.h"
#include "x2_netplay.h"
#include "x2_display.h"
#include "x2_coop_terrain.h"
#include "x2_coop_shot_art.h"
#include "x2_coop_view.h"
#include "snes/interp_bridge.h"
#include "x2_zero_animation.h"
#include "snes/cart.h"
static X2CoopContext coop_context;
static unsigned coop_entries, coop_returns;
static unsigned coop_animation_starts;
static unsigned coop_zero_chr_skipped;
static unsigned coop_partner_terrain;
static unsigned coop_zero_geometry;
static unsigned coop_partner_objects,coop_partner_shots;
static unsigned coop_partner_contact,coop_enemy;
static unsigned coop_native_terrain_queries;
static unsigned coop_damage_source_slot,coop_damage_source_calls[2];
static unsigned coop_item_probe_slot,coop_item_side[2],coop_item_updates,coop_world_updates;
static uint8_t coop_unmapped_sequences[32];
static X2ZeroAssets *coop_zero_assets;
static X2ZeroAnimationMap coop_zero_map;
static void coop_zero_chr(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(coop_zero_assets && cpu->D==X2_COOP_BODY &&
      coop_context.players[coop_context.current].character==X2_COOP_ZERO) {
    ++coop_zero_chr_skipped;
  }
}
static unsigned coop_word(const uint8_t *p) { return p[0]|(unsigned)p[1]<<8; }
static bool coop_spike_observing;
static unsigned coop_spike_fatal_samples[2];
static void coop_spike_terrain_end(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(!coop_spike_observing || cpu->D!=X2_COOP_BODY || g_ram[X2_COOP_BODY+0x26]!=0x7f)return;
  int type=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
      (int)coop_word(g_ram+X2_COOP_BODY+5),(int)coop_word(g_ram+X2_COOP_BODY+8)+17);
  if(type==0x3f)++coop_spike_fatal_samples[X2CoopRuntimeAttached()?coop_context.current:0];
}
static void coop_terrain_query(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(!X2CoopControllerRoutingEnabled())return;
  int type=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
                             (int)coop_word(g_ram),(int)coop_word(g_ram+2));
  /* Native scripted beam-out can query negative world Y through uint16.
   * Safe enrollment deliberately rejects those out-of-map coordinates;
   * equivalence with the original lookup is required inside the map. */
  if(coop_word(g_ram)>=8192 || coop_word(g_ram+2)>=8192) {
    check(type==-1,"safe landing query rejects original out-of-map script coordinates");
    return;
  }
  if(type!=(cpu->A&63)) {
    printf("native terrain mismatch: xy=%u,%u helper=%d native=%u table=%02x:%04x scene=%u/%u stage=%u active=%u current=%u cpu=%02x/%02x/%04x\n",
        coop_word(g_ram),coop_word(g_ram+2),type,cpu->A&63,g_ram[0x9c4],coop_word(g_ram+0x9c2),
        g_ram[0xd1],g_ram[0xd2],g_ram[0x1fad],X2CoopRuntimeActive(),coop_context.current,cpu->DB,cpu->P,cpu->D);
    check(0,"landing query matches the original X2 collision lookup");
  }
  ++coop_native_terrain_queries;
}
static void coop_contact_observe(CpuState *cpu,uint32_t pc) {
  if(coop_context.current==1)++coop_partner_contact;
  unsigned d=cpu->D;
  if((pc&65535)==0xd752 && d==coop_damage_source_slot)++coop_damage_source_calls[coop_context.current];
  if((pc&65535)==0xd752 && d>=0xd18 && d<0x10d8 && !((d-0xd18)%64) &&
      g_ram[d] && (g_ram[d+0x27]&127) && g_ram[d+0x26] && !(g_ram[d+0x26]&128))
    coop_enemy=d;
}
static void coop_place(uint8_t *body,unsigned x,unsigned y) {
  body[5]=(uint8_t)x;body[6]=(uint8_t)(x>>8);
  body[8]=(uint8_t)y;body[9]=(uint8_t)(y>>8);
}
static void coop_item_side_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(cpu->D==coop_item_probe_slot && X2CoopRuntimeActive())++coop_item_side[coop_context.current];
}
static void coop_item_update_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_item_probe_slot)return;
  if((pc&65535)==0xce73)++coop_world_updates;
  else if(cpu->D==coop_item_probe_slot)++coop_item_updates;
}
static void coop_combat_replay(const char *name);
static void coop_view_native_step(unsigned input,bool stock);
static void coop_special_art_sample(unsigned seat,unsigned stats[5],bool uppercut);
static void coop_shoryuken_check(const void *ready,size_t n);
static void coop_giga_target_check(const void *ready,size_t n,unsigned target);
static void coop_vehicle_picture(const char *path);
static void coop_visible_death_art(unsigned victim,bool team);
static void coop_scene_art_sample(unsigned seat,unsigned stats[7]);
static void coop_midpoint_check(void);
static void coop_death_overlap_check(const void *ready,size_t n,unsigned enemy);
static void coop_rabbit_check(void);
static unsigned coop_zero_movement_input(unsigned tick);
#include "mmx_coop_interaction_test.inc"
#include "mmx_coop_hurt_test.inc"
#include "mmx_coop_head_contact_test.inc"
#include "mmx_coop_crystal_time_test.inc"
#include "mmx_coop_shared_hit_test.inc"
#include "mmx_coop_mine_owner_test.inc"
static int coop_checkpoint=-1;
static void coop_checkpoint_assist(CpuState *cpu,uint32_t pc) {
  (void)cpu;(void)pc;
  if(coop_checkpoint>=0) {g_ram[0x1fb4]=(uint8_t)coop_checkpoint;coop_checkpoint=-1;}
}
#include "mmx_coop_crystal_rider_test.inc"
static void coop_bubble_owner_check(unsigned enemy);
static void coop_lifecycle_guard_check(const void *ready,size_t n,unsigned enemy);
static void coop_zero_state_locks_check(const void *ready,size_t n,unsigned enemy);
static void coop_contact_check(void) {
  /* Reach a real loaded enemy through normal world updates. Teleport only
   * the disposable test bodies for the contact; never write its damage, HP,
   * overlap return or the player's damage/invulnerability/result flags. */
  /* Earlier cases can restore a different world into these slot addresses.
   * Reacquire through actual contact updates rather than reuse an observer. */
  coop_enemy=0;
  for(unsigned i=0;i<300 && !coop_enemy;++i)frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
  check(coop_enemy && g_ram[coop_enemy],"original stage spawns a damaging enemy");
  unsigned ex=coop_word(g_ram+coop_enemy+5),ey=coop_word(g_ram+coop_enemy+8);
  unsigned hp1=g_ram[X2_COOP_BODY+0x27]&127,hp2=coop_context.players[1].body[0x27]&127;
  printf("co-op contact fixture: slot=%04x class=%u position=%u,%u hp=%u damage=%u seats=%u,%u\n",
      coop_enemy,g_ram[coop_enemy+10],ex,ey,g_ram[coop_enemy+0x27]&127,g_ram[coop_enemy+0x26],hp1,hp2);
  coop_place(g_ram+X2_COOP_BODY,ex-80,ey);
  coop_place(coop_context.players[1].body,ex,ey);
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);
  check(ready!=NULL,"fatal-contact fixture snapshot allocates");
  size_t n=RtlSaveSnapshotToMemory(ready,cap);check(n>0,"real enemy contact setup saves");
  if(getenv("MMX2_HEAD_CONTACT_PROBE")) {coop_head_contact_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_LIFECYCLE_GUARD_PROBE")) {coop_lifecycle_guard_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_ZERO_STATE_LOCK_PROBE")) {coop_zero_state_locks_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_BUBBLE_OWNER_PROBE")) {coop_bubble_owner_check(coop_enemy);free(ready);return;}
  if(getenv("MMX2_CRYSTAL_TIME_PROBE")) {coop_crystal_time_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_MINE_OWNER_PROBE")) {coop_mine_owner_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_SHARED_HIT_PROBE")) {coop_shared_hit_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_CRYSTAL_RIDER_PROBE") || getenv("MMX2_CRYSTAL_LADDER_SOURCE") || getenv("MMX2_CRYSTAL_CALLER_PROBE")) {coop_crystal_rider_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_HURT_PROBE")) {coop_hurt_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_HURT_CHARGE_PROBE")) {coop_hurt_charge_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_DEATH_OVERLAP_PROBE")) {coop_death_overlap_check(ready,n,coop_enemy);free(ready);return;}
  if(getenv("MMX2_SHORYUKEN_PROBE")) {coop_shoryuken_check(ready,n);free(ready);return;}
  if(getenv("MMX2_GIGA_WORLD_PROBE")) {
    coop_giga_target_check(ready,n,coop_enemy);free(ready);return;
  }
  if(getenv("MMX2_GIGA_CAST_PROBE")) {
    bool dual=!strcmp(getenv("MMX2_GIGA_CAST_PROBE"),"dual");
    bool stock=!strcmp(getenv("MMX2_GIGA_CAST_PROBE"),"stock");
    unsigned art_facing=0;
    for(unsigned armor=4;armor<=5;++armor)for(unsigned caster=0;caster<(dual || stock?1u:2u);++caster) {
      if(getenv("MMX2_GIGA_ART_PROBE") && coop_context.players[caster].character!=X2_COOP_ZERO)continue;
      if(stock && coop_context.players[0].character!=X2_COOP_X)continue;
      check(RtlLoadSnapshotFromMemory(ready,n),"native Giga cast restores its authored scene");
      g_ram[0x1fd0]=(uint8_t)((g_ram[0x1fd0]&~5)|armor);
      unsigned original=coop_context.current;
      for(unsigned seat=0;seat<2;++seat) {
        check(X2CoopContextSelect(&coop_context,g_ram,seat),"Giga cast prerequisite projects its body");
        g_ram[0x1fca]=0;g_ram[0x1fcb]=0xdc;
        g_ram[X2_COOP_BODY+0x28]=128;
        coop_place(g_ram+X2_COOP_BODY,ex-80-seat*48,ey);
        X2CoopContextCapture(&coop_context,g_ram);
      }
      check(X2CoopContextSelect(&coop_context,g_ram,original),"Giga cast prerequisite restores interrupted ownership");
      if(stock)check(X2CoopRuntimeDetach(),"Giga cost reference uses the original single-player controller");
      if(getenv("MMX2_GIGA_ART_PROBE")) {
        frame((armor==4?SNES_PAD_LEFT:SNES_PAD_RIGHT)<<(caster*12));frame(0);
      }
      frame(dual?SNES_PAD_R|(SNES_PAD_R<<12):SNES_PAD_R<<(caster*12));frame(0);
      const uint8_t *b=caster==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[caster].body;
      printf("native Giga selection: roster=%u caster=%u armor=%u dual=%u weapon=%u action=%02x/%02x\n",
          coop_context.players[0].character,caster,armor,dual,b[0x33],b[2],b[3]);
      check(b[0x33]==18,"original weapon-cycle input selects native Giga Crush for its seat");
      frame(dual?SNES_PAD_Y|(SNES_PAD_Y<<12):SNES_PAD_Y<<(caster*12));
      unsigned active=0,last=~0u,frozen=0,moved=0,fired=0,replayed=0,art[5]={0};
      for(unsigned update=0;update<320;++update) {
        b=caster==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[caster].body;
        unsigned state=b[2]|(unsigned)b[3]<<8;
        if(state!=last) {
          printf("native Giga cast: roster=%u caster=%u update=%u state=%04x world_lock=%02x/%02x freeze=%u stock=%u live_energy=%04x charge_kind=%u armor=%u\n",
              coop_context.players[0].character,caster,update,state,g_ram[0x1f2b],g_ram[0x1f4f],g_ram[0x1f45],stock,coop_word(g_ram+0x1fca),b[0x59],g_ram[0x1fd0]);
          last=state;
        }
        active+=b[2]==0x58;
        if(active && b[2]!=0x58)break;
        if(getenv("MMX2_GIGA_ART_PROBE"))coop_special_art_sample(caster,art,false);
        if(stock) {frame(0);continue;}
        if(g_ram[0x1f2b] && !replayed) {
          coop_combat_replay("native active Giga effect survives actual rollback");replayed=1;
        }
        const uint8_t *other=(caster^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[caster^1].body;
        if(dual && (other[2]==0x58 || g_ram[0x1f4f]>1))
          check(0,"simultaneous native Giga requests have one shared effect owner");
        unsigned ox=coop_word(other+5),oy=coop_word(other+8),locked=g_ram[0x1f2b];
        const uint8_t *shots=(caster^1)==coop_context.current?g_ram+X2_COOP_SHOTS:coop_context.players[caster^1].shots;
        if(locked && !frozen) {
          unsigned busy=0;for(unsigned slot=0;slot<X2_COOP_SHOT_BYTES;slot+=64)busy+=shots[slot]!=0;
          check(!busy,"Giga held-input prerequisite has free counterpart projectile slots");
        }
        unsigned pad=b[2]==0x58?(SNES_PAD_RIGHT|SNES_PAD_A|SNES_PAD_B|SNES_PAD_Y):0;
        unsigned other_pad=locked?(SNES_PAD_RIGHT|SNES_PAD_Y):0;
        frame((pad<<(caster*12))|(other_pad<<((caster^1)*12)));
        other=(caster^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[caster^1].body;
        if(locked && g_ram[0x1f2b]) {
          moved+=ox!=coop_word(other+5) || oy!=coop_word(other+8);++frozen;
          shots=(caster^1)==coop_context.current?g_ram+X2_COOP_SHOTS:coop_context.players[caster^1].shots;
          for(unsigned slot=0;slot<X2_COOP_SHOT_BYTES;slot+=64)fired+=shots[slot]!=0;
        }
      }
      if(stock) {
        printf("original single-player Giga cost: armor=%u active=%u energy=%04x\n",armor,active,coop_word(g_ram+0x1fca));
        check(active && b[2]!=0x58 && !g_ram[0x1f4f] && !g_ram[0x1f2b],"original Giga reference returns control and clears its world hold");
        check(!(coop_word(g_ram+0x1fca)&0x3fff),"original Giga empties the meter with either native cost branch");
        check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Giga reference restores co-op attachment");continue;
      }
      unsigned charge[2];original=coop_context.current;
      for(unsigned seat=0;seat<2;++seat) {
        check(X2CoopContextSelect(&coop_context,g_ram,seat),"Giga cast observes each personal charge");
        charge[seat]=coop_word(g_ram+0x1fca);
      }
      check(X2CoopContextSelect(&coop_context,g_ram,original),"Giga cast observation restores interrupted ownership");
      printf("native Giga cast result: roster=%u caster=%u armor=%u dual=%u active=%u energy=%04x/%04x\n",
          coop_context.players[0].character,caster,armor,dual,active,charge[0],charge[1]);
      if(getenv("MMX2_GIGA_ART_PROBE") && coop_context.players[caster].character==X2_COOP_ZERO) {
        printf("original Zero Giga art: seat=%u armor=%u samples=%u/%u poses=%x captures=%x facing=%x\n",
            caster,armor,art[0],art[1],art[2],art[3],art[4]);
        check(art[0] && art[1] && art[2]==15 && art[3]==3,"both native Giga sequences retain every adapted original Zero pose and rendered rollback");
        art_facing|=art[4];
      }
      check(active && b[2]!=0x58,"actual native Giga cast reaches its original control return");
      check(frozen && replayed && !g_ram[0x1f2b] && !g_ram[0x1f4f],"Giga world hold and cast lock both release naturally");
      check(!moved,"native Giga world hold blocks counterpart movement");
      check(!fired,"native Giga world hold blocks counterpart fire with unused original slots");
      /* Original06:AF3A costs3800, or1C00 after08:B89D halves it.
       * Both clamp a full1C00 meter to zero, as the stock run confirms. */
      check(!(charge[caster]&0x3fff) && (charge[caster^1]&0x3fff)==0x1c00,
          "native Giga cast spends only its caster's charge");
      coop_combat_replay("native Giga cast state survives actual rollback");
      for(unsigned seat=0;seat<2;++seat) {
        const uint8_t *body=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        unsigned x=coop_word(body+5);
        for(unsigned update=0;update<4;++update)frame(SNES_PAD_RIGHT<<(seat*12));
        body=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        printf("native Giga returned control: caster=%u seat=%u x=%u->%u action=%02x/%02x hold=%02x\n",
            caster,seat,x,coop_word(body+5),body[2],body[3],body[0x6e]);
        check(coop_word(body+5)>x,"each seat regains independent movement after the original Giga return");
      }
      if(!dual) {
        frame(SNES_PAD_Y<<((caster^1)*12));frame(0);
        const uint8_t *shots=(caster^1)==coop_context.current?g_ram+X2_COOP_SHOTS:coop_context.players[caster^1].shots;
        unsigned live=0;for(unsigned slot=0;slot<X2_COOP_SHOT_BYTES;slot+=64)live+=shots[slot]!=0;
        check(live,"counterpart fire resumes after the native Giga world hold");
      }
      for(unsigned cycle=0;cycle<10;++cycle) {
        b=caster==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[caster].body;
        if(b[0x33]==18)break;
        frame(SNES_PAD_R<<(caster*12));frame(0);
      }
      check(b[0x33]==18,"insufficient-charge prerequisite selects Giga through native weapon cycling");
      frame(SNES_PAD_Y<<(caster*12));
      unsigned borrowed=0;
      for(unsigned update=0;update<10;++update) {
        frame(0);b=caster==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[caster].body;
        borrowed+=b[2]==0x58 || g_ram[0x1f4f];
      }
      check(!borrowed,"insufficient Giga cannot borrow the counterpart's full charge");
      if(dual) {
        frame(SNES_PAD_Y<<12);
        for(unsigned update=0;update<8;++update)frame(0);
        const uint8_t *waiting=coop_context.current==1?g_ram+X2_COOP_BODY:coop_context.players[1].body;
        check(waiting[2]==0x58 && g_ram[0x1f4f]==1,"waiting Giga player can cast with fresh Fire after the shared effect returns");
        coop_combat_replay("waiting Giga request retains original current-state rollback");
      }
    }
    if(getenv("MMX2_GIGA_ART_PROBE"))check(art_facing==3,"original Zero Giga presentation covers both native facings");
    check(RtlLoadSnapshotFromMemory(ready,n),"native Giga cast returns to its original stage");free(ready);return;
  }
  if(getenv("MMX2_GIGA_ENERGY_PROBE")) {
    for(unsigned victim=0;victim<2;++victim) {
      check(RtlLoadSnapshotFromMemory(ready,n),"native Giga charge contact restores");
      g_ram[0x1fd0]|=4; /* Original body armor/availability is a prerequisite. */
      unsigned original=coop_context.current;
      for(unsigned seat=0;seat<2;++seat) {
        check(X2CoopContextSelect(&coop_context,g_ram,seat),"Giga prerequisite selects its native personal body");
        g_ram[0x1fca]=0;g_ram[0x1fcb]=0xc0;
        g_ram[X2_COOP_BODY+0x28]=seat==victim?0:128;
        coop_place(g_ram+X2_COOP_BODY,seat==victim?ex-80:ex-160,ey);
        X2CoopContextCapture(&coop_context,g_ram);
      }
      check(X2CoopContextSelect(&coop_context,g_ram,original),"Giga prerequisite returns to the native world owner");
      unsigned before=coop_context.players[victim].body[0x27]&127;
      /* Original class0 enemy projectile:00:D15A ->00:FA37 ->02:D638.
       * Seed its spawn descriptor only. Original init supplies collision,
       * damage and animation; its native handler runs motion/contact.
       * 08:D981 charges by06:B0E6's0400.
       * Direct enemy contact is intentionally not an energy source. */
      unsigned shot=0x1318;while(shot<0x1518 && g_ram[shot])shot+=64;
      check(shot<0x1518,"native Giga projectile has an unused original slot");
      memset(g_ram+shot,0,64);g_ram[shot]=1;coop_place(g_ram+shot,ex-80,ey);
      for(unsigned update=0;update<8;++update) {
        frame(0);original=coop_context.current;
        check(X2CoopContextSelect(&coop_context,g_ram,victim),"native projectile charge observes its actual recipient");
        bool charged=(coop_word(g_ram+0x1fca)&0x3fff)!=0;
        check(X2CoopContextSelect(&coop_context,g_ram,original),"projectile observation preserves its interrupted native seat");
        if(charged)break;
      }
      const uint8_t *hit=victim==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[victim].body;
      unsigned charge[2];original=coop_context.current;
      for(unsigned seat=0;seat<2;++seat) {
        check(X2CoopContextSelect(&coop_context,g_ram,seat),"native Giga charge observes each projected seat");
        charge[seat]=coop_word(g_ram+0x1fca);
      }
      check(X2CoopContextSelect(&coop_context,g_ram,original),"Giga charge observation preserves world ownership");
      printf("native Giga projectile charge: roster=%u victim=%u energy=%04x/%04x HP=%u before=%u class=%u init=%u damage=%u\n",
          coop_context.players[0].character,victim,charge[0],charge[1],hit[0x27]&127,before,g_ram[shot+10],g_ram[shot+1],g_ram[shot+0x26]);
      check((charge[0]&0xc000)==0xc000 && (charge[1]&0xc000)==0xc000,"Giga availability bits remain shared across personal projections");
      check((charge[victim]&0x3fff)==0x400 && !(charge[victim^1]&0x3fff),"actual native Giga projectile charge belongs only to its recipient");
      coop_combat_replay("native personal Giga charge survives actual rollback");
    }
    check(RtlLoadSnapshotFromMemory(ready,n),"native Giga charge returns to its original stage");free(ready);return;
  }
  for(unsigned i=0;i<4 && (coop_context.players[1].body[0x27]&127)==hp2;++i)frame(0);
  check(coop_partner_contact>0,"real enemies check partner contact");
  check((coop_context.players[1].body[0x27]&127)<hp2 && (g_ram[X2_COOP_BODY+0x27]&127)==hp1,
        "real enemy contact damages only the overlapping seat");
  unsigned lives=g_ram[0x1fb3];check(lives>0,"native team starts with spare lives");
  check(RtlLoadSnapshotFromMemory(ready,n),"fatal partner setup restores");
  /* Two HP is the prerequisite; the original enemy's actual two-damage hit
   * must produce the zero-HP/fallen result. No death/result flag is written. */
  coop_context.players[1].body[0x27]=2;
  for(unsigned i=0;i<4 && coop_context.players[1].status==X2_COOP_ALIVE;++i)frame(0);
  check(coop_context.players[1].status==X2_COOP_FALLEN && g_ram[0x1fb3]==lives,
        "fatal partner contact waits without consuming a team life");
  if(getenv("MMX2_DEATH_ART_PROBE"))coop_visible_death_art(1,false);
  frame(SNES_PAD_SELECT<<12);frame(0);
  check(coop_context.players[1].status==X2_COOP_FALLEN,"Select cannot revive a fallen partner");
  check(RtlLoadSnapshotFromMemory(ready,n),"fatal anchor setup restores");
  coop_place(g_ram+X2_COOP_BODY,ex,ey);g_ram[X2_COOP_BODY+0x27]=2;
  coop_place(coop_context.players[1].body,ex-80,ey);
  for(unsigned i=0;i<4 && coop_context.players[0].status==X2_COOP_ALIVE;++i)frame(0);
  check(coop_context.players[0].status==X2_COOP_FALLEN && coop_context.anchor==1 && coop_context.current==1 &&
      g_ram[0x1fb3]==lives,"fatal anchor contact transfers the living world actor without a lost life");
  if(getenv("MMX2_DEATH_ART_PROBE"))coop_visible_death_art(0,false);
  frame(SNES_PAD_SELECT);frame(0);
  check(coop_context.players[0].status==X2_COOP_FALLEN,"Select cannot revive fallen P1");
  check(RtlLoadSnapshotFromMemory(ready,n),"team wipe setup restores");
  if(getenv("MMX2_DEATH_ART_PROBE")) {
    /* Let the original camera settle while both are safely alive; retail
     * death freezes it, so an offscreen hit cannot qualify body pixels. */
    coop_place(g_ram+X2_COOP_BODY,ex-80,ey);coop_place(coop_context.players[1].body,ex-80,ey);
    for(unsigned update=0;update<32;++update)frame(0);
    ex=coop_word(g_ram+coop_enemy+5);ey=coop_word(g_ram+coop_enemy+8);
    g_ram[X2_COOP_BODY+0x28]=0;coop_context.players[1].body[0x28]=0;
    printf("visible team-death prerequisite: enemy=%u,%u camera=%u,%u HP=%u/%u\n",ex,ey,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[X2_COOP_BODY+0x27]&127,coop_context.players[1].body[0x27]&127);
  }
  coop_place(g_ram+X2_COOP_BODY,ex,ey);g_ram[X2_COOP_BODY+0x27]=2;
  coop_place(coop_context.players[1].body,ex,ey);coop_context.players[1].body[0x27]=2;
  for(unsigned i=0;i<4 && (coop_context.players[0].status==X2_COOP_ALIVE ||
      coop_context.players[1].status==X2_COOP_ALIVE);++i)frame(0);
  check(coop_context.players[0].status==X2_COOP_FALLEN && coop_context.players[1].status==X2_COOP_FALLEN,
        "one actual enemy hit can wipe both overlapping seats");
  if(getenv("MMX2_DEATH_ART_PROBE"))
    coop_visible_death_art(coop_context.players[0].character==X2_COOP_ZERO?0:1,true);
  unsigned landing=0,missing_landing=0,settling=0;
  for(unsigned i=0;i<1816;++i) {
    frame(0);
    if(coop_context.players[0].character==X2_COOP_ZERO &&
        coop_context.players[0].status==X2_COOP_ALIVE &&
        g_ram[X2_COOP_BODY+2]==0x22 && g_ram[X2_COOP_BODY+3]==4) {
      ++landing;missing_landing+=!coop_context.players[0].zero_animation.valid;
      if(landing==1)coop_combat_replay("native Zero landing survives actual rollback");
    }
    if(g_ram[0x1fb3]!=lives && coop_context.players[1].status==X2_COOP_ALIVE && ++settling>=16)break;
  }
  if(coop_context.players[0].character==X2_COOP_ZERO) {
    printf("native Zero landing: samples=%u missing=%u\n",landing,missing_landing);
    check(landing>0 && !missing_landing,"native Zero stage-retry landing retains original source animation");
  }
  printf("co-op team retry: lives=%u before=%u scene=%u/%u player=%u/%u hp=%u seats=%u/%u\n",
      g_ram[0x1fb3],lives,g_ram[0xd1],g_ram[0xd2],g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2],
      g_ram[X2_COOP_BODY+0x27]&127,coop_context.players[0].status,coop_context.players[1].status);
  check(g_ram[0x1fb3]+1==lives,"team wipe consumes exactly one native team life");
  check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
        "native team restart revives and safely enrolls both seats");
  free(ready);
}
static void coop_object_observe(CpuState *cpu,uint32_t pc) {
  (void)cpu;
  if(coop_context.current==1) {
    ++coop_partner_objects;
    if((pc&65535)==0xd0a0)++coop_partner_shots;
  }
}
static void coop_snapshot_check(void) {
  const size_t cap=2u*1024u*1024u;
  uint8_t *start=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
  check(start && expected && actual,"co-op snapshot buffers allocate");
  size_t n=RtlSaveSnapshotToMemory(start,cap);
  check(n>0,"active co-op snapshot saves");
  for(unsigned i=0;i<30;++i)frame((i<8?SNES_PAD_Y:0)|((i<12?SNES_PAD_LEFT:0)<<12));
  size_t en=RtlSaveSnapshotToMemory(expected,cap);
  check(RtlLoadSnapshotFromMemory(start,n),"active co-op snapshot loads");
  size_t an=RtlSaveSnapshotToMemory(actual,cap);
  same(start,n,actual,an,"co-op complete immediate restore");
  for(unsigned i=0;i<30;++i)frame((i<8?SNES_PAD_Y:0)|((i<12?SNES_PAD_LEFT:0)<<12));
  an=RtlSaveSnapshotToMemory(actual,cap);
  same(expected,en,actual,an,"co-op 30-frame deterministic replay");
  /* Reject malformed owned-state bytes before any guest writes. */
  size_t suffix=an-X2CoopRuntimeStateSize();
  actual[suffix+6]=1;
  check(!RtlLoadSnapshotFromMemory(actual,an),"bad co-op suffix rejects before guest mutation");
  actual[suffix+6]=0;
  size_t after=RtlSaveSnapshotToMemory(start,cap);
  same(actual,an,start,after,"rejected co-op snapshot preserves the live machine");
  /* The LLE chunk's last uint32 is the next native tick's viewport margin.
   * Invalid input must fail preflight, before touching the live guest. */
  size_t margin=RtlSnapshotGuestSize(NULL)+52;
  check(margin+4<=an,"viewport margin lies within the current save chunk");
  memset(actual+margin,255,4);
  check(!RtlLoadSnapshotFromMemory(actual,an),"out-of-range simulation viewport rejects before guest mutation");
  after=RtlSaveSnapshotToMemory(actual,cap);
  same(start,an,actual,after,"rejected viewport preserves the live machine");
  /* Use the real rollback format, including the shared timing residue. */
  n=RtlRollbackSaveToMemory(start,cap);check(n>0,"co-op rollback captures");
  for(unsigned i=0;i<20;++i)frame(SNES_PAD_RIGHT<<12);
  en=RtlNetplaySnapshotToMemory(expected,cap);
  check(RtlRollbackLoadFromMemory(start,n),"co-op rollback restores");
  for(unsigned i=0;i<20;++i)frame(SNES_PAD_RIGHT<<12);
  an=RtlNetplaySnapshotToMemory(actual,cap);
  same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),
       "co-op rollback replay preserves canonical netplay state");
  free(start);free(expected);free(actual);
}
static void coop_absent_start_check(unsigned absent) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"absent Start fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"absent Start fixture saves");
  unsigned survivor=absent^1;const X2CoopPlayer *p=&coop_context.players[absent];
  unsigned hp=p->body[0x27],weapon=p->body[0x33];uint8_t energy[X2_COOP_ENERGY_BYTES];memcpy(energy,p->energy,sizeof(energy));
  frame(0);for(unsigned i=0;i<32;++i)frame(SNES_PAD_START<<(absent*12));
  check(p->status==X2_COOP_ABSENT && !X2CoopRuntimeMenuOwner() && coop_context.anchor==survivor &&
      coop_context.current==survivor && g_ram[0xd1]==4 && g_ram[0xd2]==4,
      "absent seat's new and held Start cannot rejoin or open a native menu");
  frame(0);frame(SNES_PAD_START<<(survivor*12));
  for(unsigned i=0;i<180 && (g_ram[0x1ed9]!=2 || X2CoopRuntimeMenuOwner()!=survivor+1);++i)frame(0);
  check(g_ram[0x1ed9]==2 && X2CoopRuntimeMenuOwner()==survivor+1,"sole survivor opens its own native menu");
  frame(0);for(unsigned i=0;i<32;++i)frame(SNES_PAD_START<<(absent*12));
  check(p->status==X2_COOP_ABSENT && g_ram[0x1ed9]==2 && X2CoopRuntimeMenuOwner()==survivor+1,
      "absent Start cannot take or close the survivor's native menu");
  frame(0);frame(SNES_PAD_START<<(survivor*12));
  for(unsigned i=0;i<240 && X2CoopRuntimeMenuOwner();++i)frame(0);
  check(!X2CoopRuntimeMenuOwner() && p->status==X2_COOP_ABSENT &&
      p->body[0x27]==hp && p->body[0x33]==weapon && !memcmp(energy,p->energy,sizeof(energy)),
      "survivor alone closes its menu while absent inventory and enrollment stay unchanged");
  printf("absent Start native gate: roster=%u absent=%u survivor=%u passed\n",coop_context.players[0].character,absent,survivor);
  check(RtlLoadSnapshotFromMemory(saved,n),"absent Start fixture restores the original withdrawal");free(saved);
}
static void coop_withdraw_check(void) {
  for(unsigned index=0;index<2;++index) {
    unsigned seat=index^1,other=seat^1,art[7]={0};
    X2CoopPlayer *p=&coop_context.players[seat];
    for(unsigned player=0;player<2;++player) {
      uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
      b[0x28]=128; /* Protection only; transport must not heal either actor. */
      b[0x27]=(uint8_t)(128+(player==seat?5:9));
      uint8_t *e=player==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[player].energy;
      e[1]=(uint8_t)((e[1]&192)|(player==seat?7:10));
      if(player==seat)b[0x11]=(uint8_t)((b[0x11]&~64u)|(seat?0:64));
    }
    X2CoopContextCapture(&coop_context,g_ram);
    uint8_t energy[X2_COOP_ENERGY_BYTES];memcpy(energy,p->energy,sizeof(energy));
    unsigned hp=p->body[0x27]&127,weapon=p->body[0x33],lives=g_ram[0x1fb3];
    for(unsigned i=0;i<89;++i)frame(SNES_PAD_SELECT<<(seat*12));
    check(p->status==X2_COOP_ALIVE && !p->transport.phase,"both seats remain enrolled before 90 Select frames");
    frame(SNES_PAD_SELECT<<(seat*12));
    check(p->status==X2_COOP_ABSENT && p->transport.phase==1 && coop_context.anchor==other,
        "90 Select frames remove the actor from gameplay and start its original departure beam");
    unsigned departure=0,arrival=0,owner_x=coop_word(g_ram+X2_COOP_BODY+5);
    for(unsigned direction=0;direction<2;++direction) {
      unsigned px=coop_word(p->body+5),py=coop_word(p->body+8),elapsed=0;
      while(p->transport.phase && elapsed<120) {
        if(getenv("MMX2_VOLUNTARY_ART_PROBE"))coop_scene_art_sample(seat,art);
        unsigned held=SNES_PAD_RIGHT|SNES_PAD_Y|(direction?SNES_PAD_SELECT:0);
        if(p->transport.phase!=5 || p->transport.tick<6)held|=SNES_PAD_START;
        frame((held<<(seat*12))|(!direction && elapsed<6?SNES_PAD_RIGHT<<(other*12):0));++elapsed;
        if(p->transport.phase) {
          check(coop_word(p->body+5)==px && coop_word(p->body+8)==py && !X2CoopRuntimeMenuOwner(),
              "beam movement is visual and the transported seat cannot move or open a menu");
          for(unsigned slot=0;slot<9;++slot)check(!p->shots[slot*64],"transported Fire cannot allocate a private shot");
        }
      }
      check(!p->transport.phase && elapsed<120,"original voluntary beam completes without a stuck controller");
      check((p->body[0x27]&127)==hp && p->body[0x33]==weapon &&
          !memcmp(energy,p->energy,sizeof(energy)) && g_ram[0x1fb3]==lives,
          "voluntary departure and arrival retain private HP, selected weapon, energy and lives");
      if(!direction) {
        departure=elapsed;
        check(p->status==X2_COOP_ABSENT && !p->body[0xe] && coop_context.anchor==other &&
            coop_word(g_ram+X2_COOP_BODY+5)>owner_x,"sole survivor keeps its own driving input during departure");
        coop_absent_start_check(seat);
        frame(0);frame(SNES_PAD_SELECT<<(seat*12));
        check(p->status==X2_COOP_ALIVE && p->transport.phase==4 && coop_context.anchor==other,
            "safe Select rejoin starts an original arrival before returning control or the world anchor");
      } else arrival=elapsed;
    }
    check(p->status==X2_COOP_ALIVE && !coop_context.anchor && !coop_context.current,
        "completed voluntary rejoin restores the preferred world actor");
    for(unsigned held=0;held<100;++held)frame(SNES_PAD_SELECT<<(seat*12));
    check(p->status==X2_COOP_ALIVE && !p->transport.phase,"held rejoin Select cannot become another withdrawal without release");
    if(getenv("MMX2_VOLUNTARY_ART_PROBE")) {
      printf("native voluntary beam art: roster=%u seat=%u character=%u out=%u in=%u phases=%02x poses=%02x samples=%u opaque=%u composed=%u replays=%02x facings=%u\n",
          coop_context.players[0].character,seat,p->character,departure,arrival,art[0],art[1],art[2],art[3],art[4],art[5],art[6]);
      check((art[0]&0x36)==0x36 && art[1]==127 && art[4]==4,
          "both characters retain all original voluntary poses and four-phase composed rollback");
    }
    coop_combat_replay("completed voluntary transport and ownership survive actual rollback");frame(0);
  }
}
static void coop_weapon_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native weapon fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"native weapon fixture saves");
  for(unsigned weapon=2;weapon<=16;weapon+=2) {
    check(RtlLoadSnapshotFromMemory(saved,n),"native weapon fixture restores");
    unsigned at=X2_COOP_ENERGY+weapon-2;
    /* Owned full/fractional energy plus shared unlocks are prerequisites;
     * only the native firing path may spend the partner's reserve. */
    g_ram[at]=0;g_ram[at+1]=0xdc;
    coop_context.players[1].energy[weapon-2]=0;
    coop_context.players[1].energy[weapon-1]=14;
    coop_context.players[1].body[0x33]=(uint8_t)weapon;
    coop_context.players[1].body[0x67]=g_snes->cart->rom[0x32f56+weapon/2];
    frame(SNES_PAD_Y<<12);for(unsigned i=0;i<5;++i)frame(0);
    unsigned partner=coop_word(coop_context.players[1].energy+weapon-2);
    printf("co-op weapon %u: anchor=%u partner=%u unlocks=%02x\n",weapon/2,
        coop_word(g_ram+at)&0x3fff,partner,g_ram[at+1]&0xc0);
    check(partner<14*256 && (coop_word(g_ram+at)&0x3fff)==28*256 && (g_ram[at+1]&0x40),
          "native special weapon spends only its collector seat's energy and preserves shared unlock");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native weapon fixture restores its original inventory");free(saved);
}
static void coop_combat_replay(const char *name) {
  const size_t cap=2u*1024u*1024u;
  uint8_t *saved=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
  check(saved && expected && actual,"active combat replay buffers allocate");
  size_t n=RtlRollbackSaveToMemory(saved,cap);check(n>0,"active combat rollback captures");
  for(unsigned i=0;i<8;++i)frame(0);
  size_t en=RtlNetplaySnapshotToMemory(expected,cap);
  check(RtlRollbackLoadFromMemory(saved,n),"active combat rollback restores");
  for(unsigned i=0;i<8;++i)frame(0);
  size_t an=RtlNetplaySnapshotToMemory(actual,cap);
  same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),name);
  check(RtlRollbackLoadFromMemory(saved,n),"combat fixture returns to its exact checkpoint");
  free(saved);free(expected);free(actual);
}
static void coop_shoryuken_check(const void *ready,size_t n) {
  for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].character==X2_COOP_ZERO)
  for(unsigned facing=0;facing<2;++facing) {
    check(RtlLoadSnapshotFromMemory(ready,n),"Shoryuken restores the same original stage");
    /* Secret acquisition, full HP and protection are prerequisites only.
     * Native motion history, action, animation, effect and return flags
     * must be produced by the original directional/Fire inputs. */
    g_ram[0x1fb1]|=128;g_ram[0x1fd1]=32;
    unsigned original=coop_context.current;
    for(unsigned player=0;player<2;++player) {
      check(X2CoopContextSelect(&coop_context,g_ram,player),"Shoryuken prerequisite projects each personal actor");
      g_ram[X2_COOP_BODY+0x27]=32;g_ram[X2_COOP_BODY+0x28]=128;
      coop_place(g_ram+X2_COOP_BODY,coop_word(g_ram+coop_enemy+5)-160-player*48,
          coop_word(g_ram+coop_enemy+8));
      check(!g_ram[X2_COOP_BODY+0x33],"native Shoryuken prerequisite retains the ordinary buster");
      X2CoopContextCapture(&coop_context,g_ram);
    }
    check(X2CoopContextSelect(&coop_context,g_ram,original),"Shoryuken prerequisite restores original ownership");
    for(unsigned i=0;i<48;++i)frame(0);
    unsigned forward=facing?SNES_PAD_LEFT:SNES_PAD_RIGHT;
    for(unsigned i=0;i<3;++i)frame(forward<<(seat*12));
    for(unsigned i=0;i<3;++i)frame(SNES_PAD_DOWN<<(seat*12));
    for(unsigned i=0;i<3;++i)frame((SNES_PAD_DOWN|forward)<<(seat*12));
    frame((SNES_PAD_DOWN|forward|SNES_PAD_Y)<<(seat*12));
    unsigned active=0,last=~0u,art[5]={0};
    for(unsigned update=0;update<240;++update) {
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      unsigned state=b[2]|(unsigned)b[3]<<8;
      if(state!=last) {printf("native Shoryuken: seat=%u facing=%u update=%u state=%04x motion=%u HP=%u learned=%02x\n",
          seat,facing,update,state,b[0x7f],b[0x27],g_ram[0x1fb1]);last=state;}
      active+=b[2]==0x42;if(active && b[2]!=0x42)break;
      coop_special_art_sample(seat,art,true);frame(0);
    }
    printf("original Zero Shoryuken art: seat=%u facing=%u active=%u samples=%u phases=%x poses=%x captures=%x native_facing=%x\n",
        seat,facing,active,art[0],art[1],art[2],art[3],art[4]);
    check(active && art[1]==15 && art[2]==255 && art[3]==15 && art[4]==(1u<<(facing^1)),
        "native Shoryuken reaches all four original Zero adapters and their visible poses/replay");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"native Shoryuken qualification restores the original stage");
}
#include "mmx_coop_giga_pair_test.inc"
static void coop_giga_target_check(const void *ready,size_t n,unsigned target) {
  if(getenv("MMX2_GIGA_PAIRED")){coop_giga_pair_check(ready,n,target);return;}
  unsigned reference_hp=0,reference_hits=0,reference_retired=0;
  bool trace=getenv("MMX2_GIGA_TRACE")!=NULL;
  if(trace && coop_context.players[0].character!=X2_COOP_X)return;
  for(unsigned step=0;step<(trace?2u:4u);++step) {
    bool stock=step==0,dual=step==3;unsigned seat=step==2?1:0;
    if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Giga target reference restores co-op attachment");
    check(RtlLoadSnapshotFromMemory(ready,n),"Giga target case restores the same native encounter");
    unsigned owner=coop_context.anchor;if(dual)seat=owner;
    unsigned kind=g_ram[target+10],before=g_ram[target+0x27]&127,lives=g_ram[0x1fb3];
    check(g_ram[target] && before,"native Giga target starts alive without an HP assist");
    /* Reuse the established living world owner's position, including its
     * native airborne arrival. Enrollment's ground-only search is not an
     * appropriate prerequisite for an already living Giga caster. */
    const uint8_t *anchor=coop_context.anchor==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[coop_context.anchor].body;
    unsigned x=coop_word(anchor+5),y=coop_word(anchor+8);
    g_ram[0x1fd0]=(uint8_t)((g_ram[0x1fd0]&~5)|4);
    unsigned original=coop_context.current;
    for(unsigned player=0;player<2;++player) {
      check(X2CoopContextSelect(&coop_context,g_ram,player),"Giga target prerequisite projects each caster");
      g_ram[0x1fca]=0;g_ram[0x1fcb]=0xdc;g_ram[X2_COOP_BODY+0x28]=128;
      coop_place(g_ram+X2_COOP_BODY,x,y);memcpy(g_ram+X2_COOP_BODY+0x22,g_ram+X2_COOP_BODY+5,2);
      memcpy(g_ram+X2_COOP_BODY+0x24,g_ram+X2_COOP_BODY+8,2);
      X2CoopContextCapture(&coop_context,g_ram);
    }
    check(X2CoopContextSelect(&coop_context,g_ram,original),"Giga target prerequisite preserves native ownership");
    if(stock)check(X2CoopRuntimeDetach(),"Giga target reference uses the original single-player game");
    const uint8_t *body=NULL;unsigned cycles=0;
    for(;cycles<64;++cycles) {
      frame(dual?SNES_PAD_R|(SNES_PAD_R<<12):SNES_PAD_R<<(seat*12));frame(0);
      body=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(body[0x33]==18)break;
    }
    printf("native Giga target selection: stage=%u stock=%u seat=%u cycles=%u weapon=%u action=%02x/%02x locks=%02x/%02x/%02x/%02x\n",
        g_ram[0x1fad],stock,seat,cycles+1,body[0x33],body[2],body[3],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f45],g_ram[0x1f63]);
    check(body[0x33]==18,"native weapon cycling selects Giga for the target check");
    AudioTraceStats audio_start={0};uint64_t port_start=0;
    if(trace) {audio_trace_get_stats(&audio_start);audio_trace_copy_port_events(0,0,NULL,NULL,&port_start);}
    frame(dual?SNES_PAD_Y|(SNES_PAD_Y<<12):SNES_PAD_Y<<(seat*12));
    unsigned hp=before,hits=0,retired=0,active=0,max_effects=0,last=~0u;bool replayed=false;
    for(unsigned update=0;update<360;++update) {
      if(!g_ram[target] || g_ram[target+10]!=kind)retired=1;
      unsigned next=retired?0:g_ram[target+0x27]&127;
      hits+=next<hp;hp=next;
      if(g_ram[0x1f4f]>max_effects)max_effects=g_ram[0x1f4f];
      body=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(active && body[2]!=0x58)break;
      active+=body[2]==0x58;
      unsigned state=body[2]|(unsigned)body[3]<<8;
      if(trace && state==0x0258)printf("Giga native sphere radius: stock=%u update=%u radius=%u intensity=%u\n",stock,update,body[0x4e],body[0x8b]);
      if(trace && state!=last) {
        const char *prefix=getenv("MMX2_COOP_SCREENSHOT");char path[1024];
        printf("Giga presentation transition: stock=%u update=%u state=%04x\n",stock,update,state);
        if(prefix) {snprintf(path,sizeof(path),"%s.stock%u-state%04x.ppm",prefix,stock,state);coop_vehicle_picture(path);}
        last=state;
      }
      if(!trace && !stock && !replayed && g_ram[0x1f2b]) {
        coop_combat_replay("native Giga target damage survives active-effect rollback");replayed=true;
      }
      frame(0);
    }
    if(trace) {
      const char *prefix=getenv("MMX2_COOP_SCREENSHOT");AudioTraceStats end;audio_trace_get_stats(&end);
      char path[1024];uint64_t start=0,count=0;
      check(prefix!=NULL,"Giga audio capture has an existing evidence prefix");
      snprintf(path,sizeof(path),"%s.stock%u.wav",prefix,stock);
      check(!audio_trace_dump_wav(path,(int64_t)audio_start.produced,end.produced-audio_start.produced,&start,&count) &&
          start==audio_start.produced && count==end.produced-start,"Giga captures its entire actual native PCM interval");
      AudioTracePortEvent *events=malloc(AUDIO_TRACE_PORT_RING*sizeof(*events));uint64_t oldest,total;
      check(events!=NULL,"Giga native event capture allocates");
      unsigned copied=audio_trace_copy_port_events(port_start,AUDIO_TRACE_PORT_RING,events,&oldest,&total);
      check(oldest<=port_start && total-port_start==copied,"Giga native sound command history retains every event");
      snprintf(path,sizeof(path),"%s.stock%u-ports.csv",prefix,stock);FILE *f=fopen(path,"w");check(f!=NULL,"Giga native sound commands open");
      fputs("sample,frame,type,port,value\n",f);
      for(unsigned i=0;i<copied;++i)fprintf(f,"%llu,%u,%u,%u,%u\n",(unsigned long long)(events[i].sample_idx-start),events[i].frame,events[i].type,events[i].port,events[i].val);
      fclose(f);free(events);
      printf("Giga native audio: stock=%u samples=%llu events=%u\n",stock,(unsigned long long)count,copied);
      if(!stock) {coop_combat_replay("native Giga presentation result survives actual rollback");replayed=true;}
    }
    printf("native Giga target: stage=%u kind=%02x roster=%u stock=%u seat=%u dual=%u owner=%u HP=%u->%u drops=%u retired=%u active=%u effects=%u\n",
        g_ram[0x1fad],kind,coop_context.players[0].character,stock,seat,dual,owner,before,hp,hits,retired,active,max_effects);
    check(active && body[2]!=0x58 && !g_ram[0x1f4f] && !g_ram[0x1f2b] && max_effects==1,
        "Giga target check completes one original shared effect");
    check(g_ram[0x1fb3]==lives,"Giga target prerequisite does not lose a native life");
    if(stock) {reference_hp=hp;reference_hits=hits;reference_retired=retired;}
    else {
      check(replayed && hp==reference_hp && hits==reference_hits && retired==reference_retired,
          "either native Giga caster and simultaneous requests match original target damage exactly");
      coop_combat_replay("native Giga target result retains current-state rollback");
    }
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"Giga target comparison restores its original encounter");
}
static void coop_camera_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"shared camera fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"shared camera fixture saves");
  unsigned initial=coop_word(coop_context.players[1].body+5),outside=0,max_gap=0;
  for(unsigned i=0;i<210;++i) {
    /* Protection is a prerequisite; all movement, bounds and camera results
     * must come from the production controller and original camera code. */
    g_ram[X2_COOP_BODY+0x28]=128;coop_context.players[1].body[0x28]=128;
    frame((SNES_PAD_RIGHT|((i%50)<20?SNES_PAD_B:0))<<12);
    int a=(int)coop_word(g_ram+X2_COOP_BODY+5),b=(int)coop_word(coop_context.players[1].body+5);
    unsigned gap=(unsigned)abs(a-b);if(gap>max_gap)max_gap=gap;
    int camera=(int)coop_word(g_ram+0x1e5d);
    if(i>120 && (a-camera<8 || a-camera>248 || b-camera<8 || b-camera>248))++outside;
  }
  printf("shared camera: p1=%u p2=%u camera=%u max_gap=%u outside=%u limits=%u..%u\n",
      coop_word(g_ram+X2_COOP_BODY+5),coop_word(coop_context.players[1].body+5),coop_word(g_ram+0x1e5d),max_gap,outside,
      coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68));
  check(coop_word(coop_context.players[1].body+5)>initial && max_gap==224 && !outside,
        "opposed seats retain X1's shared-screen distance and native camera bounds");
  coop_combat_replay("shared midpoint camera rollback matches");
  check(RtlLoadSnapshotFromMemory(saved,n),"shared camera fixture restores original world");free(saved);
}
static bool midpoint_observing;
static unsigned midpoint_odd[2][2],midpoint_unit[2];
static void coop_midpoint_observe(CpuState *cpu,uint32_t pc) {
  if(!midpoint_observing || cpu->D!=0x1e58)return;
  unsigned axis=(pc&65535)==0xdec1 || (pc&65535)==0xdecc;
  int a=(int)coop_word(g_ram+X2_COOP_BODY+(axis?8:5));
  int b=(int)coop_word(coop_context.players[coop_context.anchor^1].body+(axis?8:5));
  int lower=a<b?a:b,upper=a>b?a:b;
  unsigned expected=(unsigned)((lower+upper)/2+((upper-lower)&1 && a==upper));
  check(cpu->A==expected && cpu->_flag_Z==(expected==0) && cpu->_flag_N==0,
      "native camera receives the nearer integer midpoint with original N/Z flags");
  if((upper-lower)&1)++midpoint_odd[axis][a>b];
  if(upper-lower==1) {
    check(cpu->A==a,"one-pixel phase differences never move the camera target off the world actor");
    ++midpoint_unit[axis];
  }
}
static void coop_midpoint_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"odd camera prerequisite allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"odd camera prerequisite saves");
  static bool installed;
  if(!installed) {
    /* Observe after production's target hook and the original SEC. This
     * consumes the actual A/N/Z fed into native camera subtraction. */
    const unsigned sites[]={0xdea2,0xdead,0xdec1,0xdecc};
    for(unsigned i=0;i<4;++i)check(interp_bridge_add_pre_opcode_hook(sites[i],coop_midpoint_observe),"native midpoint observation attaches");
    installed=true;
  }
  memset(midpoint_odd,0,sizeof(midpoint_odd));memset(midpoint_unit,0,sizeof(midpoint_unit));
  unsigned owner=coop_context.anchor;const int gaps[]={-3,-1,1,3};
  for(unsigned axis=0;axis<2;++axis)for(unsigned gap=0;gap<4;++gap) {
    unsigned x=coop_word(g_ram+0x1e5d)+96,y=coop_word(g_ram+0x1e60)+64;
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"odd-coordinate prerequisite projects each body");
      uint8_t *b=g_ram+X2_COOP_BODY;
      coop_place(b,(unsigned)((int)x+(seat!=owner && !axis?gaps[gap]:0)),
          (unsigned)((int)y+(seat!=owner && axis?gaps[gap]:0)));
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
    }
    check(X2CoopContextSelect(&coop_context,g_ram,owner),"odd-coordinate prerequisite restores its actual world owner");
    midpoint_observing=true;for(unsigned tick=0;tick<8;++tick)frame(0);midpoint_observing=false;
  }
  printf("native odd midpoint: roster=%u owner=%u oddX=%u/%u oddY=%u/%u unit=%u/%u\n",
      coop_context.players[0].character,owner,midpoint_odd[0][0],midpoint_odd[0][1],midpoint_odd[1][0],midpoint_odd[1][1],midpoint_unit[0],midpoint_unit[1]);
  for(unsigned axis=0;axis<2;++axis)check(midpoint_odd[axis][0] && midpoint_odd[axis][1] && midpoint_unit[axis],
      "both native axes exercise odd coordinates on either side of the world actor");
  check(coop_context.anchor==owner,"odd native camera targets retain simulation ownership");
  coop_combat_replay("odd-coordinate native camera result survives actual rollback");
  check(RtlLoadSnapshotFromMemory(saved,n),"odd camera observation restores its native scene");free(saved);
}
static void coop_vertical_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*owner1=malloc(cap);
  check(saved && owner1,"vertical camera fixtures allocate");
  size_t n=RtlSaveSnapshotToMemory(saved,cap),n1=0;check(n>0,"vertical camera fixture saves");
  unsigned floor_y=coop_word(g_ram+X2_COOP_BODY+8),xs[2]={coop_word(g_ram+X2_COOP_BODY+5),coop_word(coop_context.players[1].body+5)};
  unsigned camera_y=(floor_y-384)&~15u,high_y=camera_y+64;
  for(unsigned lane=0;lane<(getenv("MMX2_MIDPOINT_PROBE")?1u:4u);++lane) {
    unsigned low=lane==0 || lane==3?0:1,high=low^1;
    if(lane!=1)check(RtlLoadSnapshotFromMemory(lane==3?owner1:saved,lane==3?n1:n),"vertical case restores its actual world owner");
    unsigned before_owner=coop_context.anchor,lives=g_ram[0x1fb3],original=coop_context.current;
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"vertical prerequisite projects each personal body");
      uint8_t *b=g_ram+X2_COOP_BODY;coop_place(b,xs[seat],seat==low?floor_y:high_y);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
      b[0x27]=(uint8_t)(128+(seat?9:5));b[0x28]=128;
      g_ram[X2_COOP_ENERGY+1]=(uint8_t)((g_ram[X2_COOP_ENERGY+1]&192)|(seat?10:7));
      X2CoopContextCapture(&coop_context,g_ram);memcpy(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
    }
    /* Bypass the upward pan only. Keep original terrain and the native lower
     * death bound; no transport, death, support or result flag is supplied. */
    g_ram[0x1e6a]=(uint8_t)camera_y;g_ram[0x1e6b]=(uint8_t)(camera_y>>8);
    g_ram[0x1e60]=(uint8_t)camera_y;g_ram[0x1e61]=(uint8_t)(camera_y>>8);
    check(X2CoopContextSelect(&coop_context,g_ram,high),"higher-body prerequisite projects");
    uint16_t px,py;
    check(X2CoopFindSceneReturn(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
        coop_context.players[low].character,&px,&py),"native higher position has clear visible return space");
    check(X2CoopContextSelect(&coop_context,g_ram,original),"vertical prerequisite restores original world ownership");
    unsigned elapsed=0,phases=0;bool returned=false,hidden=false;
    for(;elapsed<240;++elapsed) {
      frame(0);const uint8_t *b=low==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[low].body;
      unsigned phase=coop_context.players[low].transport.phase,previous_phases=phases;phases|=1u<<phase;
      if(!b[0xe] && !hidden) {hidden=true;coop_combat_replay("pending vertical catch-up survives actual rollback");}
      if(phase==4 && !(previous_phases&(1u<<4))) {
        const uint8_t *h=high==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[high].body;
        check(abs((int)coop_word(b+5)-(int)coop_word(h+5))<=64 &&
            abs((int)coop_word(b+8)-(int)coop_word(h+8))<=64,
            "catch-up arrival retains a clear position beside the current higher owner");
      }
      if(phases!=1 && !phase && b[0xe]) {returned=true;break;}
    }
    const uint8_t *b=low==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[low].body;
    printf("native vertical catch-up: roster=%u low=%u owner=%u->%u elapsed=%u returned=%u hidden=%u y=%u->%u camera=%u min=%u max=%u\n",
        coop_context.players[0].character,low,before_owner,coop_context.anchor,elapsed,returned,hidden,floor_y,coop_word(b+8),
        coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c));
    check(returned && (phases&0x36)==0x36 && coop_context.anchor==high && g_ram[0x1fb3]==lives,
        "either low actor catches up over real floor and the visible player owns the world");
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *p=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      bool same_energy=true;for(unsigned i=0;i<X2_COOP_ENERGY_BYTES;++i)if((e[i]&(i&1?63:255))!=energy[seat][i])same_energy=false;
      check(coop_context.players[seat].status==X2_COOP_ALIVE && (p[0x27]&127)==(seat?9:5) &&
          same_energy,"vertical catch-up retains both living actors' private HP and energy");
    }
    coop_combat_replay("returned vertical ownership and native falling physics survive actual rollback");
    for(unsigned wait=0;wait<150;++wait)frame(0);
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *p=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      printf("native vertical landing: seat=%u xy=%u,%u HP=%u ground=%02x/%02x status=%u action=%02x/%02x lives=%u/%u\n",
          seat,coop_word(p+5),coop_word(p+8),p[0x27]&127,p[0x2b],p[0x2c],coop_context.players[seat].status,p[2],p[3],g_ram[0x1fb3],lives);
      check(coop_context.players[seat].status==X2_COOP_ALIVE && (p[0x2b]&4) &&
          coop_word(p+8)>high_y+64 && g_ram[0x1fb3]==lives,"both rescued actors fall and land on original terrain without a retry");
    }
    if(getenv("MMX2_MIDPOINT_PROBE"))coop_midpoint_check();
    if(!lane) {n1=RtlSaveSnapshotToMemory(owner1,cap);check(n1>0,"actual P2 world ownership saves for the other low-seat case");}
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"vertical qualification restores the original native scene");free(saved);free(owner1);
}
static void coop_charged_native_reference(void);
static uint16_t native_buster_pixels[64];
static int native_buster_origin[2];
static void native_buster_reference(void) {
  /* Capture the original game's output with co-op detached, before either
   * roster is attached. Expected pixels come from real Cx4/OAM and live VRAM,
   * independently of the private arrangement/DMA decoder under test. */
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved && !X2CoopRuntimeAttached(),"stock buster reference starts with co-op detached");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"stock buster reference saves");
  frame(SNES_PAD_Y);for(unsigned i=0;i<4;++i)frame(0);
  int x=(int)coop_word(g_ram+X2_COOP_SHOTS+5)-(int)coop_word(g_ram+0x1e5d);
  int y=(int)coop_word(g_ram+X2_COOP_SHOTS+8)-(int)coop_word(g_ram+0x1e60);
  frame(0);
  unsigned native=128;
  for(unsigned i=0;i<128;++i)if((g_ppu->oam[i*2+1]&0xffff)==0x64fd && (g_ppu->oam[i*2]>>8)<224) {native=i;break;}
  check(native<128,"stock Cx4 emits the original buster reference");
  unsigned xy=g_ppu->oam[native*2],attr=g_ppu->oam[native*2+1]>>8;
  native_buster_origin[0]=(int)(xy&255)-x;native_buster_origin[1]=(int)(xy>>8)-y;
  unsigned opaque=0;
  for(unsigned row=0;row<8;++row)for(unsigned col=0;col<8;++col) {
    unsigned tx=attr&64?7-col:col,ty=attr&128?7-row:row;
    unsigned tile=g_ppu->oam[native*2+1]&255;
    unsigned base=(attr&1?PPU_objTileAdr2(g_ppu):PPU_objTileAdr1(g_ppu))+tile*16+ty;
    unsigned lo=g_ppu->vram[base&32767],hi=g_ppu->vram[(base+8)&32767];
    unsigned color=((lo>>(7-tx))&1)|(((lo>>(15-tx))&1)<<1)|(((hi>>(7-tx))&1)<<2)|(((hi>>(15-tx))&1)<<3);
    native_buster_pixels[row*8+col]=color?(uint16_t)(32768|g_ppu->cgram[128+((attr>>1)&7)*16+color]):0;
    opaque+=color!=0;
  }
  check(opaque==36,"stock buster reference contains the original 36 opaque pixels");
  check(RtlLoadSnapshotFromMemory(saved,n),"stock buster reference restores the untouched stage");free(saved);
}
static void coop_shot_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"shot presentation fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"shot presentation fixture saves");
  frame(SNES_PAD_Y|(SNES_PAD_Y<<12));for(unsigned i=0;i<4;++i)frame(0);
  int position[2][2];
  for(unsigned seat=0;seat<2;++seat) {
    const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS:coop_context.players[seat].shots;
    position[seat][0]=(int)coop_word(b+5)-(int)coop_word(g_ram+0x1e5d);
    position[seat][1]=(int)coop_word(b+8)-(int)coop_word(g_ram+0x1e60);
  }
  frame(0);
  unsigned planes=0,counts[2]={0};const PpuExtraObject *shots[2]={0};
  for(size_t i=0;i<g_ppu->extraObjectCount;++i) {
    const PpuExtraObject *o=&g_ppu->extraObjects[i];if(o->oamSlot==127 || !o->oamSlot)continue;
    int seat=X2CoopRuntimePrivateObjectOwner(o);check(seat>=0 && seat<2,"private shot has an explicit valid creator");
    unsigned submission=(o->order>>1)-1;const X2CoopWorldDrawList *world=X2CoopRuntimeVisibleWorld();
    check(submission<world->count && world->actors[submission].owner==seat+1 &&
        X2CoopRuntimePrivateDraw(&world->actors[submission]),"private shot order retains its actual globally submitted descriptor and creator");
    ++planes;++counts[seat];shots[seat]=o;unsigned opaque=0;
    for(unsigned y=0;y<o->height;++y)for(unsigned x=0;x<o->width;++x)opaque+=(o->pixels[y*o->stride+x]&32768)!=0;
    printf("shot plane: xy=%d,%d size=%u,%u opaque=%u\n",o->x,o->y,o->width,o->height,opaque);
  }
  check(planes==2 && counts[0]==1 && counts[1]==1,"both native busters submit independent private pixels");
  for(unsigned seat=0;seat<2;++seat)for(unsigned i=0;i<9;++i) {
    const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+i*64:coop_context.players[seat].shots+i*64;
    if(b[0])printf("shot art fixture: seat=%u slot=%u class=%u xy=%u,%u group=%02x pose=%02x flags=%02x tile=%02x table=%04x\n",
        seat,i,b[10],coop_word(b+5),coop_word(b+8),b[0x16],b[0x17],b[0x11],b[0x18],coop_word(b+0x31));
  }
  for(unsigned seat=0;seat<2;++seat) {
    const PpuExtraObject *o=shots[seat];
    check(o->width==8 && o->height==8,"private buster retains the original native dimensions");
    unsigned different=0;
    for(unsigned y=0;y<8;++y)for(unsigned x=0;x<8;++x)
      different+=native_buster_pixels[y*8+x]!=o->pixels[y*o->stride+x];
    printf("shot presentation: seat=%u xy=%d,%d native_origin=%d,%d pixel_differences=%u\n",
        seat,o->x,o->y,native_buster_origin[0],native_buster_origin[1],different);
    check(!different,"all private buster pixels match the independent stock Cx4/OAM reference");
    check(o->x==position[seat][0]+native_buster_origin[0] && o->y==position[seat][1]+native_buster_origin[1],
          "private buster position matches the original native presentation frame");
  }
  const char *capture=getenv("MMX2_COOP_SCREENSHOT");
  if(capture) {
    char path[1024];check(snprintf(path,sizeof(path),"%s.shots-%u.ppm",capture,coop_context.players[0].character)<(int)sizeof(path),"shot capture path fits");
    FILE *f=fopen(path,"wb");check(f!=NULL,"shot capture opens");
    unsigned width=256+g_ppu->extraLeftRight*2;fprintf(f,"P6\n%u 224\n255\n",width);
    for(unsigned y=0;y<224;++y)for(unsigned x=0;x<width;++x) {
      const uint8_t *p=g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4;uint8_t rgb[3]={p[2],p[1],p[0]};fwrite(rgb,1,3,f);
    }
    fclose(f);
  }
  coop_combat_replay("visible native shot caches rollback match");
  check(RtlLoadSnapshotFromMemory(saved,n),"shot fixture restores original world");free(saved);
}
static uint64_t shot_picture(unsigned seat,unsigned *opaque) {
  uint64_t hash=UINT64_C(1469598103934665603);*opaque=0;
  for(size_t i=0;i<g_ppu->extraObjectCount;++i) {
    const PpuExtraObject *o=&g_ppu->extraObjects[i];
    if(X2CoopRuntimePrivateObjectOwner(o)!=(int)seat)continue;
    const unsigned fields[]={(unsigned)o->x,(unsigned)o->y,o->width,o->height,o->priority,o->oamSlot};
    for(unsigned j=0;j<6;++j)hash=(hash^fields[j])*UINT64_C(1099511628211);
    for(unsigned y=0;y<o->height;++y)for(unsigned x=0;x<o->width;++x) {
      unsigned color=o->pixels[y*o->stride+x];*opaque+=(color&32768)!=0;
      hash=(hash^color)*UINT64_C(1099511628211);
    }
  }
  return hash;
}
#include "mmx_coop_pool_pressure_test.inc"
#include "mmx_coop_charged_pair_test.inc"
#include "mmx_coop_charged_native_test.inc"
#include "mmx_coop_silk_item_test.inc"
#include "mmx_coop_wheel_block_test.inc"
#include "mmx_coop_charged_mine_test.inc"
static void coop_reused_shot_check(void) {
  const size_t cap=2u*1024u*1024u;
  uint8_t *saved=malloc(cap),*retired=malloc(cap),*ready=malloc(cap);
  check(saved && retired && ready,"reused-shot comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"reused-shot comparison saves");
  /* Obtain real old descriptors through native charged shots, then retire
   * them normally. Do not manufacture a live pose, upload or result flag. */
  for(unsigned i=0;i<201;++i)frame(SNES_PAD_Y|(SNES_PAD_Y<<12));
  unsigned old[2][9]={{0}};
  for(unsigned i=0;i<24;++i) {
    frame(0);
    for(unsigned seat=0;seat<2;++seat)for(unsigned slot=0;slot<9;++slot) {
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:
          coop_context.players[seat].shots+slot*64;
      if(b[0] && coop_word(b+0x31))old[seat][slot]=coop_word(b+0x31);
    }
  }
  unsigned live=1;
  for(unsigned i=0;i<180 && live;++i) {
    live=0;
    for(unsigned seat=0;seat<2;++seat)for(unsigned slot=0;slot<9;++slot) {
      uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:
          coop_context.players[seat].shots+slot*64;
      if(b[0]) {++live;coop_place(b,coop_word(g_ram+0x1e5d)+600,coop_word(b+8));}
    }
    frame(0);
  }
  check(!live,"native charged shots retire before slot reuse");
  for(unsigned seat=0;seat<2;++seat) {
    unsigned retained=0;
    for(unsigned slot=0;slot<9;++slot) {
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:
          coop_context.players[seat].shots+slot*64;
      retained+=old[seat][slot] && old[seat][slot]==coop_word(b+0x31);
    }
    printf("reused-shot prerequisite: seat=%u retained_native_directories=%u\n",seat,retained);
    check(retained>0,"retired slots retain actual previous charged-shot directories");
  }
  size_t rn=RtlSaveSnapshotToMemory(retired,cap);check(rn>0,"retired-shot prerequisite saves");
  unsigned exposed[2]={0};
  for(unsigned seat=0;seat<2;++seat)for(unsigned weapon=0;weapon<=16;weapon+=2) {
    check(RtlLoadSnapshotFromMemory(retired,rn),"reused-shot comparison restores retired slots");
    g_ram[X2_COOP_BODY+0x28]=128;coop_context.players[1].body[0x28]=128;
    for(unsigned i=0;i<16;i+=2) {
      g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;
      coop_context.players[1].energy[i]=0;coop_context.players[1].energy[i+1]=28;
    }
    for(unsigned choice=0;choice<weapon/2;++choice) {
      g_ram[X2_COOP_BODY+0x28]=128;coop_context.players[1].body[0x28]=128;
      frame(SNES_PAD_R<<(seat*12));for(unsigned i=0;i<40;++i)frame(0);
    }
    const uint8_t *body=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    check(body[0x33]==weapon,"reused-shot prerequisite selects the actual native weapon");
    size_t qn=RtlSaveSnapshotToMemory(ready,cap);check(qn>0,"pre-allocation reused-shot state saves");
    uint64_t expected[12];unsigned pixels[12],pending=0,visible=0;
    for(unsigned lane=0;lane<2;++lane) {
      check(RtlLoadSnapshotFromMemory(ready,qn),"reused-shot lane restores identical native state");
      /* Only the comparison lane clears unused old directory words. The
       * other lane retains actual charged-shot debris through allocation. */
      if(!lane)for(unsigned slot=0;slot<9;++slot) {
        uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:
            coop_context.players[seat].shots+slot*64;
        check(!b[0],"directory comparison only touches inactive slots");b[0x31]=b[0x32]=0;
      }
      for(unsigned tick=0;tick<12;++tick) {
        frame((!tick || weapon==12)?SNES_PAD_Y<<(seat*12):0);
        unsigned opaque;uint64_t picture=shot_picture(seat,&opaque);
        if(!lane) {expected[tick]=picture;pixels[tick]=opaque;}
        else {
          check(picture==expected[tick] && opaque==pixels[tick],
                "reused native shot pixels/palette/position ignore unconsumed stale directories");
          visible+=opaque!=0;
          for(unsigned slot=0;slot<9;++slot) {
            const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:
                coop_context.players[seat].shots+slot*64;
            pending+=b[0] && (b[0x17]&128) && old[seat][slot] &&
                coop_word(b+0x31)==old[seat][slot];
          }
        }
      }
    }
    printf("reused-shot comparison: seat=%u weapon=%u visible_frames=%u pending_stale_samples=%u\n",
        seat,weapon,visible,pending);
    check(visible>0,"reused-shot comparison observes actual rendered attacks");exposed[seat]+=pending;
  }
  check(exposed[0] && exposed[1],"both seats expose native pending poses with previous occupant directories");
  check(RtlLoadSnapshotFromMemory(saved,n),"reused-shot comparison restores original gameplay");
  free(saved);free(retired);free(ready);
}
static void coop_weapon_picture_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*ready=malloc(cap);
  check(saved && ready,"different-weapon picture comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"different-weapon picture comparison saves");
  for(unsigned seat=0;seat<2;++seat)for(unsigned weapon=0;weapon<=16;weapon+=2) {
    check(RtlLoadSnapshotFromMemory(saved,n),"weapon picture comparison restores the initial stage");
    /* Keep both actors eligible for input during the long native shoulder
     * cycling setup. Enemy contact is qualified separately. */
    g_ram[X2_COOP_BODY+0x28]=128;coop_context.players[1].body[0x28]=128;
    for(unsigned i=0;i<16;i+=2) {
      g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;
      coop_context.players[1].energy[i]=0;coop_context.players[1].energy[i+1]=28;
    }
    for(unsigned choice=0;choice<weapon/2;++choice) {
      g_ram[X2_COOP_BODY+0x28]=128;coop_context.players[1].body[0x28]=128;
      frame(SNES_PAD_R<<(seat*12));for(unsigned i=0;i<40;++i)frame(0);
    }
    unsigned other=seat^1;
    if(weapon==2) {frame(SNES_PAD_R<<(other*12));for(unsigned i=0;i<40;++i)frame(0);}
    unsigned selected=seat?coop_context.players[1].body[0x33]:g_ram[X2_COOP_BODY+0x33];
    check(selected==weapon,"picture fixture selects its weapon through original shoulder cycling");
    /* Strike Chain's original $01:9964 checks held Fire at $0A0F. Releasing
     * the button retracts it before this sample; exercise an active chain. */
    unsigned held=weapon==12?SNES_PAD_Y<<(seat*12):0;
    frame(SNES_PAD_Y<<(seat*12));for(unsigned i=0;i<3;++i)frame(held);
    size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn>0,"active weapon picture checkpoint saves");
    for(unsigned i=0;i<4;++i)frame(held);
    unsigned expected_opaque,actual_opaque;uint64_t expected=shot_picture(seat,&expected_opaque);
    check(RtlLoadSnapshotFromMemory(ready,rn),"active weapon picture checkpoint restores");
    frame(held|(SNES_PAD_R<<(other*12)));for(unsigned i=0;i<3;++i)frame(held);
    uint64_t actual=shot_picture(seat,&actual_opaque);
    unsigned changed=other?coop_context.players[1].body[0x33]:g_ram[X2_COOP_BODY+0x33];
    printf("independent weapon picture: seat=%u weapon=%u other=%u opaque=%u/%u hash=%016llx/%016llx\n",
        seat,weapon,changed,expected_opaque,actual_opaque,(unsigned long long)expected,(unsigned long long)actual);
    if(!changed || changed==weapon) {
      const uint8_t *b=other?coop_context.players[1].body:g_ram+X2_COOP_BODY;
      printf("weapon change guards: action=%u/%u hp=%u invulnerable=%u lock=%u script=%u flags=%u delay=%u global=%u/%u freeze=%u/%u input=%04x/%04x\n",
          b[2],b[3],b[0x27]&127,b[0x28],b[0x35],b[0x6e],b[0x7e],b[0xab],g_ram[0x1f36],g_ram[0x1f45],
          g_ram[0x1f24],g_ram[0x1f2b],coop_word(b+0x36),coop_word(b+0x3a));
    }
    if(!expected_opaque || !actual_opaque)for(unsigned slot=0;slot<9;++slot) {
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:coop_context.players[seat].shots+slot*64;
      if(b[0])printf("weapon picture slot: slot=%u state=%u/%u/%u/%u class=%u visible=%u group=%02x pose=%02x xy=%u,%u table=%04x\n",
          slot,b[0],b[1],b[2],b[3],b[10],b[14],b[22],b[23],coop_word(b+5),coop_word(b+8),coop_word(b+0x31));
    }
    check(changed!=weapon && changed!=0,"other seat changes to a distinct native weapon");
    check(expected_opaque && expected_opaque==actual_opaque && expected==actual,
          "active projectile pixels, palette and position survive the other seat's native weapon load");
    if(weapon==14) {
      check(coop_context.players[seat].weapon_lock && !coop_context.players[other].weapon_lock && !g_ram[0x1f45],
            "active native projectile locks only its owner while the global scene gate stays clear");
      coop_combat_replay("active personal weapon lock survives actual rollback");
      frame(SNES_PAD_R<<(seat*12));frame(0);
      selected=seat?coop_context.players[seat].body[0x33]:g_ram[X2_COOP_BODY+0x33];
      check(selected==weapon,"original weapon-switch guard still blocks the projectile owner");
      /* Position the projectile outside visibility, then let original update,
       * visibility and cleanup code retire it. Never clear its live/counter
       * flags to manufacture the cleanup result. */
      for(unsigned slot=0;slot<9;++slot) {
        uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:coop_context.players[seat].shots+slot*64;
        if(b[0])coop_place(b,coop_word(g_ram+0x1e5d)+600,coop_word(b+8));
      }
      for(unsigned i=0;i<30 && coop_context.players[seat].weapon_lock;++i)frame(0);
      check(!coop_context.players[seat].weapon_lock && !coop_context.players[other].weapon_lock && !g_ram[0x1f45],
            "native offscreen retirement releases the personal counter without changing the scene gate");
      frame(SNES_PAD_R<<(seat*12));frame(0);
      selected=seat?coop_context.players[seat].body[0x33]:g_ram[X2_COOP_BODY+0x33];
      check(selected==16,"projectile owner can switch weapons again after original native cleanup");
    }
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"global scene-gate check restores the initial stage");
  g_ram[0x1f45]=1;frame(SNES_PAD_R|(SNES_PAD_R<<12));frame(0);
  check(!g_ram[X2_COOP_BODY+0x33] && !coop_context.players[1].body[0x33] && g_ram[0x1f45]==1,
        "the original global scene lock remains authoritative for both native controllers");
  check(RtlLoadSnapshotFromMemory(saved,n),"different-weapon picture comparison restores original inventory");free(saved);free(ready);
}
static void coop_menu_check(bool acquired_tank,unsigned tank_index) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native pause ownership fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"native pause ownership fixture saves");
  for(unsigned seat=0;seat<2;++seat) {
    check(RtlLoadSnapshotFromMemory(saved,n),"native pause ownership fixture restores");
    /* Unlocks are prerequisites, not selection results. */
    for(unsigned i=1;i<16;i+=2)g_ram[X2_COOP_ENERGY+i]|=64;
    g_ram[X2_COOP_BODY+0x27]=136;coop_context.players[1].body[0x27]=134;
    if(!acquired_tank)g_ram[0x1fb6]=0x8e;
    else check(tank_index<4 && (g_ram[0x1fb6+tank_index]&128) && (g_ram[0x1fb6+tank_index]&31)>=10,
        "native menu uses the actually acquired and natively filled tank");
    unsigned tank_before=g_ram[0x1fb6+tank_index]&31;uint8_t other_tanks[4];memcpy(other_tanks,g_ram+0x1fb6,4);
    frame(SNES_PAD_START<<(seat*12));
    for(unsigned i=0;i<180 && (g_ram[0x1ed9]!=2 || X2CoopRuntimeMenuOwner()!=seat+1);++i)frame(0);
    printf("native co-op menu opens: seat=%u state=%u/%u cursor=%u owner=%u world=%u/%u\n",
        seat,g_ram[0x1ed9],g_ram[0x1eda],g_ram[0x1ee2],coop_context.anchor,g_ram[0xd1],g_ram[0xd2]);
    check(g_ram[0x1ed9]==2 && X2CoopRuntimeMenuOwner()==seat+1 && coop_context.anchor==seat,"either seat opens its own original pause menu");
    for(unsigned i=0;i<20;++i)frame(0);
    unsigned cursor=g_ram[0x1ee2];
    frame(SNES_PAD_DOWN<<((seat^1)*12));for(unsigned i=0;i<5;++i)frame(0);
    check(g_ram[0x1ee2]==cursor,"other seat cannot move the owner's native menu cursor");
    frame(SNES_PAD_DOWN<<(seat*12));for(unsigned i=0;i<5;++i)frame(0);
    printf("native co-op menu selection: seat=%u cursor=%u before=%u\n",seat,g_ram[0x1ee2],cursor);
    check(g_ram[0x1ee2]==2,"owner selects the next unlocked native special weapon");
    coop_combat_replay("active owner menu rollback matches");
    unsigned other_hp=coop_context.players[seat^1].body[0x27]&127;
    frame(SNES_PAD_RIGHT<<(seat*12));for(unsigned i=0;i<5;++i)frame(0);
    check(g_ram[0x1eda]==2,"owner reaches the shared native subtank menu");
    /* Original grid: up/down toggles bit1, left/right selects bit0. */
    if(tank_index&2) {frame(SNES_PAD_DOWN<<(seat*12));for(unsigned gap=0;gap<5;++gap)frame(0);}
    if(tank_index&1) {frame(SNES_PAD_RIGHT<<(seat*12));for(unsigned gap=0;gap<5;++gap)frame(0);}
    printf("earned tank cursor: owner=%u expected=%u state=%u cursor=%u\n",seat,tank_index,g_ram[0x1eda],g_ram[0x1ee2]);
    if(acquired_tank)check(g_ram[0x1eda]==2 && g_ram[0x1ee2]==22+tank_index*2,
        "original native grid selects the genuinely acquired slot before the actual heal input");
    frame(SNES_PAD_Y<<(seat*12));frame(0);
    coop_combat_replay("active subtank healing rollback matches");
    for(unsigned i=0;i<70;++i)frame(0);
    printf("native co-op subtank: owner=%u hp=%u other=%u slot=%u tank=%02x all=%02x/%02x/%02x/%02x\n",seat,
        g_ram[X2_COOP_BODY+0x27]&127,coop_context.players[seat^1].body[0x27]&127,tank_index,g_ram[0x1fb6+tank_index],
        g_ram[0x1fb6],g_ram[0x1fb7],g_ram[0x1fb8],g_ram[0x1fb9]);
    check((g_ram[X2_COOP_BODY+0x27]&127)==g_ram[0x1fd1] &&
        (coop_context.players[seat^1].body[0x27]&127)==other_hp && (g_ram[0x1fb6+tank_index]&31)<tank_before,
        "shared subtank drains through native healing for only its menu owner");
    if(acquired_tank)for(unsigned i=0;i<4;++i)if(i!=tank_index)
      check(g_ram[0x1fb6+i]==other_tanks[i],"native menu leaves every nonselected earned tank unchanged");
    /* Right-column tanks first move left within the original grid. */
    for(unsigned move=0;move<3 && g_ram[0x1eda];++move) {
      frame(SNES_PAD_LEFT<<(seat*12));for(unsigned i=0;i<5;++i)frame(0);
    }
    check(!g_ram[0x1eda] && g_ram[0x1ee2]==2,"subtank returns to the owner's selected native weapon");
    frame(SNES_PAD_START<<(seat*12));
    for(unsigned i=0;i<240 && X2CoopRuntimeMenuOwner();++i)frame(0);
    for(unsigned i=0;i<5;++i)frame(0);
    unsigned chosen=seat==coop_context.current?g_ram[X2_COOP_BODY+0x33]:coop_context.players[seat].body[0x33];
    unsigned other=seat!=coop_context.current?g_ram[X2_COOP_BODY+0x33]:coop_context.players[seat^1].body[0x33];
    printf("native co-op menu exits: seat=%u state=%u anchor=%u selections=%u/%u\n",seat,g_ram[0x1ed9],coop_context.anchor,chosen,other);
    check(!X2CoopRuntimeMenuOwner() && !coop_context.anchor && chosen==2 && !other,
          "native menu commits only its owner's weapon and restores the world anchor");
  }
  if(!acquired_tank)check(RtlLoadSnapshotFromMemory(saved,n),"native menu fixture restores original inventory");free(saved);
}
static void coop_hud_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native HUD comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n>0,"native HUD comparison saves");
  const unsigned cases[][2]={{16,1},{16,7},{16,8},{16,9},{16,15},{16,16},{28,13},{28,28},{32,31},{32,32}};
  for(unsigned c=0;c<sizeof(cases)/sizeof(cases[0]);++c) {
    check(RtlLoadSnapshotFromMemory(saved,n),"native HUD comparison restores");
    g_ram[0x1fd1]=(uint8_t)cases[c][0];g_ram[X2_COOP_BODY+0x27]=(uint8_t)(128|cases[c][1]);
    frame(0);frame(0);
    const PpuExtraObject *hud=NULL;
    for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(!g_ppu->extraObjects[i].oamSlot)hud=&g_ppu->extraObjects[i];
    check(hud && hud->width==64 && hud->height==96 && hud->x==8-g_ppu->extraLeftCur,
        "fixed four-column HUD stays inside the actual native or wide viewport");
    uint16_t reference[16*80]={0};
    /* Real original Cx4/OAM bar strips are the independent reference. Only
     * decode the native HP column, excluding the character badge. */
    for(int slot=6;slot>=0;--slot) {
      unsigned xy=g_ppu->oam[slot*2],attr=g_ppu->oam[slot*2+1];
      int sx=(int)(xy&255)-8,sy=(int)(xy>>8);
      if(sx || sy>=80 || (attr>>8)!=0x34)continue;
      for(unsigned y=0;y<16 && sy+(int)y<80;++y)for(unsigned x=0;x<16;++x) {
        unsigned tile=((attr&255)+y/8*16+x/8)&255,at=(PPU_objTileAdr1(g_ppu)+tile*16+(y&7))&32767;
        unsigned lo=g_ppu->vram[at],hi=g_ppu->vram[(at+8)&32767],shift=7-(x&7);
        unsigned color=((lo>>shift)&1)|(((lo>>(shift+8))&1)<<1)|(((hi>>shift)&1)<<2)|(((hi>>(shift+8))&1)<<3);
        if(color)reference[(sy+y)*16+x]=(uint16_t)(32768|g_ppu->cgram[160+color]);
      }
    }
    unsigned different=0,reserved=0;
    for(unsigned y=0;y<80;++y)for(unsigned x=0;x<16;++x)different+=reference[y*16+x]!=hud->pixels[y*hud->stride+x];
    for(unsigned y=0;y<96;++y)for(unsigned x=16;x<32;++x)reserved+=hud->pixels[y*hud->stride+x]!=0 || hud->pixels[y*hud->stride+x+32]!=0;
    printf("native HP HUD: maximum=%u value=%u pixel_differences=%u reserved_pixels=%u\n",cases[c][0],cases[c][1],different,reserved);
    check(!different && !reserved,"partial HP strips match native output while both buster columns stay reserved");
    for(unsigned seat=0;seat<2;++seat) {
      const PpuExtraObject *local=X2CoopRuntimeLocalHud(seat);unsigned differences=0;
      check(local && local->width==32 && local->height==96 && local->stride==32,
          "local HUD has exactly its own health and ammo columns");
      for(unsigned y=0;y<96;++y)for(unsigned x=0;x<32;++x)
        differences+=local->pixels[y*local->stride+x]!=hud->pixels[y*hud->stride+seat*32+x];
      check(!differences,"each logical seat's HUD preserves its native meter and character badge");
    }
  }
  const X2CoopContext *shown=X2CoopRuntimeVisibleContext();X2CoopContext before=*shown;
  uint16_t compact[32*196],local[2][32*96];
  X2CoopHudRenderLayout(g_ppu,shown,coop_zero_assets,g_snes->cart->rom,g_snes->cart->romImageSize,
      g_ram[0x1fd1],-1,true,compact);
  for(unsigned seat=0;seat<2;++seat)X2CoopHudRenderLayout(g_ppu,shown,coop_zero_assets,
      g_snes->cart->rom,g_snes->cart->romImageSize,g_ram[0x1fd1],(int)seat,false,local[seat]);
  unsigned xseat=shown->players[0].character==X2_COOP_X?0:1,x_differences=0,gap=0,bottom=0;
  for(unsigned y=0;y<96;++y)for(unsigned x=0;x<32;++x)x_differences+=compact[y*32+x]!=local[xseat][y*32+x];
  for(unsigned y=96;y<100;++y)for(unsigned x=0;x<32;++x)gap+=compact[y*32+x]!=0;
  for(unsigned y=116;y<196;++y)for(unsigned x=0;x<16;++x)bottom+=compact[y*32+x]!=0;
  check(!x_differences && !gap && bottom,"compact HUD keeps X upright above Zero's separate inverted meters in either roster");
  check(!memcmp(shown,&before,sizeof(before)),"HUD layouts leave private gameplay state unchanged");
  check(RtlLoadSnapshotFromMemory(saved,n),"native HUD comparison restores original HP");free(saved);
}
static void coop_actual_heart_hud_check(void) {
  /* Observe an actually earned maximum. Never supply the upgrade or replace
   * the displayed co-op HP; only the detached reference receives that HP. */
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"earned Heart Tank HUD comparison allocates");
  frame(0);frame(0);
  unsigned maximum=g_ram[0x1fd1],hp[2];uint16_t shown[2][16*80];
  const PpuExtraObject *hud=NULL;
  for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(!g_ppu->extraObjects[i].oamSlot)hud=&g_ppu->extraObjects[i];
  check(hud && hud->width==64 && hud->height==96,"actual upgrade renders both shared-maximum HP columns");
  for(unsigned seat=0;seat<2;++seat) {
    const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    check(coop_context.players[seat].status==X2_COOP_ALIVE,"both living actors retain their actual post-upgrade HP");
    hp[seat]=b[0x27]&127;check(hp[seat]<=maximum,"actual upgraded body HP stays within the shared maximum");
    for(unsigned y=0;y<80;++y)for(unsigned x=0;x<16;++x)shown[seat][y*16+x]=hud->pixels[y*hud->stride+seat*32+x];
  }
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"actually earned Heart Tank state saves");
  check(X2CoopRuntimeDetach(),"earned HUD uses original detached Cx4/OAM reference");
  for(unsigned seat=0;seat<2;++seat) {
    g_ram[X2_COOP_BODY+0x27]=(uint8_t)(128|hp[seat]);frame(0);frame(0);
    check(g_ram[0x1fd1]==maximum,"original reference retains the actually earned maximum");
    uint16_t reference[16*80]={0};
    for(int slot=6;slot>=0;--slot) {
      unsigned xy=g_ppu->oam[slot*2],attr=g_ppu->oam[slot*2+1];
      int sx=(int)(xy&255)-8,sy=(int)(xy>>8);if(sx || sy>=80 || (attr>>8)!=0x34)continue;
      for(unsigned y=0;y<16 && sy+(int)y<80;++y)for(unsigned x=0;x<16;++x) {
        unsigned tile=((attr&255)+y/8*16+x/8)&255,at=(PPU_objTileAdr1(g_ppu)+tile*16+(y&7))&32767;
        unsigned lo=g_ppu->vram[at],hi=g_ppu->vram[(at+8)&32767],shift=7-(x&7);
        unsigned color=((lo>>shift)&1)|(((lo>>(shift+8))&1)<<1)|(((hi>>shift)&1)<<2)|(((hi>>(shift+8))&1)<<3);
        if(color)reference[(sy+y)*16+x]=(uint16_t)(32768|g_ppu->cgram[160+color]);
      }
    }
    unsigned different=0,opaque=0;
    for(unsigned i=0;i<16*80;++i) {different+=reference[i]!=shown[seat][i];opaque+=reference[i]!=0;}
    printf("earned Heart Tank HUD: roster=%u seat=%u max=%u HP=%u opaque=%u pixel_differences=%u\n",
        coop_context.players[0].character,seat,maximum,hp[seat],opaque,different);
    check(opaque && !different,"both actual Heart Tank HP columns match original upgraded native pixels");
  }
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"earned HUD restores its co-op roster");
  check(RtlLoadSnapshotFromMemory(saved,n),"earned HUD restores actual acquired inventory and both private actors");
  coop_combat_replay("actually acquired Heart Tank max/HP/HUD survive current-build rollback");free(saved);
}
static void coop_x_palette_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native X palette comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n>0,"native X palette comparison saves");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1,different=0,unresolved=0;
  for(unsigned i=0;i<240;++i) {
    frame(SNES_PAD_Y<<(x*12));uint16_t colors[256];memcpy(colors,g_ppu->cgram,sizeof(colors));
    unresolved+=!X2CoopRuntimeRenderPalette(colors);
    if(memcmp(colors+144,g_ppu->cgram+144,16*sizeof(uint16_t))) {
      if(different<4) {
        const uint8_t *b=x==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[x].body;
        printf("native X palette difference: frame=%u phase=%u index=%u timer=%u\n",i,b[0x5b],b[0x82],b[0x5a]);
      }
      ++different;
    }
  }
  printf("native X charge palette: seat=%u frames=240 differences=%u\n",x,different);
  check(!different && !unresolved,"private X colors preserve the complete native charge flash cadence");
  check(RtlLoadSnapshotFromMemory(saved,n),"native X palette comparison restores original world");free(saved);
}
static void coop_weapon_hud_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"eight-weapon HUD comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n>0,"eight-weapon HUD comparison saves");
  for(unsigned i=0;i<16;i+=2) {
    g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;
    coop_context.players[1].energy[i]=0;coop_context.players[1].energy[i+1]=14;
  }
  for(unsigned weapon=2;weapon<=16;weapon+=2) {
    frame(SNES_PAD_R|(SNES_PAD_R<<12));for(unsigned i=0;i<40;++i)frame(0);
    printf("native weapon cycling: expected=%u selected=%u/%u\n",weapon,g_ram[X2_COOP_BODY+0x33],coop_context.players[1].body[0x33]);
    check(g_ram[X2_COOP_BODY+0x33]==weapon && coop_context.players[1].body[0x33]==weapon,
        "both seats cycle to the next native unlocked weapon");
    g_ram[X2_COOP_ENERGY+weapon-1]=(uint8_t)((g_ram[X2_COOP_ENERGY+weapon-1]&192)|142);
    frame(0);frame(0);
    const PpuExtraObject *hud=NULL;
    for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(!g_ppu->extraObjects[i].oamSlot)hud=&g_ppu->extraObjects[i];
    check(hud!=NULL,"both weapon columns remain in the fixed HUD");uint16_t reference[16*96]={0};
    for(int slot=15;slot>=7;--slot) {
      unsigned xy=g_ppu->oam[slot*2],attr=g_ppu->oam[slot*2+1];
      int sx=(int)(xy&255)-24,sy=(int)(xy>>8);if(sx || sy>=96 || (attr>>8)!=0x36)continue;
      for(unsigned y=0;y<16 && sy+(int)y<96;++y)for(unsigned x=0;x<16;++x) {
        unsigned tile=((attr&255)+y/8*16+x/8)&255,at=(PPU_objTileAdr1(g_ppu)+tile*16+(y&7))&32767;
        unsigned lo=g_ppu->vram[at],hi=g_ppu->vram[(at+8)&32767],shift=7-(x&7);
        unsigned color=((lo>>shift)&1)|(((lo>>(shift+8))&1)<<1)|(((hi>>shift)&1)<<2)|(((hi>>(shift+8))&1)<<3);
        if(color)reference[(sy+y)*16+x]=(uint16_t)(32768|g_ppu->cgram[176+color]);
      }
    }
    unsigned different=0,opaque=0;
    for(unsigned y=0;y<96;++y)for(unsigned x=0;x<16;++x) {
      unsigned color=reference[y*16+x];opaque+=color!=0;
      different+=hud->pixels[y*hud->stride+x+16]!=color;
      different+=hud->pixels[y*hud->stride+x+48]!=color;
    }
    printf("native weapon HUD: weapon=%u opaque=%u differences=%u\n",weapon/2,opaque,different);
    check(opaque>0 && !different,"both personal weapon bars and icons match native OAM/VRAM/palette pixels");
  }
  coop_combat_replay("personal weapon art caches and fixed HUD rollback match");
  check(RtlLoadSnapshotFromMemory(saved,n),"weapon HUD comparison restores original inventory");free(saved);
}
#include "mmx_coop_pickup_sizes_test.inc"
static void coop_pickup_check(void) {
  if(getenv("MMX2_PICKUP_SIZES_PROBE")) {coop_pickup_sizes_check();return;}
  bool airborne=getenv("MMX2_REFILL_AIRBORNE_PROBE")!=NULL;
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native pickup fixture allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n>0,"native pickup fixture saves");
  /* Initialize only a normal item descriptor in an empty shared slot. Its
   * initialization, movement, overlap, refill and removal all run natively. */
  for(unsigned seat=0;seat<2;++seat)for(unsigned kind=0;kind<6;++kind) {
    if(airborne && kind)continue;
    check(RtlLoadSnapshotFromMemory(saved,n),"native pickup fixture restores");
    if(airborne) {
      /* Reuse the visible enemy-floor area from the death checks. The
       * original spawn corridor ends a jump before the item lock starts. */
      for(unsigned player=0;player<2;++player) {
        uint8_t *p=player?coop_context.players[player].body:g_ram+X2_COOP_BODY;
        coop_place(p,293-player*32,872);memcpy(p+0x22,p+5,2);memcpy(p+0x24,p+8,2);
        memset(p+0x1a,0,4);p[4]=p[7]=0;p[0x28]=128;
      }
      for(unsigned tick=0;tick<16;++tick)frame(0);
      unsigned settled=0;
      for(;settled<180;++settled) {
        const uint8_t *a=g_ram+X2_COOP_BODY,*b=coop_context.players[1].body;
        if((a[0x2b]&4) && (b[0x2b]&4) && !a[2] && !b[2])break;
        g_ram[X2_COOP_BODY+0x28]=coop_context.players[1].body[0x28]=128;frame(0);
      }
      check(settled<180,"airborne refill starts both actors in original grounded idle");
    }
    g_ram[X2_COOP_BODY+0x27]=136;coop_context.players[1].body[0x27]=132;
    g_ram[0x1fb6]=128;
    g_ram[X2_COOP_ENERGY]=0;g_ram[X2_COOP_ENERGY+1]=(uint8_t)(192|(seat?10:4));
    coop_context.players[1].energy[0]=0;coop_context.players[1].energy[1]=(uint8_t)(seat?4:10);
    g_ram[X2_COOP_BODY+0x33]=coop_context.players[1].body[0x33]=kind==1?2:0;
    uint8_t *collector=seat?coop_context.players[1].body:g_ram+X2_COOP_BODY;
    if(kind==2)collector[0x27]=(uint8_t)(128|g_ram[0x1fd1]);
    if(kind==5)coop_place(coop_context.players[1].body,coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8));
    unsigned hp_other=(seat?g_ram[X2_COOP_BODY+0x27]:coop_context.players[1].body[0x27])&127;
    uint8_t *partner=seat?g_ram+X2_COOP_BODY:coop_context.players[1].body;
    unsigned floor_y=coop_word(partner+8),frozen_x=0,frozen_y=0,locked=0,moved=0;
    if(airborne) {
      for(unsigned tick=0;tick<4;++tick)frame(SNES_PAD_B<<((seat^1)*12));
      /* Original00:D9C8 subtracts vertical speed: positive is upward. */
      check(!(partner[0x2b]&4) && coop_word(partner+8)<floor_y && (int16_t)coop_word(partner+0x1c)>0,
          "the noncollector actually jumps through native controls before refill");
    }
    unsigned hp_before=collector[0x27]&127,lives=g_ram[0x1fb3],d=0x1518;
    while(d<0x1818 && g_ram[d])d+=48;
    check(d<0x1818,"native pickup fixture finds an empty shared item slot");
    memset(g_ram+d,0,48);g_ram[d]=1;g_ram[d+10]=(uint8_t)(kind==1 || kind==3?1:kind>=4?4:2);g_ram[d+11]=128;
    coop_place(g_ram+d,coop_word(collector+5),coop_word(collector+8)-12);
    unsigned frames=0,replayed=0,freeze_mask=0;
    for(;frames<240 && g_ram[d];++frames) {
      frame(0);
      if(airborne)for(unsigned i=0;i<8;++i)if(g_ram[0x1f24+i])freeze_mask|=1u<<i;
      if(airborne && g_ram[0x1f2b]) {
        unsigned x=coop_word(partner+5),y=coop_word(partner+8);
        if(!locked) {frozen_x=x;frozen_y=y;}
        else if(x!=frozen_x || y!=frozen_y)++moved;
        ++locked;
      }
      if(!replayed && kind<2 && g_ram[d+2]==6 && g_ram[d+3]==2) {
        coop_combat_replay("active collector refill rollback matches");replayed=1;
      }
    }
    unsigned hp=(seat?coop_context.players[1].body[0x27]:g_ram[X2_COOP_BODY+0x27])&127;
    unsigned other=(seat?g_ram[X2_COOP_BODY+0x27]:coop_context.players[1].body[0x27])&127;
    unsigned energy=seat?coop_word(coop_context.players[1].energy):coop_word(g_ram+X2_COOP_ENERGY)&0x3fff;
    unsigned other_energy=seat?coop_word(g_ram+X2_COOP_ENERGY)&0x3fff:coop_word(coop_context.players[1].energy);
    printf("native pickup: seat=%u kind=%u frames=%u hp=%u/%u energy=%u/%u tank=%02x lives=%u/%u\n",
        seat,kind,frames,hp,other,energy,other_energy,g_ram[0x1fb6],g_ram[0x1fb3],lives);
    check(!g_ram[d] && !g_ram[0x1f2b],"native item retires and releases its original world freeze");
    check(other==hp_other,"pickup never heals the other player");
    if(kind==0)check(hp==hp_before+8 && replayed,"native large health pickup heals only its collector");
    if(kind==1 || kind==3)check(energy==12*256 && other_energy==10*256,
        "selected or automatic native weapon refill belongs only to its collector");
    if(kind==2)check(hp==g_ram[0x1fd1] && g_ram[0x1fb6]>128,"full collector HP overflows into the shared subtank");
    if(kind>=4)check(g_ram[0x1fb3]==lives+1,"one native item grants exactly one shared life, including overlapping seats");
    if(airborne) {
      printf("airborne refill freeze: collector=%u locked=%u moved=%u floor=%u frozen=%u mask=%02x forced=%02x/%02x action=%02x/%02x\n",
          seat,locked,moved,floor_y,frozen_y,freeze_mask,partner[0x6e],partner[0xa3],partner[2],partner[3]);
      check(locked>=2 && frozen_y<floor_y && !moved,"ordinary native refill stops airborne noncollector physics for its entire collision freeze");
      coop_combat_replay("airborne refill release and resumed physics survive actual rollback");
      unsigned below=0,elapsed=0;
      for(;elapsed<120;++elapsed) {
        frame(0);unsigned y=coop_word(partner+8);below+=y>floor_y;
        if(y==floor_y)break;
      }
      printf("airborne native refill: roster=%u collector=%u lock_updates=%u moved=%u floor=%u frozen=%u landed=%u updates=%u below=%u\n",
          coop_context.players[0].character,seat,locked,moved,floor_y,frozen_y,coop_word(partner+8),elapsed,below);
      check(elapsed<120 && !below && coop_context.players[seat^1].status==X2_COOP_ALIVE,
          "airborne noncollector resumes native physics and lands on the original floor without penetration");
    }
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native pickup fixture restores original inventory");free(saved);
}
#include "mmx_coop_friendly_fire_test.inc"
#include "mmx_coop_zero_audio_test.inc"
#include "mmx_coop_zero_firelock_test.inc"
#include "mmx_coop_zero_state_locks_test.inc"
#include "mmx_coop_zero_capsule_lock_test.inc"
#include "mmx_coop_continuation_test.inc"
#include "mmx_coop_burner_owner_test.inc"
#include "mmx_coop_bubble_owner_test.inc"
#include "mmx_coop_stage_reset_test.inc"
#include "mmx_coop_retry_scan_test.inc"
#include "mmx_coop_hunter_award_test.inc"
#include "mmx_coop_intro_finish_test.inc"
#include "mmx_coop_dash_art_test.inc"
/* Private prepared-validation sources: export real cooperative state at an
 * existing ready boundary, then return before automated outcome checks. */
static bool coop_human_scene_export(const char *scene) {
  const char *prefix=getenv("MMX2_HUMAN_SCENE_EXPORT");if(!prefix)return false;
  check(X2CoopRuntimeAttached() && X2CoopRuntimeActive(),"human scene has an actual attached cooperative simulation");
  unsigned current=coop_context.current;
  if(getenv("MMX2_HUMAN_WEAPON_PREREQUISITES")) {
    /* Explicit earlier-progression/resource bypass only. Match the existing
     * charged-weapon setup's native arms bit and C000|1C00 meter encoding.
     * No selection, attack, projectile, victim or success state is supplied. */
    g_ram[0x1fd0]|=2;
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"human weapon prerequisites project each private inventory");
      for(unsigned slot=0;slot<X2_COOP_ENERGY_BYTES/2;++slot) {
        g_ram[X2_COOP_ENERGY+slot*2]=0;g_ram[X2_COOP_ENERGY+slot*2+1]=0xdc;
      }
      X2CoopContextCapture(&coop_context,g_ram);
    }
    check(X2CoopContextSelect(&coop_context,g_ram,current),"human weapon prerequisites restore the actual world owner");
    unsigned unlocked=0;for(unsigned i=0;i<8;++i)unlocked+=(g_ram[X2_COOP_ENERGY+i*2+1]&64)!=0;
    check(unlocked==8,"human weapon source actually contains all eight shared native unlocks");
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      for(unsigned slot=0;slot<X2_COOP_ENERGY_BYTES/2;++slot)check((coop_word(e+slot*2)&0x3fff)==0x1c00,
          "human weapon source retains each actual private full meter");
    }
    printf("Human scene bypass: all eight shared native weapon unlocks; both private nine-meter reserves28.0; native arms upgrade bit02. No attacks or outcomes supplied.\n");
  }
  for(unsigned seat=0;seat<2;++seat)check(coop_context.players[seat].status==X2_COOP_ALIVE &&
      !coop_context.players[seat].transport.phase && (coop_hurt_body(seat)[0x27]&127),"human scene retains both actual living roster members and positive private HP");
  char path[1024];check(snprintf(path,sizeof(path),"%s.%s-r%u.sav",prefix,scene,coop_context.players[0].character)<(int)sizeof(path),"human scene export path fits");
  check(RtlSaveSnapshot(path),"genuine current-build cooperative human scene exports");
  printf("Human scene exported: path=%s stage=%u variant=%u checkpoint=%u roster=%u camera=%u,%u body=%u,%u/%u,%u armor=%02x\n",
      path,g_ram[0x1fad],g_ram[0x1fae],g_ram[0x1fb4],coop_context.players[0].character,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),
      coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+5),coop_word(coop_hurt_body(1)+8),g_ram[0x1fd0]);fflush(stdout);
  return true;
}
#include "mmx_coop_low_roof_test.inc"
#include "mmx_coop_armor_visual_test.inc"
#include "mmx_coop_overlap_visual_test.inc"
#include "mmx_coop_render_replay_test.inc"
#include "mmx_coop_independent_view_test.inc"
static void coop_human_checkpoint_export(void) {
  unsigned stage=0,checkpoint=0;
  check(getenv("MMX2_HUMAN_SCENE_EXPORT") &&
      sscanf(getenv("MMX2_HUMAN_CHECKPOINT"),"%u,%u",&stage,&checkpoint)==2 && stage<=8 && checkpoint<=1,
      "human checkpoint preparation selects one ordinary authored stage/checkpoint source");
  const size_t cap=2u*1024u*1024u;uint8_t *caller=malloc(cap);check(caller!=NULL,"human checkpoint caller allocates");
  size_t n=RtlSaveSnapshotToMemory(caller,cap);check(n,"human checkpoint preserves its untouched caller");
  /* The original checkpoint directory supplies all positions, terrain,
   * actors and room limits. No checkpoint ROM field or result is patched. */
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
  g_ram[0x1fad]=(uint8_t)stage;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=(int)checkpoint;
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"human source requests the unchanged original checkpoint loader");
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned tick=0;
  for(;tick<3000;++tick) {
    frame(0);bool ready=coop_checkpoint<0 && X2CoopRuntimeActive() && g_ram[0xd1]==4 && g_ram[0xd2]==4 &&
        !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63];
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *b=coop_hurt_body(seat);const X2CoopPlayer *p=&coop_context.players[seat];
      ready=ready && p->status==X2_COOP_ALIVE && !p->transport.phase && b[1]==2 && b[3]==2 &&
          (b[2]==0 || b[2]==8 || b[2]==0x0a) && (b[0x27]&127) && !b[0x6e] && !(b[0xa3]&128);
    }
    if(ready)break;
  }
  coop_native_idle_state("human-authored-checkpoint",tick,false);
  check(tick<3000 && g_ram[0x1fad]==stage && g_ram[0x1fb4]==checkpoint,
      "native checkpoint loader genuinely initializes both living ordinary controllers before human export");
  char scene[64];snprintf(scene,sizeof(scene),"stage%u-cp%u",stage,checkpoint);
  check(coop_human_scene_export(scene),"human checkpoint source exports without asserting any mechanism outcome");
  check(RtlLoadSnapshotFromMemory(caller,n),"human checkpoint export restores its original caller");coop_checkpoint=-1;free(caller);
}
static void coop_crystal_field_picture(uint32_t *pixels) {
  static CoopNativeViewPicture picture;
  /* Class10 drives BG1 vertical HDMA; reuse the existing native BG1 renderer
   * and center crop rather than asking its invisible controller for OBJ art. */
  coop_view_native_picture(&picture,-1);memcpy(pixels,picture.pixels,COOP_CRYSTAL_FIELD_PIXELS*4);
}
#include "mmx_coop_weather_test.inc"
#include "mmx_coop_rewind_ui_test.inc"
#include "mmx_coop_lifecycle_guard_test.inc"
static void coop_zero_combat_check(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"original Zero combat fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"original Zero combat fixture saves");
  unsigned input=SNES_PAD_Y<<(zero*12);
  bool friendly=getenv("MMX2_FRIENDLY_FIRE_PROBE")!=NULL;
  if(friendly)coop_friendly_begin(zero);
  for(unsigned i=0;i<201;++i)coop_zero_check_frame(input,zero);
  X2ZeroCombat *z=&coop_context.players[zero].zero_combat;
  printf("co-op original Zero charge: seat=%u held=%u phase=%u\n",zero,z->charge,z->phase);
  check(z->charge==201,"original Zero reaches saber charge at 201 gameplay frames");
  if(friendly)coop_friendly_overlap=0;
  coop_combat_replay("charged Zero release rollback matches");
  unsigned emitted=0,recovered=0;
  for(unsigned i=1;i<=18;++i) {
    coop_zero_check_frame(0,zero);if(!emitted && z->fired)emitted=i;if(!recovered && !z->burst)recovered=i;
    if(i==8)coop_combat_replay("active original Zero beam rollback matches");
  }
  printf("co-op original Zero first burst: emitted=%u recovered=%u mask=%03x\n",emitted,recovered,z->shot_mask);
  check(emitted==8 && recovered==18 && z->combo==1 && z->ready,"original Zero first beam follows X3's 8/18 frame timing");
  if(friendly) {printf("first real friendly Zero beam: seat=%u overlap_samples=%u\n",zero,coop_friendly_overlap);
    check(coop_friendly_overlap,"first actual Zero beam crosses its unprotected teammate");coop_friendly_overlap=0;}
  emitted=recovered=0;
  for(unsigned i=1;i<=29;++i) {
    coop_zero_check_frame(i==1?input:0,zero);if(!emitted && z->fired)emitted=i;if(!recovered && !z->burst)recovered=i;
  }
  printf("co-op original Zero second burst: emitted=%u recovered=%u mask=%03x\n",emitted,recovered,z->shot_mask);
  check(emitted==10 && recovered==29 && z->combo==2 && z->ready,"original Zero second beam follows X3's 10/29 frame timing");
  if(friendly) {printf("second real friendly Zero beam: seat=%u overlap_samples=%u\n",zero,coop_friendly_overlap);
    check(coop_friendly_overlap,"second actual Zero beam crosses its unprotected teammate");}
  for(unsigned i=0;i<180 && (z->shot_mask || coop_context.players[zero].body[0x7d]);++i)frame(0);
  check(!z->shot_mask && !coop_context.players[zero].body[0x7d],"original combo waits for native beams and their effects to retire");
  coop_enemy=0;
  for(unsigned i=0;i<300 && !coop_enemy;++i)frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
  check(coop_enemy && g_ram[coop_enemy] && (g_ram[coop_enemy+0x27]&127),"saber fixture reaches a real living enemy");
  unsigned ex=coop_word(g_ram+coop_enemy+5),ey=coop_word(g_ram+coop_enemy+8);
  uint8_t *body=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
  uint8_t *other=zero!=coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero^1].body;
  coop_place(other,ex-80,coop_word(other+8));
  coop_place(body,ex-20,ey+18);body[0x69]&=191;
  frame(0);frame(input);
  check(z->slash==1 && z->projectile>=X2_COOP_SHOTS && z->projectile<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES,
        "original charge combo begins the saber attack");
  const uint8_t *saber=zero==coop_context.current?g_ram+z->projectile:
      coop_context.players[zero].shots+z->projectile-X2_COOP_SHOTS;
  check(saber[0] && coop_word(saber+0x3e)==0x5a53,"saber owns its tagged native projectile slot");
  if(friendly) {
    uint8_t *attack=malloc(cap);check(attack!=NULL,"actual friendly saber lane allocates");
    size_t an=RtlSaveSnapshotToMemory(attack,cap);check(an,"actual ready saber saves before either collision lane");
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+0x26])
      coop_place(g_ram+d,coop_word(g_ram+0x1e5d)+1024,coop_word(g_ram+d+8));
    coop_friendly_begin(zero);
    for(unsigned tick=0;tick<40;++tick) {
      coop_friendly_frame(0,zero);
      if(tick==7)coop_combat_replay("real friendly saber geometry and untouched teammate survive rollback");
    }
    printf("original friendly saber: roster=%u shooter=%u offensive_overlap_samples=%u HP=%u\n",
        coop_context.players[0].character,zero,coop_friendly_overlap,coop_friendly_hp);
    check(coop_friendly_overlap,"real tagged saber crosses its unprotected teammate");
    check(RtlLoadSnapshotFromMemory(attack,an),"positive enemy hit restores the identical real saber");free(attack);
  }
  /* The same native owner/input/subtank/rollback checks must also work while
   * Zero's saber filters the player's native action-edge word. The helper
   * returns to this exact active attack before the real hit check continues. */
  coop_menu_check(false,0);
  for(unsigned i=0;i<24 && !z->hits;++i) {
    frame(0);
    if(z->slash>=7 && z->slash<=13) {
      const uint8_t *shot=zero==coop_context.current?g_ram+z->projectile:
          coop_context.players[zero].shots+z->projectile-X2_COOP_SHOTS;
      unsigned box=coop_word(shot+0x20),enemy_box=coop_word(g_ram+coop_enemy+0x20);
      const uint8_t *b=g_snes->cart->rom+0x30000+(box&32767);
      const uint8_t *e=g_snes->cart->rom+0x30000+(enemy_box&32767);
      printf("saber probe: age=%u shot=%u,%u face=%02x box=%04x(%d,%d,%u,%u) enemy=%u,%u box=%04x(%d,%d,%u,%u)\n",
          z->slash,coop_word(shot+5),coop_word(shot+8),shot[0x11],box,(int8_t)b[0],(int8_t)b[1],b[2],b[3],
          coop_word(g_ram+coop_enemy+5),coop_word(g_ram+coop_enemy+8),enemy_box,(int8_t)e[0],(int8_t)e[1],e[2],e[3]);
    }
  }
  printf("co-op original saber: age=%u hit_slots=%04x enemy_hp=%u\n",z->slash,z->hits,g_ram[coop_enemy+0x27]&127);
  check(z->hits && !(g_ram[coop_enemy+0x27]&127),"original saber arc reaches native enemy damage and destroys the eligible enemy");
  coop_combat_replay("active saber phase and native hit ownership rollback match");
  check(RtlLoadSnapshotFromMemory(saved,n),"original combat fixture restores its starting world");free(saved);
}
static void coop_zero_air_combat_check(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"original airborne combat fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"air combat fixture saves");
  unsigned fire=SNES_PAD_Y<<(zero*12),jump=SNES_PAD_B<<(zero*12);
  X2ZeroCombat *z=&coop_context.players[zero].zero_combat;
  for(unsigned i=0;i<201;++i)frame(fire);
  check(z->charge==201,"air combat retains original full charge prerequisite");
  for(unsigned burst=1;burst<=2;++burst) {
    for(unsigned i=0;i<180;++i) {
      const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
      if((b[0x2b]&4) && !b[2])break;
      frame(burst==1?fire:0);
    }
    for(unsigned i=0;i<4;++i)frame(jump|(burst==1?fire:0));
    const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
    check(!(b[0x2b]&4),"original native jump reaches an actual airborne release");
    if(burst==2)frame(fire);
    unsigned emitted=0,air_emitted=0,recovered=0;
    for(unsigned i=1;i<=180;++i) {
      frame(0);
      if(!emitted && z->fired) {
        emitted=i;air_emitted=z->air;
        coop_combat_replay("original airborne beam survives actual rollback");
      }
      if(!z->burst && z->combo==burst) {recovered=i;break;}
    }
    printf("original Zero air burst: seat=%u burst=%u emitted=%u airborne=%u recovered=%u combo=%u ready=%u\n",
        zero,burst,emitted,air_emitted,recovered,z->combo,z->ready);
    check(emitted && air_emitted && recovered && z->ready,
        "original charged beam fires in air and recovers its next combo");
  }
  for(unsigned i=0;i<240;++i) {
    const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
    if((b[0x2b]&4) && !b[2] && !z->shot_mask && !b[0x7d])break;
    frame(0);
  }
  {
    const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
    printf("air saber prerequisite: seat=%u current=%u action=%u/%u ground=%02x hp=%u xy=%u,%u combo=%u ready=%u shots=%03x cooldown=%u locks=%u/%u\n",
        zero,coop_context.current,b[2],b[3],b[0x2b],b[0x27]&127,coop_word(b+5),coop_word(b+8),
        z->combo,z->ready,z->shot_mask,b[0x7d],g_ram[0x1f4f],g_ram[0x1f45]);
    check((b[0x2b]&4) && !b[2] && !z->shot_mask && !b[0x7d],"air saber waits for native idle and projectile retirement");
  }
  for(unsigned i=0;i<4;++i)frame(jump);
  {
    const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
    check(!(b[0x2b]&4),"air saber prerequisite actually jumps out of native idle");
  }
  frame(fire);
  printf("air saber start: seat=%u slash=%u air=%u combo=%u ready=%u\n",zero,z->slash,z->air,z->combo,z->ready);
  check(z->slash==1 && z->air,"original saber combo begins from native airborne input");
  for(unsigned i=0;i<7;++i)frame(0);
  unsigned pose=X2ZeroCombatPose(z,coop_zero_assets,0),blade=X2ZeroCombatBlade(z);
  printf("original Zero air saber: seat=%u age=%u body=%u blade=%u\n",zero,z->slash,pose,blade);
  check(pose>=124 && pose<131 && blade>=145 && blade<152,
      "air saber uses original X3 air body and blade poses");
  coop_combat_replay("original airborne saber survives actual rollback");
  unsigned landed=0;
  for(unsigned i=0;i<240;++i) {
    frame(0);
    const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
    if(!z->slash && (b[0x2b]&4)) {landed=i+1;break;}
  }
  check(landed,"air combat releases native gravity and lands without a stuck action");
  check(RtlLoadSnapshotFromMemory(saved,n),"air combat fixture restores original world");free(saved);
}

#include "mmx_coop_charge_landing_test.inc"

typedef struct ArmorHeadReference {int x,y;unsigned flip,valid;} ArmorHeadReference;
static ArmorHeadReference armor_head_reference[10][80];
static unsigned armor_art_samples[2],armor_art_dx,armor_art_dy;
static unsigned chaser_graph_samples[2][5],chaser_graph_poses[2][5];
static void coop_vehicle_exit_check(unsigned seat) {
  if(!getenv("MMX2_VEHICLE_EXIT_CHECK"))return;
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native pilot exit comparison allocates");
  for(unsigned i=0;i<60;++i)frame(0);
  uint8_t *other=coop_context.players[seat^1].body;
  coop_place(other,coop_word(g_ram+0xccd)-80,coop_word(g_ram+0xcd0)+27);
  memcpy(other+0x22,other+5,2);memcpy(other+0x24,other+8,2);memset(other+0x1a,0,4);other[0x28]=128;
  g_ram[X2_COOP_BODY+0x27]=133;g_ram[X2_COOP_ENERGY+1]=199;
  X2CoopContextCapture(&coop_context,g_ram);
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"native pilot exit prerequisite saves");
  unsigned first[2]={0},lives=g_ram[0x1fb3];
  for(unsigned lane=0;lane<2;++lane) {
    if(!lane) {
      check(X2CoopRuntimeDetach(),"pilot exit reference detaches co-op");
    } else {
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"pilot exit comparison reattaches its original roster");
      check(RtlLoadSnapshotFromMemory(saved,n),"pilot exit comparison restores identical native input state");
    }
    for(unsigned tick=0;tick<120;++tick) {
      unsigned pad=tick<8?SNES_PAD_UP|SNES_PAD_B:SNES_PAD_RIGHT;
      frame(pad<<(lane?seat*12:0));
      const uint8_t *b=!lane || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(!first[lane] && b[2]!=0x2c && !(g_ram[0xcd8]&64)) {
        first[lane]=tick+1;
        printf("native armor first exit: lane=%u seat=%u tick=%u action=%02x/%02x pilot=%u,%u armor=%u,%u resources=%u/%u lives=%u\n",
            lane,seat,tick+1,b[2],b[3],coop_word(b+5),coop_word(b+8),
            coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),b[0x27]&127,g_ram[X2_COOP_ENERGY+1]&63,g_ram[0x1fb3]);
        check((b[0x27]&127)==5 && (g_ram[X2_COOP_ENERGY+1]&63)==7 && g_ram[0x1fb3]==lives,
            "actual native pilot departure retains HP/energy/team lives");
        if(lane)coop_combat_replay("actual native pilot exit survives rollback");
      }
    }
    printf("native armor exit outcome: lane=%u seat=%u first=%u action=%02x/%02x occupied=%u\n",
        lane,seat,first[lane],g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+3],(g_ram[0xcd8]&64)!=0);
  }
  check(first[0] && first[1] && first[0]==first[1],
      "both seats leave native Rabbit on the same first transition as original single-player");
  check(RtlLoadSnapshotFromMemory(saved,n),"pilot exit comparison restores its mounted prerequisite");free(saved);
}
static void coop_vehicle_art_sample(unsigned seat,unsigned phase,unsigned tick) {
  if(!getenv("MMX2_VEHICLE_ART_CHECK"))return;
  if(phase>=8 || tick>=80)check(false,"native pilot reference index fits");
  /* Read the existing current-build presentation payload. The live body is
   * already a simulation update ahead; at Chaser speed that can exceed2px.
   * Never compensate renderer position using that unrelated live frame. */
  size_t size=X2CoopRuntimeStateSize(),cc=X2CoopContextSize();uint8_t *state=malloc(size);
  X2CoopContext shown;
  check(state && X2CoopRuntimeStateSave(state,size)==size &&
      X2CoopContextLoad(&shown,state+size-6-18*sizeof(X2ShotArt)-cc,cc),"native pilot presentation state decodes");
  unsigned cx=coop_word(state+size-6),cy=coop_word(state+size-4);free(state);
  const uint8_t *b=shown.players[seat].body;
  bool chaser=!b[0x16] && (b[2]==0x2c || b[2]==0x5a);
  if(getenv("MMX2_INTRO_ART_PROBE")) {
    if((b[2]!=0x5a && b[2]) || !b[0xe] || coop_word(b+5)<cx+16 || coop_word(b+5)>cx+240 ||
        coop_word(b+8)<cy+32 || coop_word(b+8)>cy+216)return;
    chaser=!b[0x16] && (b[0x17]&127)>=0x68 && (b[0x17]&127)<=0x6c;
    if(!chaser) {
      if(shown.players[seat].character==X2_COOP_ZERO) {
        const PpuExtraObject *plane=NULL;uint16_t expected[128*128];
        for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(g_ppu->extraObjects[i].oamSlot==127)plane=&g_ppu->extraObjects[i];
        bool body_ok=shown.players[seat].zero_animation.valid && plane && plane->width==128 && plane->height==128 &&
            plane->x==(int)coop_word(b+5)-(int)cx-64 && plane->y==(int)coop_word(b+8)-(int)cy-72 &&
            X2ZeroAssetsRenderPose(coop_zero_assets,shown.players[seat].zero_animation.pose,(b[0x11]&64)!=0,expected,128);
        if(!body_ok)printf("intro body mismatch: live=%02x/%02x visible=%02x/%02x native_pose=%02x Zero_pose=%02x valid=%u plane=%u mode=%u/%u\n",
            g_ram[0x9da],g_ram[0x9db],b[2],b[3],b[0x17],shown.players[seat].zero_animation.pose,
            shown.players[seat].zero_animation.valid,plane!=NULL,g_ram[0xd1],g_ram[0xd2]);
        check(body_ok,"scripted intro jump keeps original Zero animation and body placement");
        bool exact=true;
        for(unsigned y=0;y<128;++y)if(memcmp(expected+y*128,plane->pixels+y*plane->stride,128*sizeof(uint16_t)))exact=false;
        check(exact,"scripted intro jump keeps exact imported Zero body pixels");
        ++armor_art_samples[X2_COOP_ZERO];
      }
      return;
    }
  }
  unsigned height=chaser?32:20;
  if(chaser)check((b[0x17]&127)>=0x68 && (b[0x17]&127)<=0x6c,"native Chaser rider pose fits the original range");
  int bx=(int)coop_word(b+5),by=(int)coop_word(b+8);
  /* Different seats may reach a slope pose on different updates. Match the
   * independently observed native OAM head by actual pose/facing instead. */
  unsigned pose=b[0x17]&127,index=pose==0x6c?8+((b[0x11]&64)!=0):pose-0x68+((b[0x11]&64)?4:0);
  ArmorHeadReference *r=chaser?&armor_head_reference[index][0]:
      &armor_head_reference[phase][tick];
  if(coop_context.players[seat].character==X2_COOP_X) {
    unsigned matches=0;ArmorHeadReference observed={0};
    /* NMI presents the previous update, while b can already hold the next
     * punch pose. Select the submitted head, never a tile inferred from that
     * live pose. The unarmored split head is the adjacent8px tile0/1 pair. */
    for(unsigned split=0;split<2 && !matches;++split)for(unsigned slot=0;slot<128;++slot) {
      unsigned xy=g_ppu->oam[slot*2],a=g_ppu->oam[slot*2+1];
      unsigned high=(g_ppu->highOam[slot/4]>>((slot&3)*2))&3;
      int x=(int)((xy&255)|((high&1)<<8));if(x>=256)x-=512;
      int y=(int)(xy>>8);
      if(((high&2)!=0)==(split!=0) || ((split || chaser) && (a&255)!=b[0x18]) ||
          ((a>>8)&63)!=(b[0x11]&63) || abs(x+cx-bx)>24 || abs(y+cy-by+36)>16)continue;
      if(split) {
        unsigned pair=0;
        for(unsigned j=0;j<128;++j) {
          unsigned xy2=g_ppu->oam[j*2],a2=g_ppu->oam[j*2+1];
          unsigned h2=(g_ppu->highOam[j/4]>>((j&3)*2))&3;
          int x2=(int)((xy2&255)|((h2&1)<<8));if(x2>=256)x2-=512;
          pair+=!(h2&2) && (a2&255)==b[0x18]+1 && (a2&0xff00)==(a&0xff00) &&
              (xy2>>8)==(unsigned)y && x2==x+((a&0x4000)?-8:8);
        }
        if(pair!=1)continue;
        if(a&0x4000)x-=8;
      }
      observed=(ArmorHeadReference){x+cx-bx,y+cy-by,(a>>14)&1,1};++matches;
    }
    if(matches!=1)printf("native armor head reference missing: phase=%u tick=%u matches=%u group=%02x pose=%02x tile=%02x flags=%02x\n",
        phase,tick,matches,b[0x16],b[0x17],b[0x18],b[0x11]);
    if(matches!=1)check(false,"actual native X OAM supplies one unambiguous pilot head");
    if(!r->valid)*r=observed;
    else if(chaser && (r->x!=observed.x || r->y!=observed.y || r->flip!=observed.flip))
      check(false,"native Chaser pose keeps an independently consistent OAM head anchor");
  } else {
    const PpuExtraObject *helmet=NULL;
    for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(g_ppu->extraObjects[i].width==128 &&
        g_ppu->extraObjects[i].height==height && g_ppu->extraObjects[i].stride==128)helmet=&g_ppu->extraObjects[i];
    if(!r->valid || !helmet)check(false,"Zero pilot has an independent native X head reference and a submitted helmet");
    if(helmet->height!=height || helmet->width!=128)check(false,"pilot submits original helmet/upper body without standing legs");
    unsigned different=0,opaque=0;const uint8_t *pose=X2ZeroAssetsPose(coop_zero_assets,0);
    for(unsigned y=0;y<height;++y)for(unsigned x=0;x<128;++x) {
      unsigned color=pose[(y+44)*128+(r->flip?127-x:x)];
      unsigned expected=color?32768|X2ZeroAssetsColor(coop_zero_assets,color):0;
      different+=helmet->pixels[y*helmet->stride+x]!=expected;opaque+=color!=0;
    }
    int dx=helmet->x+64-(r->flip?11:5)+cx-bx,dy=helmet->y+cy-by;
    unsigned error_x=(unsigned)abs(dx-r->x),error_y=(unsigned)abs(dy-r->y);
    if(error_x>armor_art_dx)armor_art_dx=error_x;
    if(error_y>armor_art_dy)armor_art_dy=error_y;
    if(abs(dx-r->x)>2 || abs(dy-r->y)>2 || different)
      printf("native armor Zero head mismatch: phase=%u tick=%u expected=%d,%d flip=%u actual=%d,%d pixels=%u\n",
          phase,tick,r->x,r->y,r->flip,dx,dy,different);
    if(!opaque || different || error_x>2 || error_y>2)check(false,
        "original Zero helmet pixels/facing and submitted position match the native pilot head within2px");
  }
  if(chaser && shown.players[seat].character==X2_COOP_ZERO && b[0x7b]>=0x7c && b[0x7b]<=0x80) {
    unsigned graph=b[0x7b]-0x7c,pose=b[0x17]&127;
    ++chaser_graph_samples[seat][graph];
    if(pose>=104 && pose<=108)chaser_graph_poses[seat][graph]|=1u<<(pose-104);
  }
  ++armor_art_samples[coop_context.players[seat].character];
}
extern void X2DrawPpuFrame(void);
static void coop_vehicle_picture(const char *path) {
  FILE *f=fopen(path,"wb");check(f!=NULL,"vehicle picture opens");
  unsigned width=256+g_ppu->extraLeftRight*2;fprintf(f,"P6\n%u 224\n255\n",width);
  for(unsigned y=0;y<224;++y)for(unsigned x=0;x<width;++x) {
    const uint8_t *pixel=g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4;
    uint8_t rgb[3]={pixel[2],pixel[1],pixel[0]};fwrite(rgb,1,3,f);
  }
  fclose(f);
}
static void coop_zero_stage_departure_art(unsigned *samples,unsigned *poses) {
  size_t size=X2CoopRuntimeStateSize(),cc=X2CoopContextSize();uint8_t *state=malloc(size);
  X2CoopContext shown;
  check(state && X2CoopRuntimeStateSave(state,size)==size &&
      X2CoopContextLoad(&shown,state+size-6-18*sizeof(X2ShotArt)-cc,cc),"native departure presentation state decodes");
  unsigned zero=shown.players[0].character==X2_COOP_ZERO?0:1;
  const uint8_t *body=shown.players[zero].body;unsigned pose=body[0x17]&127;
  const PpuExtraObject *plane=NULL;
  for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(g_ppu->extraObjects[i].oamSlot==127)plane=&g_ppu->extraObjects[i];
  uint16_t expected[128*128];
  check(plane && plane->width==128 && plane->height==128 &&
      plane->x==(int)coop_word(body+5)-(int)coop_word(state+size-6)-64 &&
      plane->y==(int)coop_word(body+8)-(int)coop_word(state+size-4)-72 &&
      X2ZeroAssetsRenderPose(coop_zero_assets,pose,(body[0x11]&64)!=0,expected,128),
      "suspended native beam keeps original Zero's plane and latched placement");
  bool exact=true;for(unsigned y=0;y<128;++y)if(memcmp(plane->pixels+y*plane->stride,expected+y*128,128*sizeof(uint16_t)))exact=false;
  check(exact,"native Zero departure uses exact original X3 pose pixels");
  ++*samples;if(pose>=0x3c && pose<=0x42)*poses|=1u<<(pose-0x3c);free(state);
}
static void coop_special_art_sample(unsigned seat,unsigned stats[5],bool uppercut) {
  if(coop_context.players[seat].character!=X2_COOP_ZERO)return;
  CaptureSimulationFrame(1);
  size_t size=X2CoopRuntimeStateSize(),cc=X2CoopContextSize();uint8_t *state=malloc(size);
  X2CoopContext shown;
  if(!state || X2CoopRuntimeStateSave(state,size)!=size ||
      !X2CoopContextLoad(&shown,state+size-6-18*sizeof(X2ShotArt)-cc,cc))check(0,"native special original presentation state decodes");
  const X2CoopPlayer *p=&shown.players[seat];const uint8_t *body=p->body;
  if(body[2]!=(uppercut?0x42:0x58) || (uppercut && !body[3])) {free(state);return;}
  /* Native9E6A starts79 in state18; A06C starts7A in state0C.
   * Action42 starts81/82/83/84 in states02/04/08/0A.
   * Body6F is the movement/weapon animation base, not the requested graph. */
  unsigned phase=uppercut?(body[3]==2?0:body[3]<=6?1:body[3]==8?2:3):
      body[3]>=0x0c && body[3]<0x18;
  unsigned seq=uppercut?0x81+phase:(phase?0x7a:0x79);
  const X2ZeroAnimation *a=&p->zero_animation;
  if(!a->valid)check(0,"native special keeps an original Zero animation instead of disappearing");
  if(!uppercut && !phase && a->pose>=82 && a->pose<=85)stats[2]|=1u<<(a->pose-82);
  if(!body[0xe]) {free(state);return;}
  const PpuExtraObject *plane=NULL;
  for(size_t i=0;i<g_ppu->extraObjectCount;++i) {
    const PpuExtraObject *o=g_ppu->extraObjects+i;
    if(o->oamSlot==127 && o->width==128 && o->height==128)plane=o;
  }
  uint16_t expected[128*128];bool exact=true;
  if(!plane || plane->x!=(int)coop_word(body+5)-(int)coop_word(state+size-6)-64 ||
      plane->y!=(int)coop_word(body+8)-(int)coop_word(state+size-4)-72 ||
      !X2ZeroAssetsRenderPose(coop_zero_assets,a->pose,(body[0x11]&64)!=0,expected,128))
    check(0,"native special submits original Zero at its latched position and facing");
  for(unsigned y=0;y<128;++y)if(memcmp(plane->pixels+y*plane->stride,expected+y*128,128*sizeof(uint16_t)))exact=false;
  if(!exact)check(0,"native special body pixels match the original imported X3 pose");
  if(uppercut) {
    ++stats[0];stats[1]|=1u<<phase;
    if(a->pose>=24 && a->pose<=29)stats[2]|=1u<<(a->pose-24);
    if(a->pose>=100 && a->pose<=101)stats[2]|=1u<<(a->pose-100+6);
  } else ++stats[phase];
  stats[4]|=1u<<((body[0x11]>>6)&1);
  if((uppercut || a->pose==85) && !(stats[3]&(1u<<phase))) {
    stats[3]|=1u<<phase;
    const char *prefix=getenv("MMX2_COOP_SCREENSHOT");
    if(prefix) {char path[1024];snprintf(path,sizeof(path),"%s.%s-p%u-f%u-s%02x.ppm",prefix,uppercut?"shoryuken":"giga",seat+1,(body[0x11]>>6)&1,seq);coop_vehicle_picture(path);}
    size_t bytes=g_ppu->renderPitch*224u;uint8_t *before=malloc(bytes);
    check(before!=NULL,"native special composed rollback reference allocates");memcpy(before,g_ppu->renderBuffer,bytes);
    coop_combat_replay("adapted original Zero special survives actual rollback");CaptureSimulationFrame(1);
    check(!memcmp(before,g_ppu->renderBuffer,bytes),"native special whole composed frame is exact after actual rollback");free(before);
  }
  free(state);
}
static unsigned coop_death_orb_oam_pieces;
static void coop_death_orb_observe(unsigned victim,bool team,unsigned update) {
  coop_death_orb_oam_pieces=0;
  if(!getenv("MMX2_ORB_ART_PROBE"))return;
  static unsigned frames,planes_total,changed_total,x_frames,moving_frames,previous_x;
  if(!update)frames=planes_total=changed_total=x_frames=moving_frames=0;
  size_t size=X2CoopRuntimeStateSize(),bytes=g_ppu->renderPitch*224u;
  uint8_t *state=malloc(size),*picture=malloc(bytes);
  check(state && picture && X2CoopRuntimeStateSave(state,size)==size,"native orb presentation observation saves");
  CaptureSimulationFrame(1);memcpy(picture,g_ppu->renderBuffer,bytes);
  if(update==40 || update==80) {
    coop_combat_replay("visible native orb emissions and emitter ownership survive actual rollback");
    CaptureSimulationFrame(1);
    unsigned changed=0,minx=999,miny=999,maxx=0,maxy=0;
    for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256+g_ppu->extraLeftRight*2;++x)
      if(memcmp(picture+y*g_ppu->renderPitch+x*4,g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4,3)) {
        ++changed;if(x<minx)minx=x;if(y<miny)miny=y;if(x>maxx)maxx=x;if(y>maxy)maxy=y;
      }
    if(changed) {
      uint8_t *after=malloc(size);check(after && X2CoopRuntimeStateSave(after,size)==size,"orb rollback diagnostics save");
      unsigned differences=0;size_t first=size;for(size_t i=0;i<size;++i)if(state[i]!=after[i]) {++differences;if(first==size)first=i;}
      printf("orb rollback frame mismatch: victim=%u team=%u update=%u pixels=%u box=%u,%u..%u,%u runtime_bytes=%u first=%zu\n",
          victim,team,update,changed,minx,miny,maxx,maxy,differences,first);free(after);
      const char *prefix=getenv("MMX2_COOP_SCREENSHOT");if(prefix) {char path[1024];snprintf(path,sizeof(path),"%s.rollback-after.ppm",prefix);coop_vehicle_picture(path);
        snprintf(path,sizeof(path),"%s.rollback-before.ppm",prefix);FILE *f=fopen(path,"wb");check(f!=NULL,"orb rollback reference opens");
        unsigned width=256+g_ppu->extraLeftRight*2;fprintf(f,"P6\n%u 224\n255\n",width);
        for(unsigned y=0;y<224;++y)for(unsigned x=0;x<width;++x) {const uint8_t *q=picture+y*g_ppu->renderPitch+x*4;uint8_t rgb[3]={q[2],q[1],q[0]};fwrite(rgb,1,3,f);}fclose(f);}
    }
    check(!changed,"native orb composed frame is exact after actual rollback");
    check(X2CoopRuntimeStateSave(state,size)==size,"restored native orb presentation saves");
  }
  PpuExtraObject planes[60];size_t plane_count=0;
  for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(g_ppu->extraObjects[i].order==UINT32_MAX)planes[plane_count++]=g_ppu->extraObjects[i];
  X2CoopContext shown;check(X2CoopContextLoad(&shown,state+size-6-18*sizeof(X2ShotArt)-X2CoopContextSize(),
      X2CoopContextSize()),"orb frame retains the native survivor observation");
  unsigned survivor_x=coop_word(shown.players[victim^1].body+5);
  if(update && !team && plane_count && survivor_x!=previous_x)++moving_frames;
  previous_x=survivor_x;
  uint8_t *orbs=state+size-6-18*sizeof(X2ShotArt)-X2CoopContextSize()-40*32,tags[40];
  unsigned queued=0,shown_planes=0;bool native_orb_used[128]={0};
  for(size_t i=0;i<plane_count;++i)if(planes[i].x+planes[i].width>-g_ppu->extraLeftCur &&
      planes[i].x<256+g_ppu->extraRightCur && planes[i].y+planes[i].height>0 && planes[i].y<224)++shown_planes;
  X2ShotArt native_art;X2ShotArtInit(&native_art,g_ppu->vram);
  uint16_t colors[256],native_pixels[40][16*16]={0};X2ShotImage images[40]={0};int positions[40][2]={0};
  memcpy(colors,g_ppu->cgram,sizeof(colors));
  check(X2NativePalette(g_snes->cart->rom,g_snes->cart->romImageSize,0x100,0,colors),"original blue death palette resolves independently");
  uint16_t *canvas=malloc(256*256*sizeof(uint16_t));check(canvas!=NULL,"existing native sprite oracle allocates");
  for(unsigned i=0;i<40;++i) {const uint8_t *q=orbs+i*32;
    if(q[0] && q[10]==14 && (q[14]&128) && q[22]==0x1d) {
      check(X2ShotArtRender(&native_art,g_snes->cart->rom,g_snes->cart->romImageSize,q,colors,canvas,&images[i]) &&
          images[i].width<=16 && images[i].height<=16,"original native sprite oracle resolves the orb art");
      positions[i][0]=(int)coop_word(q+5)-(int)coop_word(orbs-4)+images[i].x;
      positions[i][1]=(int)coop_word(q+8)-(int)coop_word(orbs-2)+images[i].y;
      if(positions[i][0]+(int)images[i].width>-g_ppu->extraLeftCur && positions[i][0]<256+g_ppu->extraRightCur &&
          positions[i][1]+(int)images[i].height>0 && positions[i][1]<224) {
        /* Count actual native OAM availability, including Giga's finite
         * sprite budget, rather than every actor's earlier visibility flag. */
        for(unsigned o=0;o<128;++o) {
          unsigned xy=g_ppu->oam[o*2],hi=g_ppu->highOam[o/4]>>((o&3)*2);
          unsigned a=g_ppu->oam[o*2+1],flags=a>>8,side=hi&2?16:8;
          if(native_orb_used[o] || ((xy&255)|((hi&1)<<8))!=((unsigned)positions[i][0]&511) ||
              (xy>>8)!=((unsigned)positions[i][1]&255) || images[i].width!=side || images[i].height!=side ||
              (flags&63)!=(q[0x11]&63))continue;
          bool match=true;
          for(unsigned y=0;match && y<side;++y)for(unsigned x=0;x<side;++x) {
            unsigned tx=flags&64?side-1-x:x,ty=flags&128?side-1-y:y;
            unsigned tile=((a&255)+(ty/8)*16+tx/8)&255;
            unsigned base=(flags&1?PPU_objTileAdr2(g_ppu):PPU_objTileAdr1(g_ppu))+tile*16+(ty&7),bit=7-(tx&7);
            unsigned lo=g_ppu->vram[base&32767],up=g_ppu->vram[(base+8)&32767];
            unsigned c=((lo>>bit)&1)|(((lo>>(bit+8))&1)<<1)|(((up>>bit)&1)<<2)|(((up>>(bit+8))&1)<<3);
            bool expected=(canvas[(y+images[i].y+128)*256+x+images[i].x+128]&32768)!=0;
            if((c!=0)!=expected) {match=false;break;}
          }
          if(match) {
            native_orb_used[o]=true;++coop_death_orb_oam_pieces;
            unsigned first=PPU_objPriority(g_ppu)?(g_ppu->oamaddl&0xfe)>>1:0;
            if(q[2]==0x5a && o!=first)++queued;
            break;
          }
        }
      }
      for(unsigned y=0;y<images[i].height;++y)memcpy(native_pixels[i]+y*16,
          canvas+(y+images[i].y+128)*256+images[i].x+128,images[i].width*sizeof(uint16_t));
    }
    tags[i]=q[2];orbs[i*32+2]=0;
  }
  free(canvas);
  if(shown_planes!=queued) {
    printf("orb surface mismatch: victim=%u team=%u update=%u queued=%u planes=%zu camera=%u,%u obsel=%02x first=%u\n",
        victim,team,update,queued,plane_count,coop_word(state+size-6),coop_word(state+size-4),g_ppu->obsel,
        PPU_objPriority(g_ppu)?(g_ppu->oamaddl&0xfe)>>1:0);
    for(unsigned i=0;i<40;++i) {const uint8_t *q=orbs+i*32;if(q[0] && q[10]==14 && tags[i]==0x5a)
      printf("unresolved orb %04x xy=%u,%u flags=%02x attr=%02x pose=%02x/%02x\n",0x1818+i*32,coop_word(q+5),coop_word(q+8),q[14],q[17],q[22],q[23]);}
    for(unsigned i=0;i<128;++i)if((g_ppu->oam[i*2+1]&0xff00)==0x3200) {
      unsigned xy=g_ppu->oam[i*2],hi=g_ppu->highOam[i/4]>>(i%4*2);
      printf("unresolved OAM %u xy=%u,%u attr=%04x large=%u\n",i,(xy&255)|((hi&1)<<8),xy>>8,g_ppu->oam[i*2+1],(hi>>1)&1);
    }
  }
  check(shown_planes==queued,"every visible native Zero orb retains its own original sprite and emitter surface");
  /* Only the saved presentation cache is muted for the reference render.
   * Actual WRAM allocations/tags, simulation ownership and CPU stay intact.
   * The original PPU supplies the original blue art and all scene occlusion. */
  check(X2CoopRuntimeStateLoad(state,size),"native orb reference retains the current simulation with original PPU art");
  CaptureSimulationFrame(1);unsigned changes=0,bad=0;
  for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256+g_ppu->extraLeftRight*2;++x) {
    const uint8_t *actual=picture+y*g_ppu->renderPitch+x*4,*blue=g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4;
    if(!memcmp(actual,blue,3))continue;
    ++changes;bool inside=false;
    for(size_t i=0;i<plane_count;++i) {
      int px=(int)x-g_ppu->extraLeftCur-planes[i].x,py=(int)y-planes[i].y;
      if(px>=0 && px<planes[i].width && py>=0 && py<planes[i].height &&
          (planes[i].pixels[py*planes[i].stride+px]&32768))inside=true;
    }
    bool exact_tint=inside && blue[0]>blue[2] && blue[0]>blue[1] && actual[2]==blue[0] &&
        actual[1]==(blue[2]<blue[1]?blue[2]:blue[1]) && actual[0]==blue[2];
    /* A living charged X changes the underlying native OAM palette. Zero's
     * own orb ramp stays original buster blue -> red. Compare the independent
     * ROM sprite/palette rather than tinting that unrelated charge ramp. */
    if(!exact_tint && inside && g_ram[0xd1]==4 && g_ram[0xd2]==4)for(unsigned i=0;i<40;++i)if(tags[i]==0x5a) {
      int px=(int)x-g_ppu->extraLeftCur-positions[i][0],py=(int)y-positions[i][1];
      if(px<0 || py<0 || px>=(int)images[i].width || py>=(int)images[i].height)continue;
      unsigned c=native_pixels[i][py*16+px],r=c&31,g=(c>>5)&31,b=(c>>10)&31;
      if(!(c&32768))continue;
      if(b>r && b>g) {unsigned old_r=r;r=b;g=old_r<g?old_r:g;b=old_r;}
      if(actual[2]==((r<<3)|(r>>2)) && actual[1]==((g<<3)|(g>>2)) && actual[0]==((b<<3)|(b>>2)))exact_tint=true;
    }
    if(!exact_tint) {
      if(bad<3)printf("orb tint mismatch: victim=%u team=%u update=%u xy=%u,%u inside=%u blue=%u,%u,%u actual=%u,%u,%u\n",
          victim,team,update,x,y,inside,blue[2],blue[1],blue[0],actual[2],actual[1],actual[0]);
      if(!bad) {printf("orb native palette: mode=%u/%u inidisp=%02x renderflags=%x colors=",g_ram[0xd1],g_ram[0xd2],g_ppu->inidisp,g_ppu->renderFlags);
        for(unsigned c=144;c<160;++c)printf("%04x,",g_ppu->cgram[c]);
        printf("\n");}
      ++bad;
    }
  }
  if(!team && coop_context.players[victim].character==X2_COOP_ZERO) {
    unsigned missing=0;
    for(unsigned i=0;i<40;++i)for(unsigned y=0;y<images[i].height;++y)for(unsigned x=0;x<images[i].width;++x) {
      unsigned color=native_pixels[i][y*16+x];if(!(color&32768))continue;
      unsigned r=color&31,g=(color>>5)&31,b=(color>>10)&31;if(b<=r || b<=g)continue;
      int px=positions[i][0]+(int)x+g_ppu->extraLeftCur,py=positions[i][1]+(int)y;
      if(px<0 || px>=256+g_ppu->extraLeftRight*2 || py<0 || py>=224)continue;
      const uint8_t *blue=g_ppu->renderBuffer+py*g_ppu->renderPitch+px*4,*actual=picture+py*g_ppu->renderPitch+px*4;
      r=(r<<3)|(r>>2);g=(g<<3)|(g>>2);b=(b<<3)|(b>>2);
      if(blue[0]==b && blue[1]==g && blue[2]==r &&
          (actual[0]!=r || actual[1]!=(r<g?r:g) || actual[2]!=b))++missing;
    }
    check(!missing,"every visible original blue orb pixel receives Zero's exact emitter tint");
  }
  for(unsigned i=0;i<40;++i)orbs[i*32+2]=tags[i];
  check(X2CoopRuntimeStateLoad(state,size),"native orb emitter presentation restores");CaptureSimulationFrame(1);
  bool exact=true;for(unsigned y=0;y<224;++y)if(memcmp(picture+y*g_ppu->renderPitch,g_ppu->renderBuffer+y*g_ppu->renderPitch,
      (256+g_ppu->extraLeftRight*2)*4))exact=false;
  check(exact,"native orb reference does not alter the final composed frame");
  check(!bad,"all composed orb changes are exact X1 blue-to-red shading within original orb pixels");
  if(!team && coop_context.players[victim].character==X2_COOP_X) {
    check(!plane_count && !changes,"X death orbs retain original native pixels without a Zero recolor");++x_frames;
  }
  ++frames;planes_total+=(unsigned)plane_count;changed_total+=changes;
  if(update==40) {
    const char *prefix=getenv("MMX2_COOP_SCREENSHOT");if(prefix) {char path[1024];
      snprintf(path,sizeof(path),"%s.%sorbs-c%u-p%u.ppm",prefix,team?"team-":"",coop_context.players[victim].character,victim+1);coop_vehicle_picture(path);
      snprintf(path,sizeof(path),"%s.%sorbs-c%u-p%u.sav",prefix,team?"team-":"",coop_context.players[victim].character,victim+1);check(RtlSaveSnapshot(path),"visible native orb state saves");}
  }
  if(update==255) {
    printf("native orb art: victim=%u character=%u team=%u frames=%u red_planes=%u exact_tint_pixels=%u X_frames=%u moving_frames=%u\n",
        victim,coop_context.players[victim].character,team,frames,planes_total,changed_total,x_frames,moving_frames);
    if(!team && coop_context.players[victim].character==X2_COOP_ZERO)
      check(planes_total && changed_total && moving_frames,"visible Zero death retains original orb art in its own red ramp while the survivor moves");
  }
  free(state);free(picture);
}
static void coop_visible_death_art(unsigned victim,bool team) {
  if(coop_context.players[victim].character!=X2_COOP_ZERO) {
    if(!getenv("MMX2_X_DEATH_PROBE"))return;
    size_t size=X2CoopRuntimeStateSize(),cc=X2CoopContextSize();uint8_t *state=malloc(size);
    check(state!=NULL,"native X death graphics observation allocates");
    unsigned samples=0,stale=0,other=victim^1;
    for(unsigned update=0;update<(getenv("MMX2_ORB_ART_PROBE")?256u:64u);++update) {
      unsigned pad=getenv("MMX2_ORB_ART_PROBE")?((update/8)&1?SNES_PAD_LEFT:SNES_PAD_RIGHT):update<8?SNES_PAD_RIGHT:0;
      frame(!team?pad<<(other*12):0);
      coop_death_orb_observe(victim,team,update);
      X2CoopContext shown;
      check(X2CoopRuntimeStateSave(state,size)==size &&
          X2CoopContextLoad(&shown,state+size-6-18*sizeof(X2ShotArt)-cc,cc),"native X death graphics context decodes");
      const uint8_t *b=shown.players[victim].body;
      int x=(int)coop_word(b+5)-(int)coop_word(state+size-6),y=(int)coop_word(b+8)-(int)coop_word(state+size-4);
      if(shown.players[victim].status!=X2_COOP_FALLEN || b[2]!=0x0c || !b[0xe] || x<16 || x>240 || y<32 || y>216)continue;
      ++samples;if(b[0xa4]!=(b[0x17]&127))++stale;
      if(samples==1) {
        printf("native X death first: victim=%u phase=%u screen=%d,%d pose=%u uploaded=%u\n",victim,b[3],x,y,b[0x17]&127,b[0xa4]);
        const char *prefix=getenv("MMX2_COOP_SCREENSHOT");
        if(prefix) {char path[1024];snprintf(path,sizeof(path),"%s.death-x-p%u.ppm",prefix,victim+1);coop_vehicle_picture(path);
          snprintf(path,sizeof(path),"%s.death-x-p%u.sav",prefix,victim+1);check(RtlSaveSnapshot(path),"native X death snapshot saves");}
      }
    }
    printf("native X death graphics: victim=%u samples=%u stale=%u\n",victim,samples,stale);free(state);
    check(samples && !stale,"visible fallen X retains the retail pose upload before its native sprite draw");return;
  }
  size_t size=X2CoopRuntimeStateSize(),cc=X2CoopContextSize();uint8_t *state=malloc(size);
  check(state!=NULL,"visible death presentation state allocates");
  unsigned samples=0,missing=0,wrong=0,other=victim^1;
  unsigned before=coop_word((other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body)+5);
  for(unsigned update=0;update<(getenv("MMX2_ORB_ART_PROBE")?256u:64u);++update) {
    unsigned pad=getenv("MMX2_ORB_ART_PROBE")?((update/8)&1?SNES_PAD_LEFT:SNES_PAD_RIGHT):update<8?SNES_PAD_RIGHT:0;
    frame(!team?pad<<(other*12):0);
    coop_death_orb_observe(victim,team,update);
    if(update==8) {
      coop_combat_replay("visible native death countdown and survivor survive actual rollback");
      X2DrawPpuFrame(); /* State restore clears host overlays; compose the restored frame. */
    }
    X2CoopContext shown;
    check(X2CoopRuntimeStateSave(state,size)==size &&
        X2CoopContextLoad(&shown,state+size-6-18*sizeof(X2ShotArt)-cc,cc),"visible native death context decodes");
    const X2CoopPlayer *p=&shown.players[victim];const uint8_t *b=p->body;
    int x=(int)coop_word(b+5)-(int)coop_word(state+size-6),y=(int)coop_word(b+8)-(int)coop_word(state+size-4);
    if(team && update==0)printf("team-death body prerequisite: mode=%u/%u owner=%u status=%u action=%02x/%02x visible=%u screen=%d,%d native_pose=%u Zero_pose=%u\n",g_ram[0xd1],g_ram[0xd2],shown.anchor,p->status,b[2],b[3],b[0xe],x,y,b[0x17]&127,p->zero_animation.pose);
    if(p->status!=X2_COOP_FALLEN || b[2]!=0x0c || !b[0xe] || x<16 || x>240 || y<32 || y>216)continue;
    const PpuExtraObject *plane=NULL;
    for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(g_ppu->extraObjects[i].oamSlot==127)plane=&g_ppu->extraObjects[i];
    uint16_t expected[128*128];
    /* Native death sequence6C uses the verified identical original X3
     * pose keys, including when the private live animation is suspended. */
    unsigned pose=team && b[0x6f]==0x6c?(b[0x17]&127):p->zero_animation.pose;
    check(p->zero_animation.valid && X2ZeroAssetsRenderPose(coop_zero_assets,pose,
        (b[0x11]&64)!=0,expected,128),"visible death uses the original X3 Zero animation pose");
    ++samples;if(!plane) {
      ++missing;
      printf("missing Zero death plane: team=%u update=%u phase=%u visible=%u mode=%u/%u\n",team,update,b[3],b[0xe],g_ram[0xd1],g_ram[0xd2]);
    }
    else {
      bool exact=plane->width==128 && plane->height==128 && plane->x==x-64 && plane->y==y-72;
      for(unsigned row=0;row<128 && exact;++row)if(memcmp(plane->pixels+row*plane->stride,expected+row*128,128*sizeof(uint16_t)))exact=false;
      if(!exact)++wrong;
    }
    if(samples==1) {
      printf("visible Zero death first: team=%u victim=%u world=%u,%u camera=%u,%u screen=%d,%d native_pose=%u Zero_pose=%u plane=%u\n",
          team,victim,coop_word(b+5),coop_word(b+8),coop_word(state+size-6),coop_word(state+size-4),x,y,b[0x17]&127,p->zero_animation.pose,plane!=NULL);
      const char *prefix=getenv("MMX2_COOP_SCREENSHOT");
      if(prefix) {char path[1024];snprintf(path,sizeof(path),"%s.%sdeath-zero-p%u.ppm",prefix,team?"team-":"",victim+1);coop_vehicle_picture(path);
        snprintf(path,sizeof(path),"%s.%sdeath-zero-p%u.sav",prefix,team?"team-":"",victim+1);check(RtlSaveSnapshot(path),"visible native death snapshot saves");}
    }
  }
  const uint8_t *survivor=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;
  printf("visible Zero death: team=%u victim=%u samples=%u missing=%u wrong=%u survivor=%u->%u\n",team,victim,samples,missing,wrong,before,coop_word(survivor+5));free(state);
  check(samples && (team || coop_word(survivor+5)>before),"native enemy fatality has an on-screen corpse window and retains any living survivor control");
  check(!missing && !wrong,"fallen Zero retains the original X3 body pixels through its visible native death countdown");
}
static unsigned native_pit_tick,native_pit_y,native_pit_sounds,native_pit_orbs;
static unsigned pit_sounds[2],pit_orbs[2];
static bool pit_observing;
static void coop_pit_effects(CpuState *cpu,uint32_t pc) {
  if(!pit_observing || cpu->D!=X2_COOP_BODY)return;
  unsigned seat=X2CoopRuntimeAttached()?coop_context.current:0;
  if((pc&65535)==0xa691)++pit_sounds[seat];
  else {if(!g_ram[cpu->X] || g_ram[cpu->X+10]!=14)check(false,"native death actually allocates its orb actor");++pit_orbs[seat];}
}
#include "mmx_coop_death_overlap_test.inc"
static void coop_pit_position(unsigned seat,unsigned x,unsigned y) {
  uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
  coop_place(b,x,y);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
  memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x27]=133;b[0x28]=0;
}
static void coop_authored_pit_probe(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);
  check(ready!=NULL,"authored pit prerequisite allocates");size_t n=RtlSaveSnapshotToMemory(ready,cap);
  check(n!=0,"authored arm-room pit prerequisite saves");bool accepted=true;
  bool presentation=getenv("MMX2_PIT_PRESENTATION_PROBE")!=NULL,presented=true;
  if(presentation) {
    check(interp_bridge_add_pre_opcode_hook(0x08a691,coop_pit_effects) &&
        interp_bridge_add_pre_opcode_hook(0x08a6e3,coop_pit_effects),"actual native pit sound and orb observations register");
  }
  printf("authored pit terrain: left=%d center=%d right=%d floor=%d bottom=%d\n",
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1382,704),
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1392,704),
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1402,704),
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1439,704),
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1392,784));
  for(int lane=-1;lane<2;++lane) {
    bool stock=lane<0;if(stock && coop_context.players[0].character!=X2_COOP_X)continue;
    if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"native pit reference restores attachment");
    check(RtlLoadSnapshotFromMemory(ready,n),"pit case restores its authored living room");
    unsigned seat=stock?0:(unsigned)lane,other=seat^1,lives=g_ram[0x1fb3];
    for(unsigned player=0;player<2;++player)coop_pit_position(player,player==seat?1392:1439,player==seat?616:687);
    if(stock)check(X2CoopRuntimeDetach(),"authored pit compares the original single-player fatal transition");
    if(presentation) {
      /* Native reference has no co-op context; route only the same guest
       * code through its existing interpreter boundaries for observation. */
      X2CoopControllerSetRoutingEnabled(true);pit_observing=true;
      memset(pit_sounds,0,sizeof(pit_sounds));memset(pit_orbs,0,sizeof(pit_orbs));
    }
    unsigned tick=0;
    for(;tick<180;++tick) {
      if(!stock && !presentation && tick==40)coop_combat_replay("authored pit fatality and survivor handoff survive actual rollback");
      frame(0);const uint8_t *b=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(b[2]==0x0c || !(b[0x27]&127) || (!stock && coop_context.players[seat].status!=X2_COOP_ALIVE))break;
    }
    const uint8_t *victim=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    printf("authored pit fatal: stock=%u roster=%u seat=%u tick=%u xy=%u,%u HP=%u action=%02x/%02x status=%u anchor=%u lives=%u/%u locks=%02x/%02x/%02x\n",
        stock,coop_context.players[0].character,seat,tick,coop_word(victim+5),coop_word(victim+8),victim[0x27]&127,
        victim[2],victim[3],coop_context.players[seat].status,coop_context.anchor,g_ram[0x1fb3],lives,g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f45]);
    bool fatal=tick<180 && (victim[2]==0x0c || !(victim[0x27]&127));accepted&=fatal;
    if(stock) {native_pit_tick=tick;native_pit_y=coop_word(victim+8);}
    if(!stock) {
      check(tick==native_pit_tick && coop_word(victim+8)==native_pit_y &&
          native_pit_y==coop_word(g_ram+0x1e6c)+256,"both seats match the original pit fatal update and level-bottom boundary");
      const uint8_t *b=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;unsigned before=coop_word(b+5);
      for(unsigned update=0;update<120;++update)frame(update<8?SNES_PAD_LEFT<<(other*12):0);
      b=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;
      printf("authored pit survivor: roster=%u victim=%u status=%u/%u anchor=%u lives=%u/%u x=%u->%u mode=%u/%u\n",
          coop_context.players[0].character,seat,coop_context.players[seat].status,coop_context.players[other].status,
          coop_context.anchor,g_ram[0x1fb3],lives,before,coop_word(b+5),g_ram[0xd1],g_ram[0xd2]);
      accepted&=coop_context.players[seat].status==X2_COOP_FALLEN && coop_context.players[other].status==X2_COOP_ALIVE &&
          coop_context.anchor==other && g_ram[0x1fb3]==lives && coop_word(b+5)<before && g_ram[0xd1]==4 && g_ram[0xd2]==4;
      for(unsigned update=0;update<90;++update)frame(SNES_PAD_SELECT<<(seat*12));frame(0);
      check(coop_context.players[seat].status==X2_COOP_FALLEN && coop_context.players[other].status==X2_COOP_ALIVE &&
          g_ram[0x1fb3]==lives,"actual pit victim cannot Select-revive or charge its living teammate a life");
      if(!presentation)coop_combat_replay("fallen pit victim and living survivor survive actual rollback");
    } else if(presentation)for(unsigned update=0;update<211;++update)frame(0);
    if(presentation) {
      pit_observing=false;
      printf("authored pit presentation: stock=%u roster=%u seat=%u sounds=%u/%u orbs=%u/%u mode=%u/%u lives=%u/%u\n",
          stock,coop_context.players[0].character,seat,pit_sounds[0],pit_sounds[1],pit_orbs[0],pit_orbs[1],g_ram[0xd1],g_ram[0xd2],g_ram[0x1fb3],lives);
      if(stock) {
        native_pit_sounds=pit_sounds[0];native_pit_orbs=pit_orbs[0];
        check(native_pit_sounds==1 && native_pit_orbs==48,"original pit reference emits one sound and all six eight-orb bursts");
      } else presented&=pit_sounds[seat]==native_pit_sounds && pit_orbs[seat]==native_pit_orbs;
    }
  }
  if(presentation)for(unsigned first=0;first<2;++first)for(unsigned delay_case=0;delay_case<3;++delay_case) {
    check(RtlLoadSnapshotFromMemory(ready,n),"overlapping pit case restores the same authored living room");
    unsigned lives=g_ram[0x1fb3],delay=delay_case==2?100:delay_case?10:0;
    memset(pit_sounds,0,sizeof(pit_sounds));memset(pit_orbs,0,sizeof(pit_orbs));pit_observing=true;
    coop_pit_position(first,1392,616);coop_pit_position(first^1,1439,687);
    for(unsigned update=0;update<delay;++update)frame(0);
    coop_pit_position(first^1,1392,616);
    bool returned=false;unsigned elapsed=0;
    for(;elapsed<1816;++elapsed) {
      if(elapsed==68 || elapsed==120) {
        pit_observing=false;
        coop_combat_replay("overlapping native pit death timers and orb actors survive actual rollback");
        pit_observing=true;
      }
      frame(0);
      if(g_ram[0x1fb3]+1==lives && g_ram[0xd1]==4 && g_ram[0xd2]==4 &&
          coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE) {returned=true;break;}
    }
    pit_observing=false;
    printf("authored pit overlap: roster=%u first=%u delay=%u returned=%u elapsed=%u lives=%u/%u sounds=%u/%u orbs=%u/%u mode=%u/%u\n",
        coop_context.players[0].character,first,delay,returned,elapsed,g_ram[0x1fb3],lives,
        pit_sounds[0],pit_sounds[1],pit_orbs[0],pit_orbs[1],g_ram[0xd1],g_ram[0xd2]);
    presented&=returned && pit_sounds[0]==native_pit_sounds && pit_sounds[1]==native_pit_sounds &&
        pit_orbs[0]==native_pit_orbs && pit_orbs[1]==native_pit_orbs;
    if(returned) {
      unsigned settling=0;
      for(;settling<400;++settling) {
        frame(0);const uint8_t *other=coop_context.players[coop_context.current^1].body;
        if(!g_ram[X2_COOP_BODY+2] && !other[2])break;
      }
      unsigned before[2];for(unsigned seat=0;seat<2;++seat)before[seat]=coop_word((seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body)+5);
      for(unsigned update=0;update<8;++update)frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
      bool moving=settling<400 && g_ram[0x1fb3]+1==lives;
      for(unsigned seat=0;seat<2;++seat)moving&=coop_word((seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body)+5)>before[seat];
      check(moving,"both players regain native control after one pit retry and original checkpoint arrival");
    }
  }
  if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"pit probe restores co-op attachment");
  check(RtlLoadSnapshotFromMemory(ready,n),"authored pit probe restores its living source");free(ready);
  check(accepted,"each actual pit fatality leaves a fallen actor and a controllable survivor without a life charge");
  if(presentation)check(presented,"single and overlapping actual pit fatalities retain both native presentations and one retry life");
}
static unsigned capsule_npc_calls,capsule_effect_calls,capsule_grant_calls,capsule_demo_calls;
static uint64_t capsule_demo_hash;
typedef struct {
  bool active,pending;
  unsigned d,before,started,awarded,initialized;
} CapsuleEffectObservation;
static CapsuleEffectObservation capsule_native_effect;
static void coop_capsule_effect_observe(CpuState *cpu,uint32_t pc) {
  if(!capsule_native_effect.active)return;
  unsigned at=pc&0x7fffff,d=cpu->D;
  if(d<0xd18 || d>=0x10d8 || (d-0xd18)%64 || !g_ram[d] || g_ram[d+10]!=0x4e)return;
  if(at==0x08c690 || at==0x08c673) {
    /* The compiled01:CD45 effect dispatcher has no opcode callbacks.
     * These already routed animation gateways see its genuine JSL frame,
     * before PHP/PHB; do not reroute production code just for counters. */
    unsigned s=cpu->S;if(s+3>=0x2000)return;
    unsigned caller=(((unsigned)g_ram[s+3]<<16)|(uint16_t)(coop_word(g_ram+s+1)-3))&0x7fffff;
    if(at==0x08c690 && caller==0x01cdc7) {
      ++capsule_native_effect.started;++capsule_effect_calls;capsule_native_effect.initialized|=1u<<((d-0xd18)/64);
    } else if(at==0x08c673 && caller==0x01cdcc) {
      capsule_native_effect.pending=true;capsule_native_effect.d=d;capsule_native_effect.before=g_ram[0x1fd0];
    }
  } else if(at==0x00d859 && capsule_native_effect.pending && capsule_native_effect.d==d) {
    unsigned mask=g_snes->cart->rom[6u*32768u+(0xd7dfu&32767u)+g_ram[d+11]];
    /*01:CDD8..CDE8 awards on the native animation's V flag, independently
     * of its separate N-flag retirement. Require that real write and the
     * same live native effect's TRB11 result at its ordinary draw tail. */
    if(!(capsule_native_effect.before&mask) && (g_ram[0x1fd0]&mask)==mask && mask) {
      check((capsule_native_effect.initialized&(1u<<((d-0xd18)/64))) && (g_ram[d+15]&64) && !(g_ram[d+17]&14),
          "same initialized native armor animation reaches its real award flag and effect transition");
      ++capsule_native_effect.awarded;++capsule_grant_calls;
      printf("Actual native armor effect award: slot=%04x subtype=%u mask=%02x grant=%02x->%02x mode=%u/%u animation=%02x\n",
          d,g_ram[d+11],mask,capsule_native_effect.before,g_ram[0x1fd0],g_ram[d+1],g_ram[d+2],g_ram[d+15]);
    }
    capsule_native_effect.pending=false;
  }
}
typedef struct {
  unsigned body[2],camera[2],limits[4],targets[4],phase[2];
} CapsulePanSample;
static struct {
  bool active,previous,cooperative;
  unsigned updates,stationary,positive[2],negative[2],target_changes,shared;
  CapsulePanSample last;
} capsule_pan;
static unsigned capsule_pan_seen;
static void coop_capsule_pan_observe(CpuState *cpu,uint32_t pc) {
  (void)cpu;(void)pc;if(!capsule_pan.active)return;
  CapsulePanSample now={0};
  const uint8_t *body=g_ram+X2_COOP_BODY;
  now.body[0]=coop_word(body+5);now.body[1]=coop_word(body+8);
  now.camera[0]=coop_word(g_ram+0x1e5d);now.camera[1]=coop_word(g_ram+0x1e60);
  static const unsigned limits[]={0x1e66,0x1e68,0x1e6a,0x1e6c};
  static const unsigned targets[]={0x1e6e,0x1e70,0x1e78,0x1e7e};
  for(unsigned i=0;i<4;++i) {now.limits[i]=coop_word(g_ram+limits[i]);now.targets[i]=coop_word(g_ram+targets[i]);}
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4d) {
    now.phase[0]=g_ram[d+2];now.phase[1]=g_ram[d+3];break;
  }
  ++capsule_pan.updates;
  if(capsule_pan.previous) {
    const CapsulePanSample *old=&capsule_pan.last;
    capsule_pan.target_changes+=memcmp(old->targets,now.targets,sizeof(now.targets))!=0;
    if(!memcmp(old->body,now.body,sizeof(now.body))) {
      ++capsule_pan.stationary;
      for(unsigned axis=0;axis<2;++axis) {
        int delta=(int)now.camera[axis]-(int)old->camera[axis];
        if(!delta || (now.phase[0]!=4 && now.phase[0]!=6))continue;
        if(capsule_pan.cooperative)for(unsigned seat=0;seat<2;++seat) {
          X2CoopView view=X2CoopViewsForPlayer(g_ram,&coop_context,seat,false);
          if(view.x!=(int)now.camera[0] || view.y!=(int)now.camera[1])check(false,
              "each independent peer follows the actual shared native capsule pan while its owner is stationary");
          ++capsule_pan.shared;
        }
        unsigned *count=delta>0?&capsule_pan.positive[axis]:&capsule_pan.negative[axis];
        if(!(*count)++)printf("Native capsule stationary pan: update=%u axis=%c delta=%d body=%u,%u camera=%u,%u->%u,%u limits=%u/%u/%u/%u->%u/%u/%u/%u targets=%u/%u/%u/%u->%u/%u/%u/%u phase=%u/%u->%u/%u\n",
            capsule_pan.updates,axis?'Y':'X',delta,now.body[0],now.body[1],old->camera[0],old->camera[1],now.camera[0],now.camera[1],
            old->limits[0],old->limits[1],old->limits[2],old->limits[3],now.limits[0],now.limits[1],now.limits[2],now.limits[3],
            old->targets[0],old->targets[1],old->targets[2],old->targets[3],now.targets[0],now.targets[1],now.targets[2],now.targets[3],
            old->phase[0],old->phase[1],now.phase[0],now.phase[1]);
      }
    }
  }
  capsule_pan.last=now;capsule_pan.previous=true;
}
static void coop_capsule_pan_replay(const char *name) {
  uint8_t before[X2_COOP_VIEW_STATE_BYTES],after[X2_COOP_VIEW_STATE_BYTES];X2CoopViewsSave(before);
  CapsuleEffectObservation effect=capsule_native_effect;
  unsigned calls=capsule_demo_calls;uint64_t hash=capsule_demo_hash;
  capsule_pan.active=capsule_native_effect.active=false;
  coop_combat_replay(name);
  capsule_pan.active=true;capsule_native_effect=effect;capsule_demo_calls=calls;capsule_demo_hash=hash;
  X2CoopViewsSave(after);check(!memcmp(before,after,sizeof(before)),
      "actual capsule pan and release restore complete independent camera, bounds and visit history");
}
static void coop_capsule_observe(CpuState *cpu,uint32_t pc) {
  if(pc==0x299660) {
    if(g_ram[0x1f63]) {
      ++capsule_demo_calls;
      for(unsigned i=0x3b;i<=0x3e;++i) {capsule_demo_hash^=g_ram[cpu->D+i];capsule_demo_hash*=UINT64_C(1099511628211);}
    }
    return;
  }
  (void)cpu;if(pc==0x01cddc)++capsule_grant_calls;else if(pc==0x299300)++capsule_npc_calls;else ++capsule_effect_calls;
}
#include "mmx_coop_subtank_acquired_test.inc"
static void coop_upgrade_lock_probe(bool tank) {
  bool acquired_tank=tank && getenv("MMX2_SUBTANK_EARNED_PROBE");
  if(tank && getenv("MMX2_SUBTANK_ENTRY_PROBE")) {coop_subtank_first_entry();return;}
  bool independent_tank=getenv("MMX2_SUBTANK_INDEPENDENT_PROBE")!=NULL;
  bool prior_independent=X2CoopViewsIndependent();const char *prior_aspect=X2Display_GetFixedAspect();
  /* Original stage1 events29:D69A (heart0B/sub1 at1008/597) and
   * 29:DBEF (subtank05/sub40 at2168/575, stage2). Reuse the
   * supported checkpoint positioning prerequisite, leaving the event,
   * collision, award, lock and native death results entirely original. */
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*ready=malloc(cap);
  check(saved && ready,"authored heart-lock setup allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"authored heart-lock source scene saves");
  /* Native typed event streams29:D3D1: DBEF/E068/E28F/E6DE. Earlier
   * tanks/fullness are prerequisites; the selected collectible stays unearned. */
  static const unsigned sites[][4]={{2,2168,575,0x40},{3,1912,1378,0x80},{4,56,2098,0x20},{5,3274,182,0x10}};
  unsigned site=acquired_tank && getenv("MMX2_SUBTANK_SITE")?(unsigned)atoi(getenv("MMX2_SUBTANK_SITE")):0;
  check(site<4,"actual tank fixture selects an authored original site");
  if(independent_tank)check(acquired_tank && !site && X2Display_SetFixedAspect("native"),
      "independent collected-item check reuses only the original-positive stage2 DBEF SubTank source");
  unsigned stage=tank?sites[site][0]:1,pickup_x=tank?sites[site][1]:1008,pickup_y=tank?sites[site][2]:597;
  unsigned tank_flag=sites[site][3],arrival_x=pickup_x<128?pickup_x+96:pickup_x-80,camera_x=pickup_x<160?0:pickup_x-160;
  /* Site3's measured terrain has a solid left wall and clear floor to the
   * right; the old left arrival was embedded and could not enroll Zero. */
  if(acquired_tank && site==3)arrival_x=pickup_x+64;
  unsigned checkpoint_index=acquired_tank && site==1?1:0;
  uint8_t *table=g_snes->cart->rom+6u*32768u+(0xa4c5u&32767u);
  unsigned record=coop_word(table+coop_word(table+stage*2)+checkpoint_index*2);
  uint8_t *cp=table+record,original[31];
  memcpy(original,cp,sizeof(original));cp[4]=arrival_x&255;cp[5]=arrival_x>>8;
  cp[6]=0x44;cp[7]=2;cp[8]=camera_x&255;cp[9]=camera_x>>8;
  if(tank) {
    /* Position the native loader in the authored upper Sub Tank room;
     * bypass its camera traversal only, retaining native terrain/events. */
    cp[10]=cp[20]=0;cp[11]=cp[21]=2;cp[22]=0xf8;cp[23]=2;
    if(acquired_tank && site) {
      unsigned camera_y=(pickup_y-96)&~15u;
      unsigned min_y=coop_word(original+20),max_y=coop_word(original+22);
      if(min_y>camera_y)min_y=camera_y;
      if(max_y<camera_y+256)max_y=camera_y+256;
      const unsigned offsets[]={6,8,10,12,14,16,18,20,22};
      const unsigned values[]={pickup_y-24,camera_x,camera_y,camera_x/2,camera_y/2,camera_x,camera_x,min_y,max_y};
      for(unsigned i=0;i<9;++i) {cp[offsets[i]]=(uint8_t)values[i];cp[offsets[i]+1]=(uint8_t)(values[i]>>8);}
      for(unsigned i=0;i<site;++i) {g_ram[0x1fd0]|=(uint8_t)sites[i][3];g_ram[0x1fb6+i]=142;}
      check(!(g_ram[0x1fd0]&tank_flag) && !g_ram[0x1fb6+site],"earlier progress never supplies the tested tank flag/slot");
      /* Site1's native alcove is too narrow for initial32px enrollment.
       * Enroll genuinely at the original entrance, then reuse the proven
       * original camera/forward-edge approach from the intro encounter. */
      if(site==1)memcpy(cp,original,sizeof(original));
    }
  }
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
  g_ram[0x1fad]=(uint8_t)stage;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=(int)checkpoint_index;
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"heart setup uses original stage/checkpoint loader");
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned elapsed=0;
  for(;elapsed<3000;++elapsed) {frame(0);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
  check(elapsed<3000,"heart setup reaches its original checkpoint");
  coop_enemy=0;
  for(unsigned tick=0;tick<120;++tick) {
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *p=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      p[0x27]=(uint8_t)(128|g_ram[0x1fd1]);p[0x28]=128;
    }
    frame(0);
  }
  memcpy(cp,original,sizeof(original));
  if(acquired_tank && site==1) {
    check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
        "original entrance genuinely enrolls both bodies before the narrow authored alcove");
    unsigned edge=coop_word(g_snes->cart->rom+0x5c8b),cx=pickup_x-edge-1,cy=(pickup_y-96)&~15u;
    coop_place(g_ram+0x1e58,cx,cy);
    const unsigned at[]={0x1e7a,0x1e7c,0x1e66,0x1e68,0x1e6a,0x1e6c};
    const unsigned value[]={cx,cy,cx,cx+512,cy,cy+256};
    for(unsigned i=0;i<6;++i) {g_ram[at[i]]=(uint8_t)value[i];g_ram[at[i]+1]=(uint8_t)(value[i]>>8);}
    for(unsigned tick=0;tick<120;++tick) {
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=coop_hurt_body(seat);coop_place(b,cx+136+seat*32,pickup_y-24);
        memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[0x28]=128;
      }
      frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
      bool found=false;for(unsigned d=0x1518;d<0x1818;d+=48)
        if(g_ram[d] && g_ram[d+10]==5 && g_ram[d+11]==tank_flag)found=true;
      if(found) {
        /* Keep the genuinely spawned event, then center the native viewport
         * on its actual room before contact. The forward activation edge
         * can extend beyond the physical controller viewport. */
        coop_place(g_ram+0x1e58,camera_x,cy);
        g_ram[0x1e7a]=(uint8_t)camera_x;g_ram[0x1e7b]=(uint8_t)(camera_x>>8);
        for(unsigned seat=0;seat<2;++seat) {
          uint8_t *b=coop_hurt_body(seat);coop_place(b,pickup_x+32+seat*32,pickup_y-24);
          memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);
        }
        break;
      }
    }
  }
  unsigned heart=0;
  for(unsigned d=0x1518;d<0x1818;d+=48)if(g_ram[d] && g_ram[d+10]==(tank?5:0xb) && g_ram[d+11]==(tank?tank_flag:1))heart=d;
  printf("authored upgrade prerequisite: tank=%u roster=%u item=%04x enemy=%04x seats=%u/%u position=%u,%u camera=%u,%u max=%u hearts=%02x\n",
      tank,coop_context.players[0].character,heart,coop_enemy,coop_context.players[0].status,coop_context.players[1].status,
      coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[0x1fd1],g_ram[0x1fd3]);
  if(acquired_tank && (!heart || coop_context.players[1].status!=X2_COOP_ALIVE)) {
    for(unsigned d=0x1518;d<0x1818;d+=48)if(g_ram[d])
      printf("SubTank prerequisite native item: slot=%04x class=%02x sub=%02x mode=%u/%u xy=%u,%u\n",
          d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8));
    /* One local authored terrain sample decides whether the selected arrival
     * is an unsupported alcove or an actual clear enrollment floor. */
    for(int y=(int)pickup_y-32;y<=(int)pickup_y+128;y+=16) {
      printf("SubTank prerequisite terrain y=%d:",y);
      for(int x=(int)pickup_x-96;x<=(int)pickup_x+128;x+=16)
        printf(" %02x",X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x,y));
      puts("");
    }
  }
  check(heart && coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "original authored upgrade spawns with both living roster seats");
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"authored uncollected heart setup saves");
  AcquiredTankReference tank_reference={0};
  if(acquired_tank)tank_reference=coop_subtank_original_reference(heart,pickup_x,pickup_y);
  for(int dead=3;dead>=0;--dead) {
    if((getenv("MMX2_HEART_HUD_PROBE") || acquired_tank) && dead<2)continue;
    check(RtlLoadSnapshotFromMemory(ready,rn),"each heart-lock victim restores original uncollected event");
    if(independent_tank)X2CoopViewsConfigure(true);
    unsigned live=dead<2?dead^1:(unsigned)dead-2,lives=g_ram[0x1fb3],maximum=g_ram[0x1fd1],reserve=g_ram[0x1fb6];
    uint16_t inventory[2][X2_COOP_ENERGY_BYTES/2];
    if(acquired_tank) {
      for(unsigned seat=0;seat<2;++seat) {
        check(X2CoopContextSelect(&coop_context,g_ram,seat),"actual tank inventory prerequisite projects its own seat");
        for(unsigned w=0;w<X2_COOP_ENERGY_BYTES/2;++w) {
          inventory[seat][w]=(uint16_t)((seat?7:3)*256+17+seat*13+w);
          g_ram[X2_COOP_ENERGY+w*2]=(uint8_t)inventory[seat][w];
          g_ram[X2_COOP_ENERGY+w*2+1]=(uint8_t)(192|(inventory[seat][w]>>8));
        }
      }
      check(X2CoopContextSelect(&coop_context,g_ram,0),"actual tank inventory prerequisite restores world owner");
    }
    /* Position below the native pit plane, bypassing descent/terrain only.
     * The real fatal hit must produce HP0/FALLEN; no death/result flag is set. */
    uint8_t *b;
    if(dead<2) {
      coop_pit_position((unsigned)dead,pickup_x-48,coop_word(g_ram+0x1e6c)+288);
      for(unsigned tick=0;tick<16 && coop_context.players[dead].status==X2_COOP_ALIVE;++tick)frame(0);
      b=dead==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[dead].body;
      printf("upgrade fatal prerequisite: tank=%u dead=%d status=%u anchor=%u HP=%u inv=%u action=%02x/%02x xy=%u,%u enemy=%04x xy=%u,%u damage=%u locks=%u/%u lives=%u/%u\n",
          tank,dead,coop_context.players[dead].status,coop_context.anchor,b[0x27]&127,b[0x28],b[2],b[3],coop_word(b+5),coop_word(b+8),coop_enemy,
          coop_word(g_ram+coop_enemy+5),coop_word(g_ram+coop_enemy+8),g_ram[coop_enemy+0x26],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1fb3],lives);
      check(coop_context.players[dead].status==X2_COOP_FALLEN && coop_context.anchor==live && g_ram[0x1fb3]==lives,
          "actual native fatality leaves a living collector without spending a life");
    } else {
      b=(live^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[live^1].body;coop_place(b,pickup_x-48,pickup_y-32);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
    }
    b=live==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[live].body;coop_place(b,coop_word(g_ram+heart+5),coop_word(g_ram+heart+8));
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
    unsigned locks=0,changed=0,moved=0,before=0,after=0,freeze_x=0,freeze_y=0;
    unsigned partner_x=0,partner_y=0;
    bool replayed=false,was_locked=false;
    for(unsigned tick=0;tick<600;++tick) {
      bool locked=g_ram[0x1f2b]!=0;
      const uint8_t *other=(live^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[live^1].body;
      const uint8_t *collector=live==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[live].body;
      unsigned timer=dead<2?(other[3]|other[0x4f]<<8|other[0x8b]<<16):0;
      if(locked) {
        if(!locks) {before=timer;freeze_x=coop_word(collector+5);freeze_y=coop_word(collector+8);partner_x=coop_word(other+5);partner_y=coop_word(other+8);}
        ++locks;after=timer;changed+=timer!=before;
        if(was_locked && (coop_word(collector+5)!=freeze_x || coop_word(collector+8)!=freeze_y ||
            (dead>=2 && (coop_word(other+5)!=partner_x || coop_word(other+8)!=partner_y))))++moved;
        if(!replayed && locks==8) {coop_combat_replay("real upgrade lock and any corpse countdown survive actual rollback");replayed=true;}
      }
      if(locks && !locked)break;
      was_locked=locked;frame(dead>=2?(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12)):SNES_PAD_RIGHT<<(live*12));
    }
    printf("authored upgrade/death lock: tank=%u roster=%u dead=%d lock_updates=%u timer=%06x->%06x changed=%u moved=%u max=%u->%u heart=%02x lives=%u/%u mode=%u/%u fallen=%u action=%02x/%02x\n",
        tank,coop_context.players[0].character,dead,locks,before,after,changed,moved,maximum,g_ram[0x1fd1],g_ram[0x1fd3],g_ram[0x1fb3],lives,
        g_ram[0xd1],g_ram[0xd2],coop_context.players[live^1].status,coop_context.players[live^1].body[2],coop_context.players[live^1].body[3]);
    check(locks>=8 && !g_ram[0x1f2b] && (tank?(g_ram[0x1fd1]==maximum &&
        (acquired_tank?(g_ram[0x1fd0]==tank_reference.upgrades && !memcmp(g_ram+0x1fb6,tank_reference.tanks,4)):
          (reserve==0 && g_ram[0x1fb6]==128))):
        (g_ram[0x1fd1]==maximum+2 && (g_ram[0x1fd3]&1))),
        "actual authored upgrade grants shared inventory through its complete native special lock");
    check((dead>=2 || changed) && !moved,"native upgrade lock pauses all living movement while any fallen death countdown advances");
    check(coop_context.players[live^1].status==(dead>=2?X2_COOP_ALIVE:X2_COOP_FALLEN) && g_ram[0x1fb3]==lives &&
        g_ram[0xd1]==4 && g_ram[0xd2]==4,"upgrade lock retains roster status without false scene transport or team retry");
    if(!tank && getenv("MMX2_HEART_HUD_PROBE"))coop_actual_heart_hud_check();
    if(acquired_tank) {
      for(unsigned seat=0;seat<2;++seat) {
        const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
        for(unsigned w=0;w<X2_COOP_ENERGY_BYTES/2;++w)check((coop_word(e+w*2)&0x3fff)==inventory[seat][w],
            "actual SubTank grant retains all9 personal meters and fractions");
      }
      if(independent_tank)coop_subtank_collected_visits(false,live,&tank_reference);
      coop_acquired_subtank_menu_check(&tank_reference);
    }
  }
  if(independent_tank) {X2CoopViewsConfigure(prior_independent);check(X2Display_SetFixedAspect(prior_aspect),"collected-item check restores its caller's independent/aspect policy");}
  check(RtlLoadSnapshotFromMemory(saved,n),"heart qualification restores original scene and native inventory");free(saved);free(ready);
}
#include "mmx_coop_capsule_fallen_test.inc"
#include "mmx_coop_join_clearance_test.inc"
#include "mmx_coop_spike_contact_test.inc"
#include "mmx_coop_join_hazard_test.inc"
static void coop_capsule_probe(void) {
  bool cooperative=getenv("MMX2_CAPSULE_COOP")!=NULL;
  const char *selected_stage=getenv("MMX2_CAPSULE_STAGE");
  unsigned stage=selected_stage?(unsigned)atoi(selected_stage):(getenv("MMX2_CAPSULE_ARMS")?8:7);
  check(stage==1 || stage==6 || stage==7 || stage==8 || stage==11,"capsule fixture selects an original capsule");
  bool arms=stage==8,body_capsule=stage==1,secret=stage==11;
  unsigned checkpoint_index=secret?1:(arms || body_capsule)?0:2;
  unsigned pod_x=secret?1664:arms?1480:body_capsule?1600:stage==6?3744:7112;
  unsigned pod_y=secret?2898:arms?658:body_capsule?1154:stage==6?1426:4802;
  unsigned grant=secret?128:arms?2:body_capsule?4:stage==6?1:8;
  unsigned grant_address=secret?0x1fb1:0x1fd0;
  unsigned floor_x=secret?1574:arms?1439:body_capsule?1551:stage==6?3842:7014,floor_y=secret?2991:pod_y+29;
  unsigned endpoint_x=stage==6?3744:floor_x,endpoint_y=stage==6?1441:floor_y;
  unsigned native_updates=arms?814:body_capsule?765:stage==6?0:652;
  unsigned checkpoint_record=secret?0x6c5:arms?0x58f:body_capsule?0x1af:stage==6?0x497:0x532;
  if(!cooperative && coop_context.players[0].character!=X2_COOP_X)return;
  unsigned x=cooperative?(coop_context.players[0].character==X2_COOP_X?0:1):0,zero=x^1;
  bool absent_x=cooperative && getenv("MMX2_CAPSULE_ABSENT_X")!=NULL,contact_started=false;
  const char *fallen=getenv("MMX2_CAPSULE_FALLEN_PROBE");
  bool fallen_zero=cooperative && fallen && !strcmp(fallen,"zero");
  bool capsule_firelock=getenv("MMX2_ZERO_CAPSULE_LOCK")!=NULL;
  const char *interrupt=getenv("MMX2_CAPSULE_INTERRUPT_PROBE");
  bool interrupt_movie=interrupt && !strcmp(interrupt,"movie");
  bool pan_probe=getenv("MMX2_CAPSULE_PAN_PROBE")!=NULL;
  bool effect_probe=pan_probe || (!cooperative && !secret);
  if(pan_probe)check(arms && !fallen && !interrupt && !capsule_firelock && !absent_x,
      "stationary pan comparison uses the intact actual arms-capsule sequence");
  if(capsule_firelock)check(cooperative && body_capsule && !fallen && !absent_x && !getenv("MMX2_CAPSULE_INTERRUPT_PROBE"),"capsule fire-lock reuses only the qualified healthy body-capsule sequence");
  uint8_t fallen_energy[X2_COOP_ENERGY_BYTES]={0};unsigned fallen_lives=0;
  if(fallen)check(cooperative && arms && (!strcmp(fallen,"x") || fallen_zero),"fallen capsule check reuses the qualified arm-room pit and names a native role");
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"original capsule-location probe allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  bool routing=X2CoopControllerRoutingEnabled();
  bool prior_independent=X2CoopViewsIndependent();const char *prior_aspect=X2Display_GetFixedAspect();
  check(n && (cooperative || X2CoopRuntimeDetach()),"capsule comparison keeps the requested native/co-op lane");
  if(pan_probe && cooperative) {
    X2CoopViewsConfigure(true);check(X2Display_SetFixedAspect("native"),"actual capsule pan uses independent native-size peer views");
  }
  if(cooperative && arms && getenv("MMX2_ARMOR_PIT_PROBE"))g_ram[0x1fd0]|=6;
  /* As in the existing detached pit reference, retain original guest code
   * while routing its compiled boundaries through the same observer. */
  if(!cooperative)X2CoopControllerSetRoutingEnabled(true);
  if(pan_probe)check(interp_bridge_add_pre_opcode_hook(0x00cf4e,coop_capsule_pan_observe),
      "original capsule pan observes the actual completed native world update");
  if(effect_probe)check(interp_bridge_add_pre_opcode_hook(0x08c690,coop_capsule_effect_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08c673,coop_capsule_effect_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00d859,coop_capsule_effect_observe),"capsule effect observation reuses actual animation and draw gateways");
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
  g_ram[0x1fad]=(uint8_t)stage;g_ram[0x1fae]=secret?2:0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=(int)checkpoint_index;
  if(secret) {
    /* Native29:9317 requires completed upgrades and full X HP. Supply those
     * prerequisites only; the actual effect must set learned1FB1:80. */
    check(!(g_ram[0x1fb1]&128),"secret capsule starts without learned Shoryuken");
    g_ram[0x1fd0]=g_ram[0x1fd3]=255;g_ram[0x1fd1]=32;
  }
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"original capsule probe selects the native checkpoint");
  interp_bridge_add_pre_opcode_hook(0x299300,coop_capsule_observe);
  interp_bridge_add_pre_opcode_hook(0x299660,coop_capsule_observe);
  interp_bridge_add_pre_opcode_hook(0x01cd45,coop_capsule_observe);
  interp_bridge_add_pre_opcode_hook(0x01cddc,coop_capsule_observe);
  /* Reuse the original checkpoint loader's complete viewport acquisition.
   * Alter only this private runtime copy's player/camera position fields;
   * source ROM, actor records, inventory and grants remain intact. Bounds
   * are bypassed only for the explicitly assisted arm/body room fixture. */
  const size_t checkpoint_offset=6u*32768u+((0xa4c5u+checkpoint_record)&32767u);
  uint8_t *checkpoint=g_snes->cart->rom+checkpoint_offset,original_checkpoint[31];
  memcpy(original_checkpoint,checkpoint,sizeof(original_checkpoint));
  unsigned arrival_x=stage==7?pod_x:floor_x,arrival_y=pod_y-42,camera_x=pod_x-152;
  checkpoint[4]=arrival_x&255;checkpoint[5]=arrival_x>>8;
  checkpoint[6]=arrival_y&255;checkpoint[7]=arrival_y>>8;
  checkpoint[8]=camera_x&255;checkpoint[9]=camera_x>>8;
  /* Stage8 checkpoint0 normally stops before the arm room. This private
   * position fixture also opens its camera bound to that room; no actor,
   * capsule state, grant or native demonstration field is changed. */
  if(arms) {checkpoint[18]=0;checkpoint[19]=7;}
  if(body_capsule) {checkpoint[10]=0xf0;checkpoint[11]=3;checkpoint[22]=0;checkpoint[23]=4;}
  if(stage==6) {checkpoint[10]=0;checkpoint[11]=5;}
  if(secret) {
    unsigned camera_y=pod_y-160;
    checkpoint[10]=(uint8_t)camera_y;checkpoint[11]=(uint8_t)(camera_y>>8);
    checkpoint[18]=0;checkpoint[19]=7;
  }
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned elapsed=0;
  for(;elapsed<3000;++elapsed) {frame(0);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
  if(stage==7)memcpy(checkpoint,original_checkpoint,sizeof(original_checkpoint));
  check(elapsed<3000 && g_ram[0x1fb4]==checkpoint_index,"original capsule probe reaches the positioned native checkpoint");
  if(effect_probe)check(X2CoopControllerRoutingEnabled(),"native capsule loader preserves actual observer routing");
  uint8_t *body=g_ram+X2_COOP_BODY;
  /* Native class4D chooses the original position/index from06:D6F1/D721.
   * Preserve actual arrival, physics and capsule contact. */
  for(unsigned wait=0;wait<120;++wait) {body[0x27]=(uint8_t)(128|g_ram[0x1fd1]);frame(0);}
  if(stage!=7)memcpy(checkpoint,original_checkpoint,sizeof(original_checkpoint));
  printf("capsule arrival: stage=%u body=%u,%u camera=%u,%u bounds=%u..%u/%u..%u\n",
      stage,coop_word(body+5),coop_word(body+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),
      coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c));
  check(g_ram[0xd1]==4 && g_ram[0xd2]==4 && body[2]!=0x0c && (body[0x27]&127),"capsule positioned loader retains a living player");
  if(cooperative) {
    /* Bypass traversal to a clear enrollment area, then use the actual
     * authored capsule. Stage7 uses the original movie's lower endpoint. */
    coop_place(body,floor_x,floor_y);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);
    memset(body+0x1a,0,4);body[4]=body[7]=0;
    for(unsigned wait=0;wait<180 && coop_context.players[1].status!=X2_COOP_ALIVE;++wait)frame(0);
    printf("capsule enrollment prerequisite: roster=%u seats=%u/%u owner=%u,%u camera=%u,%u\n",
        coop_context.players[0].character,coop_context.players[0].status,coop_context.players[1].status,
        coop_word(body+5),coop_word(body+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
    check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
        "both seats naturally enroll before capsule ownership qualification");
    if(getenv("MMX2_JOIN_HAZARD_PROBE")) {
      const char *kind=getenv("MMX2_JOIN_HAZARD_PROBE");
      check(stage==7 && (!strcmp(kind,"spike") || !strcmp(kind,"oneway")),"hazard enrollment names one bounded native leg-room case");
      check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"hazard enrollment reuses the existing actual-world observer");
      coop_item_probe_slot=~0u;coop_join_hazard_check(!strcmp(kind,"oneway"));
      check(RtlLoadSnapshotFromMemory(saved,n),"hazard enrollment restores original scene");free(saved);return;
    }
    if(getenv("MMX2_SPIKE_CONTACT_PROBE")) {
      check(stage==7,"spike comparison reuses the existing native leg-capsule checkpoint");coop_spike_contact_check();
      check(RtlLoadSnapshotFromMemory(saved,n),"spike comparison restores the original co-op scene");free(saved);return;
    }
    if(getenv("MMX2_WHEEL_BLOCK_PROBE")) {
      check(body_capsule,"Wheel column comparison uses actual native body-area controllers");coop_wheel_terrain_check();
      check(RtlLoadSnapshotFromMemory(saved,n),"Wheel column comparison restores the original co-op scene");free(saved);return;
    }
    if(getenv("MMX2_JOIN_CLEARANCE_PROBE")) {
      check(arms || body_capsule,"negative enrollment reuses actual arm/body-room geometry");coop_join_clearance_check(body_capsule);
      check(RtlLoadSnapshotFromMemory(saved,n),"negative enrollment restores the original co-op scene");free(saved);return;
    }
    if(getenv("MMX2_ARMOR_PIT_PROBE")) {
      check(arms,"mounted fatality reuses the accepted authored arm-room pit");coop_rabbit_check();
      check(RtlLoadSnapshotFromMemory(saved,n),"mounted pit qualification restores its original scene");free(saved);return;
    }
    if(getenv("MMX2_CAPSULE_PIT_PROBE")) {
      check(arms,"pit probe uses the authored arm-room gap");coop_authored_pit_probe();
      check(RtlLoadSnapshotFromMemory(saved,n),"pit qualification restores the original co-op scene");free(saved);return;
    }
    if(fallen) {
      if(!coop_capsule_fallen_check(x,zero,!fallen_zero,pod_x,pod_y,grant_address,fallen_energy)) {
        check(RtlLoadSnapshotFromMemory(saved,n),"fallen-X capsule refusal restores source gameplay");free(saved);return;
      }
      fallen_lives=g_ram[0x1fb3];goto capsule_x_contact;
    }
    if(absent_x) {
      /* Enrollment clears Select edge state. Observe its real release before
       * holding a new withdrawal request, including a just-enrolled P2. */
      frame(0);
      unsigned held=0;
      for(;held<180 && coop_context.players[x].status==X2_COOP_ALIVE;++held) {
        uint8_t *xb=x==coop_context.current?body:coop_context.players[x].body;
        xb[0x27]=(uint8_t)(128|g_ram[0x1fd1]);xb[0x28]=128;
        frame(SNES_PAD_SELECT<<(x*12));
      }
      printf("capsule real X withdrawal: X=%u updates=%u status=%u anchor=%u\n",x,held,coop_context.players[x].status,coop_context.anchor);
      if(coop_context.players[x].status!=X2_COOP_ABSENT) {
        printf("capsule withdrawal guard: current=%u mode=%u/%u body=%02x/%02x/%02x HP=%u locks=%02x/%02x global=%02x/%02x/%02x victory=%02x input=%03x/%03x active=%u menu=%u other_status=%u\n",
            coop_context.current,g_ram[0xd1],g_ram[0xd2],body[0],body[1],body[2],body[0x27]&127,body[0x6e],body[0xa3],
            g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63],g_ram[0x1f36],coop_context.players[0].input,coop_context.players[1].input,
            X2CoopRuntimeActive(),X2CoopRuntimeMenuOwner(),coop_context.players[zero].status);
      }
      check(coop_context.players[x].status==X2_COOP_ABSENT,"X withdraws through actual Select before capsule contact");
      frame(0);
    }
    uint8_t *z=zero==coop_context.current?body:coop_context.players[zero].body;
    z[0x27]=133;z[0x28]=128;
    if(zero==coop_context.current)g_ram[X2_COOP_ENERGY+1]=(uint8_t)((g_ram[X2_COOP_ENERGY+1]&192)|7);
    else coop_context.players[zero].energy[1]=7;
    coop_place(z,pod_x,pod_y);memcpy(z+0x22,z+5,2);memcpy(z+0x24,z+8,2);memset(z+0x1a,0,4);z[4]=z[7]=0;
    unsigned initial=g_ram[grant_address];
    bool forced=false;
    for(unsigned wait=0;wait<120;++wait) {
      frame(0);if(absent_x && coop_context.players[x].status!=X2_COOP_ABSENT)forced=true;
    }
    if(absent_x)check(!forced && coop_context.players[x].status==X2_COOP_ABSENT,
        "Zero's capsule contact cannot force withdrawn X back into play");
    unsigned waiting=0;
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4d && g_ram[d+2]==2)++waiting;
    printf("capsule Zero-only contact: roster=%u waiting=%u upgrades=%02x->%02x anchor=%u\n",
        coop_context.players[0].character,waiting,initial,g_ram[grant_address],coop_context.anchor);
    check(waiting==1 && g_ram[grant_address]==initial && !g_ram[0x1f63],"Zero cannot start X's capsule dialogue or grant while X stays away");
    if(secret && absent_x) {
      /* The actual pod/stair ledge has no clear adjacent enrollment footprint
       * (the observed candidates intersect solid3B). Do not force admission
       * to make the fixture pass. Qualify unavailable-X behavior here; the
       * separate both-present lane qualifies actual acquisition/demo. */
      unsigned hp=coop_context.players[x].body[0x27]&127;
      for(unsigned wait=0;wait<16;++wait)frame(SNES_PAD_SELECT<<(x*12));
      check(coop_context.players[x].status==X2_COOP_ABSENT &&
          coop_context.players[zero].status==X2_COOP_ALIVE &&
          (coop_context.players[x].body[0x27]&127)==hp &&
          !(g_ram[0x1fb1]&128) && !g_ram[0x1f63],
          "blocked secret-pod rejoin cannot force X into play or grant Zero the secret");
      check(RtlLoadSnapshotFromMemory(saved,n),"unavailable-X secret case restores the original scene");free(saved);return;
    }
    if(absent_x) {
      frame(0);unsigned rejoin=0;
      for(;rejoin<16 && coop_context.players[x].status==X2_COOP_ABSENT;++rejoin)frame(SNES_PAD_SELECT<<(x*12));
      printf("capsule safe X rejoin: X=%u updates=%u status=%u anchor=%u\n",x,rejoin,coop_context.players[x].status,coop_context.anchor);
      check(coop_context.players[x].status==X2_COOP_ALIVE,"actual Select safely rejoins X beside the still-usable capsule");
      frame(0);
      for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4d && g_ram[d+2]>2)contact_started=true;
    }
  }
  if(capsule_firelock)coop_zero_capsule_lock_begin(zero);
capsule_x_contact: ;
  /* Give the head reference the same120-update idle interval as the
   * cooperative Zero-only eligibility prerequisite. */
  if(!cooperative && stage==6)for(unsigned wait=0;wait<120;++wait)frame(0);
  /* The native arrival lands on the upper platform. Position through that
   * skipped obstacle into the actual pod after the complete area is loaded. */
  printf("native pod terrain: center=%d head=%d feet=%d\n",
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,pod_x,pod_y),
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,pod_x,pod_y-32),
      X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,pod_x,pod_y+16));
  uint8_t *entrant=cooperative && x!=coop_context.current?coop_context.players[x].body:body;
  if(!contact_started) {
    coop_place(entrant,pod_x,pod_y);memcpy(entrant+0x22,entrant+5,2);memcpy(entrant+0x24,entrant+8,2);
    memset(entrant+0x1a,0,4);entrant[4]=entrant[7]=0;
  }
  unsigned before=g_ram[grant_address];capsule_npc_calls=capsule_effect_calls=capsule_grant_calls=0;
  uint8_t native_mapping[6];memcpy(native_mapping,g_ram+0xffc0,sizeof(native_mapping));
  capsule_demo_calls=0;capsule_demo_hash=UINT64_C(14695981039346656037);
  bool movie=false,jumped=false;unsigned jump_left=0,movie_updates=0,shoryuken_updates=0;
  unsigned pan_replayed=0,pan_released=0,pan_lives=g_ram[0x1fb3];
  const char *prefix=getenv("MMX2_COOP_SCREENSHOT");char path[1024];
  if(prefix) {
    snprintf(path,sizeof(path),"%s.before.sav",prefix);check(RtlSaveSnapshot(path),"original capsule pre-entry state exports");
  }
  /* Native29:9445..947B installs capsule targets;29:B50F..B528 restores
   * their saved values. Observe the real world-update boundary throughout
   * contact, movie and release; neither origin nor targets are supplied. */
  if(pan_probe) {
    memset(&capsule_pan,0,sizeof(capsule_pan));capsule_pan.active=true;capsule_pan.cooperative=cooperative;
  }
  if(effect_probe) {
    memset(&capsule_native_effect,0,sizeof(capsule_native_effect));capsule_native_effect.active=true;
  }
  for(unsigned tick=0;tick<3000;++tick) {
    entrant=cooperative && x!=coop_context.current?coop_context.players[x].body:body;
    entrant[0x27]=(uint8_t)((secret?0:128)|g_ram[0x1fd1]);entrant[0x28]=128;
    /* Dialogue returns X beside a raised pod base. Use one native jump
     * into its center once ordinary control resumes, then let it land. */
    bool pod_open=false;
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4d && g_ram[d+2]==6)pod_open=true;
    if(!jumped && pod_open && entrant[2]<0x1c && entrant[2]!=0x0c && !entrant[0x30]) {jumped=true;jump_left=12;}
    unsigned pad=(!movie && (!jumped || coop_word(entrant+5)<pod_x))?SNES_PAD_RIGHT:0;
    if(jump_left) {pad|=SNES_PAD_B;--jump_left;}
    if((tick%30)<2)pad|=SNES_PAD_Y;
    if(g_ram[0x1f63]) {pad=SNES_PAD_LEFT|SNES_PAD_A|SNES_PAD_Y|(absent_x?SNES_PAD_SELECT:0);++movie_updates;}
    unsigned pads=pad<<(x*12);
    if(cooperative && g_ram[0x1f63])pads|=SNES_PAD_SELECT<<(zero*12);
    bool zero_locked=capsule_firelock && g_ram[0x1f63],zero_fire=zero_locked && (coop_zero_capsule_locked%48)<24;
    if(zero_fire)pads|=SNES_PAD_Y<<(zero*12);
    frame(pads);
    if(zero_locked && g_ram[0x1f63]) {
      coop_zero_capsule_lock_sample(zero,zero_fire);
      if(coop_zero_capsule_locked==32) {
        unsigned calls=capsule_demo_calls,world=coop_world_updates;uint64_t hash=capsule_demo_hash;
        coop_combat_replay("actual recorded capsule script with Zero Fire input retains canonical rollback");
        capsule_demo_calls=calls;capsule_demo_hash=hash;coop_world_updates=world;
      }
    }
    if(fallen_zero && (coop_context.players[zero].status!=X2_COOP_FALLEN || (coop_hurt_body(zero)[0x27]&127) || coop_context.players[x].status!=X2_COOP_ALIVE || coop_context.anchor!=x || g_ram[0x1fb3]!=fallen_lives))
      check(false,"every actual capsule dialogue/movie/release frame retains the fallen counterpart, living X owner and team lives");
    bool movie_interrupt_ready=false;
    if(interrupt_movie && g_ram[0x1f63] && capsule_demo_calls)
      for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4d &&
          g_ram[d+1]==2 && g_ram[d+2]==8 && g_ram[d+3]==14)movie_interrupt_ready=true;
    if(interrupt && (interrupt_movie?movie_interrupt_ready:(!movie && coop_hurt_body(x)[2]==0x1e && !(g_ram[grant_address]&grant)))) {
      check(cooperative && arms,"fatal script check reuses the established native arm capsule");
      if(interrupt_movie) {
        printf("Actual capsule movie grant: address=%04x mask=%02x before=%02x after=%02x compiled_callee_observations=%u recorded_commands=%u\n",
            grant_address,grant,before,g_ram[grant_address],capsule_grant_calls,capsule_demo_calls);
        /* The compiled grant callee does not invoke the opcode observer.
         * The unearned-to-earned transition and actual recorded phase above
         * supply the native grant witness without forcing its result. */
        check(!(before&grant) && (g_ram[grant_address]&grant),
            "real original grant precedes recorded phase8/14 fatality and is retained as the pre-fatal baseline");
      }
      coop_capsule_interrupt_check(x,zero,grant_address,interrupt_movie,native_mapping);
      check(RtlLoadSnapshotFromMemory(saved,n),"capsule fatal-interruption check restores source gameplay");free(saved);return;
    }
    if(secret && movie && body[2]==0x42)++shoryuken_updates;
    if(!movie && g_ram[0x1f63]) {
      movie=true;if(cooperative) {
        unsigned calls=capsule_demo_calls;uint64_t hash=capsule_demo_hash;
        if(pan_probe)coop_capsule_pan_replay("actual capsule recorded demonstration survives rollback");
        else coop_combat_replay("actual capsule recorded demonstration survives rollback");
        capsule_demo_calls=calls;capsule_demo_hash=hash;
      }
      if(prefix) {snprintf(path,sizeof(path),"%s.movie.sav",prefix);check(RtlSaveSnapshot(path),"actual original recorded demonstration exports");}
    }
    if(pan_probe && cooperative) {
      unsigned signs=(capsule_pan.negative[0] || capsule_pan.negative[1]?1u:0u)|
          (capsule_pan.positive[0] || capsule_pan.positive[1]?2u:0u);
      if(signs&~pan_replayed) {
        coop_capsule_pan_replay("stationary native capsule pan survives actual rollback in its observed direction");pan_replayed|=signs;
      }
      const X2CoopViewState *s=X2CoopViewsState();
      if(!pan_released && movie && !g_ram[0x1f63] && !coop_context.players[0].transport.phase &&
          !coop_context.players[1].transport.phase && s->valid==3 && s->camera_valid==3) {
        unsigned owner=coop_context.anchor;bool continuous=s->camera[owner][0]==coop_word(g_ram+0x1e5d) &&
            s->camera[owner][1]==coop_word(g_ram+0x1e60);
        for(unsigned i=0;i<4;++i)continuous&=s->current[owner][i]==coop_word(g_ram+0x1e66+i*2);
        printf("Native capsule pan release: roster=%u owner=%u native=%u,%u views=%u,%u/%u,%u current_limits_match=%u lives=%u/%u\n",
            coop_context.players[0].character,owner,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),s->camera[0][0],s->camera[0][1],
            s->camera[1][0],s->camera[1][1],continuous,g_ram[0x1fb3],pan_lives);
        check(continuous && g_ram[0x1fb3]==pan_lives,"native capsule release retains the actual owner camera and current limits while both independent histories resume");
        coop_capsule_pan_replay("actual capsule release and resumed independent camera history survive rollback");pan_released=1;
      }
    }
    if(tick==40 || tick==499 || tick==1499 || tick==2999) {
      printf("original capsule-location probe: tick=%u body=%u,%u action=%02x/%02x upgrades=%02x->%02x npc=%u effects=%u grants=%u camera=%u,%u locks=%02x/%02x demo=%02x coop=%u X=%u\n",
          tick,coop_word(body+5),coop_word(body+8),body[2],body[3],before,g_ram[grant_address],capsule_npc_calls,capsule_effect_calls,capsule_grant_calls,
          coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63],cooperative,x);
      if(prefix) {snprintf(path,sizeof(path),"%s.%u.ppm",prefix,tick);coop_vehicle_picture(path);
        snprintf(path,sizeof(path),"%s.%u.sav",prefix,tick);check(RtlSaveSnapshot(path),"original capsule observation exports");}
      for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4d)
        printf("original capsule actor: slot=%04x state=%02x/%02x/%02x xy=%u,%u\n",d,g_ram[d+1],g_ram[d+2],g_ram[d+3],coop_word(g_ram+d+5),coop_word(g_ram+d+8));
      for(unsigned d=0x1518;d<0x1818;d+=48)if(g_ram[d])
        printf("original nearby item: slot=%04x kind=%02x sub=%02x state=%02x/%02x xy=%u,%u\n",
            d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8));
    }
  }
  capsule_pan.active=false;
  capsule_native_effect.active=false;
  if(interrupt)check(false,interrupt_movie?"native recorded capsule phase8/14 interruption prerequisite was actually reached":
      "native early capsule dialogue interruption prerequisite was actually reached");
  printf("capsule disposition: coop=%u X=%u upgrades=%02x->%02x movie=%u remaining=%02x effects=%u grants=%u\n",
      cooperative,x,before,g_ram[grant_address],movie,g_ram[0x1f63],capsule_effect_calls,capsule_grant_calls);
  check((g_ram[grant_address]&grant) && !(before&grant) && movie && !g_ram[0x1f63],
      "the real native capsule grants its upgrade and reaches its recorded demonstration terminator");
  printf("capsule native command trace: entries=%u hash=%016llx\n",capsule_demo_calls,(unsigned long long)capsule_demo_hash);
  printf("native capsule movie endpoint: updates=%u position=%u,%u action=%02x/%02x\n",
      movie_updates,coop_word(body+5),coop_word(body+8),body[2],body[3]);
  if(capsule_firelock)printf("Native Zero capsule lock decision: roster=%u zero=%u mode=%s movie_frames=%u locked=%u requested=%u positive=%u untagged=%u tagged=%u offensive=%u slash=%u grant=%02x lives=%u\n",coop_context.players[0].character,zero,getenv("MMX2_ZERO_CAPSULE_LOCK"),movie_updates,coop_zero_capsule_locked,coop_zero_capsule_requested,coop_zero_capsule_positive,coop_zero_capsule_untagged,coop_zero_capsule_tagged,coop_zero_capsule_offensive,coop_zero_capsule_slash,g_ram[grant_address],g_ram[0x1fb3]);
  if(secret) {printf("native acquired Shoryuken: updates=%u\n",shoryuken_updates);
    check(shoryuken_updates>0,"the acquired native secret demonstration actually executes Shoryuken");}
  /* Head display-frame totals vary between reference setups. Compare
   * every native command index/countdown/action entry and the endpoint;
   * keep displayed-frame timing as a separate observation. */
  bool original_demo=secret?(capsule_demo_calls==85 && capsule_demo_hash==UINT64_C(0xb08208a7fe83003e)):
      stage==6?(capsule_demo_calls==54 && capsule_demo_hash==UINT64_C(0x75c4d49b3befd619)):
      capsule_firelock?(capsule_demo_calls==131 && capsule_demo_hash==UINT64_C(0xfe6e323a5b120c3c)):
      body_capsule?(movie_updates==native_updates && capsule_demo_calls==131 && capsule_demo_hash==UINT64_C(0xfe6e323a5b120c3c)):
      movie_updates==native_updates;
  /* The current detached/routed body reference observes these exact131
   * commands and the original endpoint. Current co-op's654 versus native765
   * displayed frames also occurs without test Fire. Keep that known cadence
   * gap visible under REL-012; the ordinary capsule gate above still checks
   * its original timing. This focused gate qualifies attack refusal only. */
  if(capsule_firelock)printf("Native capsule fire-lock cadence observation: presented=%u original=%u timing_equal=%u command_equal=%u\n",movie_updates,native_updates,movie_updates==native_updates,original_demo);
  check(original_demo && coop_word(body+5)==endpoint_x && coop_word(body+8)==endpoint_y && body[2]==0,
      "native command progression and final endpoint preserve the original demonstration");
  if(secret)check(!g_ram[0x1f45] && !g_ram[0x1f4f] &&
      !memcmp(native_mapping,g_ram+0xffc0,sizeof(native_mapping)),
      "secret demonstration releases native pools and restores the original action mapping");
  if(cooperative) {
    const uint8_t *z=zero==coop_context.current?body:coop_context.players[zero].body;
    unsigned energy=zero==coop_context.current?g_ram[X2_COOP_ENERGY+1]&63:coop_context.players[zero].energy[1];
    printf("capsule partner return: roster=%u anchor=%u Zero=%u,%u HP=%u energy=%u visible=%02x\n",
        coop_context.players[0].character,coop_context.anchor,coop_word(z+5),coop_word(z+8),z[0x27]&127,energy,z[0x0e]);
    if(fallen_zero) {
      X2CoopContextCapture(&coop_context,g_ram);
      printf("capsule fallen Zero after demo: roster=%u status=%u HP=%u grant=%02x owner=%u lives=%u\n",coop_context.players[0].character,coop_context.players[zero].status,z[0x27]&127,g_ram[grant_address],coop_context.anchor,g_ram[0x1fb3]);
      check(coop_context.anchor==x && coop_context.players[x].status==X2_COOP_ALIVE && coop_context.players[zero].status==X2_COOP_FALLEN && !(z[0x27]&127) && !memcmp(fallen_energy,coop_context.players[zero].energy,sizeof(fallen_energy)),"actual capsule movie never revives its natively fallen Zero or changes his private reserves");
      coop_combat_replay("native capsule grant/release with a fallen counterpart survives rollback");
    } else {
    check(coop_context.anchor==x && coop_context.players[zero].status==X2_COOP_ALIVE && z[0x0e] &&
        (z[0x27]&127)==5 && energy==7,"capsule keeps X ownership and returns its living partner with personal inventory");
    }
  } else if(!secret)check(capsule_effect_calls && capsule_grant_calls,"detached original calls its actual native armor effect and grant");
  if(effect_probe)check(capsule_native_effect.started && capsule_native_effect.awarded,
        "same real native armor effect initializes its graph and performs the actual unearned-to-earned award");
  if(pan_probe) {
    printf("Native capsule pan prerequisite: updates=%u stationary=%u positive=%u/%u negative=%u/%u target_changes=%u final_camera=%u,%u final_limits=%u/%u/%u/%u final_targets=%u/%u/%u/%u\n",
        capsule_pan.updates,capsule_pan.stationary,capsule_pan.positive[0],capsule_pan.positive[1],capsule_pan.negative[0],capsule_pan.negative[1],capsule_pan.target_changes,
        capsule_pan.last.camera[0],capsule_pan.last.camera[1],capsule_pan.last.limits[0],capsule_pan.last.limits[1],capsule_pan.last.limits[2],capsule_pan.last.limits[3],
        capsule_pan.last.targets[0],capsule_pan.last.targets[1],capsule_pan.last.targets[2],capsule_pan.last.targets[3]);
    check((capsule_pan.positive[0] && capsule_pan.negative[0]) || (capsule_pan.positive[1] && capsule_pan.negative[1]),
        "actual arms capsule supplies stationary-body native camera pans of both signs on the same axis");
    if(cooperative) {
      check(capsule_pan.shared && pan_replayed==3 && pan_released && g_ram[0x1fb3]==pan_lives,
          "both native pan directions share actual peer origins, survive mid-pan rollback and release without losing camera history or team lives");
      capsule_pan_seen|=1u<<coop_context.players[0].character;
    }
  }
  if(cooperative && getenv("MMX2_ARMOR_VISUAL_PROBE"))coop_earned_armor_visual_check(x);
  if(capsule_firelock) {
    check(coop_zero_capsule_locked+1==movie_updates && coop_zero_capsule_requested && coop_zero_capsule_requested<coop_zero_capsule_locked,"held/released Zero Fire covers the actual native recorded-script interval");
    if(coop_zero_capsule_untagged || coop_zero_capsule_tagged || coop_zero_capsule_offensive || coop_zero_capsule_slash)coop_zero_capsule_lock_bad|=1u<<coop_context.players[0].character;
  }
  if(pan_probe && cooperative) {X2CoopViewsConfigure(prior_independent);check(X2Display_SetFixedAspect(prior_aspect),"capsule pan restores its caller's camera policy");}
  check((cooperative || X2CoopRuntimeAttach(&coop_context,coop_zero_assets)) && RtlLoadSnapshotFromMemory(saved,n),
      "original capsule-location probe restores the co-op scene");free(saved);
  if(effect_probe)X2CoopControllerSetRoutingEnabled(routing);
}
static void coop_chaser_tether_check(unsigned seat,const void *mounted,size_t n) {
  const size_t cap=2u*1024u*1024u;uint8_t *after=malloc(cap);
  check(after && RtlLoadSnapshotFromMemory(mounted,n),"authored Chaser shared-view prerequisite restores");
  unsigned lives=g_ram[0x1fb3],gap=0,outside=0,offset=0;
  for(unsigned tick=0;tick<600;++tick) {
    for(unsigned player=0;player<2;++player) {
      uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
      b[0x28]=128; /* Isolate view retention from ordinary enemy damage. */
    }
    frame(0);
    const uint8_t *p=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    int x=(int)coop_word(p+5),bike=(int)coop_word(g_ram+0xccd);
    unsigned error=(unsigned)abs(x-bike);if(error>offset)offset=error;
    const uint8_t *other=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;
    unsigned distance=(unsigned)abs(x-(int)coop_word(other+5));if(distance>gap)gap=distance;
    int camera=(int)coop_word(g_ram+0x1e5d);
    if(tick>=32 && (x-camera<8 || x-camera>248 ||
        (int)coop_word(other+5)-camera<8 || (int)coop_word(other+5)-camera>248))++outside;
    check(coop_context.players[seat].status==X2_COOP_ALIVE && coop_context.players[seat^1].status==X2_COOP_ALIVE &&
        g_ram[0x1fb3]==lives,"idle counterpart remains living through the native vehicle shared view");
  }
  printf("native Chaser shared view: roster=%u pilot=%u max_gap=%u outside=%u rider_offset=%u bike=%u,%u players=%u/%u camera=%u\n",
      coop_context.players[0].character,seat,gap,outside,offset,coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),
      coop_word(coop_context.players[0].body+5),coop_word(coop_context.players[1].body+5),coop_word(g_ram+0x1e5d));
  check(gap==224 && !outside && offset<=8,"shared tether retains both visible bodies and original rider/chassis alignment");
  size_t an=RtlSaveSnapshotToMemory(after,cap);check(an>0,"tethered vehicle checkpoint saves");
  unsigned finish[3],follower[3];
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(after,an),"tether release input lane restores");
    for(unsigned tick=0;tick<24;++tick)frame(lane?(SNES_PAD_RIGHT|SNES_PAD_A)<<((lane==1?(seat^1):seat)*12):0);
    finish[lane]=coop_word(g_ram+0xccd);
    const uint8_t *b=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;
    follower[lane]=coop_word(b+5);
  }
  printf("native Chaser tether release: roster=%u pilot=%u bike=%u/%u/%u follower=%u/%u/%u\n",
      coop_context.players[0].character,seat,finish[0],finish[1],finish[2],follower[0],follower[1],follower[2]);
  check(follower[1]>follower[0] && finish[1]>finish[0] && follower[2]==follower[0] && finish[2]<=finish[0]+2,
      "on-foot input releases the tether while pilot Dash cannot drag the idle counterpart offscreen");
  coop_combat_replay("mounted shared view, tether and original chassis offset survive actual rollback");
  check(RtlLoadSnapshotFromMemory(mounted,n),"Chaser shared view comparison restores its native prerequisite");free(after);
}
static void coop_chaser_hazard_check(unsigned seat,const void *mounted,size_t n) {
  struct {unsigned first,death,blocked,updates,x,y,vx,vy,hp;} observed[2]={{0}};
  uint16_t history[1024][9]={{0}};uint8_t sampled[1024]={0};
  bool dash=getenv("MMX2_CHASER_HAZARD_DASH")!=NULL;
  bool guard_damage=getenv("MMX2_CHASER_HAZARD_DAMAGE")==NULL;
  const size_t cap=2u*1024u*1024u;uint8_t *after=malloc(cap);
  check(after!=NULL,"native Chaser hazard comparison allocates");
  const void *start=mounted;size_t sn=n;
  bool solo=getenv("MMX2_CHASER_HAZARD_SOLO")!=NULL;
  if(solo) {
    check(RtlLoadSnapshotFromMemory(mounted,n),"sole-pilot prerequisite restores the original bike");
    for(unsigned held=0;held<180 && coop_context.players[seat^1].status==X2_COOP_ALIVE;++held) {
      for(unsigned player=0;player<2;++player) {
        uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;b[0x28]=128;
      }
      frame(SNES_PAD_SELECT<<((seat^1)*12));
    }
    for(unsigned wait=0;wait<120 && coop_context.players[seat^1].transport.phase;++wait)frame(0);
    check(coop_context.players[seat^1].status==X2_COOP_ABSENT && !coop_context.players[seat^1].transport.phase,
        "real Select withdraws the counterpart before matched original vehicle physics");
    sn=RtlSaveSnapshotToMemory(after,cap);check(sn>0,"actual sole-pilot vehicle checkpoint saves");start=after;
  }
  for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(start,sn),"native Chaser hazard restores the actual boarded event bike");
    unsigned lives=g_ram[0x1fb3];g_ram[X2_COOP_BODY+0x28]=guard_damage?128:0;
    if(!lane)check(X2CoopRuntimeDetach(),"native Chaser hazard reference detaches to original X");
    coop_item_probe_slot=0xcc8;unsigned world=coop_world_updates,last=~0u,stationary=0,previous_step=0;
    unsigned previous_x=coop_word(g_ram+0xccd),previous_y=coop_word(g_ram+0xcd0);
    for(unsigned tick=0;tick<900;++tick) {
      if(guard_damage)g_ram[X2_COOP_BODY+0x28]=128;
      if(lane && !solo) {
        uint8_t *b=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;b[0x28]=128;
      }
      frame(dash?(SNES_PAD_RIGHT|SNES_PAD_A)<<(lane?seat*12:0):0);
      const uint8_t *b=!lane || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      unsigned steps=coop_world_updates-world;
      uint16_t sample[]={coop_word(g_ram+0xcc8),coop_word(g_ram+0xcca),coop_word(g_ram+0xccd),
          coop_word(g_ram+0xcd0),coop_word(g_ram+0xce2),coop_word(g_ram+0xce4),
          coop_word(g_ram+0xcf3),(uint16_t)(g_ram[0xcd8]&64),b[2]};
      check(steps<1024,"native Chaser physics sample remains bounded");
      if(!lane) {memcpy(history[steps],sample,sizeof(sample));sampled[steps]=1;}
      else if(!sampled[steps] || memcmp(history[steps],sample,sizeof(sample))) {
        printf("native Chaser physics mismatch: dash=%u seat=%u step=%u sample=%u expected=%u xy=%u,%u/%u,%u velocity=%04x,%04x/%04x,%04x mode=%04x/%04x flags=%04x/%04x\n",
            dash,seat,steps,sampled[steps],history[steps][8],sample[2],sample[3],history[steps][2],history[steps][3],
            sample[4],sample[5],history[steps][4],history[steps][5],sample[1],history[steps][1],sample[6],history[steps][6]);
        check(false,"co-op chassis physics matches each sampled original world update");
      }
      if(steps!=previous_step) {
        stationary=sample[2]==previous_x && sample[3]==previous_y?stationary+1:0;
        previous_step=steps;previous_x=sample[2];previous_y=sample[3];
      }
      if(stationary>=12 && g_ram[0xcc8] && (g_ram[0xcd8]&64) && b[2]==0x2c)observed[lane].blocked=steps;
      unsigned key=g_ram[0xcc8]|(unsigned)g_ram[0xcc9]<<8|(unsigned)g_ram[0xcca]<<16|
          (unsigned)b[2]<<24;
      if(key!=last || !(b[0x27]&127)) {
        int floor=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
            coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0)+16);
        printf("native Chaser hazard step: stock=%u roster=%u seat=%u tick=%u world=%u bike=%u/%u/%u occupied=%u player=%02x/%02x HP=%u xy=%u,%u vehicle=%u,%u floor=%02x contact=%04x prior=%02x bike_HP=%u blink=%u/%u camera=%u,%u bottom=%u lives=%u\n",
            !lane,coop_context.players[0].character,seat,tick,steps,g_ram[0xcc8],g_ram[0xcc9],g_ram[0xcca],
            (g_ram[0xcd8]&64)!=0,b[2],b[3],b[0x27]&127,coop_word(b+5),coop_word(b+8),
            coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),floor,coop_word(g_ram+0xcf3),g_ram[0xce1],
            g_ram[0xcef]&127,g_ram[0xd06],g_ram[0xd07],
            coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e6c)+256,g_ram[0x1fb3]);last=key;
      }
      if(!observed[lane].first && (!g_ram[0xcc8] || !(g_ram[0xcd8]&64) || b[2]!=0x2c))observed[lane].first=steps;
      if(!(b[0x27]&127))observed[lane].death=steps;
      observed[lane].updates=steps;observed[lane].x=coop_word(b+5);observed[lane].y=coop_word(b+8);
      observed[lane].vx=coop_word(g_ram+0xccd);observed[lane].vy=coop_word(g_ram+0xcd0);observed[lane].hp=b[0x27]&127;
      if(observed[lane].death || observed[lane].blocked || (observed[lane].first && steps>=observed[lane].first+90))break;
    }
    coop_item_probe_slot=0;
    printf("native Chaser hazard result: dash=%u stock=%u roster=%u seat=%u first=%u death=%u blocked=%u updates=%u player=%u,%u bike=%u,%u HP=%u lives=%u/%u\n",
        dash,!lane,coop_context.players[0].character,seat,observed[lane].first,observed[lane].death,observed[lane].blocked,observed[lane].updates,
        observed[lane].x,observed[lane].y,observed[lane].vx,observed[lane].vy,observed[lane].hp,g_ram[0x1fb3],lives);
    check((observed[lane].first || observed[lane].blocked) && observed[lane].updates,"original authored Chaser course reaches a real terrain or hazard outcome");
    if(!lane) {
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(start,sn),
          "stock Chaser hazard comparison restores its actual co-op prerequisite");
    } else {
      check((observed[0].death!=0)==(observed[1].death!=0),"co-op retains the original Chaser hazard's lethal or surviving result");
      if(solo) {
        check(coop_context.players[seat^1].status==X2_COOP_ABSENT,"native vehicle hazard cannot rejoin its withdrawn counterpart");
        coop_combat_replay("sole-pilot native Chaser outcome survives actual rollback");continue;
      }
      check(coop_context.players[seat^1].status==X2_COOP_ALIVE && g_ram[0x1fb3]==lives,
          "Chaser pilot hazard cannot charge a team life while another player lives");
      size_t an=RtlSaveSnapshotToMemory(after,cap);check(an>0,"actual Chaser hazard outcome saves");
      unsigned finish[3];
      for(unsigned input=0;input<3;++input) {
        check(RtlLoadSnapshotFromMemory(after,an),"post-hazard control lane restores");
        for(unsigned i=0;i<8;++i)frame(input?SNES_PAD_RIGHT<<((input==1?(seat^1):seat)*12):0);
        const uint8_t *b=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;
        finish[input]=coop_word(b+5);
      }
      printf("native Chaser hazard survivor: roster=%u pilot=%u finish=%u/%u/%u anchor=%u bike=%u/%u occupied=%u\n",
          coop_context.players[0].character,seat,finish[0],finish[1],finish[2],coop_context.anchor,g_ram[0xcc8],g_ram[0xcc9],(g_ram[0xcd8]&64)!=0);
      check(finish[1]>finish[0] && (!observed[1].death || finish[2]==finish[0]),
          "survivor controls move its own body and a fallen pilot cannot drive it");
      coop_combat_replay("actual Chaser hazard outcome and survivor ownership survive rollback");
    }
  }
  check(RtlLoadSnapshotFromMemory(mounted,n),"Chaser hazard comparison restores its boarded prerequisite");free(after);
}
static void coop_chaser_exit_check(unsigned seat,const void *mounted,size_t n) {
  unsigned reference=0,cooperative=0;
  for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(mounted,n),"native Chaser exit restores the actual boarded event bike");
    g_ram[X2_COOP_BODY+0x27]=133;g_ram[X2_COOP_BODY+0x28]=128;
    g_ram[X2_COOP_ENERGY+1]=(uint8_t)((g_ram[X2_COOP_ENERGY+1]&192)|7);
    X2CoopContextCapture(&coop_context,g_ram);
    unsigned lives=g_ram[0x1fb3],before=g_ram[X2_COOP_BODY+0x27]&127;
    if(!lane)check(X2CoopRuntimeDetach(),"native Chaser exit reference uses detached stock controls");
    unsigned released=0,last_action=255,last_graph=255,alive=0;
    for(unsigned tick=0;tick<90;++tick) {
      frame(tick==0?(SNES_PAD_UP|SNES_PAD_B)<<(lane?seat*12:0):0);
      const uint8_t *b=!lane || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      unsigned graph=b[0x7b],action=b[2];
      if(action!=last_action || graph!=last_graph) {
        printf("native Chaser exit input: stock=%u roster=%u seat=%u tick=%u action=%02x/%02x graph=%02x pose=%02x occupied=%u xy=%u,%u vehicle=%u,%u HP=%u lives=%u\n",
            !lane,coop_context.players[0].character,seat,tick,action,b[3],graph,b[0x17],(g_ram[0xcd8]&64)!=0,
            coop_word(b+5),coop_word(b+8),coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),b[0x27]&127,g_ram[0x1fb3]);
        last_action=action;last_graph=graph;
      }
      alive=b[0x27]&127;
      if(action!=0x2c && !(g_ram[0xcd8]&64) && alive) {released=tick+1;break;}
      if(!alive || g_ram[0x1fb3]!=lives)break;
    }
    printf("native Chaser Up+Jump comparison: stock=%u roster=%u seat=%u released=%u HP=%u/%u lives=%u/%u\n",
        !lane,coop_context.players[0].character,seat,released,alive,before,g_ram[0x1fb3],lives);
    if(!lane) {
      reference=released;
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(mounted,n),
          "native Chaser stock comparison returns to exact co-op state");
    } else {
      cooperative=released;
      check(reference && reference==cooperative,"co-op Chaser Up+Jump retains the original game's actual exit timing");
      const X2CoopPlayer *p=&coop_context.players[seat];
      check((p->body[0x27]&127)==5 && (p->energy[1]&63)==7 && g_ram[0x1fb3]==lives &&
          p->status==X2_COOP_ALIVE && coop_context.players[seat^1].status==X2_COOP_ALIVE,
          "actual Chaser exit retains injured private HP, energy, lives and both living actors");
      const uint8_t *other=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;
      unsigned ox=coop_word(other+5);
      for(unsigned i=0;i<8;++i)frame(SNES_PAD_RIGHT<<((seat^1)*12));
      other=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;
      check(coop_word(other+5)>ox,"other-seat native controls remain active after the pilot exits");
      coop_combat_replay("native Chaser exit decision and current ownership survive actual rollback");
    }
  }
  check(RtlLoadSnapshotFromMemory(mounted,n),"native Chaser exit observation restores the boarded prerequisite");
}
#include "mmx_coop_rejoin_owner_test.inc"
static void coop_chaser_check(void) {
  memset(chaser_graph_samples,0,sizeof(chaser_graph_samples));memset(chaser_graph_poses,0,sizeof(chaser_graph_poses));
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*ready=malloc(cap),*mounted=malloc(cap);
  check(saved && ready && mounted,"native Ride Chaser comparison allocates");
  memset(armor_art_samples,0,sizeof(armor_art_samples));armor_art_dx=armor_art_dy=0;
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"native Ride Chaser comparison saves");
  if(getenv("MMX2_CHASER_CONTROLS")) {
    /* The Chaser reads the stage's original $7F:8223/$7F:8323 resource
     * bindings. Its controls/art need the native bike stage initialization,
     * rather than the junkyard's unrelated object-cache entries. */
    memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
    g_ram[0x1fad]=7;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=1;
    check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"Chaser uses the original stage/checkpoint prerequisite");
    g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
    unsigned elapsed=0;
    for(;elapsed<3000;++elapsed) {frame(0);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
    check(elapsed<3000 && g_ram[0x1fad]==7 && g_ram[0x1fb4]==1,"native Chaser stage initialization completes");
    for(unsigned i=0;i<120;++i)frame(0);
    for(unsigned i=0;i<120 && coop_context.players[1].status!=X2_COOP_ALIVE;++i) {
      g_ram[X2_COOP_BODY+0x27]=(uint8_t)(128|g_ram[0x1fd1]);frame(SNES_PAD_RIGHT);
    }
    check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
        "both roster seats naturally enroll before Chaser qualification");
  }
  if(getenv("MMX2_CHASER_CONTROLS")) {
    /* Reach an authored stage7 type1/$35 event. Do not seed
     * the reserved vehicle: its native event/resource acquisition is part
     * of the prerequisite. Protection and inputs do not set boarding. */
    /* Original stage7 checkpoint1 is the lower first-bike area:
     * $06:A4C5 + $513 starts576/5360, camera512/5360 with Y max5404.
     * Checkpoint0's maximum4892 excludes this event, even after teleporting.
     * Use its supported native loader, then approach by actual inputs. */
    unsigned approach=0;
    for(;approach<180 && !g_ram[0xcc8];++approach) {
      for(unsigned player=0;player<2;++player) {
        uint8_t *body=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
        body[0x27]=(uint8_t)(128|g_ram[0x1fd1]);body[0x28]=128;
      }
      frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
    }
    printf("authored chaser approach: roster=%u ticks=%u body=%u,%u vehicle=%u kind=%u xy=%u,%u camera=%u,%u\n",
        coop_context.players[0].character,approach,coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),
        g_ram[0xcc8],g_ram[0xcd2],coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
    if(approach==180 && getenv("MMX2_CHASER_STOCK_PICTURE"))coop_vehicle_picture(getenv("MMX2_CHASER_STOCK_PICTURE"));
    check(approach<180 && g_ram[0xcd2]==1,"the authored native stage event creates the Ride Chaser");
    for(unsigned i=0;i<60;++i)frame(0);
  } else {
    /* The original scheduler $00:CF4F dispatches kind1 to $02:A000.
     * Seed only the reserved descriptor/type/position; original initialization,
     * gravity, overlap admission and pilot writes must produce the result. */
    check(!g_ram[0xcc8],"Ride Chaser starts with an empty reserved slot");
    unsigned chaser_x=coop_word(g_ram+X2_COOP_BODY+5),chaser_y=coop_word(g_ram+X2_COOP_BODY+8)-32;
    /* Keep both bodies outside native overlap while preparing the empty bike;
     * Zero's taller original box can otherwise board it during initialization. */
    for(unsigned player=0;player<2;++player) {
      uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
      coop_place(b,chaser_x-80-player*32,coop_word(b+8));
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
    }
    memset(g_ram+0xcc8,0,0x50);g_ram[0xcc8]=1;g_ram[0xcd2]=1;
    /* Original spawner $03:F5E8 copies its direction subtype to $0CFB.
     * A right-facing Chaser auto-drives right; Left brakes rather than turns. */
    g_ram[0xcfb]=64;
    coop_place(g_ram+0xcc8,chaser_x,chaser_y);
    for(unsigned i=0;i<60;++i)frame(0);
  }
  printf("native chaser prerequisite: roster=%u state=%u/%u/%u kind=%u xy=%u,%u flags=%02x\n",
      coop_context.players[0].character,g_ram[0xcc8],g_ram[0xcc9],g_ram[0xcca],g_ram[0xcd2],
      coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),g_ram[0xcd8]);
  check(g_ram[0xcc8] && g_ram[0xcc9]==2 && g_ram[0xcd2]==1 && !(g_ram[0xcd8]&64),
      "original Ride Chaser initializes with an empty saddle");
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn>0,"native empty Ride Chaser saves");
  for(unsigned seat=0;seat<2;++seat) {
    if(getenv("MMX2_CHASER_REJOIN_PROBE") && seat!=1)continue;
    check(RtlLoadSnapshotFromMemory(ready,rn),"native Ride Chaser seat case restores");
    unsigned x=coop_word(g_ram+0xccd),y=coop_word(g_ram+0xcd0);
    for(unsigned player=0;player<2;++player) {
      uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
      coop_place(b,x+(player==seat?0:-80),y-(player==seat?90:13));
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
    }
    unsigned elapsed=0;
    for(;elapsed<120;++elapsed) {
      frame(0);
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(b[2]==0x2c && (g_ram[0xcd8]&64))break;
    }
    const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    printf("native chaser boarding: roster=%u seat=%u elapsed=%u action=%02x/%02x occupied=%u anchor=%u body=%u,%u vehicle=%u,%u\n",
        coop_context.players[0].character,seat,elapsed,b[2],b[3],(g_ram[0xcd8]&64)!=0,coop_context.anchor,
        coop_word(b+5),coop_word(b+8),coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0));
    check(b[2]==0x2c && (g_ram[0xcd8]&64) && coop_context.anchor==seat,
        "either seat boards the native Ride Chaser and owns its pilot projection");
    if(getenv("MMX2_CHASER_CONTROLS")) {
      unsigned warmup=0;
      for(;warmup<80;++warmup) {
        frame(SNES_PAD_RIGHT<<(seat*12));
        if(g_ram[0xcca]==4 && (g_ram[0xce1]&4))break;
      }
      printf("native chaser drive prerequisite: roster=%u seat=%u warmup=%u mode=%u xy=%u,%u velocity=%04x ground=%02x\n",
          coop_context.players[0].character,seat,warmup,g_ram[0xcca],coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),
          coop_word(g_ram+0xce2),g_ram[0xce1]);
      check(warmup<80 && (g_ram[0xcd8]&64),"original directional input reaches native grounded Chaser driving");
      frame(0);
      /* Measure the native bike's contribution to the composed image. Hide
       * only its resource/palette OAM pieces, rerender without simulation,
       * then restore. Submitted sprites alone do not prove visibility. */
      size_t picture_bytes=g_ppu->renderPitch*224;uint8_t *picture=malloc(picture_bytes);
      check(picture!=NULL,"native bike visibility comparison allocates");memcpy(picture,g_ppu->renderBuffer,picture_bytes);
      uint16_t bike_oam[128];unsigned bike_pieces=0;
      int bike_x=(int)coop_word(g_ram+0xccd)-(int)coop_word(g_ram+0x1e5d);
      int bike_y=(int)coop_word(g_ram+0xcd0)-(int)coop_word(g_ram+0x1e60);
      for(unsigned slot=0;slot<128;++slot) {
        unsigned xy=g_ppu->oam[slot*2],attr=g_ppu->oam[slot*2+1];bike_oam[slot]=(uint16_t)xy;
        int sx=(int)((xy&255)|(((g_ppu->highOam[slot/4]>>((slot&3)*2))&1)<<8));if(sx>=256)sx-=512;
        if(((attr>>8)&63)==(g_ram[0xcd9]&63) && (attr&255)>=g_ram[0xce0] &&
            (attr&255)<=g_ram[0xce0]+0x43 && abs(sx-bike_x)<64 && abs((int)(xy>>8)-bike_y)<40) {
          ++bike_pieces;g_ppu->oam[slot*2]=(uint16_t)((xy&255)|0xe000);
        }
      }
      X2DrawPpuFrame();unsigned bike_pixels=0;
      for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256+g_ppu->extraLeftRight*2;++x)
        bike_pixels+=memcmp(picture+y*g_ppu->renderPitch+x*4,g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4,3)!=0;
      for(unsigned slot=0;slot<128;++slot)g_ppu->oam[slot*2]=bike_oam[slot];
      X2DrawPpuFrame();free(picture);
      printf("native Chaser composed visibility: roster=%u seat=%u pieces=%u changed_pixels=%u\n",
          coop_context.players[0].character,seat,bike_pieces,bike_pixels);
      check(bike_pieces>=8 && bike_pixels>=128,"authored native Ride Chaser is visible in the composed co-op image");
      if(getenv("MMX2_COOP_SCREENSHOT")) {
        char path[1024];const char *capture=getenv("MMX2_COOP_SCREENSHOT");
        check(snprintf(path,sizeof(path),"%s.chaser-%u-%u.sav",capture,coop_context.players[0].character,seat)<(int)sizeof(path),"Chaser snapshot path fits");
        check(RtlSaveSnapshot(path),"current grounded Chaser prerequisite exports");
        check(snprintf(path,sizeof(path),"%s.chaser-%u-%u.ppm",capture,coop_context.players[0].character,seat)<(int)sizeof(path),"Chaser picture path fits");
        coop_vehicle_picture(path);
      }
      size_t mn=RtlSaveSnapshotToMemory(mounted,cap);check(mn>0,"native Chaser driving state saves");
      if(getenv("MMX2_ARMOR_VISUAL_PROBE")) {
        printf("Native earned armor visibility failure mask: %02x\n",coop_armor_visual_missing);
        check(!coop_armor_visual_missing,"earned native X armor remains drawn after return and either personal menu in both rosters");
      }
      if(getenv("MMX2_DASH_ART_PROBE")) {
        printf("Native dash flame failure mask: %02x\n",coop_dash_missing);
        check(!coop_dash_missing,"either actual co-op dash creates its native visible flame at its creator in both rosters");
      }
      if(getenv("MMX2_CHASER_REJOIN_PROBE")) {coop_chaser_rejoin_check(seat,mounted,mn);continue;}
      if(getenv("MMX2_CHASER_TETHER_PROBE")) {coop_chaser_tether_check(seat,mounted,mn);continue;}
      if(getenv("MMX2_CHASER_HAZARD_PROBE")) {coop_chaser_hazard_check(seat,mounted,mn);continue;}
      if(getenv("MMX2_CHASER_EXIT_PROBE")) {coop_chaser_exit_check(seat,mounted,mn);continue;}
      printf("native Chaser sprite: roster=%u seat=%u visible=%02x attr=%02x group=%02x pose=%02x tile=%02x resource=%02x/%02x\n",
          coop_context.players[0].character,seat,g_ram[0xcd6],g_ram[0xcd9],g_ram[0xcde],g_ram[0xcdf],g_ram[0xce0],g_ram[0x18223],g_ram[0x18323]);
      if(!coop_context.players[0].character && !seat && getenv("MMX2_CHASER_STOCK_PICTURE")) {
        check(X2CoopRuntimeDetach(),"Chaser presentation reference detaches without advancing its native state");
        for(unsigned reference=0;reference<8;++reference)frame(SNES_PAD_RIGHT);
        X2DrawPpuFrame();coop_vehicle_picture(getenv("MMX2_CHASER_STOCK_PICTURE"));
        printf("stock Chaser sprite: visible=%02x attr=%02x group=%02x pose=%02x tile=%02x resource=%02x/%02x\n",
            g_ram[0xcd6],g_ram[0xcd9],g_ram[0xcde],g_ram[0xcdf],g_ram[0xce0],g_ram[0x18223],g_ram[0x18323]);
        check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(mounted,mn),
            "Chaser presentation comparison restores the exact co-op frame");
        X2DrawPpuFrame();
      }
      uint8_t neutral[12][0x50];int finish[8]={0},speed[8]={0};unsigned attack=0,foreign=0,submitted_fire=0,moving=0,first_x=0,first_y=0;
      for(unsigned lane=0;lane<(getenv("MMX2_CHASER_GRAPH_PROBE")?8u:6u);++lane) {
        check(RtlLoadSnapshotFromMemory(mounted,mn),"native Chaser control lane restores");
        for(unsigned tick=0;tick<(lane>=6?80u:12u);++tick) {
          unsigned pad=lane==0?0:lane==1?SNES_PAD_LEFT|SNES_PAD_A|SNES_PAD_Y:
              lane==3 || lane>=6?SNES_PAD_LEFT:SNES_PAD_RIGHT;
          if(lane==6 && !tick)pad|=SNES_PAD_B;
          if(lane==7 && !tick)pad|=SNES_PAD_Y;
          if(lane==4 && tick<8)pad|=SNES_PAD_A;
          if(lane==5 && tick<3)pad|=SNES_PAD_Y;
          frame(pad<<((lane==1?(seat^1):seat)*12));
          coop_vehicle_art_sample(seat,lane,tick);
          if(!lane)memcpy(neutral[tick],g_ram+0xcc8,0x50);
          if(lane==1 && (memcmp(neutral[tick]+2,g_ram+0xcca,8) ||
              memcmp(neutral[tick]+0x1a,g_ram+0xce2,6) || memcmp(neutral[tick]+0x37,g_ram+0xcff,4)))
            check(false,"other-seat steering/dash/fire cannot change the native Chaser's motion or actions");
          int velocity=abs((int16_t)coop_word(g_ram+0xce2));if(velocity>speed[lane])speed[lane]=velocity;
          for(unsigned player=0;player<2;++player)for(unsigned slot=0;slot<9;++slot) {
            const uint8_t *shot=player==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:coop_context.players[player].shots+slot*64;
            if(!shot[0] || shot[10]!=0x24 || !coop_word(shot+0x20))continue;
            if(player!=seat)++foreign;
            else if(lane==5) {
              if(!attack) {first_x=coop_word(shot+5);first_y=coop_word(shot+8);}
              moving|=coop_word(shot+5)!=first_x || coop_word(shot+8)!=first_y;++attack;
            }
          }
          if(lane==5)for(size_t i=0;i<g_ppu->extraObjectCount;++i) {
            const PpuExtraObject *o=&g_ppu->extraObjects[i];
            if(X2CoopRuntimePrivateObjectOwner(o)!=(int)seat)continue;
            for(unsigned y=0;y<o->height;++y)for(unsigned x=0;x<o->width;++x)submitted_fire+=(o->pixels[y*o->stride+x]&32768)!=0;
          }
        }
        finish[lane]=(int)coop_word(g_ram+0xccd);
        printf("native chaser control: roster=%u seat=%u lane=%u end=%d max_speed=%d attack=%u foreign=%u submitted_fire=%u moving=%u\n",
            coop_context.players[0].character,seat,lane,finish[lane],speed[lane],attack,foreign,submitted_fire,moving);
        if(lane==5)coop_combat_replay("native Chaser firing and actual pilot controls survive rollback");
      }
      if(getenv("MMX2_CHASER_GRAPH_PROBE") && coop_context.players[seat].character==X2_COOP_ZERO) {
        for(unsigned graph=0;graph<5;++graph)printf("native Zero Chaser graph: seat=%u seq=%02x samples=%u poses=%02x\n",
            seat,graph+0x7c,chaser_graph_samples[seat][graph],chaser_graph_poses[seat][graph]);
        check(chaser_graph_samples[seat][2] && (chaser_graph_poses[seat][3]&7)==7 &&
            (chaser_graph_poses[seat][4]&0x19)==0x19,"original Zero pilot presents all native ground/jump/fire poses");
        coop_combat_replay("native Chaser graph result retains actual rollback");
      }
      check(abs(finish[2]-finish[0])<=1 && finish[3]<finish[2]-2,"only the actual rider brakes the original auto-driving Chaser");
      check(speed[4]>speed[2] && attack && moving && submitted_fire && !foreign,
          "pilot Dash boosts native speed and Fire produces its own moving native attack with submitted sprite pixels");
    }
  }
  if(getenv("MMX2_VEHICLE_ART_CHECK")) {
    printf("native chaser pilot art: roster=%u native_samples=%u Zero_samples=%u max_error=%u,%u\n",
        coop_context.players[0].character,armor_art_samples[0],armor_art_samples[1],armor_art_dx,armor_art_dy);
    check(armor_art_samples[0]>=72 && armor_art_samples[1]>=72 && armor_art_dx<=2 && armor_art_dy<=2,
        "original Zero Chaser rider pixels/facing align with the native pilot across steering/dash/fire");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native Ride Chaser comparison restores its scene");free(saved);free(ready);free(mounted);
}
static void coop_armor_hold_outside(void) {
  for(unsigned player=0;player<2;++player)if(coop_context.players[player].status==X2_COOP_ALIVE) {
    uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
    coop_place(b,coop_word(g_ram+0xccd)-96-player*32,coop_word(g_ram+0xcd0)-100);
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
  }
}
static void coop_vehicle_energy(unsigned player,unsigned amount) {
  uint8_t *energy=player==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[player].energy;
  for(unsigned slot=0;slot<9;++slot) {
    energy[slot*2]=(uint8_t)(amount+slot+32);
    energy[slot*2+1]=(uint8_t)((player==coop_context.current?0xc0:0)|(amount+slot));
  }
}
static void coop_armor_damage_probe(unsigned seat) {
  /* Injury and positions prepare a real hostile contact. Native $03:899A
   * counts the complete decreasing blink delays before destruction;120
   * updates observe damage only. Never supply hit/eject/destruction results. */
  unsigned expected_other=coop_context.players[seat^1].status;
  unsigned enemy=0,approach=0;
  for(;approach<180 && !enemy;++approach) {
    for(unsigned d=0xd18;d<0x10d8;d+=64)
      if(g_ram[d] && (g_ram[d+0x27]&127) && g_ram[d+0x26] && !(g_ram[d+0x26]&128)) {enemy=d;break;}
    if(enemy)break;
    uint8_t *other=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;
    coop_place(other,coop_word(g_ram+0xccd)-64,coop_word(g_ram+0xcd0)+27);other[0x28]=128;
    frame(SNES_PAD_RIGHT<<(seat*12));
  }
  check(enemy!=0,"Rabbit damage comparison has a real initialized hostile NPC");
  unsigned ex=coop_word(g_ram+enemy+5),ey=coop_word(g_ram+enemy+8),lives=g_ram[0x1fb3];
  printf("native armor damage prerequisite: roster=%u seat=%u approach=%u enemy=%04x class=%02x HP=%u damage=%u xy=%u,%u\n",
      coop_context.players[0].character,seat,approach,enemy,g_ram[enemy+10],g_ram[enemy+0x27]&127,g_ram[enemy+0x26],ex,ey);
  coop_place(g_ram+0xcc8,ex,ey);g_ram[0xcef]=1;
  for(unsigned player=0;player<2;++player) {
    uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
    uint8_t *energy=player==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[player].energy;
    if(coop_context.players[player].status!=X2_COOP_ALIVE)continue;
    coop_place(b,ex-(player==seat?0:96),ey-(player==seat?0:13));
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
    b[0x27]=(uint8_t)(128|(player==seat?5:9));b[0x28]=player==seat?0:128;
    energy[1]=(uint8_t)((player==coop_context.current?0xc0:0)|(player==seat?7:10));
  }
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);
  check(ready!=NULL,"native armor destruction comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(ready,cap);check(n>0,"native injured armor/contact prerequisite saves");
  uint16_t history[1024][16]={{0}};uint8_t sampled[1024]={0};
  unsigned damage[2]={0},eject[2]={0},retire[2]={0};
  for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,n),"native armor destruction restores its exact living prerequisite");
    if(!lane)check(X2CoopRuntimeDetach(),"armor destruction reference uses detached original X");
    coop_item_probe_slot=0xcc8;unsigned base=coop_world_updates,last=~0u;bool replayed=false;
    for(unsigned tick=0;tick<900;++tick) {
      uint8_t *b=!lane || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      /* Once native contact has depleted armor HP, protection isolates the
       * eject/resource contract from unrelated later ordinary enemy hits. */
      if(damage[lane])b[0x28]=128;
      if(lane) {
        uint8_t *other=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;
        other[0x28]=128;
      }
      frame(0);b=!lane || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      const uint8_t *energy=!lane || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      unsigned steps=coop_world_updates-base;
      uint16_t sample[]={coop_word(g_ram+0xcc8),coop_word(g_ram+0xcca),coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),
          g_ram[0xcef]&127,g_ram[0xcd8],g_ram[0xd06],g_ram[0xcfa]|(unsigned)g_ram[0xd0f]<<8,
          coop_word(b+2),b[0xa3],b[0x27]&127,coop_word(b+5),coop_word(b+8),g_ram[0x1fb3],energy[1]&63,b[0x6e]};
      check(steps<1024,"native armor destruction samples remain bounded");
      if(!lane) {memcpy(history[steps],sample,sizeof(sample));sampled[steps]=1;}
      else if(!sampled[steps] || memcmp(history[steps],sample,sizeof(sample))) {
        printf("native armor destruction mismatch: roster=%u seat=%u world=%u sampled=%u\n",coop_context.players[0].character,seat,steps,sampled[steps]);
        for(unsigned field=0;field<16;++field)if(history[steps][field]!=sample[field])
          printf("armor field%u original=%04x coop=%04x\n",field,history[steps][field],sample[field]);
        check(false,"co-op retains every sampled native armor destruction/ejection result");
      }
      if(!damage[lane] && !sample[4])damage[lane]=steps;
      if(!eject[lane] && !(sample[5]&64) && b[2]!=0x2c)eject[lane]=steps;
      if(!retire[lane] && !g_ram[0xcc8])retire[lane]=steps;
      unsigned key=sample[4]|(unsigned)sample[5]<<8|(unsigned)b[2]<<16|(unsigned)g_ram[0xcc8]<<24;
      if(key!=last) {
        printf("native armor destruction: stock=%u roster=%u seat=%u world=%u vehicle=%u/%u/%u HP=%u occupied=%u action=%02x/%02x lock=%02x pilot_HP=%u energy=%u lives=%u xy=%u,%u\n",
            !lane,coop_context.players[0].character,seat,steps,g_ram[0xcc8],g_ram[0xcc9],g_ram[0xcca],sample[4],
            (sample[5]&64)!=0,b[2],b[3],b[0xa3],sample[10],sample[14],sample[13],sample[11],sample[12]);last=key;
      }
      if(lane && damage[lane] && !replayed) {
        coop_combat_replay("active native armor destruction countdown and pilot survive actual rollback");
        base=coop_world_updates-steps;replayed=true;
      }
      if(retire[lane] && steps>=retire[lane]+12)break;
    }
    coop_item_probe_slot=0;
    printf("native armor destruction result: stock=%u roster=%u seat=%u damage=%u eject=%u retire=%u lives=%u/%u\n",
        !lane,coop_context.players[0].character,seat,damage[lane],eject[lane],retire[lane],g_ram[0x1fb3],lives);
    check(damage[lane] && eject[lane] && retire[lane],"native hostile damage completes original armor destruction and pilot ejection");
    check(g_ram[0x1fb3]==lives,"native Rabbit destruction preserves team lives");
    if(!lane)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"armor destruction restores co-op attachment");
    else {
      check(coop_context.players[seat].status==X2_COOP_ALIVE && coop_context.players[seat^1].status==expected_other,
          "armor destruction retains the living pilot and the counterpart's original membership");
      for(unsigned player=0;player<2;++player) {
        const uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
        const uint8_t *energy=player==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[player].energy;
        check((b[0x27]&127)==(player==seat?5u:9u) && (energy[1]&63)==(player==seat?7u:10u),
            "completed native armor destruction retains each actor's distinct HP and weapon energy");
        if(coop_context.players[player].status!=X2_COOP_ALIVE)continue;
        unsigned before=coop_word(b+5);
        for(unsigned update=0;update<8;++update)frame(SNES_PAD_LEFT<<(player*12));
        b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
        check(coop_word(b+5)<before,"each actor regains actual independent movement after native armor destruction");
      }
      coop_combat_replay("native completed armor destruction and restored personal inventory survive rollback");
    }
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"armor destruction returns to its original mounted prerequisite");free(ready);
}
static void coop_armor_pit_probe(unsigned seat) {
  unsigned bottom=coop_word(g_ram+0x1e6c)+256,drop=616,x=1392,other=seat^1;
  bool solo=coop_context.players[other].status!=X2_COOP_ALIVE;
  uint8_t *partner=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;
  check(g_ram[0x1fad]==8 && !X2CoopHasFloorBelow(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1392,616) &&
      X2CoopHasFloorBelow(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1439,616),
      "mounted fatality reuses the actual empty arm-room gap and its independently supported ledge");
  printf("native mounted pit prerequisite: roster=%u seat=%u bottom=%u drop=%u clear_x=%u\n",
      coop_context.players[0].character,seat,bottom,drop,x);
  if(coop_context.players[other].status==X2_COOP_ALIVE) {
    coop_place(partner,1439,687);memcpy(partner+0x22,partner+5,2);memcpy(partner+0x24,partner+8,2);
    memset(partner+0x1a,0,4);partner[4]=partner[7]=0;partner[0x28]=128;
  }
  for(unsigned player=0;player<2;++player) {
    if(coop_context.players[player].status==X2_COOP_FALLEN)continue;
    uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
    b[0x27]=(uint8_t)(128|(player==seat?5:9));
    coop_vehicle_energy(player,player==seat?7:10);
  }
  coop_place(g_ram+0xcc8,x,drop);
  uint8_t *pilot=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
  coop_place(pilot,x,drop);memcpy(pilot+0x22,pilot+5,2);memcpy(pilot+0x24,pilot+8,2);
  memset(pilot+0x1a,0,4);pilot[4]=pilot[7]=0;pilot[0x27]=133;pilot[0x28]=0;
  int cx=(int)x-128;if(cx<(int)coop_word(g_ram+0x1e66))cx=(int)coop_word(g_ram+0x1e66);
  if(cx>(int)coop_word(g_ram+0x1e68))cx=(int)coop_word(g_ram+0x1e68);
  coop_place(g_ram+0x1e58,(unsigned)cx,bottom-256);
  memcpy(g_ram+0x1e7a,g_ram+0x1e5d,2);memcpy(g_ram+0x1e7c,g_ram+0x1e60,2);
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);
  check(ready!=NULL,"mounted fatality comparison allocates");size_t n=RtlSaveSnapshotToMemory(ready,cap);
  check(n>0,"mounted native fall prerequisite saves");
  X2CoopContextCapture(&coop_context,g_ram);
  uint8_t initial_energy[2][X2_COOP_ENERGY_BYTES];
  for(unsigned player=0;player<2;++player)memcpy(initial_energy[player],coop_context.players[player].energy,sizeof(initial_energy[player]));
  unsigned fatal[2]={0},height[2]={0},lives=g_ram[0x1fb3],native_energy=0;

  for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,n),"mounted native fall restores its actual pilot and chassis");
    if(!lane)check(X2CoopRuntimeDetach(),"mounted fatality reference uses original X");
    coop_item_probe_slot=0xcc8;unsigned base=coop_world_updates;
    for(unsigned tick=0;tick<180;++tick) {
      frame(0);const uint8_t *b=!lane || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(!(b[0x27]&127) || b[2]==0x0c) {fatal[lane]=coop_world_updates-base;height[lane]=coop_word(b+8);break;}
    }
    coop_item_probe_slot=0;
    const uint8_t *b=!lane || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    printf("native mounted fatality: stock=%u roster=%u seat=%u world=%u Y=%u HP=%u action=%02x/%02x vehicle=%u/%u/%u occupied=%u status=%u/%u lives=%u/%u\n",
        !lane,coop_context.players[0].character,seat,fatal[lane],height[lane],b[0x27]&127,b[2],b[3],
        g_ram[0xcc8],g_ram[0xcc9],g_ram[0xcca],(g_ram[0xcd8]&64)!=0,coop_context.players[0].status,coop_context.players[1].status,g_ram[0x1fb3],lives);
    check(fatal[lane]!=0,"actual mounted fall reaches the original native fatal boundary");
    if(solo || lane)check(lane==0 || (fatal[0]==fatal[1] && height[0]==height[1]),
        "both native pilots retain the original mounted fatal update and height");
    if(solo) {
      if(lane)coop_combat_replay("last mounted pilot death and native team retry survive actual rollback");
      unsigned elapsed=0;bool pending_replayed=false;
      for(;elapsed<1800;++elapsed) {
        frame(0);
        if(lane && !pending_replayed && g_ram[0x1fb3]+1==lives &&
            coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ABSENT) {
          coop_combat_replay("pending automatic retry enrollment retains private inventory through actual rollback");pending_replayed=true;
        }
        bool alive=lane?coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE:
            (g_ram[X2_COOP_BODY+0x27]&127)==g_ram[0x1fd1];
        if(g_ram[0x1fb3]+1==lives && g_ram[0xd1]==4 && g_ram[0xd2]==4 && alive)break;
      }
      printf("native last mounted retry: stock=%u roster=%u seat=%u elapsed=%u lives=%u/%u energy=%u/%u status=%u/%u mode=%u/%u\n",
          !lane,coop_context.players[0].character,seat,elapsed,g_ram[0x1fb3],lives,g_ram[X2_COOP_ENERGY+1]&63,
          coop_context.players[1].energy[1]&63,coop_context.players[0].status,coop_context.players[1].status,g_ram[0xd1],g_ram[0xd2]);
      check(elapsed<1800 && g_ram[0x1fb3]+1==lives,"last native mounted death spends one life and completes its actual checkpoint retry");
      if(!lane) {
        native_energy=g_ram[X2_COOP_ENERGY+1]&63;
        for(unsigned i=0;i<X2_COOP_ENERGY_BYTES;++i)
          check((g_ram[X2_COOP_ENERGY+i]&((i&1)?63:255))==initial_energy[seat][i],
              "original X2 retry retains all nine distinct native charge amounts and fractions");
      }
      else {
        X2CoopContextCapture(&coop_context,g_ram);
        check(pending_replayed && (coop_context.players[seat].energy[1]&63)==native_energy,
            "last mounted pilot's retry inventory matches original single-player through pending enrollment");
        for(unsigned player=0;player<2;++player)
          check(!memcmp(coop_context.players[player].energy,initial_energy[player],sizeof(initial_energy[player])),
              "native checkpoint retry retains both independent nine-meter inventories");
      }
    }
    if(!lane) {check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"mounted fall reference restores co-op attachment");continue;}
    if(solo)continue;
    check(fatal[0]==fatal[1] && height[0]==height[1],"both native pilots retain the original mounted fatal update and height");
    coop_combat_replay("actual mounted fatality and survivor ownership survive rollback");
    const uint8_t *survivor=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;
    unsigned start=coop_word(survivor+5);
    for(unsigned tick=0;tick<100;++tick) {
      uint8_t *live=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;live[0x28]=128;
      frame((SNES_PAD_SELECT<<(seat*12))|(tick<8?SNES_PAD_RIGHT<<(other*12):0));
    }
    survivor=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;
    printf("native mounted survivor: roster=%u victim=%u status=%u/%u anchor=%u action=%02x/%02x xy=%u,%u start=%u vehicle=%u occupied=%u lives=%u/%u\n",
        coop_context.players[0].character,seat,coop_context.players[0].status,coop_context.players[1].status,coop_context.anchor,
        survivor[2],survivor[3],coop_word(survivor+5),coop_word(survivor+8),start,g_ram[0xcc8],(g_ram[0xcd8]&64)!=0,g_ram[0x1fb3],lives);
    check(coop_context.players[seat].status==X2_COOP_FALLEN && coop_context.players[other].status==X2_COOP_ALIVE &&
        coop_context.anchor==other && coop_word(survivor+5)>start && survivor[2]!=0x2c && g_ram[0x1fb3]==lives,
        "native mounted death leaves the other seat controlling its own body without revival or a life charge");
    X2CoopContextCapture(&coop_context,g_ram);
    check((survivor[0x27]&127)==9 && (coop_context.players[seat].energy[1]&63)==7 &&
        (coop_context.players[other].energy[1]&63)==10,
        "actual mounted pilot death retains both private energy values and the survivor's injured HP");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"mounted fatality comparison restores its living source");free(ready);
}
static void coop_authored_armor_prerequisite(void) {
  /* Read the native column index ($00:DCE9), not an invented stage list.
   * Locate one original class2F/subtype1 empty-Rabbit event. The supported
   * stage loader acquires resources; the original streamer allocates the NPC
   * and $03:97DE constructs the reserved vehicle. Never seed either object. */
  unsigned source=0,event_x=0,event_y=0;
  const uint8_t *rom=g_snes->cart->rom;
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),
      "authored Rabbit uses the original stage/checkpoint loader");
  {
    memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
    g_ram[0x1fad]=6;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
    g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
    unsigned elapsed=0;
    for(;elapsed<3000;++elapsed) {frame(0);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
    check(elapsed<3000,"authored Rabbit native stage initialization completes");
    for(unsigned col=0;col<256 && !source;++col) {
      unsigned begin=coop_word(g_ram+0xf800+col*2),end=coop_word(g_ram+0xf802+col*2);
      if(begin<0xfa00 || end<begin || end>0xffff || (end-begin)%5)continue;
      for(unsigned entry=begin;entry+5<=end;entry+=5) {
        unsigned ptr=coop_word(g_ram+entry+3);
        if(ptr<0x8000)continue;
        size_t off=0x29u*0x8000u+(ptr&0x7fff);
        if(off+7>g_snes->cart->romImageSize)continue;
        const uint8_t *record=rom+off;
        if((record[0]&15)!=3 || record[3]!=0x2f || record[4]!=1)continue;
        check(!g_ram[entry],"authored empty Rabbit event has not already been allocated");
        source=ptr;event_x=coop_word(record+5)&0x1fff;event_y=coop_word(record+1);break;
      }
    }
  }
  check(source==0xe975 && event_x==1088 && event_y==872,
      "native stage6 content index contains the original authored empty Rabbit");
  for(unsigned i=0;i<120;++i)frame(0);
  for(unsigned i=0;i<120 && coop_context.players[1].status!=X2_COOP_ALIVE;++i) {
    g_ram[X2_COOP_BODY+0x27]=(uint8_t)(128|g_ram[0x1fd1]);frame(SNES_PAD_RIGHT);
  }
  check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "both roster seats naturally enroll before authored Rabbit admission");
  check(!g_ram[0xcc8],"authored Rabbit prerequisite has no seeded reserved vehicle");
  for(unsigned player=0;player<2;++player) {
    uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
    coop_place(b,event_x-100-player*32,event_y-100);
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
  }
  unsigned cx=event_x-240,cy=event_y-250;
  g_ram[0x1e5d]=(uint8_t)cx;g_ram[0x1e5e]=(uint8_t)(cx>>8);
  g_ram[0x1e60]=(uint8_t)cy;g_ram[0x1e61]=(uint8_t)(cy>>8);
  g_ram[0x1e7a]=(uint8_t)cx;g_ram[0x1e7b]=(uint8_t)(cx>>8);
  g_ram[0x1e7c]=(uint8_t)(cy-1);g_ram[0x1e7d]=(uint8_t)((cy-1)>>8);
  coop_combat_replay("original authored Rabbit allocation and construction survive actual rollback");
  unsigned elapsed=0;
  for(;elapsed<120 && !g_ram[0xcc8];++elapsed)frame(0);
  printf("authored Rabbit spawn: roster=%u stage=%u source=29:%04x event=%u,%u ticks=%u vehicle=%u/%u/%u kind=%u xy=%u,%u camera=%u,%u bounds=%u..%u/%u..%u\n",
      coop_context.players[0].character,g_ram[0x1fad],source,event_x,event_y,elapsed,
      g_ram[0xcc8],g_ram[0xcc9],g_ram[0xcca],g_ram[0xcd2],coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),
      coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c));
  check(g_ram[0xcc8] && g_ram[0xcd2]==0 && coop_word(g_ram+0xccd)==event_x+32 && coop_word(g_ram+0xcd0)==event_y-16,
      "the original authored event constructs the empty native Rabbit");
  /* Holding prerequisite bodies outside overlap prevents their terrain
   * resolution from boarding during the empty-vehicle settling wait. Only
   * positions/protection are supplied; never the vehicle, pilot or result. */
  for(unsigned i=0;i<60;++i) {
    coop_armor_hold_outside();
    frame(0);
  }
}
static void coop_rabbit_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*ready=malloc(cap),*mounted=malloc(cap),*opposite=malloc(cap);
  check(saved && ready && mounted && opposite,"native Ride Armor comparison allocates");
  memset(armor_art_samples,0,sizeof(armor_art_samples));armor_art_dx=armor_art_dy=0;
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"native Ride Armor comparison saves");
  if(getenv("MMX2_AUTHORED_ARMOR_CHECK"))coop_authored_armor_prerequisite();
  else {
  /* Native Rabbit component prerequisite in the existing real stage. Its
   * original initializer, gravity, collision, boarding and input must run.
   * This does not qualify authored placement or the route to the vehicle. */
  check(!g_ram[0xcc8],"Ride Armor prerequisite starts with an empty reserved slot");
  memset(g_ram+0xcc8,0,0x50);g_ram[0xcc8]=1;
  if(getenv("MMX2_ARMOR_PIT_PROBE"))coop_place(g_ram+0xcc8,1439,623);
  else coop_place(g_ram+0xcc8,coop_word(g_ram+X2_COOP_BODY+5)+112,coop_word(g_ram+X2_COOP_BODY+8)-64);
  for(unsigned i=0;i<60;++i) {
    if(getenv("MMX2_ARMOR_PIT_PROBE"))coop_armor_hold_outside();
    frame(0);
  }
  }
  printf("native armor prerequisite: roster=%u armor=%u/%u/%u kind=%u xy=%u,%u camera=%u,%u\n",
      coop_context.players[0].character,g_ram[0xcc8],g_ram[0xcc9],g_ram[0xcca],g_ram[0xcd2],
      coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
  check(g_ram[0xcc8] && g_ram[0xcc9]==2 && !(g_ram[0xcd8]&64),
      "native Rabbit initializes and settles with an empty cockpit");
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn>0,"native empty Ride Armor saves");
  bool hazard=getenv("MMX2_ARMOR_DAMAGE_PROBE") || getenv("MMX2_ARMOR_PIT_PROBE");
  for(unsigned vehicle_case=0;vehicle_case<(getenv("MMX2_ARMOR_PIT_PROBE")?6u:4u);++vehicle_case) {
    unsigned seat=hazard?(vehicle_case&1):vehicle_case==2?0:vehicle_case==3?1:vehicle_case;
    check(RtlLoadSnapshotFromMemory(ready,rn),"native Ride Armor seat case restores");
    if(hazard && vehicle_case>=2 && vehicle_case<4) {
      unsigned absent=seat^1;
      uint8_t *ab=absent==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[absent].body;
      ab[0x27]=137;coop_vehicle_energy(absent,10);
      for(unsigned i=0;i<90;++i) {coop_armor_hold_outside();frame(SNES_PAD_SELECT<<(absent*12));}
      for(unsigned i=0;i<40;++i) {coop_armor_hold_outside();frame(0);}
      check(coop_context.players[absent].status==X2_COOP_ABSENT && coop_context.anchor==seat && !(g_ram[0xcd8]&64),
          "either counterpart actually withdraws before sole-pilot native boarding");
    } else if(!hazard && vehicle_case==3) {
      g_ram[X2_COOP_BODY+0x27]=133;g_ram[X2_COOP_ENERGY+1]=0xc7;
      for(unsigned i=0;i<90;++i) {
        if(getenv("MMX2_AUTHORED_ARMOR_CHECK"))coop_armor_hold_outside();
        frame(SNES_PAD_SELECT);
      }
      if(getenv("MMX2_AUTHORED_ARMOR_CHECK")) {
        for(unsigned i=0;i<40;++i) {coop_armor_hold_outside();frame(0);}
        check(!(g_ram[0xcd8]&64),"authored Rabbit cockpit stays empty until P1's actual withdrawal completes");
      } else frame(0);
      check(coop_context.players[0].status==X2_COOP_ABSENT && coop_context.anchor==1,
          "P1 withdraws normally before P2 boards the native vehicle");
    }
    unsigned ax=coop_word(g_ram+0xccd),ay=coop_word(g_ram+0xcd0);
    for(unsigned player=0;player<2;++player) {
      uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
      if(hazard && coop_context.players[player].status!=X2_COOP_ALIVE)continue;
      bool boarding=player==seat || (!hazard && vehicle_case==2);
      coop_place(b,ax+(boarding?0:-80),ay-(boarding?90:13));
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
    }
    unsigned elapsed=0;
    for(;elapsed<120;++elapsed) {
      frame(0);
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(b[2]==0x2c && (g_ram[0xcd8]&64))break;
    }
    const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    printf("native armor boarding: seat=%u elapsed=%u pilot_action=%02x/%02x body=%u,%u hp=%u armor=%u/%u/%u flags=%02x/%02x xy=%u,%u anchor=%u\n",
        seat,elapsed,b[2],b[3],coop_word(b+5),coop_word(b+8),b[0x27]&127,g_ram[0xcc8],g_ram[0xcc9],g_ram[0xcca],
        g_ram[0xcd2],g_ram[0xcd3],coop_word(g_ram+0xccd),coop_word(g_ram+0xcd0),coop_context.anchor);
    check(b[2]==0x2c && (g_ram[0xcd8]&64),
        "either seat boards the native empty Ride Armor through native landing");
    for(unsigned i=0;i<30;++i)frame(0);
    if(getenv("MMX2_ARMOR_DAMAGE_PROBE")) {coop_armor_damage_probe(seat);continue;}
    if(getenv("MMX2_ARMOR_PIT_PROBE")) {
      if(vehicle_case>=4) {
        unsigned other=seat^1,lives=g_ram[0x1fb3];
        coop_vehicle_energy(other,10);
        coop_pit_position(other,1392,616);
        unsigned elapsed=0;
        for(;elapsed<180 && coop_context.players[other].status==X2_COOP_ALIVE;++elapsed) {
          uint8_t *pilot=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;pilot[0x28]=128;frame(0);
        }
        check(elapsed<180 && coop_context.players[other].status==X2_COOP_FALLEN &&
            coop_context.players[seat].status==X2_COOP_ALIVE && coop_context.anchor==seat && g_ram[0x1fb3]==lives,
            "actual counterpart pit death leaves the native pilot living without a life charge");
        for(unsigned i=0;i<100;++i)frame(0);
      }
      coop_armor_pit_probe(seat);continue;
    }
    coop_vehicle_art_sample(seat,0,0);
    if(coop_context.players[seat].character==X2_COOP_ZERO) {
      const uint8_t *zb=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      unsigned planes=0;for(size_t i=0;i<g_ppu->extraObjectCount;++i)planes+=g_ppu->extraObjects[i].oamSlot==127;
      printf("native armor Zero presentation: case=%u seat=%u sequence=%02x pose=%02x flags=%02x animation=%u planes=%u\n",
          vehicle_case,seat,zb[0x3c],zb[0x17],zb[0x11],coop_context.players[seat].zero_animation.valid,planes);
    }
    if(vehicle_case==3 && getenv("MMX2_COOP_SCREENSHOT")) {
      char path[1024];const char *capture=getenv("MMX2_COOP_SCREENSHOT");
      check(snprintf(path,sizeof(path),"%s.mounted-%u.sav",capture,coop_context.players[0].character)<(int)sizeof(path),"mounted state path fits");
      check(RtlSaveSnapshot(path),"current mounted prerequisite exports without changing native state");
      check(snprintf(path,sizeof(path),"%s.mounted-%u.ppm",capture,coop_context.players[0].character)<(int)sizeof(path),"mounted capture path fits");
      FILE *f=fopen(path,"wb");check(f!=NULL,"mounted capture opens");
      unsigned width=256+g_ppu->extraLeftRight*2;fprintf(f,"P6\n%u 224\n255\n",width);
      for(unsigned y=0;y<224;++y)for(unsigned x=0;x<width;++x) {
        const uint8_t *pixel=g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4;
        uint8_t rgb[3]={pixel[2],pixel[1],pixel[0]};fwrite(rgb,1,3,f);
      }
      fclose(f);
    }
    if(!hazard && vehicle_case==2)check(coop_context.anchor==0 && coop_context.players[1].body[2]!=0x2c,
        "simultaneous native boarding retains the original first-seat priority");
    if(getenv("MMX2_AUTHORED_ARMOR_CHECK")) {
      check(coop_context.anchor==seat,"the actual authored Rabbit pilot owns the native projection");
      unsigned x=coop_word(g_ram+0xccd);
      for(unsigned i=0;i<20;++i)frame(SNES_PAD_RIGHT<<((seat^1)*12));
      check(coop_word(g_ram+0xccd)==x,"other-seat input cannot drive the authored Rabbit");
      for(unsigned i=0;i<12;++i)frame(SNES_PAD_RIGHT<<(seat*12));
      printf("authored Rabbit pilot control: roster=%u case=%u seat=%u vehicle=%u..%u anchor=%u other_status=%u\n",
          coop_context.players[0].character,vehicle_case,seat,x,coop_word(g_ram+0xccd),coop_context.anchor,
          coop_context.players[seat^1].status);
      check(coop_word(g_ram+0xccd)>x+8 && coop_context.anchor==seat,
          "either authored Rabbit pilot drives through its own native input");
      coop_combat_replay("authored Rabbit pilot ownership and movement survive actual rollback");
      continue;
    }
    if(vehicle_case==3) {
      frame(SNES_PAD_SELECT);frame(0);
      for(unsigned i=0;i<60 && (coop_context.players[0].status==X2_COOP_ABSENT || coop_context.players[0].transport.phase);++i)frame(0);
      printf("native armor rejoin: roster=%u P1_status=%u anchor=%u pilot=%u,%u returned=%u,%u resources=%u/%u\n",
          coop_context.players[0].character,coop_context.players[0].status,coop_context.anchor,
          coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),
          coop_word(coop_context.players[0].body+5),coop_word(coop_context.players[0].body+8),
          coop_context.players[0].body[0x27]&127,coop_context.players[0].energy[1]&63);
      check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.anchor==1 &&
          (coop_context.players[0].body[0x27]&127)==5 && (coop_context.players[0].energy[1]&63)==7,
          "P1 safely rejoins without taking P2's vehicle ownership or losing private resources");
    }
    unsigned initial=coop_word(g_ram+0xccd);
    for(unsigned i=0;i<20;++i)frame(SNES_PAD_RIGHT<<((seat^1)*12));
    printf("native armor input isolation: case=%u pilot=%u start=%u end=%u anchor=%u\n",
        vehicle_case,seat,initial,coop_word(g_ram+0xccd),coop_context.anchor);
    check(coop_word(g_ram+0xccd)==initial,"non-pilot input cannot move an occupied native Ride Armor");
    unsigned camera_start=coop_word(g_ram+0x1e5d);
    unsigned other_start=coop_word(coop_context.players[seat^1].body+5);
    for(unsigned i=0;i<30;++i)frame(SNES_PAD_RIGHT<<(seat*12));
    printf("native armor movement: seat=%u start=%u end=%u anchor=%u\n",seat,initial,coop_word(g_ram+0xccd),coop_context.anchor);
    check(coop_word(g_ram+0xccd)>initial+8,"actual pilot input drives the native Ride Armor");
    if(vehicle_case==3) {
      unsigned camera_end=coop_word(g_ram+0x1e5d),other_end=coop_word(coop_context.players[0].body+5);
      printf("native armor rejoin camera: roster=%u pilot=%u..%u P1=%u..%u camera=%u..%u limits=%u..%u\n",
          coop_context.players[0].character,initial,coop_word(g_ram+0xccd),other_start,other_end,
          camera_start,camera_end,coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68));
      check(camera_end>camera_start && other_end==other_start && coop_context.anchor==1 &&
          camera_end>=coop_word(g_ram+0x1e66) && camera_end<=coop_word(g_ram+0x1e68),
          "native camera follows the moving P2 pilot after P1 rejoins and stands still");
    }
    coop_combat_replay("native Ride Armor pilot and actual movement survive rollback");
    unsigned held_start=coop_entries,display=0;
    for(;display<180 && coop_entries-held_start<100;++display)frame(SNES_PAD_SELECT<<(seat*12));
    printf("native armor withdrawal guard: case=%u pilot=%u native_ticks=%u display_frames=%u\n",
        vehicle_case,seat,coop_entries-held_start,display);
    check(coop_entries-held_start>=100,"pilot withdrawal check holds Select beyond90 native controller updates");
    b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    check(coop_context.players[seat].status==X2_COOP_ALIVE && b[2]==0x2c && (g_ram[0xcd8]&64),
        "Select cannot withdraw a mounted pilot");
    initial=coop_word(g_ram+0xccd);
    /* Return over the corridor already traversed, rather than demand motion
     * into the next authored obstacle after a long stationary Select hold. */
    for(unsigned i=0;i<30;++i)frame(SNES_PAD_LEFT<<(seat*12));
    printf("native armor after rejected withdrawal: case=%u pilot=%u start=%u end=%u\n",
        vehicle_case,seat,initial,coop_word(g_ram+0xccd));
    check(coop_word(g_ram+0xccd)+8<initial,"rejected pilot withdrawal leaves actual driving input active");
    if(getenv("MMX2_VEHICLE_EDGES_CHECK")) {
    for(unsigned i=0;i<60;++i)frame(0);
    check(g_ram[0xcca]==2 && (g_ram[0xcf3]&4),"pilot edge checks start in the original grounded idle state");
    size_t mn=RtlSaveSnapshotToMemory(mounted,cap);check(mn>0,"native mounted idle saves");
    size_t on=0;unsigned facings=getenv("MMX2_VEHICLE_ART_CHECK")?2:1;
    if(facings==2) {
      for(unsigned i=0;i<8;++i)frame(SNES_PAD_RIGHT<<(seat*12));
      for(unsigned i=0;i<60;++i)frame(0);
      check(g_ram[0xcca]==2 && (g_ram[0xcf3]&4),"opposite pilot facing settles through real directional input");
      on=RtlSaveSnapshotToMemory(opposite,cap);check(on>0,"opposite native pilot facing saves");
    }
    for(unsigned facing=0;facing<facings;++facing) {
    const uint8_t *phase_state=facing?opposite:mounted;size_t phase_n=facing?on:mn;
    check(RtlLoadSnapshotFromMemory(phase_state,phase_n),"native jump edge restores its grounded facing");
    unsigned ground=coop_word(g_ram+0xcd0),highest=ground;
    for(unsigned i=0;i<8;++i) {
      frame(SNES_PAD_B<<(seat*12));coop_vehicle_art_sample(seat,1+facing*4,i);unsigned y=coop_word(g_ram+0xcd0);if(y<highest)highest=y;
    }
    for(unsigned i=0;i<60;++i) {frame(0);coop_vehicle_art_sample(seat,1+facing*4,8+i);unsigned y=coop_word(g_ram+0xcd0);if(y<highest)highest=y;}
    printf("native armor jump edge: case=%u pilot=%u facing=%u ground=%u highest=%u\n",vehicle_case,seat,facing,ground,highest);
    check(highest+8<ground,"pilot's newly pressed Jump produces actual native armor flight");
    check(RtlLoadSnapshotFromMemory(phase_state,phase_n),"native dash edge restores grounded idle");
    initial=coop_word(g_ram+0xccd);unsigned dash=0;
    for(unsigned i=0;i<20;++i) {
      frame(i<8?SNES_PAD_A<<(seat*12):0);coop_vehicle_art_sample(seat,2+facing*4,i);dash|=g_ram[0xcca]==14 || g_ram[0xcca]==16;
    }
    printf("native armor dash edge: case=%u pilot=%u facing=%u start=%u end=%u mode_seen=%u\n",
        vehicle_case,seat,facing,initial,coop_word(g_ram+0xccd),dash);
    check(dash && abs((int)coop_word(g_ram+0xccd)-(int)initial)>8,
        "pilot's newly pressed Dash enters the original mode and moves the armor");
    check(RtlLoadSnapshotFromMemory(phase_state,phase_n),"native punch edge restores grounded idle");
    unsigned punch=0,replayed=0,attack=0,foreign=0;int fist_x=0,fist_y=0;
    for(unsigned i=0;i<20;++i) {
      frame(i<3?SNES_PAD_Y<<(seat*12):0);coop_vehicle_art_sample(seat,3+facing*4,i);punch|=g_ram[0xcca]==6;
      /* Original $03:825F/$03:8A9C allocates native class19 in the pilot's
       * shot pool. Require the actual attack, beyond an animation state. */
      for(unsigned player=0;player<2;++player)for(unsigned slot=0;slot<9;++slot) {
        const uint8_t *shot=player==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:
            coop_context.players[player].shots+slot*64;
        if(shot[0] && shot[10]==0x19 && coop_word(shot+0x20)) {
          if(player!=seat)++foreign;
          else {
            if(!attack) {fist_x=(int)coop_word(shot+5)-(int)coop_word(g_ram+0xccd);
              fist_y=(int)coop_word(shot+8)-(int)coop_word(g_ram+0xcd0);}
            ++attack;
          }
        }
      }
      if(g_ram[0xcca]==6 && !replayed) {
        coop_combat_replay("active native armor punch and pilot action edges survive actual rollback");replayed=1;
      }
    }
    printf("native armor punch edge: case=%u pilot=%u facing=%u mode_seen=%u attack_samples=%u foreign=%u fist_offset=%d,%d\n",
        vehicle_case,seat,facing,punch,attack,foreign,fist_x,fist_y);
    check(punch && replayed && attack && !foreign,
        "pilot's newly pressed Fire creates its own original punch animation and native attack box");
    }
    }
  coop_vehicle_exit_check(seat);
  }
  if(getenv("MMX2_VEHICLE_ART_CHECK")) {
    printf("native armor pilot art: roster=%u native_samples=%u Zero_samples=%u max_error=%u,%u\n",
        coop_context.players[0].character,armor_art_samples[0],armor_art_samples[1],armor_art_dx,armor_art_dy);
    check(armor_art_samples[0]>=400 && armor_art_samples[1]>=400 && armor_art_dx<=2 && armor_art_dy<=2,
        "both pilot facings retain original cropped Zero pixels and native OAM head alignment across jump/dash/punch");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native Ride Armor comparison restores its original scene");
  free(saved);free(ready);free(mounted);free(opposite);
}
static void coop_vehicle_check(void) {
  if(getenv("MMX2_CAPSULE_PROBE")) {coop_capsule_probe();return;}
  if(!getenv("MMX2_VEHICLE_CHECK"))return;
  if(getenv("MMX2_CHASER_CHECK")) {coop_chaser_check();return;}
  coop_rabbit_check();
}
/* REL-012: distinguish native world cadence from host throughput. */
static unsigned coop_cadence_missing;
static uint8_t *coop_cadence_cost_state;
static size_t coop_cadence_cost_size;
static struct {
  uint64_t start,last,clocks[6],united,overlap;
  unsigned mask,initial,entries[6];bool active;
} coop_cadence_cost;
static void coop_cadence_cost_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;if(!coop_cadence_cost.active)return;
  /* Reuse the current-build continuation decoder. These are the actual
   * producer's flags after its hook, never a guessed seat/PC predicate. The
   * existing serializer copies private test state without advancing clocks. */
  if(X2CoopRuntimeStateSave(coop_cadence_cost_state,coop_cadence_cost_size)!=coop_cadence_cost_size ||
      coop_cadence_cost_state[4]!=23)check(false,"native cadence attribution reads the current actual pass state");
  unsigned next=0;
  if(coop_cadence_cost_state[5]) {
    const uint8_t *p=coop_cadence_cost_state+8+X2CoopContextSize();
    if(p[24]==2)next|=1;p+=26;
    for(unsigned kind=0;kind<5;++kind,p+=27)
      if(kind!=3 && p[26]==2)next|=1u<<(kind<3?kind+1:4);
    p+=12;if(p[31] && p[26]==2)next|=1u<<5;
  }
  if(cpu->master_cycles<coop_cadence_cost.last)check(false,"native cadence attribution clocks remain monotonic inside one lane");
  uint64_t delta=cpu->master_cycles-coop_cadence_cost.last;unsigned owners=0;
  for(unsigned kind=0;kind<6;++kind) {
    unsigned bit=1u<<kind;
    if(coop_cadence_cost.mask&bit){coop_cadence_cost.clocks[kind]+=delta;++owners;}
    if((next&bit) && !(coop_cadence_cost.mask&bit))++coop_cadence_cost.entries[kind];
  }
  if(owners)coop_cadence_cost.united+=delta;
  if(owners>1)coop_cadence_cost.overlap+=delta;
  coop_cadence_cost.mask=next;coop_cadence_cost.last=cpu->master_cycles;
}
static void coop_cadence_cost_register(void) {
  /* Exact existing producer boundaries, including every native contact
   * terminal. Redirects skip later hooks at the old PC: the real repeated
   * entry observes pass2 at the same master clock, before its first opcode. */
  static const uint32_t sites[]={
    0x089430,0x0894c3,0x08c31d,0x08c325,
    0x00cf80,0x00cfa0,0x00d0a0,0x00d0c1,0x00d0c2,0x00d0ef,0x00d107,0x00d123,0x00d124,0x00d14c,
    0x08d752,0x08d79a,0x08d799,0x08d7d4,0x08d962,0x08da14,0x08da6e,0x08da71,0x08da97,0x08da9a,0x08db78,
    0x08cc7f,0x08cce7,0x08cc9f,0x08cd2d,0x08cd2e,0x08cd4c,0x2ac8c3,0x2ac8d8,0x0587af,0x0587cb,0x29d298,0x29d2c8,
    0x00cfad,0x00cfd1,0x00cfb0,0x00cfd4,0x08d865,0x08d86c,0x08d874,0x08d95d,
    0x01d822,0x01d838,0x01d8e9,0x01dfc8,0x01dfed,0x01dfee,0x01e176
  };
  for(unsigned i=0;i<sizeof(sites)/sizeof(sites[0]);++i)
    check(interp_bridge_add_pre_opcode_hook(sites[i],coop_cadence_cost_observe),"native cadence attribution reuses an existing pass boundary");
}
static void coop_cadence_check(unsigned measured,unsigned settle,int height,unsigned input) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);
  check(source!=NULL,"native cadence source allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native cadence source saves");
  const char *export_prefix=getenv("MMX2_COOP_CADENCE_EXPORT");
  if(export_prefix) {
    char path[1024];check(snprintf(path,sizeof(path),"%s.r%u-stage%u.sav",export_prefix,coop_context.players[0].character,g_ram[0x1fad])<(int)sizeof(path),"existing native cadence state export path fits");
    check(RtlSaveSnapshot(path),"actual current-build cadence source exports for desktop pacing and prepared validation");
  }
  bool costs=getenv("MMX2_COOP_CADENCE_COST")!=NULL;
  if(costs) {
    coop_cadence_cost_size=X2CoopRuntimeStateSize();coop_cadence_cost_state=malloc(coop_cadence_cost_size);
    check(coop_cadence_cost_state!=NULL,"native cadence attribution reuses one current-build state buffer");coop_cadence_cost_register();
  }
  unsigned previous=coop_item_probe_slot,counts[3]={0},origin=coop_word(g_ram+X2_COOP_BODY+5);
  for(unsigned lane=0;lane<3;++lane) {
    bool stock=lane!=1;
    check(RtlLoadSnapshotFromMemory(source,n),"native cadence restores the identical pre-workload source");
    if(stock) {
      unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
      check(X2CoopContextSelect(&coop_context,g_ram,x),"native cadence original control selects X");coop_context.anchor=(uint8_t)x;
      check(X2CoopRuntimeDetach(),"native cadence original control detaches the extra player");
      /* Keep the same original ISA path/observers on both sides. This
       * measures guest cadence, not a compiled-versus-interpreted host win. */
      X2CoopControllerSetRoutingEnabled(true);
    }
    if(stock) {uint8_t *body=g_ram+X2_COOP_BODY;coop_place(body,origin,coop_word(body+8));memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);}
    coop_item_probe_slot=~0u;coop_world_updates=0;uint64_t began=0;
    for(unsigned tick=0;tick<measured+settle;++tick) {
      if(tick==settle){
        coop_world_updates=0;began=SDL_GetPerformanceCounter();
        if(costs) {
          memset(&coop_cadence_cost,0,sizeof(coop_cadence_cost));coop_cadence_cost.start=coop_cadence_cost.last=g_cpu.master_cycles;coop_cadence_cost.active=true;
          coop_cadence_cost_observe(&g_cpu,0);coop_cadence_cost.initial=coop_cadence_cost.mask;
          memset(coop_cadence_cost.entries,0,sizeof(coop_cadence_cost.entries));
        }
      }
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        uint8_t *body=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;body[0x28]=128;
        if(height>=0){body[8]=(uint8_t)height;body[9]=(uint8_t)(height>>8);memcpy(body+0x24,body+8,2);}
      }
      frame(input|(stock?0:input<<12));
    }
    double ms=1000.0*(SDL_GetPerformanceCounter()-began)/SDL_GetPerformanceFrequency();counts[lane]=coop_world_updates;
    if(costs) {
      coop_cadence_cost_observe(&g_cpu,0);coop_cadence_cost.active=false;
      /* Inclusive real elapsed master time: a hardware interrupt during a
       * pending pass remains part of that interval. The union, not the sum
       * of nested categories, is compared with this unchanged whole window. */
      printf("Native cadence secondary clocks: roster=%u lane=%u controller=%llu terrain=%llu owned=%llu contact=%llu solid=%llu item=%llu union=%llu overlap=%llu window=%llu entries=%u/%u/%u/%u/%u/%u carried=%02x/%02x inclusive=1 host_ms_instrumented=1\n",
          coop_context.players[0].character,lane,(unsigned long long)coop_cadence_cost.clocks[0],(unsigned long long)coop_cadence_cost.clocks[1],
          (unsigned long long)coop_cadence_cost.clocks[2],(unsigned long long)coop_cadence_cost.clocks[3],(unsigned long long)coop_cadence_cost.clocks[4],
          (unsigned long long)coop_cadence_cost.clocks[5],(unsigned long long)coop_cadence_cost.united,(unsigned long long)coop_cadence_cost.overlap,
          (unsigned long long)(g_cpu.master_cycles-coop_cadence_cost.start),
          coop_cadence_cost.entries[0],coop_cadence_cost.entries[1],coop_cadence_cost.entries[2],coop_cadence_cost.entries[3],coop_cadence_cost.entries[4],coop_cadence_cost.entries[5],
          coop_cadence_cost.initial,coop_cadence_cost.mask);
    }
    printf("Native cadence result: roster=%u lane=%u stock=%u warmup=%u hardware_frames=%u world_updates=%u wall_ms=%.3f stage=%u mode=%u/%u HP=%u flags=%u/%u\n",coop_context.players[0].character,lane,stock,settle,measured,counts[lane],ms,g_ram[0x1fad],g_ram[0xd1],g_ram[0xd2],g_ram[X2_COOP_BODY+0x27]&127,g_ram[0x1f24],g_ram[0x1f2b]);fflush(stdout);
    check(counts[lane] && g_ram[0xd1]==4 && g_ram[0xd2]==4 && (g_ram[X2_COOP_BODY+0x27]&127) && !g_ram[0x1f24] && !g_ram[0x1f2b],"native cadence runs real living gameplay without a supplied freeze");
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"native cadence restores the co-op attachment");
    else check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,"native cadence keeps both actual co-op actors living");
  }
  check(counts[0]==counts[2],"matched original cadence repeats exactly after the co-op lane");
  coop_cadence_missing|=abs((int)counts[1]-(int)counts[0])>1;
  printf("Native cadence decision: roster=%u original=%u coop=%u difference=%d\n",coop_context.players[0].character,counts[0],counts[1],(int)counts[1]-(int)counts[0]);
  coop_item_probe_slot=previous;check(RtlLoadSnapshotFromMemory(source,n),"native cadence restores its unchanged source");free(source);
  free(coop_cadence_cost_state);coop_cadence_cost_state=NULL;
}
static unsigned coop_platform_camera_active,coop_platform_camera_reads,coop_platform_camera_x[2],coop_platform_camera_target;
static void coop_platform_camera_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;if(!coop_platform_camera_active || cpu->D!=0x1e58)return;
  ++coop_platform_camera_reads;coop_platform_camera_target=cpu->A;
  for(unsigned seat=0;seat<2;++seat) {
    const uint8_t *body=!X2CoopRuntimeActive() || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    coop_platform_camera_x[seat]=coop_word(body+5);
  }
}
static unsigned coop_platform_join_seen;
static unsigned coop_platform_drop_slot,coop_platform_drop_contacts,coop_platform_drop_updates,coop_platform_drop_seen;
static void coop_platform_drop_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_platform_drop_slot || cpu->D!=coop_platform_drop_slot)return;
  /* This support entry is already routed by production co-op. The compiled
   * parent actor entry is not an opcode-observation boundary. */
  if((pc&65535)==0xcc7f)coop_platform_drop_updates+=coop_context.current==coop_context.anchor;
  else coop_platform_drop_contacts|=1u<<coop_context.current;
}
static void coop_platform_drop_check(unsigned d) {
  unsigned previous=coop_item_probe_slot,lives=g_ram[0x1fb3],supported=0,drops=0,total=0,modes=0,last_mode=~0u,last_contact=0;
  coop_item_probe_slot=d;
  for(unsigned tick=0;tick<1200 && drops<8;++tick) {
    unsigned old_y=coop_word(g_ram+d+8),old_body[2],world=coop_world_updates;
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *body=coop_hurt_body(seat);old_body[seat]=coop_word(body+8);body[0x28]=128;
    }
    coop_platform_drop_contacts=coop_platform_drop_updates=0;coop_platform_drop_slot=d;frame(0);coop_platform_drop_slot=0;
    unsigned updates=coop_world_updates-world,actor_updates=coop_platform_drop_updates;
    int dy=(int)coop_word(g_ram+d+8)-(int)old_y,body_dy[2];
    for(unsigned seat=0;seat<2;++seat)body_dy[seat]=(int)coop_word(coop_hurt_body(seat)+8)-(int)old_body[seat];
    if(dy>0 || g_ram[d+2]!=last_mode || tick<3 || !(tick%128))printf("Native drop frame: roster=%u tick=%u updates=%u/%u mode=%u/%u actor_y=%u dy=%d bodies=%u/%u body_dy=%d/%d contacts=%u supported=%u velocity=%u lives=%u/%u\n",
        coop_context.players[0].character,tick,updates,actor_updates,g_ram[d+2],g_ram[d+3],coop_word(g_ram+d+8),dy,
        coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+8),body_dy[0],body_dy[1],coop_platform_drop_contacts,supported,coop_word(g_ram+d+0x1c),g_ram[0x1fb3],lives);
    check(g_ram[d] && updates<=1 && actor_updates==updates,"native drop actor updates once per original world tick");
    check(g_ram[d+2]<16,"native vertical platform retains its actual bounded controller mode");modes|=1u<<g_ram[d+2];last_mode=g_ram[d+2];
    if(coop_platform_drop_contacts==3)++supported;
    if(dy>0) {
      check(supported>1 && last_contact==3 && coop_platform_drop_contacts==3 && body_dy[0]==dy && body_dy[1]==dy,
          "both genuine native top riders receive the first and later drop displacement on the same frame");
      for(unsigned seat=0;seat<2;++seat)check(X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
          coop_word(coop_hurt_body(seat)+5),coop_word(coop_hurt_body(seat)+8)+13)==0,"native drop riders have no supporting map-floor tile");
      total+=(unsigned)dy;
      if(!drops)coop_combat_replay("actual first native platform drop preserves both riders and canonical rollback");
      ++drops;
    }
    last_contact=coop_platform_drop_contacts;
    check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE &&
        (coop_hurt_body(0)[0x27]&127)==5 && (coop_hurt_body(1)[0x27]&127)==9 && g_ram[0x1fb3]==lives,
        "actual native falling support retains both injured riders and team lives");
  }
  check(drops>=2 && total>1 && (modes&0x15)==0x15,"original vertical cycle naturally reaches first and subsequent drops after rise, hold and reversal");
  coop_combat_replay("active native platform drop retains canonical future after actual rollback");
  printf("Native drop decision: roster=%u supported=%u drops=%u total_dy=%u modes=%04x lives=%u/%u\n",coop_context.players[0].character,supported,drops,total,modes,g_ram[0x1fb3],lives);
  coop_platform_drop_seen|=1u<<coop_context.players[0].character;coop_item_probe_slot=previous;
}
#include "mmx_coop_crush_contact_test.inc"
#include "mmx_coop_lift_test.inc"
static void coop_platform_check(void) {
  if(getenv("MMX2_LIFT_PROBE")) {coop_lift_check();return;}
  if(getenv("MMX2_CRUSH_CONTACT_PROBE")) {coop_crush_contact_check();return;}
  bool timing=getenv("MMX2_PLATFORM_TIMING_PROBE")!=NULL;
  bool join_check=getenv("MMX2_PLATFORM_JOIN_PROBE")!=NULL;
  bool drop=getenv("MMX2_PLATFORM_DROP_PROBE")!=NULL;
  if(drop)check(interp_bridge_add_pre_opcode_hook(0x08cce7,coop_platform_drop_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08cc7f,coop_platform_drop_observe),"native drop observes actual original top contacts and support updates");
  if(timing)check(interp_bridge_add_pre_opcode_hook(0x00dea1,coop_platform_camera_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00deac,coop_platform_camera_observe),"platform observes actual native horizontal camera reads");
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native moving-platform fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"native moving-platform fixture saves");
  for(unsigned scenario=join_check?3:0;scenario<(drop?1u:5u);++scenario) {
  check(RtlLoadSnapshotFromMemory(saved,n),"native moving-platform case restores");
  unsigned mask=scenario==0?3:scenario&1?1:2;
  if(join_check || drop)for(unsigned seat=0;seat<2;++seat) {coop_hurt_body(seat)[0x27]=(uint8_t)(128|(seat?9:5));coop_hurt_body(seat)[0x28]=128;}
  if(scenario>=3) {
    unsigned withdrawn=mask==1?1:0;
    for(unsigned i=0;i<90;++i)frame(SNES_PAD_SELECT<<(withdrawn*12));
    frame(0);
    check(coop_context.players[withdrawn].status==X2_COOP_ABSENT && coop_context.anchor==(withdrawn^1),
        "sole-rider fixture withdraws the other seat through normal input");
  }
  for(unsigned i=0;i<30;++i)frame(0);
  unsigned owner=mask==1?0:1,ground_x=coop_word(coop_hurt_body(owner)+5),ground_y=coop_word(coop_hurt_body(owner)+8);
  unsigned d=0;
  for(unsigned slot=0xd18;slot<0x10d8;slot+=64)if(!g_ram[slot]) {d=slot;break;}
  check(d!=0,"native moving-platform fixture has an empty world actor slot");
  /* Original large-actor table $00:FB8E, type2C -> FD36 -> $07:DC5A.
   * Seed only its ordinary descriptor. Subtype20 selects the original
   * horizontal motion path; no contact, rider or movement results are set. */
  memset(g_ram+d,0,64);g_ram[d]=1;g_ram[d+10]=0x2c;g_ram[d+11]=drop?0:0x20;
  coop_place(g_ram+d,160,912);frame(0);
  check(g_ram[d+1]==2,"original moving-platform initializer runs");
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    coop_place(b,mask&(1u<<seat)?160+(seat?4:-4):240,drop?coop_word(g_ram+d+8)-40:840);
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
    if(drop){memset(b+0x1a,0,4);b[4]=b[7]=0;}
  }
  if(drop){coop_platform_drop_check(d);continue;}
  unsigned top[2]={0},start[3]={0},camera_samples=0,late[2]={0},target_mismatch=0;
  for(unsigned i=0;i<80;++i) {
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      b[0x28]=128;
    }
    coop_platform_camera_reads=0;coop_platform_camera_active=timing;
    frame(0);coop_platform_camera_active=0;
    if(timing && i>=48) {
      check(coop_platform_camera_reads,"steady native platform frame reaches the actual horizontal camera read");++camera_samples;
      unsigned x[2];
      for(unsigned seat=0;seat<2;++seat) {
        const uint8_t *body=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        x[seat]=coop_word(body+5);
        if(coop_context.players[seat].status==X2_COOP_ALIVE)late[seat]+=coop_platform_camera_x[seat]!=x[seat];
      }
      unsigned expected=coop_context.players[0].status!=X2_COOP_ALIVE?x[1]:coop_context.players[1].status!=X2_COOP_ALIVE?x[0]:(unsigned)((int)x[coop_context.anchor]+((int)x[coop_context.anchor^1]-(int)x[coop_context.anchor])/2);
      target_mismatch+=coop_platform_camera_target!=expected;
    }
    if(i==48)start[0]=coop_word(g_ram+d+5);
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(i==48)start[seat+1]=coop_word(b+5);
      if(i>=48 && abs((int)coop_word(b+8)+13-((int)coop_word(g_ram+d+8)-27))<=2)++top[seat];
    }
  }
  int delta=(int)coop_word(g_ram+d+5)-(int)start[0],moved[2];
  for(unsigned seat=0;seat<2;++seat) {
    const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    moved[seat]=(int)coop_word(b+5)-(int)start[seat+1];
    printf("native platform case=%u mask=%u anchor=%u actor=%04x mode=%u/%u xy=%u,%u seat=%u xy=%u,%u top_samples=%u carried=%d platform_delta=%d\n",
        scenario,mask,coop_context.anchor,d,g_ram[d+2],g_ram[d+3],coop_word(g_ram+d+5),coop_word(g_ram+d+8),seat,coop_word(b+5),coop_word(b+8),top[seat],moved[seat],delta);
    if(mask&(1u<<seat))check(top[seat]>=28 && moved[seat]==delta,
        "original platform supports and carries each actual rider");
    else if(coop_context.players[seat].status==X2_COOP_ALIVE)check(!top[seat] && !moved[seat],
        "original platform does not drag a non-riding player");
  }
  check(g_ram[d] && delta>0,"original platform executes its native motion once");
  if(join_check) {
    unsigned seat=owner^1,lives=g_ram[0x1fb3],hp[2];uint8_t energy[2][X2_COOP_ENERGY_BYTES];
    X2CoopContextCapture(&coop_context,g_ram);
    for(unsigned p=0;p<2;++p) {hp[p]=coop_hurt_body(p)[0x27]&127;memcpy(energy[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);}
    uint16_t wx=0,wy=0;const uint8_t *rider=coop_hurt_body(owner);
    unsigned ox=coop_word(rider+5),oy=coop_word(rider+8),px=coop_word(g_ram+d+5),cy=coop_word(g_ram+0x1e60),cx=coop_word(g_ram+0x1e5d);
    bool safe=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy);
    int tile=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,ox,oy+13);
    printf("Native moving-support join prerequisite: roster=%u owner=%u absent=%u rider=%u,%u actor=%u,%u flags=%02x/%02x tile=%02x camera=%u,%u safe=%u ground=%u,%u locks=%02x/%02x/%02x\n",coop_context.players[0].character,owner,seat,ox,oy,px,coop_word(g_ram+d+8),rider[0x2c],g_ram[d+0x2c],tile,cx,cy,safe,ground_x,ground_y,g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63]);
    check(coop_context.players[seat].status==X2_COOP_ABSENT && !coop_context.players[seat].transport.phase && coop_context.anchor==owner &&
        !safe && !tile && (rider[0x2c]&4) && (g_ram[d+0x2c]&1) && ox>=cx+76 && ox+76<cx+256 && oy>=cy+28 && oy+17<cy+224 &&
        !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63] && !rider[0x6e] && !rider[0xa3],"visible actual sole rider has moving support without static safe-ground or a scripted join lock");
    unsigned blocked=0,candidates=0;
    for(unsigned request=0;request<32;++request) {
      candidates+=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy);
      coop_hurt_body(owner)[0x28]=128;frame(SNES_PAD_SELECT<<(seat*12));
      blocked+=coop_context.players[seat].status==X2_COOP_ABSENT && !coop_context.players[seat].transport.phase;
      coop_hurt_body(owner)[0x28]=128;frame(0);
      check((coop_hurt_body(owner)[0x2c]&4) && (g_ram[d+0x2c]&1),"native platform continues to support the sole actual rider during real join requests");
    }
    rider=coop_hurt_body(owner);int carried=(int)coop_word(rider+5)-(int)ox,motion=(int)coop_word(g_ram+d+5)-(int)px;
    check(blocked==32 && !candidates && motion>0 && carried==motion && coop_word(rider+8)==oy,"all distinct Select requests reject moving support while native carry continues");
    coop_combat_replay("actual refused moving-support rejoin retains canonical rollback");
    uint8_t *body=coop_hurt_body(owner);coop_place(body,ground_x,ground_y);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);body[4]=body[7]=0;
    unsigned settled=0;for(;settled<120;++settled) {coop_hurt_body(owner)[0x28]=128;frame(0);if(X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy))break;}
    check(settled<120,"same genuinely absent seat reaches a positive original static-ground landing control");
    unsigned admitted=0;for(;admitted<32 && coop_context.players[seat].status==X2_COOP_ABSENT;++admitted) {coop_hurt_body(owner)[0x28]=128;frame(SNES_PAD_SELECT<<(seat*12));}
    check(admitted<32 && coop_context.players[seat].status==X2_COOP_ALIVE && coop_context.players[seat].transport.phase==4,"same real Select request starts enrollment after leaving unsupported moving ground");
    X2CoopContextCapture(&coop_context,g_ram);bool resources=g_ram[0x1fb3]==lives;
    for(unsigned p=0;p<2;++p)resources=resources && (coop_hurt_body(p)[0x27]&127)==hp[p] && !memcmp(energy[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);
    check(resources,"moving-support refusal and actual ground admission preserve injured HP, personal reserves and team lives");
    printf("Native moving-support join decision: roster=%u owner=%u requests=32 blocked=%u candidates=%u carried=%d/%d ground_settle=%u admitted=%u resources=%u lives=%u/%u\n",coop_context.players[0].character,owner,blocked,candidates,carried,motion,settled,admitted,resources,g_ram[0x1fb3],lives);
    coop_combat_replay("actual static-ground arrival control retains canonical rollback");coop_platform_join_seen|=1u<<(coop_context.players[0].character*2+owner);
  }
  if(timing)printf("Native platform camera decision: roster=%u case=%u mask=%u anchor=%u samples=%u late=%u/%u target_mismatch=%u delta=%d\n",coop_context.players[0].character,scenario,mask,coop_context.anchor,camera_samples,late[0],late[1],target_mismatch,delta);
  coop_combat_replay("moving-platform rider ownership survives actual rollback");
  if(timing)check(!late[0] && !late[1] && !target_mismatch,"actual carry reaches all living riders before the original camera reads without moving non-riders");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native moving-platform fixture restores its original scene");free(saved);
}
static void coop_intro_arrival_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  unsigned saved_enemy=coop_enemy;
  check(saved!=NULL,"native introduction comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"native introduction comparison saves");
  /* Run the same original stage0 loader/arrival with co-op detached and
   * attached. No scripted camera, player action or completion result is set. */
  unsigned arrival_action[2]={0};
  unsigned arrival_frames[2],arrival_end[2][4];
  for(unsigned enabled=0;enabled<2;++enabled) {
  if(!enabled)check(X2CoopRuntimeDetach(),"intro reference detaches co-op for original control behavior");
  memset(g_ram+0x1f00,0,0x50);
  g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=0;g_ram[0x1fae]=0;
  g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  for(unsigned i=0;i<3000 && (g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++i)frame(0);
  unsigned arrival=0,art_before=armor_art_samples[coop_context.players[0].character];bool art_saved=false;
  for(;arrival<1800 && g_ram[0x9da]==0x5a;++arrival) {
    g_ram[0x9d8+0x28]=128;coop_context.players[1].body[0x28]=128;frame(0);
    if(enabled && getenv("MMX2_INTRO_ART_PROBE")) {
      uint16_t original_oam[256];memcpy(original_oam,g_ppu->oam,sizeof(original_oam));
      CaptureSimulationFrame(1);
      check(!memcmp(original_oam,g_ppu->oam,sizeof(original_oam)),"intro helmet replacement restores every original OAM word after scanout");
      if(X2CoopHudPresent(g_ppu))check(X2CoopRuntimeHasHud(),"native intro retains the configured co-op HUD columns and badges");
      coop_vehicle_art_sample(0,0,0);
      const char *prefix=getenv("MMX2_COOP_SCREENSHOT");
      if(prefix && !art_saved && armor_art_samples[coop_context.players[0].character]>art_before) {
        char path[1024];snprintf(path,sizeof(path),"%s.intro-c%u.ppm",prefix,coop_context.players[0].character);
        coop_vehicle_picture(path);art_saved=true;
      }
      if(arrival==120) {
        size_t bytes=g_ppu->renderPitch*224u;uint8_t *picture=malloc(bytes);check(picture!=NULL,"intro rollback frame allocates");
        memcpy(picture,g_ppu->renderBuffer,bytes);coop_combat_replay("native intro animation and pilot ownership survive actual rollback");
        CaptureSimulationFrame(1);bool exact=true;
        for(unsigned y=0;y<224;++y)if(memcmp(picture+y*g_ppu->renderPitch,g_ppu->renderBuffer+y*g_ppu->renderPitch,
            (256+g_ppu->extraLeftRight*2)*4))exact=false;
        check(exact,"scripted intro composed frame is exact after actual rollback");free(picture);
      }
    }
  }
  if(enabled && getenv("MMX2_INTRO_ART_PROBE")) {
    printf("native intro pilot art: character=%u samples=%u\n",coop_context.players[0].character,
        armor_art_samples[coop_context.players[0].character]-art_before);
    check(armor_art_samples[coop_context.players[0].character]>art_before,"native intro submits its actual original pilot art");
  }
  arrival_action[enabled]=g_ram[0x9da];
  arrival_frames[enabled]=arrival;
  arrival_end[enabled][0]=coop_word(g_ram+0x9dd);arrival_end[enabled][1]=coop_word(g_ram+0x9e0);
  arrival_end[enabled][2]=coop_word(g_ram+0x1e5d);arrival_end[enabled][3]=coop_word(g_ram+0x1e60);
  printf("intro native arrival: coop=%u frames=%u action=%u/%u xy=%u,%u camera=%u,%u partner=%u,%u\n",
      enabled,arrival,g_ram[0x9da],g_ram[0x9db],coop_word(g_ram+0x9dd),coop_word(g_ram+0x9e0),
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(coop_context.players[1].body+5),coop_word(coop_context.players[1].body+8));
  if(enabled && getenv("MMX2_INTRO_ART_PROBE")) {frame(0);CaptureSimulationFrame(1);coop_vehicle_art_sample(0,0,0);}
  if(!enabled) {
    check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"intro comparison reattaches the same original Zero assets");
    check(RtlLoadSnapshotFromMemory(saved,n),"intro comparison restores the exact original checkpoint");
  }
  }
  check(arrival_action[0]!=0x5a,"stock introduction completes its scripted arrival");
  check(arrival_action[1]!=0x5a,"co-op introduction completes its scripted arrival");
  check(arrival_frames[0]==arrival_frames[1] && !memcmp(arrival_end[0],arrival_end[1],sizeof(arrival_end[0])),
      "original arrival timing and player/camera positions match with co-op configured");
  for(unsigned i=0;i<120;++i)frame(0);
  check(X2CoopRuntimeActive() && coop_context.current==0 && coop_context.anchor==0 &&
        coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
        "co-op safely enrolls both roster members after the original arrival");
  unsigned p1=coop_word(g_ram+X2_COOP_BODY+5),p2=coop_word(coop_context.players[1].body+5);
  for(unsigned i=0;i<30;++i) {
    g_ram[X2_COOP_BODY+0x28]=128;coop_context.players[1].body[0x28]=128;frame(SNES_PAD_LEFT<<12);
  }
  check(coop_word(g_ram+X2_COOP_BODY+5)==p1 && coop_word(coop_context.players[1].body+5)<p2,
        "post-arrival input belongs only to the selected player");
  coop_combat_replay("post-arrival co-op ownership survives actual rollback");
  if(getenv("MMX2_INTRO_ENCOUNTER_CHECK")) {
  uint8_t *encounter_start=malloc(cap);check(encounter_start!=NULL,"pre-encounter cases allocate");
  size_t cn=RtlSaveSnapshotToMemory(encounter_start,cap);check(cn>0,"pre-encounter prerequisite saves");
  for(unsigned scenario=0;scenario<(getenv("MMX2_COOP_CADENCE_PROBE")?1u:getenv("MMX2_ITEM_SOLID_CHECK")?3u:1u);++scenario) {
  check(RtlLoadSnapshotFromMemory(encounter_start,cn),"authored solid case restores before its encounter spawns");
  unsigned mask=scenario==0?3:scenario==1?1:2;
  if(scenario) {
    unsigned withdrawn=scenario==1?1:0;
    coop_item_probe_slot=~0u;coop_world_updates=0;
    unsigned display=0;
    for(;display<180 && coop_context.players[withdrawn].status==X2_COOP_ALIVE;++display)
      frame(SNES_PAD_SELECT<<(withdrawn*12));
    printf("pre-encounter withdrawal: roster=%u seat=%u display=%u native=%u\n",
        coop_context.players[0].character,withdrawn,display,coop_world_updates);
    /* World scheduling is not the eligible gameplay clock in this setup.
     * Exact89/90 timing is checked independently; this case needs a real
     * withdrawal, without advancing the later claw's encounter phase. */
    check(coop_world_updates>=90,"sole-survivor setup uses at least90 original world ticks");
    coop_item_probe_slot=0;frame(0);
    check(coop_context.players[withdrawn].status==X2_COOP_ABSENT && coop_context.anchor==(withdrawn^1),
        "authored solid case reaches a sole survivor by normal withdrawal");
  }
  /* Cross the actual forward spawn column. The existing widescreen code
   * expands the native +100 operand; use that current original-code value.
   * Only positions/protection are assisted, never actors or result flags. */
  unsigned edge=coop_word(g_snes->cart->rom+0x5c8b),camera=0x1980-edge-1;
  coop_place(g_ram+0x1e58,camera,0x200);
  g_ram[0x1e7a]=(uint8_t)camera;g_ram[0x1e7b]=(uint8_t)(camera>>8);
  g_ram[0x1e7c]=0;g_ram[0x1e7d]=2;
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    coop_place(b,camera+136+(seat?4:-4),655);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);b[0x28]=128;
  }
  for(unsigned step=0;step<4;++step)frame(0);
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    coop_place(b,0x1940+(seat?4:-4),655);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
  }
  unsigned encounter_frames=0;
  for(;encounter_frames<900;++encounter_frames) {
    g_ram[X2_COOP_BODY+0x28]=128;coop_context.players[1].body[0x28]=128;frame(0);
    unsigned found=0;
    for(unsigned d=0x1518;d<0x1818;d+=48)found|=g_ram[d] && g_ram[d+10]==3 && g_ram[d+1];
    if(found)break;
  }
  printf("intro encounter elapsed=%u\n",encounter_frames);
  unsigned platforms=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d])
    printf("intro encounter actor=%04x type=%02x sub=%02x mode=%u/%u xy=%u,%u hp=%u links=%04x/%04x\n",
        d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram[d+0x27]&127,
        coop_word(g_ram+d+0x39),coop_word(g_ram+d+0x3b));
  for(unsigned d=0x1518;d<0x1818;d+=48)if(g_ram[d]) {
    printf("intro encounter item=%04x type=%02x sub=%02x mode=%u/%u xy=%u,%u parent=%04x/%04x\n",
        d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8),coop_word(g_ram+d+0x1e),coop_word(g_ram+d+0x29));
    platforms+=g_ram[d+10]==3;
  }
  printf("intro encounter camera=%u,%u singleton=%u/%u action=%u/%u\n",coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),
      g_ram[0x1f5d],g_ram[0x1f5e],g_ram[0x9da],g_ram[0x9db]);
  check(platforms>0,"original intro encounter creates its own linked platforms");
  if(getenv("MMX2_ITEM_SOLID_CHECK")) {
    unsigned d=0;
    for(unsigned slot=0x1518;slot<0x1818;slot+=48)
      if(g_ram[slot] && g_ram[slot+1]==2 && g_ram[slot+10]==3 && g_ram[slot+11]==2) {d=slot;break;}
    check(d!=0,"item solid check selects an actually spawned visible claw segment");
    check(g_ram[d] && g_ram[d+10]==3,"authored claw remains live for this collision case");
    unsigned start=coop_word(g_ram+d+5),body_start[2],height=coop_word(g_ram+d+8)-40;
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      coop_place(b,start-40+(seat?2:-2),height);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);body_start[seat]=coop_word(b+5);
    }
    if(getenv("MMX2_COOP_CADENCE_PROBE")) {
      unsigned warm=getenv("MMX2_COOP_CADENCE_WARMUP")?(unsigned)atoi(getenv("MMX2_COOP_CADENCE_WARMUP")):0;
      check(warm<=32,"cadence priming stays bounded inside the actual native encounter");
      coop_cadence_check(64,warm,(int)height,SNES_PAD_RIGHT);continue;
    }
    coop_item_probe_slot=d;coop_item_side[0]=coop_item_side[1]=coop_item_updates=coop_world_updates=0;
    unsigned blocked[2]={0};
    for(unsigned i=0;i<64;++i) {
      /* Hold only height to isolate horizontal wall contact over the gap.
       * Native right input and the original moving solid decide each X. */
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        b[8]=(uint8_t)height;b[9]=(uint8_t)(height>>8);memcpy(b+0x24,b+8,2);
        b[0x27]=(uint8_t)((b[0x27]&128)|g_ram[0x1fd1]);
      }
      frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
      for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE) {
        const uint8_t *body=coop_hurt_body(seat);
        int gap=(int)coop_word(body+5)-(int)coop_word(g_ram+d+5);
        blocked[seat]+=gap>=-18 && gap<=-15; /* Actual E96 native wall boundary16/17px. */
      }
    }
    int delta=(int)coop_word(g_ram+d+5)-(int)start,gap[2];
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      int moved=(int)coop_word(b+5)-(int)body_start[seat];gap[seat]=(int)coop_word(b+5)-(int)coop_word(g_ram+d+5);
      printf("native item side: roster=%u case=%u seat=%u slot=%04x live=%u item=%u,%u body=%u,%u contacts=%u boundary_samples=%u updates=%u world=%u delta=%d moved=%d gap=%d\n",
          coop_context.players[0].character,scenario,seat,d,g_ram[d],coop_word(g_ram+d+5),coop_word(g_ram+d+8),
          coop_word(b+5),coop_word(b+8),coop_item_side[seat],blocked[seat],coop_item_updates,coop_world_updates,delta,moved,gap[seat]);
      if(mask&(1u<<seat)) {
        check(blocked[seat]>=20 && gap[seat]<=-11,
            "original moving claw blocks each living seat at its measured native side boundary");
        if(seat==coop_context.anchor)check(coop_item_side[seat]>=20,
            "the original world-owner control still executes actual native claw side contacts");
      }
      else check(!coop_item_side[seat],"withdrawn seat receives no solid-world collision pass");
    }
    check(g_ram[d] && coop_world_updates && coop_item_updates==coop_world_updates,
        "shared authored solid updates exactly once per native gameplay frame");
    if(!scenario)check(delta<0 && abs(gap[1]-gap[0])<=1,
        "moving claw independently blocks both seats at the same side boundary");
    coop_item_probe_slot=0;
    coop_combat_replay("authored item-solid side collision survives actual rollback");
  }
  }
  free(encounter_start);
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"introduction comparison restores its original scene");
  coop_enemy=saved_enemy;free(saved);
}
static void coop_scene_art_sample(unsigned seat,unsigned stats[7]) {
  CaptureSimulationFrame(1);
  size_t size=X2CoopRuntimeStateSize(),cc=X2CoopContextSize();uint8_t *state=malloc(size);
  X2CoopContext shown;
  check(state && X2CoopRuntimeStateSave(state,size)==size &&
      X2CoopContextLoad(&shown,state+size-6-18*sizeof(X2ShotArt)-cc,cc),"scene beam presentation state decodes");
  const X2CoopPlayer *p=&shown.players[seat];const X2CoopTransport *t=&p->transport;
  stats[0]|=1u<<t->phase;
  if(!t->phase || t->phase==3) {free(state);return;}
  unsigned pose=t->phase==2 || t->phase==4?0x3c:t->phase==1?
      (t->tick<5?0x3e + t->tick:0x3d):(t->tick<2?0x3d:0x44-t->tick);
  const PpuExtraObject *plane=NULL;
  for(size_t i=0;i<g_ppu->extraObjectCount;++i)
    if(g_ppu->extraObjects[i].oamSlot==(p->character==X2_COOP_ZERO?127u:126u))plane=&g_ppu->extraObjects[i];
  check(plane && plane->priority==2,"scene beam submits its original body plane");
  uint16_t expected[256*256];unsigned width=128,height=128,stride=128;int left=-64,top=-72;
  if(p->character==X2_COOP_ZERO) {
    check(X2ZeroAssetsRenderPose(coop_zero_assets,pose,(p->body[0x11]&64)!=0,expected,128),
        "scene beam reads the original imported X3 Zero pose");
  } else {
    /* Original body descriptor9609 has no new upload for3F..41. Native
     * graph71 supplies3E first; graph70 supplies42 first. Both load the same
     * source CHR. Rebuild the source independently of the private cache. */
    uint8_t body[X2_COOP_BODY_BYTES];memcpy(body,p->body,sizeof(body));
    body[0x10]=255;body[0x16]=0;body[0x17]=0x3e;body[0x18]=0;
    body[0x11]=(uint8_t)(0x22|(body[0x11]&64));body[0x31]=9;body[0x32]=0x96;
    X2ShotArt native={0};X2ShotImage image;uint16_t colors[256]={0};
    check(X2ShotArtUpload(&native,g_snes->cart->rom,g_snes->cart->romImageSize,g_ram,body),"original X beam source CHR loads");
    body[0x17]=(uint8_t)pose;
    check(X2ShotArtUpload(&native,g_snes->cart->rom,g_snes->cart->romImageSize,g_ram,body) &&
        X2NativePalette(g_snes->cart->rom,g_snes->cart->romImageSize,0x100,0,colors) &&
        X2ShotArtRender(&native,g_snes->cart->rom,g_snes->cart->romImageSize,body,colors,expected,&image),
        "original X beam uses native ROM arrangement, palette and CHR");
    left=image.x;top=image.y;width=image.width;height=image.height;stride=256;
  }
  check(plane->width==width && plane->height==height &&
      plane->x==(int)coop_word(p->body+5)-(int)coop_word(state+size-6)+left &&
      plane->y==(int)coop_word(p->body+8)-(int)coop_word(state+size-4)+t->y+top,
      "scene beam preserves latched native placement, facing and flight offset");
  unsigned different=0,opaque=0;const uint16_t *source=expected+(stride==256?(top+128)*256+left+128:0);
  for(unsigned y=0;y<height;++y)for(unsigned x=0;x<width;++x) {
    unsigned v=source[y*stride+x];opaque+=(v&32768)!=0;different+=v!=plane->pixels[y*plane->stride+x];
  }
  check(opaque && !different,"scene beam pixels match original X2/X3 source art exactly");
  ++stats[2];stats[1]|=1u<<(pose-0x3c);stats[3]+=opaque;stats[6]|=1u<<((p->body[0x11]>>6)&1);
  if(!(stats[5]&(1u<<t->phase))) {
    stats[5]|=1u<<t->phase;
    size_t bytes=g_ppu->renderPitch*224u;uint8_t *picture=malloc(bytes);
    check(picture!=NULL,"scene composed rollback reference allocates");memcpy(picture,g_ppu->renderBuffer,bytes);
    coop_combat_replay("active scene beam phase and resources survive actual rollback");CaptureSimulationFrame(1);
    check(!memcmp(picture,g_ppu->renderBuffer,bytes),"scene beam whole composed frame is exact after actual rollback");free(picture);
    const char *prefix=getenv("MMX2_COOP_SCREENSHOT");
    if(prefix) {char path[1024];snprintf(path,sizeof(path),"%s.beam-c%u-p%u-phase%u.ppm",prefix,p->character,seat,t->phase);coop_vehicle_picture(path);}
    ++stats[4];
  }
  free(state);
}
static unsigned coop_zero_door_lock_bad,coop_zero_door_lock_seen;
static unsigned coop_door_view_seen;
static struct {
  X2CoopView view;uint16_t current[4],limits[4];
  unsigned active,queried,seen,old_x,old_y;
} coop_door_view;
static void coop_door_view_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_door_view.active || cpu->D<0x1518 || cpu->D>=0x1818 ||
      (cpu->D-0x1518)%48 || g_ram[cpu->D+10]!=7)return;
  if((pc&65535)==0xdfc8) {
    if(coop_context.current!=1 || coop_context.anchor!=0)return;
    const X2CoopViewState *s=X2CoopViewsState();
    coop_door_view.queried=s->initialized && s->stage==g_ram[0x1fad] && (s->valid&2) && (s->camera_valid&2);
    if(!coop_door_view.queried)return;
    coop_door_view.view=X2CoopViewsForPlayer(g_ram,&coop_context,1,false);
    memcpy(coop_door_view.current,s->current[1],sizeof(coop_door_view.current));
    memcpy(coop_door_view.limits,s->limits[1],sizeof(coop_door_view.limits));
    coop_door_view.old_x=coop_word(g_ram+0x1e5d);coop_door_view.old_y=coop_word(g_ram+0x1e60);
    return;
  }
  /* Runtime's earlier DFEE hook has adopted the entrant, before the original
   * instruction starts its native forced walk. This observer never supplies
   * a camera, authored bound, anchor, scene flag or admission result. */
  check(coop_door_view.queried && coop_context.current==1 && coop_context.anchor==1,
      "actual native door admits the remote entrant with existing authored view history");
  unsigned x=(unsigned)coop_door_view.view.x,y=(unsigned)coop_door_view.view.y;
  check(x!=coop_door_view.old_x || y!=coop_door_view.old_y,
      "real independent door approach separates entrant and old world camera origins");
  bool limits=true;static const unsigned targets[]={0x1e6e,0x1e70,0x1e78,0x1e7e};
  for(unsigned i=0;i<4;++i)limits&=coop_word(g_ram+0x1e66+i*2)==coop_door_view.current[i] &&
      coop_word(g_ram+targets[i])==coop_door_view.limits[i];
  printf("Native independent door adoption: roster=%u old=%u,%u entrant=%u,%u current=%u,%u previous=%u,%u limits=%u owner=%u\n",
      coop_context.players[0].character,coop_door_view.old_x,coop_door_view.old_y,x,y,
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e7a),coop_word(g_ram+0x1e7c),limits,coop_context.anchor);
  check(limits && coop_word(g_ram+0x1e5d)==x && coop_word(g_ram+0x1e7a)==x &&
      coop_word(g_ram+0x1e60)==y && coop_word(g_ram+0x1e7c)==y,
      "scripted remote entry adopts current and previous camera origins plus actual current and target limits");
  ++coop_door_view.seen;coop_door_view.active=0;
}
static void coop_door_entry_check(unsigned boss_kind) {
  if(!getenv("MMX2_DOOR_ENTRY_CHECK") && !getenv("MMX2_DOOR_EXPORT"))return;
  bool rejoin_probe=getenv("MMX2_SCRIPT_REJOIN_PROBE")!=NULL;
  bool zero_lock=getenv("MMX2_ZERO_DOOR_LOCK")!=NULL;
  bool handoff=getenv("MMX2_INDEPENDENT_DOOR_PROBE")!=NULL;
  bool prior_independent=X2CoopViewsIndependent();const char *prior_aspect=X2Display_GetFixedAspect();
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1;
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"native doorway fixture allocates");
  for(unsigned i=0;i<600;++i) {
    if(coop_context.players[1].status==X2_COOP_ALIVE && !g_ram[X2_COOP_BODY+2])break;
    frame(0);
  }
  check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "authored pre-door checkpoint enrolls both players");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"authored pre-door prerequisite saves");
  if(coop_context.players[0].character==X2_COOP_ZERO && getenv("MMX2_DOOR_EXPORT"))
    check(RtlSaveSnapshot(getenv("MMX2_DOOR_EXPORT")),"original pre-door prerequisite exports for peer crossing");
  if(!getenv("MMX2_DOOR_ENTRY_CHECK")) {free(saved);return;}
  if(!rejoin_probe && !zero_lock && coop_context.players[0].character==X2_COOP_X) {
    unsigned lives=g_ram[0x1fb3],boss=0;
    check(X2CoopRuntimeDetach() && X2Display_SetFixedAspect(handoff?"native":"21:9"),"stock doorway uses original X with the selected room view");
    for(unsigned i=0;i<720;++i) {
      g_ram[X2_COOP_BODY+0x27]=(uint8_t)((g_ram[X2_COOP_BODY+0x27]&128)|g_ram[0x1fd1]);
      frame(i<360?SNES_PAD_RIGHT:0);
    }
    for(unsigned d=0xd18;d<0x10d8;d+=64)
      if(g_ram[d] && g_ram[d+10]==boss_kind && !g_ram[d+11] && (g_ram[d+0x27]&127))boss=d;
    printf("stock wide doorway: boss=%04x camera=%u,%u player=%u,%u lives=%u/%u\n",boss,
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+X2_COOP_BODY+5),
        coop_word(g_ram+X2_COOP_BODY+8),g_ram[0x1fb3],lives);
    check(boss && g_ram[0x1fb3]==lives,"original single-player wide doorway streams its real boss without life loss");
    check(X2Display_SetFixedAspect(NULL) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets) &&
        RtlLoadSnapshotFromMemory(saved,n),"stock door comparison restores the original co-op checkpoint and adaptive view");
  }
  if(handoff) {
    check(interp_bridge_add_pre_opcode_hook(0x01dfc8,coop_door_view_observe) &&
        interp_bridge_add_pre_opcode_hook(0x01dfee,coop_door_view_observe),"independent door observes existing native admission and scripted entry boundaries");
    check(X2Display_SetFixedAspect("native"),"independent scripted entry uses the original native viewport");
  }
  for(unsigned scenario=0;scenario<(getenv("MMX2_VOLUNTARY_PREEMPT")?4u:3u);++scenario)for(unsigned seat=0;seat<2;++seat) {
    if(rejoin_probe && (scenario!=1 || seat!=1))continue;
    if(zero_lock && (scenario || seat!=zero))continue;
    if(handoff && (scenario || seat!=1))continue;
    unsigned blocked_join=0;
    check(RtlLoadSnapshotFromMemory(saved,n),"door entry case restores the same authored checkpoint");
    if(handoff) {
      X2CoopViewsConfigure(true);memset(&coop_door_view,0,sizeof(coop_door_view));coop_door_view.active=1;
      check(coop_context.anchor==0,"independent entrant starts remotely from the actual original world owner");
    }
    if(zero_lock)coop_zero_lock_prepare(zero,getenv("MMX2_ZERO_DOOR_LOCK"));
    unsigned other=seat^1,lives=g_ram[0x1fb3],replayed=0,transported=0,returned=0,last_phase=255,art[7]={0},preempted=0;
    bool living=scenario==0 || scenario==3;
    if(getenv("MMX2_SCENE_ART_PROBE"))coop_context.players[other].body[0x11]=
        (uint8_t)((coop_context.players[other].body[0x11]&~64u)|(seat?0:64));
    if(scenario==1 || scenario==3) {
      frame(0);
      for(unsigned i=0;i<180 && coop_context.players[other].status==X2_COOP_ALIVE;++i)
        frame(SNES_PAD_SELECT<<(other*12));
      check(coop_context.players[other].status==X2_COOP_ABSENT && coop_context.anchor==seat,
          "door sole-survivor case withdraws the partner through native input");
      if(scenario==3) {
        for(unsigned wait=0;wait<120 && coop_context.players[other].transport.phase;++wait)frame(0);
        check(!coop_context.players[other].transport.phase,"preempted-arrival prerequisite finishes real withdrawal");
        unsigned approach=0;
        for(;approach<240;++approach) {
          unsigned door=0;
          for(unsigned d=0x1518;d<0x1818;d+=48)if(g_ram[d] && g_ram[d+10]==7 && g_ram[d+11]==0x83)door=d;
          int gap=door?(int)coop_word(g_ram+door+5)-(int)coop_word(g_ram+X2_COOP_BODY+5):999;
          if(gap>=24 && gap<=48)break;
          frame(SNES_PAD_RIGHT<<(seat*12));
        }
        check(approach<240,"native walking reaches the original doorway before its entry trigger");
        frame((SNES_PAD_RIGHT<<(seat*12))|(SNES_PAD_SELECT<<(other*12)));
        check(coop_context.players[other].status==X2_COOP_ALIVE && coop_context.players[other].transport.phase==4,
            "real Select starts a safe arrival while the owner approaches the original door");
      }
    } else if(scenario==2) {
      /* Zero HP is only a fallen-partner prerequisite, not proof of a
       * particular death cause. The original life/door results are untouched. */
      uint8_t *b=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;
      b[0x27]&=128;
      for(unsigned i=0;i<30 && coop_context.players[other].status==X2_COOP_ALIVE;++i)frame(0);
      check(coop_context.players[other].status==X2_COOP_FALLEN && coop_context.anchor==seat,
          "door fallen-partner prerequisite leaves the living seat in control");
    }
    for(unsigned i=0;i<840;++i) {
      X2CoopPlayer *partner=&coop_context.players[other];
      if(!scenario && partner->transport.phase!=last_phase) {
        last_phase=partner->transport.phase;
        printf("native door beam: roster=%u entrant=%u frame=%u phase=%u tick=%u y=%d visible=%u current=%u\n",
            coop_context.players[0].character,seat,i,last_phase,partner->transport.tick,
            partner->transport.y,partner->body[0xe],coop_context.current);
      }
      if(scenario==3 && (partner->transport.phase==1 || partner->transport.phase==2))preempted=1;
      if(living && !transported && partner->transport.phase) {
        /* Distinct private resources are prerequisites during transport.
         * Returning must retain them rather than initialize a fresh player. */
        partner->body[0x27]=(uint8_t)((partner->body[0x27]&128)|5);
        partner->energy[1]=(uint8_t)((partner->energy[1]&192)|7);transported=1;
      }
      for(unsigned player=0;player<2;++player)if(coop_context.players[player].status==X2_COOP_ALIVE) {
        uint8_t *b=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
        if(b[0xe] && !(transported && !returned && player==other))
          b[0x27]=(uint8_t)((b[0x27]&128)|g_ram[0x1fd1]);
      }
      unsigned input=i<360?SNES_PAD_RIGHT<<(seat*12):0;
      bool requested=rejoin_probe && g_ram[0x1f28];if(requested)input|=SNES_PAD_SELECT;
      bool zero_locked=zero_lock && g_ram[0x1f28],zero_fire=zero_locked && (coop_zero_capsule_locked%48)<24;
      const uint8_t *zero_body=coop_hurt_body(zero);
      unsigned zero_action=zero_body[2],zero_forced=zero_body[0xa3],zero_combo=coop_context.players[zero].zero_combat.combo,zero_ready=coop_context.players[zero].zero_combat.ready;
      unsigned zero_bad_before=coop_zero_capsule_tagged+coop_zero_capsule_untagged+coop_zero_capsule_slash;
      if(zero_fire)input|=SNES_PAD_Y<<(zero*12);
      frame(input);
      if(zero_locked && g_ram[0x1f28]) {
        coop_zero_capsule_lock_sample(zero,zero_fire);
        if(!zero_bad_before && coop_zero_capsule_tagged+coop_zero_capsule_untagged+coop_zero_capsule_slash) {
          printf("Native Zero door forbidden attack: roster=%u zero=%u movie_sample=%u frame=%u requested=%u lock=%02x global=%02x action=%02x/%02x forced=%02x/%02x combo=%u ready=%u slash=%u tagged=%u offensive=%u\n",coop_context.players[0].character,zero,coop_zero_capsule_locked,i,zero_fire,g_ram[0x1f28],g_ram[0x1f24],zero_action,coop_hurt_body(zero)[2],zero_forced,coop_hurt_body(zero)[0xa3],zero_combo,zero_ready,coop_context.players[zero].zero_combat.slash,coop_zero_capsule_tagged,coop_zero_capsule_offensive);
          coop_combat_replay("actual forbidden script-entry saber state retains canonical rollback");
        }
      }
      if(requested && g_ram[0x1f28]) {
        ++blocked_join;
        if(coop_context.players[0].status!=X2_COOP_ABSENT || coop_context.anchor!=1)check(false,"P1 cannot rejoin or steal ownership during the actual P2 doorway script");
      }
      if(!scenario && getenv("MMX2_SCENE_ART_PROBE"))coop_scene_art_sample(other,art);
      if(transported && !returned && !partner->transport.phase && partner->body[0xe]) {
        check((partner->body[0x27]&127)==5 && (partner->energy[1]&63)==7,
            "door transport preserves the living partner's private HP and energy");returned=1;
      }
      if(!replayed && g_ram[0x1f28] && (!rejoin_probe || blocked_join)) {
        coop_combat_replay("active original door walk/camera script survives actual rollback");replayed=1;
      }
    }
    unsigned boss=0;
    for(unsigned d=0xd18;d<0x10d8;d+=64)
      if(g_ram[d] && g_ram[d+10]==boss_kind && !g_ram[d+11] && (g_ram[d+0x27]&127))boss=d;
    const uint8_t *a=coop_context.current==0?g_ram+X2_COOP_BODY:coop_context.players[0].body;
    const uint8_t *b=coop_context.current==1?g_ram+X2_COOP_BODY:coop_context.players[1].body;
    printf("native doorway: roster=%u case=%u entering=%u boss=%04x anchor=%u scene=%u/%u camera=%u,%u limits=%u..%u players=%u,%u/%u,%u locks=%u/%u\n",
        coop_context.players[0].character,scenario,seat,boss,coop_context.anchor,g_ram[0xd1],g_ram[0xd2],
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),
        coop_word(a+5),coop_word(a+8),coop_word(b+5),coop_word(b+8),g_ram[0x1f24],g_ram[0x1f4f]);
    if(!boss) {
      const unsigned pools[][3]={{0xd18,0x10d8,64},{0x1518,0x1818,48},{0x1818,0x1d18,32},{0x1d18,0x1e58,16}};
      for(unsigned pool=0;pool<4;++pool)for(unsigned d=pools[pool][0];d<pools[pool][1];d+=pools[pool][2])if(g_ram[d])
        printf("closed doorway object: pool=%u d=%04x kind=%02x sub=%02x mode=%u/%u xy=%u,%u\n",
            pool,d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8));
    }
    check(boss!=0,"either player can cross the original final doorway and trigger the real boss");
    if(zero_lock) {
      printf("Native Zero door lock decision: roster=%u zero=%u mode=%s positive=%u locked=%u requested=%u untagged=%u tagged=%u offensive=%u slash=%u owner=%u lives=%u/%u boss=%04x\n",coop_context.players[0].character,zero,getenv("MMX2_ZERO_DOOR_LOCK"),coop_zero_capsule_positive,coop_zero_capsule_locked,coop_zero_capsule_requested,coop_zero_capsule_untagged,coop_zero_capsule_tagged,coop_zero_capsule_offensive,coop_zero_capsule_slash,coop_context.anchor,g_ram[0x1fb3],lives,boss);
      check(coop_zero_capsule_locked>48 && coop_zero_capsule_requested && coop_zero_capsule_requested<coop_zero_capsule_locked && !g_ram[0x1f28],"real Zero-owned door script receives held and released Fire and finishes naturally");
      if(coop_zero_capsule_untagged || coop_zero_capsule_tagged || coop_zero_capsule_offensive || coop_zero_capsule_slash)coop_zero_door_lock_bad|=1u<<coop_context.players[0].character;
      coop_zero_door_lock_seen|=1u<<coop_context.players[0].character;
    }
    check(replayed && g_ram[0x1fb3]==lives && coop_context.players[seat].status==X2_COOP_ALIVE,
        "native doorway completes with a living owner and no team life charge");
    check(coop_context.players[other].status==(scenario==1?X2_COOP_ABSENT:scenario==2?X2_COOP_FALLEN:X2_COOP_ALIVE),
        "native doorway preserves the partner's living, withdrawn or fallen status");
    if(living)check(transported && returned,"original doorway parks and safely returns its living partner");
    if(scenario==3)check(preempted,"original door preempts a voluntary arrival and safely completes scripted transport");
    if(!scenario && getenv("MMX2_SCENE_ART_PROBE")) {
      printf("native door beam art: roster=%u entrant=%u character=%u phases=%02x poses=%02x samples=%u opaque=%u composed=%u replays=%02x facings=%u\n",
          coop_context.players[0].character,seat,coop_context.players[other].character,art[0],art[1],art[2],art[3],art[4],art[5],art[6]);
      check((art[0]&0x36)==0x36 && art[1]==127 && art[4]==4 && (art[5]&0x36)==0x36,
          "actual doorway qualifies all seven original poses, four visible beam phases and composed rollback");
    }
    if(living)for(unsigned player=0;player<2;++player) {
      const uint8_t *body=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
      unsigned x=coop_word(body+5),left=coop_word(g_ram+0x1e5d);
      check(body[0xe] && x>=left+12 && x+12<left+256,
          "both living players finish inside the original doorway without a stranded partner");
    }
    if(rejoin_probe) {
      check(blocked_join && !g_ram[0x1f28] && !g_ram[0x1f24] && coop_context.anchor==1,"real native script blocks P1 requests and then releases with P2 ownership intact");
      frame(0);frame(SNES_PAD_SELECT);
      check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[0].transport.phase==4,"fresh P1 Select can safely return after the native script releases");
      unsigned arrival=0;for(;arrival<180 && coop_context.players[0].transport.phase;++arrival) {
        coop_hurt_body(0)[0x28]=coop_hurt_body(1)[0x28]=128;frame(0);
        if(coop_context.players[0].transport.phase && coop_context.anchor!=1)check(false,"P1 arrival retains the released script owner until formation completes");
      }
      check(arrival<180 && coop_context.players[0].status==X2_COOP_ALIVE && g_ram[0x1fb3]==lives,"P1 finishes safe enrollment after the native scripted owner releases");
      printf("Native P1 script return: roster=%u blocked_updates=%u arrival=%u owner_after=%u lives=%u/%u\n",coop_context.players[0].character,blocked_join,arrival,coop_context.anchor,g_ram[0x1fb3],lives);
    }
    if(handoff) {
      check(coop_door_view.seen==1 && !coop_door_view.active && returned && !g_ram[0x1f28] && !g_ram[0x1f24],
          "actual remote doorway adopts its camera once, completes native scrolling and returns its living counterpart");
      coop_door_view_seen|=1u<<coop_context.players[0].character;
    }
    coop_combat_replay("native doorway ownership and boss arrival survive actual rollback");
  }
  if(handoff) {X2CoopViewsConfigure(prior_independent);check(X2Display_SetFixedAspect(prior_aspect),"independent doorway restores its caller's presentation policy");}
  check(RtlLoadSnapshotFromMemory(saved,n),"native doorway fixture restores its pre-door checkpoint");free(saved);
}

static unsigned coop_unlocked_weapons(void) {
  unsigned mask=0;
  for(unsigned i=0;i<8;++i)if(g_ram[0x1fbb+i*2]&64)mask|=1u<<i;
  return mask;
}
static void coop_boss_survivor_check(const void *ready,size_t n,unsigned boss) {
  const unsigned delays[]={0,10,100};
  for(unsigned victim=0;victim<2;++victim)for(unsigned timing=0;timing<3;++timing) {
    check(RtlLoadSnapshotFromMemory(ready,n),"boss survivor restores the actual live encounter");
    unsigned survivor=victim^1,lives=g_ram[0x1fb3],kind=g_ram[boss+10];
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      b[0x27]=(uint8_t)(128|(seat==victim?1:9));b[0x28]=seat==victim?0:128;
      coop_vehicle_energy(seat,seat==victim?7:10);
    }
    X2CoopContextCapture(&coop_context,g_ram);
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];
    for(unsigned seat=0;seat<2;++seat)memcpy(energy[seat],coop_context.players[seat].energy,sizeof(energy[seat]));
    unsigned damage_source=boss;
    if(kind==0x34 && coop_context.players[0].character==X2_COOP_ZERO && getenv("MMX2_BOSS_SURVIVOR_GRENADE")) {
      /* This native parent phase also omits contact in detached stock.
       * Reuse E31's original class0 hostile spawn descriptor, never its
       * damage/overlap/death result, while retaining the live native boss. */
      damage_source=0x1318;while(damage_source<0x1518 && g_ram[damage_source])damage_source+=64;
      check(damage_source<0x1518,"native boss survivor has an unused hostile projectile slot");
      memset(g_ram+damage_source,0,64);g_ram[damage_source]=1;
      coop_place(g_ram+damage_source,coop_word(g_ram+boss+5),coop_word(g_ram+boss+8)+14);
    }
    uint8_t reference_body[X2_COOP_BODY_BYTES];memcpy(reference_body,coop_context.players[victim].body,sizeof(reference_body));
    coop_damage_source_slot=damage_source;memset(coop_damage_source_calls,0,sizeof(coop_damage_source_calls));
    unsigned contact=0;
    for(;contact<240 && coop_context.players[victim].status==X2_COOP_ALIVE;++contact) {
      unsigned x=coop_word(g_ram+boss+5),y=coop_word(g_ram+boss+8);
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        unsigned px=x-(seat==victim?0:96),py=y+14;
        unsigned cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60);
        /* The intended victim must actually overlap the native boss.
         * Clamping it to an aiming lane can leave wall-climbing bosses
         * outside contact. Only the protected survivor uses that lane. */
        if(seat==survivor) {
          if(px<cx+24)px=cx+24;if(px>cx+208)px=cx+208;
          if(py<cy+24)py=cy+24;if(py>cy+208)py=cy+208;
        }
        coop_place(b,px,py);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        if(seat==survivor)b[0x28]=128;
      }
      frame(0);
    }
    const uint8_t *dead=victim==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[victim].body;
    if(damage_source!=boss)printf("native boss hostile source: roster=%u victim=%u slot=%04x class=%u damage=%u calls=%u/%u\n",
        coop_context.players[0].character,victim,damage_source,g_ram[damage_source+10],g_ram[damage_source+0x26],
        coop_damage_source_calls[0],coop_damage_source_calls[1]);
    printf("native boss contact fatality: roster=%u kind=%02x victim=%u updates=%u status=%u/%u HP=%u action=%02x/%02x y=%u bottom=%u lives=%u/%u damage=%u boss_xy=%u,%u\n",
        coop_context.players[0].character,kind,victim,contact,coop_context.players[0].status,coop_context.players[1].status,
        dead[0x27]&127,dead[2],dead[3],coop_word(dead+8),coop_word(g_ram+0x1e6c)+256,g_ram[0x1fb3],lives,g_ram[boss+0x26],coop_word(g_ram+boss+5),coop_word(g_ram+boss+8));
    if(contact==240)printf("native boss contact guards: roster=%u victim=%u global=%02x body_88=%02x body_8a=%02x body_28=%02x body_30=%02x body_6b=%02x body_box=%04x boss_box=%04x boss_visible=%u player_xy=%u,%u\n",
        coop_context.players[0].character,victim,g_ram[0x1f1d],dead[0x88],dead[0x8a],dead[0x28],dead[0x30],dead[0x6b],
        coop_word(dead+0x20),coop_word(g_ram+boss+0x20),g_ram[boss+0xe],coop_word(dead+5),coop_word(dead+8));
    if(contact==240 && getenv("MMX2_BOSS_PARENT_REFERENCE")) {
      printf("native parent contact execution: stock=0 roster=%u victim=%u calls=%u/%u HP=%u\n",
          coop_context.players[0].character,victim,coop_damage_source_calls[0],coop_damage_source_calls[1],dead[0x27]&127);
      check(RtlLoadSnapshotFromMemory(ready,n) && X2CoopRuntimeDetach(),"failed parent-contact reference restores and detaches the same boss phase");
      /* Native stock has one body. Project the actual failed victim's
       * prepared body, even when the teammate owned the co-op world. */
      memcpy(g_ram+X2_COOP_BODY,reference_body,sizeof(reference_body));
      g_ram[X2_COOP_BODY+0x27]=129;g_ram[X2_COOP_BODY+0x28]=0;
      for(unsigned i=0;i<X2_COOP_ENERGY_BYTES;++i)g_ram[X2_COOP_ENERGY+i]=(uint8_t)(energy[victim][i]|((i&1)?0xc0:0));
      memset(coop_damage_source_calls,0,sizeof(coop_damage_source_calls));
      unsigned elapsed=0;
      for(;elapsed<240 && (g_ram[X2_COOP_BODY+0x27]&127);++elapsed) {
        uint8_t *b=g_ram+X2_COOP_BODY;
        coop_place(b,coop_word(g_ram+boss+5),coop_word(g_ram+boss+8)+14);
        memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);frame(0);
      }
      printf("native parent contact execution: stock=1 roster=%u victim=%u calls=%u/%u HP=%u frames=%u boss_phase=%u/%u/%u player=%u,%u boss=%u,%u\n",
          coop_context.players[0].character,victim,coop_damage_source_calls[0],coop_damage_source_calls[1],g_ram[X2_COOP_BODY+0x27]&127,
          elapsed,g_ram[boss+1],g_ram[boss+2],g_ram[boss+3],coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),
          coop_word(g_ram+boss+5),coop_word(g_ram+boss+8));
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(ready,n),
          "failed native parent reference returns to its original co-op prerequisite");
    }
    if(damage_source!=boss)check(coop_damage_source_calls[victim]>0,
        "the initialized original hostile projectile actually tests the fatal victim");
    coop_damage_source_slot=0;
    check(contact<240 && !(dead[0x27]&127) && dead[2]==0x0c &&
        coop_word(dead+8)<coop_word(g_ram+0x1e6c)+240 &&
        coop_context.players[victim].status==X2_COOP_FALLEN &&
        coop_context.players[survivor].status==X2_COOP_ALIVE && coop_context.anchor==survivor && g_ram[0x1fb3]==lives,
        "real native hostile contact kills only the injured teammate and transfers ordinary ownership without charging a life");
    coop_combat_replay("actual boss contact death and survivor ownership survive rollback");
    unsigned hp=g_ram[boss+0x27]&127,hit=0,death_phase=255,death_visible=0;
    for(unsigned tick=0;tick<delays[timing]+900;++tick) {
      uint8_t *b=survivor==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[survivor].body;
      unsigned x=coop_word(g_ram+boss+5),y=coop_word(g_ram+boss+8);
      unsigned px=x-64,py=y+14,cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60);
      if(px<cx+24)px=cx+24;if(px>cx+208)px=cx+208;
      if(py<cy+24)py=cy+24;if(py>cy+208)py=cy+208;
      coop_place(b,px,py);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);b[0x28]=128;
      unsigned attack=tick>=delays[timing]?(tick-delays[timing])%12:12;
      frame((attack==0?SNES_PAD_RIGHT:attack==1?SNES_PAD_Y:0)<<(survivor*12));
      dead=victim==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[victim].body;
      check(g_ram[0x1fb3]==lives && coop_context.players[victim].status==X2_COOP_FALLEN &&
          coop_context.players[survivor].status==X2_COOP_ALIVE && coop_context.anchor==survivor,
          "native boss death tail retains its living survivor, fallen teammate, ownership and team lives");
      if((g_ram[boss+0x27]&127)<hp) {hit=tick+1;death_phase=dead[3];death_visible=dead[0x0e];break;}
    }
    printf("native boss survivor attack: roster=%u kind=%02x victim=%u survivor=%u delay=%u hit=%u HP=%u->%u dead_phase=%u visible=%u lives=%u/%u\n",
        coop_context.players[0].character,kind,victim,survivor,delays[timing],hit,hp,g_ram[boss+0x27]&127,
        death_phase,death_visible,g_ram[0x1fb3],lives);
    check(hit && g_ram[boss] && g_ram[boss+10]==kind && (g_ram[boss+0x27]&127)<hp,
        "survivor's actual native projectile still damages the current boss across teammate death");
    X2CoopContextCapture(&coop_context,g_ram);
    for(unsigned seat=0;seat<2;++seat)check(!memcmp(energy[seat],coop_context.players[seat].energy,sizeof(energy[seat])),
        "boss death and survivor attacks retain both private weapon inventories");
    coop_combat_replay("survivor boss damage and completed native death state survive actual rollback");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"boss survivor qualification restores its original living encounter");
}
static unsigned coop_original_stage_award;
static int coop_original_stage_lives;
static uint64_t coop_original_password_pixels;
#include "mmx_coop_zero_finalhit_test.inc"
#include "mmx_coop_capture_child_test.inc"
#include "mmx_coop_crystal_trap_test.inc"
#include "mmx_coop_zero_capture_lock_test.inc"
#include "mmx_coop_height_landing_test.inc"
#include "mmx_coop_height_return_test.inc"
#include "mmx_coop_machine_rider_test.inc"
static void coop_boss_check(bool rematch) {
  if(!getenv("MMX2_BOSS_CHECK"))return;
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*ready=malloc(cap),*expected=malloc(cap);
  unsigned saved_enemy=coop_enemy;
  int source_extra=g_ws_extra;
  check(saved && ready && expected,"original boss encounter fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"original boss encounter fixture saves");
  for(unsigned i=0;i<30;++i)frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
  size_t en=RtlNetplaySnapshotToMemory(expected,cap);
  check(en && RtlLoadSnapshotFromMemory(saved,n),"source stage replay reference returns to its checkpoint");
  unsigned before_weapons=coop_unlocked_weapons();
  bool stock_arrival=rematch && getenv("MMX2_REMATCH_STOCK_ARRIVAL");
  if(stock_arrival)check(X2CoopRuntimeDetach(),"rematch arrival reference uses original single-player ownership");
  unsigned rematch_flag=2,rematch_checkpoint=3,rematch_kind=0x23;
  const char *rematch_case=getenv("MMX2_REMATCH_BOSS");
  if(rematch && rematch_case)check(sscanf(rematch_case,"%u,%x,%x",&rematch_checkpoint,&rematch_kind,&rematch_flag)==3 &&
      rematch_checkpoint>=2 && rematch_checkpoint<=9 && rematch_kind<=255 && rematch_flag && rematch_flag<=128 &&
      !(rematch_flag&(rematch_flag-1)),"native rematch checkpoint/class/victory bit is bounded");
  if(rematch)check(!(g_ram[0x1fd9]&rematch_flag),"selected native rematch result starts unset");
  else check(!before_weapons,"ordinary first-victory fixture starts without awarded weapons");
  /* The rematch reuses the stock encounter check's prior-victory prerequisite.
   * Ordinary first victory supplies none. Boss/live/result fields are untouched. */
  memset(g_ram+0x1f00,0,0x50);
  if(rematch)for(unsigned d=0x1fba;d<0x1fca;d+=2) {g_ram[d]=0;g_ram[d+1]=0xdc;}
  /* Original directory06:A4C5, resolved by00:E690 with DB06. Stage1 is
   * the junkyard; stage2's third checkpoint is the next normal-room candidate.
   * Its actual class23 encounter and original reward must qualify below. */
  unsigned checkpoint=rematch?rematch_checkpoint:2,stage=rematch?12:2,boss_kind=rematch?rematch_kind:0x23;
  bool machine=getenv("MMX2_MACHINE_RIDER_PROBE")!=NULL;
  const char *encounter=getenv("MMX2_STAGE_BOSS");
  if(!rematch && encounter)check(sscanf(encounter,"%u,%u,%x",&stage,&checkpoint,&boss_kind)==3 &&
      ((stage>=1 && stage<=8) || (machine && stage==10 && checkpoint==1 && boss_kind==0x61)) &&
      checkpoint<10 && boss_kind<=255,"native stage/checkpoint/boss fixture is bounded");
  /* Stage12 is fortress variant3. A room checkpoint is not a fortress
   * variant: value5 incorrectly selects native player action44 at08:950E. */
  g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=(uint8_t)stage;g_ram[0x1fae]=rematch?3:machine?1:0;
  g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=(int)checkpoint;
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"original checkpoint prerequisite hook registers");
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  for(unsigned i=0;i<3000 && (g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++i)frame(0);
  check(coop_checkpoint<0 && g_ram[0x1fb4]==checkpoint,"original boss loader selects its authored checkpoint");
  if(getenv("MMX2_WEATHER_CHECK")) {check(!rematch && stage==2 && !checkpoint,"weather check reuses the original stage2 entry loader");coop_weather_check();goto restore_source;}
  if(machine) {
    check(!rematch && stage==10 && checkpoint==1 && boss_kind==0x61,
        "machine-only early setup selects its authored original checkpoint");
    unsigned native_machine=coop_machine_checkpoint_prepare();
    if(coop_human_scene_export("machine-platform")) {
      /* Both bodies have16 actual released support updates on the real
       * item17 platforms. Leave the machine/cannons intact for human play. */
      check(RtlLoadSnapshotFromMemory(saved,n),"human machine source restores its original caller");
      coop_checkpoint=-1;coop_enemy=saved_enemy;free(saved);free(ready);free(expected);return;
    }
    size_t mn=RtlSaveSnapshotToMemory(ready,cap);check(mn,"actual living authored-platform source saves before generic boss approach");
    coop_machine_rider_check(ready,mn,native_machine);goto restore_source;
  }
  if(!rematch) {coop_door_entry_check(boss_kind);if(getenv("MMX2_SCRIPT_REJOIN_PROBE") || getenv("MMX2_ZERO_DOOR_LOCK") || getenv("MMX2_INDEPENDENT_DOOR_PROBE"))goto restore_source;}
  unsigned door_seeded=0,door_returned=0,door_seat=0;
  for(unsigned i=0;i<840;++i) {
    /* Keep the disposable shooters alive during this long prerequisite,
     * as the stock encounter check does. Boss/result state stays original. */
    for(unsigned player=0;player<2;++player) {
      uint8_t *body=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
      if(!(door_seeded && !door_returned && player==door_seat))
        body[0x27]=(uint8_t)((body[0x27]&128)|g_ram[0x1fd1]);
    }
    unsigned approach=0;
    if(i>=120 && i<360) {
      approach=SNES_PAD_RIGHT;
      bool p1_entry=getenv("MMX2_P1_BOSS_ENTRY") || (getenv("MMX2_ZERO_CAPTURE_LOCK") && coop_context.players[0].character==X2_COOP_ZERO);
      if(!p1_entry || i>=152)approach|=SNES_PAD_RIGHT<<12;
    }
    frame(approach);
    if(!rematch && stage==8) {
      if(!X2CoopRuntimeStateSave(ready,cap))check(false,"native scene return observation serializes");
      unsigned scene=ready[X2CoopContextSize()+180]; /* X2RSv10 lifecycle.scene */
      if(scene && !door_seeded) {
        door_seat=((scene&127)-1)^1;X2CoopPlayer *p=&coop_context.players[door_seat];
        check(p->status==X2_COOP_ALIVE && p->transport.phase,"authored stage8 door transports its living partner");
        p->body[0x27]=(uint8_t)((p->body[0x27]&128)|5);
        p->energy[1]=(uint8_t)((p->energy[1]&192)|7);door_seeded=1;
        coop_combat_replay("authored stage8 parked ownership and private resources survive actual rollback");
      }
      if(door_seeded && !door_returned && !scene) {
        const X2CoopPlayer *p=&coop_context.players[door_seat];
        check(p->status==X2_COOP_ALIVE && p->body[0xe] && (p->body[0x27]&127)==5 && (p->energy[1]&63)==7,
            "authored airborne door return restores the visible partner with private HP and energy");
        printf("native airborne door return: roster=%u seat=%u frame=%u xy=%u,%u hp=%u energy=%u\n",
            coop_context.players[0].character,door_seat,i,coop_word(p->body+5),coop_word(p->body+8),p->body[0x27]&127,p->energy[1]&63);
        door_returned=1;coop_combat_replay("authored airborne door return and resumed physics survive actual rollback");
      }
    }
  }
  if(!rematch && stage==8)check(door_seeded && door_returned,"authored stage8 scene returns its living partner before boss qualification");
  if(!rematch && stage==7) {
    unsigned approach=0;
    for(;approach<120 && coop_context.players[1].status==X2_COOP_ABSENT;++approach) {
      g_ram[X2_COOP_BODY+0x27]=(uint8_t)((g_ram[X2_COOP_BODY+0x27]&128)|g_ram[0x1fd1]);
      frame(SNES_PAD_RIGHT);
    }
    printf("native stage7 enrollment approach: frames=%u seats=%u/%u player=%u,%u\n",approach,
        coop_context.players[0].status,coop_context.players[1].status,
        coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8));
  }
  unsigned boss=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d]) {
    if(!rematch)printf("ordinary boss-room actor: stage=%u checkpoint=%u slot=%04x class=%02x sub=%02x mode=%u/%u xy=%u,%u hp=%u box=%04x\n",
        stage,checkpoint,d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram[d+0x27]&127,coop_word(g_ram+d+0x20));
    /* Native level parents use subtype0; class38's subtype2 child also has
     * HP, so selecting the last live class match would test the wrong actor. */
    if(g_ram[d+10]==boss_kind && !g_ram[d+11])boss=d;
  }
  /* Some original intros have several physical bounces before filling the
   * health bar. Wait for native battle mode/full HP, never seed those fields.
   * Already-ready encounters retain their established840-frame setup. */
  unsigned intro=0;
  for(;boss && g_ram[boss] && intro<1800 && (g_ram[boss+1]!=2 || (g_ram[boss+0x27]&127)!=32);++intro) {
    for(unsigned player=0;player<2;++player)if(coop_context.players[player].status==X2_COOP_ALIVE) {
      uint8_t *body=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
      body[0x27]=(uint8_t)((body[0x27]&128)|g_ram[0x1fd1]);
    }
    frame(0);
  }
  if(boss)printf("native boss intro ready: kind=%02x extra=%u mode=%u/%u/%u hp=%u\n",
      boss_kind,intro,g_ram[boss+1],g_ram[boss+2],g_ram[boss+3],g_ram[boss+0x27]&127);
  printf("native boss prerequisite: rematch=%u stage=%u checkpoint=%u boss=%04x active=%u seats=%u/%u camera=%u,%u\n",
      rematch,g_ram[0x1fad],g_ram[0x1fb4],boss,X2CoopRuntimeActive(),coop_context.players[0].status,coop_context.players[1].status,
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
  if(!boss || !g_ram[boss] || g_ram[boss+1]!=2 || (g_ram[boss+0x27]&127)!=32 ||
      (!stock_arrival && coop_context.players[1].status!=X2_COOP_ALIVE)) {
    const char *prefix=getenv("MMX2_COOP_SCREENSHOT");char path[1024];
    if(prefix) {snprintf(path,sizeof(path),"%s.arrival-failure.ppm",prefix);coop_vehicle_picture(path);}
    printf("rematch arrival state: stock=%u boss_xy=%u,%u flags=%02x/%02x/%02x locks=%02x/%02x/%02x/%02x bounds=%u/%u/%u/%u\n",
        stock_arrival,coop_word(g_ram+boss+5),coop_word(g_ram+boss+8),g_ram[boss],g_ram[boss+0x0e],g_ram[boss+0x26],
        g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f45],g_ram[0x1f63],coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c));
    for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && g_ram[d+10]==0x45)
      printf("rematch native height floor: slot=%04x mode=%u/%u phase=%u owner_support=%02x map_at_owner=%u/%u/%u\n",
          d,g_ram[d+1],g_ram[d+2],g_ram[0x1f57],g_ram[X2_COOP_BODY+0x2c],
          g_ram[0x6b00+(((g_ram[X2_COOP_BODY+5]>>1)+g_ram[0x1f57])&127)],
          g_ram[0x6b00+((((g_ram[X2_COOP_BODY+5]+32)>>1)+g_ram[0x1f57])&127)],
          g_ram[0x6b00+((((g_ram[X2_COOP_BODY+5]-32)>>1)+g_ram[0x1f57])&127)]);
    for(unsigned seat=0;seat<(stock_arrival?1u:2u);++seat) {
      const uint8_t *b=stock_arrival || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      printf("rematch arrival body: seat=%u status=%u action=%02x/%02x flags=%02x/%02x/%02x pos=%u,%u hp=%u terrain=%d\n",
          seat,coop_context.players[seat].status,b[2],b[3],b[1],b[0x6e],b[0xa3],coop_word(b+5),coop_word(b+8),b[0x27]&127,
          X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(b+5),coop_word(b+8)+16));
    }
  }
  check(boss && g_ram[boss] && g_ram[boss+10]==boss_kind && g_ram[boss+1]==2 &&
      (g_ram[boss+0x27]&127)==32 && !(g_ram[0x1fd9]&(rematch?rematch_flag:2)),"original checkpoint spawns its living native boss without completing it");
  if(stock_arrival) {
    check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original arrival reference restores co-op attachment");
    goto restore_source;
  }
  check(X2CoopRuntimeActive() && coop_context.players[0].status==X2_COOP_ALIVE &&
      coop_context.players[1].status==X2_COOP_ALIVE,"both shooters survive the authored boss arrival prerequisite");
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn>0,"live native boss prerequisite saves");
  if(getenv("MMX2_HEIGHT_LANDING_PROBE")) {check(!rematch && stage==8 && boss_kind==0x3c,"late landing check reuses the qualified native stage8 height-map arena");coop_height_landing_check(ready,rn);goto restore_source;}
  if(getenv("MMX2_HEIGHT_RETURN_PROBE")) {check(!rematch && stage==8 && boss_kind==0x3c,"moving-floor return reuses the qualified original class45 arena");coop_height_return_check(ready,rn);goto restore_source;}
  if(getenv("MMX2_CHARGED_MINE_BOSS_PROBE")) {coop_charged_mine_check(ready,rn,boss);goto restore_source;}
  if(getenv("MMX2_CAPTURE_CHILD_PROBE")) {check(!rematch && boss_kind==0x34,"actual capture-child check selects its established native parent");coop_capture_child_check(ready,rn,boss);goto restore_source;}
  if(getenv("MMX2_CRYSTAL_TRAP_PROBE")) {check(!rematch && stage==6 && checkpoint==3 && boss_kind==0x1d,"personal trap reuses the actual stage6 parent and checkpoint");coop_crystal_trap_check(ready,rn,boss);goto restore_source;}
  if(getenv("MMX2_ZERO_CAPTURE_LOCK")) {check(!rematch && boss_kind==0x34,"Zero fire lock selects the qualified native capture parent");coop_zero_capture_lock_check(ready,rn,boss);goto restore_source;}
  if(getenv("MMX2_ZERO_FIRELOCK_PROBE")) {check(!rematch && boss_kind==0x38,"actual Zero fire-lock check selects the established native Flame Stag parent");coop_zero_firelock_check(ready,rn,boss);goto restore_source;}
  if(getenv("MMX2_BUBBLE_BOSS_PROBE")) {coop_bubble_owner_check(boss);goto restore_source;}
  if(getenv("MMX2_SHARED_BOSS_HIT_PROBE")) {coop_shared_hit_check(ready,rn,boss);goto restore_source;}
  if(getenv("MMX2_ZERO_FINALHIT_PROBE")) {
    check(!rematch && stage==1 && boss_kind==0x3b,"Zero scripted-hit probe selects the actual original multi-form stage");
    coop_zero_scripted_hit_check(ready,rn,boss);goto restore_source;
  }
  if(getenv("MMX2_BOSS_SURVIVOR_PROBE")) {coop_boss_survivor_check(ready,rn,boss);goto restore_source;}
  if(getenv("MMX2_GIGA_BOSS_PROBE")) {coop_giga_target_check(ready,rn,boss);goto restore_source;}
  bool reference=!rematch && (!coop_original_stage_award || getenv("MMX2_WEAPON_DEMO_PROBE"));
  unsigned first_boss=boss;
  unsigned references=reference?2:0;
  for(unsigned step=0;step<3+references;++step) {
    boss=first_boss;
    bool stock=step<references;
    unsigned scenario=stock?(step?2:0):step-references,seat=stock || scenario==0?0:1;
    if(getenv("MMX2_WEAPON_DEMO_PROBE") && scenario!=2)continue;
    if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original reward reference restores co-op attachment");
    check(RtlLoadSnapshotFromMemory(ready,rn),"boss damage case restores the same native encounter");
    if(stock)check(X2CoopRuntimeDetach(),"specific reward reference uses the original single-player game");
    /* One HP is a kill prerequisite only. The native projectile, defeat
     * routine and return script must set the victory result themselves. */
    /* Class3B has two original forms:03:ABEE changes to state4 below12 HP,
     * then03:B05D raises HP to12. One-HP setup would merely trigger that
     * transformation.03:B2A7 later spawns class4B with the remaining HP and
     * deletes3B. Follow that actual successor and fight both forms. */
    bool full_fight=scenario==2 && boss_kind==0x3b;
    if(scenario==2 && !full_fight)g_ram[boss+0x27]=1;
    unsigned lives=g_ram[0x1fb3],hp=g_ram[boss+0x27]&127,elapsed=0,damaged=0,fight_kind=boss_kind,transformed=0;
    /* Original03:B9AC starts class3C's224-tick submerged invulnerability. */
    /* Original rematch phases/shot alignment can outlast a short probe.
     * Observe them without supplying immunity or actor-state results. */
    unsigned attack_budget=full_fight?7200u:900u;
    for(;elapsed<attack_budget && (full_fight?
        g_ram[boss] && g_ram[boss+10]==fight_kind && (g_ram[boss+0x27]&127):
        (g_ram[boss+0x27]&127)==hp);++elapsed) {
      unsigned x=coop_word(g_ram+boss+5),y=coop_word(g_ram+boss+8);
      for(unsigned player=0;player<(stock?1u:2u);++player) {
        uint8_t *body=stock || player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
        unsigned px=x-(player==seat?64:112),py=y+14;
        unsigned cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60);
        if(px<cx+24)px=cx+24;if(px>cx+208)px=cx+208;
        if(py<cy+24)py=cy+24;if(py>cy+208)py=cy+208;
        coop_place(body,px,py);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);
        body[0x27]=(uint8_t)((body[0x27]&128)|g_ram[0x1fd1]);
      }
      unsigned pad=elapsed%12==0?SNES_PAD_RIGHT:elapsed%12==1?SNES_PAD_Y:0;
      unsigned previous_hp=g_ram[boss+0x27]&127;
      frame(pad<<(seat*12));
      damaged+=(g_ram[boss+0x27]&127)<previous_hp;
      if(full_fight && !transformed && !g_ram[boss]) {
        unsigned successor=0;
        for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4b && (g_ram[d+0x27]&127))successor=d;
        check(successor!=0,"original cocoon hands its live HP to the authored second-form actor");
        printf("native boss handoff: stock=%u roster=%u seat=%u frame=%u from=%04x to=%04x class=4b hp=%u\n",
            stock,coop_context.players[0].character,seat,elapsed,boss,successor,g_ram[successor+0x27]&127);
        boss=successor;fight_kind=0x4b;transformed=1;
      }
    }
    unsigned shots=0;const uint8_t *pool=stock || seat==coop_context.current?g_ram+X2_COOP_SHOTS:coop_context.players[seat].shots;
    for(unsigned slot=0;slot<X2_COOP_SHOT_BYTES;slot+=64)shots+=pool[slot]!=0;
    printf("native boss damage: rematch=%u stock=%u roster=%u seat=%u hp=%u->%u frames=%u live=%u class=%02x mode=%u/%u result=%02x shots=%u\n",
        rematch,stock,coop_context.players[0].character,seat,hp,g_ram[boss+0x27]&127,elapsed,g_ram[boss],g_ram[boss+10],g_ram[boss+1],g_ram[boss+2],g_ram[0x1fd9],shots);
    if(!damaged && (g_ram[boss+0x27]&127)==hp) {
      const uint8_t *b=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      printf("native boss blocked shooter: seat=%u character=%u owner=%u status=%u action=%02x/%02x body_flags=%02x/%02x/%02x/%02x weapon=%u input=%02x/%02x xy=%u,%u locks=%02x/%02x/%02x/%02x\n",
          seat,coop_context.players[seat].character,coop_context.anchor,coop_context.players[seat].status,b[2],b[3],b[0x6e],b[0xa3],b[0x87],b[0x0e],b[0x33],b[0x37],b[0x3b],coop_word(b+5),coop_word(b+8),g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f45],g_ram[0x1f63]);
    }
    check(full_fight?damaged!=0:g_ram[boss] && g_ram[boss+10]==boss_kind && (g_ram[boss+0x27]&127)<hp,
        "either player can damage the real native boss");
    if(full_fight)check(transformed,"native multi-form fight reaches the real successor before claiming defeat");
    coop_combat_replay("native boss damage and shot ownership survive actual rollback");
    if(scenario==2) {
      check(!(g_ram[boss+0x27]&127),"real native projectile supplies the boss killing blow");
      if(!rematch && stage==3)for(unsigned player=0;player<(stock?1u:2u);++player) {
        /* Enemy-relative aiming can park a disposable shooter below the
         * floor at this kill phase. Qualify result flow from actual clear
         * ground; this is not a pit/death or normal-route acceptance. */
        uint8_t *body=stock || player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
        uint16_t x,y;unsigned character=stock?X2_COOP_X:coop_context.players[player].character;
        check(X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,character,&x,&y),
            "native stage3 result prerequisite has verified clear ground");
        printf("native victory landing: stock=%u roster=%u seat=%u from=%u,%u feet=%d to=%u,%u\n",
            stock,coop_context.players[0].character,player,coop_word(body+5),coop_word(body+8),
            X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
                              (int)coop_word(body+5),(int)coop_word(body+8)+16),x,y);
        coop_place(body,x,y);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);
      }
      unsigned result_mode=~0u,exit_mode=~0u,visible_suspended_zero=0,departure_samples=0,departure_poses=0;
      bool departure_replay=false;
      bool exit_capture[2]={false,false};
      for(unsigned i=0;i<1200;++i) {
        frame(0);
        if(getenv("MMX2_WEAPON_DEMO_PROBE")) {
          if(!stock && coop_context.players[coop_context.current].character==X2_COOP_ZERO && (g_ram[0x9da]==0x1e || g_ram[0x9da]==0x18 || g_ram[0xd2]==8)) {
            unsigned active=X2CoopRuntimeActive(),planes=0;
            for(size_t obj=0;obj<g_ppu->extraObjectCount;++obj)planes+=g_ppu->extraObjects[obj].oamSlot==127;
            unsigned state=g_ram[0x9db]|(unsigned)g_ram[0xa47]<<8|active<<16|(unsigned)g_ram[0x9e6]<<24;
            bool visible=g_ram[0x9e6] && coop_word(g_ram+0x9e0)>=coop_word(g_ram+0x1e60) &&
                coop_word(g_ram+0x9e0)<coop_word(g_ram+0x1e60)+224;
            visible_suspended_zero+=visible && !active;
            if(visible && !active && g_ram[0xd2]==8 && g_ram[0x9da]==0x1a) {
              coop_zero_stage_departure_art(&departure_samples,&departure_poses);
              if(!departure_replay && (g_ram[0x9ef]&127)==0x3e) {
                departure_replay=true;coop_combat_replay("native Zero departure pixels and ownership survive actual rollback");
              }
            }
            if(state!=exit_mode || g_ram[0xd2]==8) {
              exit_mode=state;const X2ZeroAnimation *za=&coop_context.players[coop_context.current].zero_animation;
              printf("native Zero exit art: roster=%u tick=%u mode=%u/%u action=%02x/%02x xy=%u,%u camera=%u,%u group=%02x pose=%02x sequence=%02x visible=%u active=%u planes=%u zero=%u/%u\n",
                  coop_context.players[0].character,i,g_ram[0xd1],g_ram[0xd2],g_ram[0x9da],g_ram[0x9db],
                  coop_word(g_ram+0x9dd),coop_word(g_ram+0x9e0),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),
                  g_ram[0x9ee],g_ram[0x9ef],g_ram[0xa47],visible,active,planes,za->valid,za->pose);
            }
            if(visible && !exit_capture[active] && getenv("MMX2_COOP_SCREENSHOT")) {
              char path[1024];exit_capture[active]=true;
              snprintf(path,sizeof(path),"%s.exit-active%u-roster%u.sav",getenv("MMX2_COOP_SCREENSHOT"),active,coop_context.players[0].character);
              check(RtlSaveSnapshot(path),"native Zero exit visual prerequisite exports");
              snprintf(path,sizeof(path),"%s.exit-active%u-roster%u.ppm",getenv("MMX2_COOP_SCREENSHOT"),active,coop_context.players[0].character);coop_vehicle_picture(path);
            }
          }
          unsigned mode=g_ram[0xd1]|(unsigned)g_ram[0xd2]<<8|(unsigned)g_ram[0xd3]<<16;
          if(mode!=result_mode || i==1199) {
            result_mode=mode;
            printf("native weapon result probe: stock=%u roster=%u tick=%u mode=%u/%u/%u native=%02x/%02x/%02x weapon=%02x demo=%02x/%02x active=%u anchor=%u actions=%04x/%04x/%04x\n",
                stock,coop_context.players[0].character,i,g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],
                g_ram[0x9d9],g_ram[0x9da],g_ram[0x9db],g_ram[0xa0b],g_ram[0x1f45],g_ram[0x1f63],X2CoopRuntimeActive(),coop_context.anchor,
                coop_word(g_ram+0xa0e),coop_word(g_ram+0xa10),coop_word(g_ram+0xa12));
          }
          if(i==1199) {
            printf("native Zero exit visibility: roster=%u suspended_visible_updates=%u original_samples=%u pose_mask=%02x rollback=%u\n",
                coop_context.players[0].character,visible_suspended_zero,departure_samples,departure_poses,departure_replay);
            if(!stock && coop_context.players[coop_context.anchor].character==X2_COOP_ZERO)
              check(departure_samples>=7 && departure_poses==127 && departure_replay,
                  "native Zero stage departure retains all seven original beam poses and actual rollback");
            check(!rematch && g_ram[0xd1]==4 && g_ram[0xd2]==10 && g_ram[0xd3]==4 &&
                !g_ram[0x9d9] && !g_ram[0x1f63] && !X2CoopRuntimeActive(),
                "ordinary native stage clear reaches password without a recorded player demonstration");
            uint64_t pixels=UINT64_C(14695981039346656037);
            for(unsigned y=0;y<224;++y)for(unsigned x=0;x<(unsigned)(256+g_ppu->extraLeftRight*2);++x) {
              const uint8_t *pixel=g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4;
              for(unsigned c=0;c<3;++c) {pixels^=pixel[c];pixels*=UINT64_C(1099511628211);}
            }
            if(stock)coop_original_password_pixels=pixels;
            printf("native password pixels: stock=%u roster=%u size=%ux224 hash=%016llx original=%016llx\n",
                stock,coop_context.players[0].character,(unsigned)(256+g_ppu->extraLeftRight*2),
                (unsigned long long)pixels,(unsigned long long)coop_original_password_pixels);
            printf("native password progress: upgrades=%02x hearts=%02x weapons=%02x special=%02x\n",
                g_ram[0x1fd0],g_ram[0x1fd3],coop_unlocked_weapons(),g_ram[0x1fb1]);
            check(pixels==coop_original_password_pixels,"ordinary co-op password display exactly matches the earned original result");
            coop_combat_replay("native password continuation survives actual rollback without resuming co-op projection");
          }
          if(i==1199 && !stock && getenv("MMX2_COOP_SCREENSHOT")) {
            char path[1024];snprintf(path,sizeof(path),"%s.result-roster%u.sav",getenv("MMX2_COOP_SCREENSHOT"),coop_context.players[0].character);
            check(RtlSaveSnapshot(path),"native weapon-result prerequisite exports");
            snprintf(path,sizeof(path),"%s.result-roster%u.ppm",getenv("MMX2_COOP_SCREENSHOT"),coop_context.players[0].character);coop_vehicle_picture(path);
          }
        }
      }
      printf("native boss return: rematch=%u roster=%u flags=%02x checkpoint=%u lives=%u/%u seats=%u/%u scene=%u/%u\n",
          rematch,coop_context.players[0].character,g_ram[0x1fd9],g_ram[0x1fb4],g_ram[0x1fb3],lives,
          coop_context.players[0].status,coop_context.players[1].status,g_ram[0xd1],g_ram[0xd2]);
      if(rematch)check((g_ram[0x1fd9]&rematch_flag) && g_ram[0x1fb4]==1,"native boss defeat records its own victory bit and returns to the rematch hub");
      else if(stock) {
        coop_original_stage_award=coop_unlocked_weapons()&~before_weapons;
        coop_original_stage_lives=(int)g_ram[0x1fb3]-(int)lives;
        printf("original specific reward: mask=%02x lives_delta=%d scene=%u/%u\n",
            coop_original_stage_award,coop_original_stage_lives,g_ram[0xd1],g_ram[0xd2]);
        check(coop_original_stage_award && !(coop_original_stage_award&(coop_original_stage_award-1)) &&
            (g_ram[0xd1]!=4 || g_ram[0xd2]!=4),"original game establishes this boss's specific native weapon award");
      } else {
        unsigned awarded=coop_unlocked_weapons()&~before_weapons;
        printf("ordinary stage reward: roster=%u before=%02x after=%02x scene=%u/%u\n",
            coop_context.players[0].character,before_weapons,coop_unlocked_weapons(),g_ram[0xd1],g_ram[0xd2]);
        check(awarded==coop_original_stage_award && (g_ram[0xd1]!=4 || g_ram[0xd2]!=4),
            "co-op first victory awards this boss's specific original weapon and enters the result flow");
        /* Finish the original result continuation before asking the loader
         * for another stage; do not overwrite an outstanding menu task. */
        for(unsigned press=0;press<6 && g_ram[0xd1]==4;++press) {
          for(unsigned i=0;i<6;++i)frame(SNES_PAD_START);
          for(unsigned i=0;i<120;++i)frame(0);
        }
        printf("native result continuation: scene=%u/%u/%u stage=%u unlocks=%02x\n",
            g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x1fad],coop_unlocked_weapons());
        check(g_ram[0xd1]!=4,"original result continuation completes through native controller input");
        /* Enter another authored stage through the same loader without
         * supplying any weapon/progression result. This bypasses stage-select
         * UI only; it tests that the actual reward reaches both new actors. */
        unsigned next_stage=stage==3?1:3;
        memset(g_ram+0x1f00,0,0x50);
        g_ram[0x1fad]=(uint8_t)next_stage;g_ram[0x1fae]=0;g_ram[0x1faf]=0x40;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
        g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
        for(unsigned i=0;i<3000 && (g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++i)frame(0);
        for(unsigned i=0;i<360;++i) {
          for(unsigned player=0;player<2;++player) {
            uint8_t *body=player==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[player].body;
            body[0x27]=(uint8_t)((body[0x27]&128)|g_ram[0x1fd1]);
          }
          frame(0);
        }
        printf("native next-stage prerequisite: assist=%d stage=%u checkpoint=%u scene=%u/%u/%u native=%u/%u hp=%u flags=%02x lock=%u/%u active=%u seats=%u/%u anchor=%u xy=%u,%u / %u,%u camera=%u,%u\n",
            coop_checkpoint,g_ram[0x1fad],g_ram[0x1fb4],g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x9d9],g_ram[0x9da],
            g_ram[0x9ff]&127,g_ram[0x1faf],g_ram[0x1f24],g_ram[0x1f2b],X2CoopRuntimeActive(),
            coop_context.players[0].status,coop_context.players[1].status,coop_context.anchor,
            coop_word(g_ram+0x9dd),coop_word(g_ram+0x9e0),coop_word(coop_context.players[1].body+5),coop_word(coop_context.players[1].body+8),
            coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
        check(coop_checkpoint<0 && g_ram[0x1fad]==next_stage && coop_context.players[0].status==X2_COOP_ALIVE &&
            coop_context.players[1].status==X2_COOP_ALIVE,"original next-stage initialization enrolls both living actors");
        unsigned weapon=2;while(!(awarded&1)) {awarded>>=1;weapon+=2;}
        frame(SNES_PAD_R|(SNES_PAD_R<<12));for(unsigned i=0;i<40;++i)frame(0);
        const uint8_t *a=coop_context.current==0?g_ram+X2_COOP_BODY:coop_context.players[0].body;
        const uint8_t *b=coop_context.current==1?g_ram+X2_COOP_BODY:coop_context.players[1].body;
        printf("native reward selection: expected=%u selected=%u/%u unlocks=%02x\n",weapon,a[0x33],b[0x33],coop_unlocked_weapons());
        check(a[0x33]==weapon && b[0x33]==weapon,"both seats select the genuinely awarded native weapon after stage initialization");
        coop_combat_replay("native shared weapon reward and next-stage ownership survive actual rollback");
      }
      if(!stock)check((int)g_ram[0x1fb3]-(int)lives==(rematch?0:coop_original_stage_lives) &&
          coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
          "native boss return preserves original team lives and both living seats");
    }
  }
restore_source:
  check(RtlLoadSnapshotFromMemory(saved,n),"original boss encounter fixture restores its source stage");
  printf("cross-stage simulation margin: saved=%d restored=%d\n",source_extra,g_ws_extra);
  for(unsigned i=0;i<30;++i)frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
  size_t an=RtlNetplaySnapshotToMemory(ready,cap);
  same(expected,RtlNetplaySnapshotHashedBytes(en),ready,RtlNetplaySnapshotHashedBytes(an),
      "cross-stage load reproduces the source stage's native future");
  check(RtlLoadSnapshotFromMemory(saved,n),"cross-stage comparison restores its source checkpoint");
  printf("source stage restored: stage=%u checkpoint=%u camera=%u,%u bodies=%u,%u / %u,%u observer=%04x\n",
      g_ram[0x1fad],g_ram[0x1fb4],coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),
      coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),
      coop_word(coop_context.players[1].body+5),coop_word(coop_context.players[1].body+8),saved_enemy);
  coop_checkpoint=-1;coop_enemy=saved_enemy;free(saved);free(ready);free(expected);
}
static unsigned coop_zero_movement_input(unsigned i) {
  return i<24?SNES_PAD_RIGHT:i<42?SNES_PAD_RIGHT|SNES_PAD_A:
      i<58?SNES_PAD_RIGHT|SNES_PAD_A|SNES_PAD_B:i<82?SNES_PAD_LEFT|SNES_PAD_B:
      i<106?SNES_PAD_LEFT|SNES_PAD_Y:i<142?SNES_PAD_RIGHT|SNES_PAD_B:
      i<156?SNES_PAD_RIGHT|SNES_PAD_Y:i<196?SNES_PAD_LEFT|SNES_PAD_A:
      SNES_PAD_RIGHT|((i%30)<15?SNES_PAD_B:0);
}
static void coop_zero_movement_check(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"original Zero movement fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n>0,"original Zero movement fixture saves");
  const uint8_t *initial=zero==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[zero].body;
  unsigned start_y=coop_word(initial+8),min_y=start_y,air=0,dash=0,invalid=0;
  uint8_t gaps[32]={0};
  for(unsigned i=0;i<240;++i) {
    unsigned input=coop_zero_movement_input(i);
    g_ram[X2_COOP_BODY+0x28]=128;coop_context.players[1].body[0x28]=128;
    frame(input<<(zero*12));
    const X2CoopPlayer *p=&coop_context.players[zero];
    const uint8_t *b=zero==coop_context.current?g_ram+X2_COOP_BODY:p->body;
    unsigned y=coop_word(b+8);if(y<min_y)min_y=y;
    air+=(b[0x2b]&4)==0;
    int vx=(int16_t)coop_word(b+0x1a);dash+=(b[0x2b]&4) && abs(vx)>=0x300;
    if(b[0xe] && !p->zero_animation.valid) {
      ++invalid;unsigned seq=b[0x6f];
      if(!(gaps[seq/8]&(1u<<(seq%8)))) {
        gaps[seq/8]|=(uint8_t)(1u<<(seq%8));
        printf("Zero movement animation gap: seat=%u frame=%u input=%03x action=%u/%u sequence=%02x pose=%02x xy=%u,%u\n",
            zero,i,input,b[2],b[3],seq,b[0x17],coop_word(b+5),y);
      }
    }
  }
  printf("original Zero movement: seat=%u air_frames=%u dash_frames=%u height=%u..%u invalid_frames=%u\n",
      zero,air,dash,min_y,start_y,invalid);
  check(air>=20 && dash && min_y+32<start_y,"original controls perform real Zero jumps and ground dashes");
  check(!invalid,"ordinary Zero run, dash, jump, turn and airborne fire keep original source animation");
  coop_combat_replay("airborne movement and original Zero animation rollback match");
  check(RtlLoadSnapshotFromMemory(saved,n),"original Zero movement fixture restores its starting world");free(saved);
}
static void coop_terrain_observe(CpuState *cpu,uint32_t pc) {
  (void)cpu;(void)pc;
  if(coop_context.current==1)++coop_partner_terrain;
}
static void coop_animation_observe(CpuState *cpu,uint32_t pc) {
  if(cpu->D!=X2_COOP_BODY)return;
  unsigned sequence=cpu->A&255;
  if((pc&65535)==0xc690 && coop_context.players[coop_context.current].character==X2_COOP_ZERO &&
      (g_ram[X2_COOP_BODY+0x16]==0 || g_ram[X2_COOP_BODY+0x16]==0x18) &&
      !coop_zero_map.offsets[sequence] && !(coop_unmapped_sequences[sequence/8]&(1u<<(sequence%8)))) {
    coop_unmapped_sequences[sequence/8]|=(uint8_t)(1u<<(sequence%8));
    printf("native Zero unmapped animation start: sequence=%02x action=%u/%u stance=%02x pose=%02x active=%u\n",
        sequence,g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+3],g_ram[X2_COOP_BODY+0x6f],g_ram[X2_COOP_BODY+0x17],X2CoopRuntimeActive());
  }
  if((pc&65535)==0xc690 && coop_animation_starts++<16)
    printf("co-op animation start: seat=%u group=%u sequence=%u pose=%u bounds=%04x\n",
           coop_context.current,g_ram[X2_COOP_BODY+0x16],cpu->A&255,
           g_ram[X2_COOP_BODY+0x17]&127,coop_word(g_ram+X2_COOP_BODY+0x20));
}
static void coop_boundary(CpuState *cpu,uint32_t pc) {
  coop_floor_drop_controller(cpu,pc);
  const X2CoopController *pass=X2CoopRuntimeController();
  if((pc&65535)==0x9430 && !pass->pass)++coop_entries;
  if((pc&65535)==0x9430 && X2CoopRuntimeActive() &&
      coop_context.players[coop_context.current].character==X2_COOP_ZERO) {
    const uint8_t *g=g_snes->cart->rom+0x32153;
    if((int8_t)g[6]-g[8]!=-26 || (int8_t)g[6]+g[8]!=16)
      check(0,"Zero native terrain shape is taller with the same foot origin");
    ++coop_zero_geometry;
  }
  if((pc&65535)==0x94c3 && pass->pass==2 && coop_context.current==(coop_context.anchor^1))++coop_returns;
}
static void coop_native_check(unsigned roster) {
  /* The state suite can finish in the attract sequence. Reuse the existing
   * encounter check's four explicit Start presses to enter original gameplay;
   * no player/action/terrain/result flags are manufactured. */
  for(unsigned press=0;press<4 && g_ram[0x9d9]!=2;++press) {
    for(unsigned i=0;i<6;++i) frame(SNES_PAD_START);
    for(unsigned i=0;i<120;++i) frame(0);
  }
  for(unsigned i=0;i<1800 && (g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++i) frame(0);
  for(unsigned i=0;i<240;++i) frame(0);
  /* Select native stage1 junkyard through the original loader (same prerequisite
   * setup as tools/test_widescreen_encounters.py). No synthetic terrain,
   * movement or collision outcomes are installed. */
  memset(g_ram+0x1f00,0,0x50);
  g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=1;g_ram[0x1fae]=0;
  g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  for(unsigned i=0;i<3000 && (g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++i) frame(0);
  for(unsigned i=0;i<120;++i) frame(0);
  printf("co-op fixture: roster=%u scene=%u/%u/%u player=%u/%u hp=%u\n",roster,g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x9d9],g_ram[0x9da],g_ram[0x9ff]&127);
  check(g_ram[0x9d9]==2,"co-op fixture has initialized native player");
  native_buster_reference();
  check(X2CoopContextInit(&coop_context,g_ram,roster),"co-op context initializes");
  /* Partner begins absent. Production enrollment must select safe live ground
   * and initialize its native action fields before any paired update. */
  unsigned zero=roster==X2_COOP_ZERO?0:1;
  coop_entries=coop_returns=coop_animation_starts=coop_zero_chr_skipped=0;
  coop_partner_terrain=coop_zero_geometry=coop_partner_objects=coop_partner_shots=0;
  coop_partner_contact=coop_enemy=0;
  coop_native_terrain_queries=0;
  memset(coop_unmapped_sequences,0,sizeof(coop_unmapped_sequences));
  const char *zero_rom=getenv("MMX2_COOP_ZERO_ROM");
  check(zero_rom!=NULL,"native Zero fixture requires owner X3 ROM");
  {
    char error[256];
    check(X2ZeroAssetsBuild(zero_rom,"zero-coop-test.bin",error,sizeof(error)),"owner X3 ROM imports for native fixture");
    coop_zero_assets=X2ZeroAssetsLoad("zero-coop-test.bin",error,sizeof(error));
    check(coop_zero_assets!=NULL,"native fixture loads original Zero resources");
    check(X2ZeroAnimationMapBuild(&coop_zero_map,g_snes->cart->rom,g_snes->cart->romImageSize,coop_zero_assets),"native X2 animations map to original Zero graphs");
    check(X2ZeroAnimationStart(&coop_zero_map,coop_zero_assets,0x49,&coop_context.players[zero].zero_animation),"Zero idle initializes from original graph");
  }
  check(interp_bridge_add_pre_opcode_hook(0x089430,coop_boundary) &&
        interp_bridge_add_pre_opcode_hook(0x0894c3,coop_boundary),"co-op native hooks register");
  check(interp_bridge_add_pre_opcode_hook(0x08c690,coop_animation_observe) &&
        interp_bridge_add_pre_opcode_hook(0x08c673,coop_animation_observe),"native animation observation registers");
  check(interp_bridge_add_pre_opcode_hook(0x08c9b9,coop_zero_chr),"Zero keeps native X CHR isolated");
  check(interp_bridge_add_pre_opcode_hook(0x08c31d,coop_terrain_observe),"native partner terrain observation registers");
  if(getenv("MMX2_SPIKE_CONTACT_PROBE"))check(interp_bridge_add_pre_opcode_hook(0x08c325,coop_spike_terrain_end),"native spike observes the existing terrain-return boundary before body projection");
  check(interp_bridge_add_pre_opcode_hook(0x00cf80,coop_object_observe) &&
        interp_bridge_add_pre_opcode_hook(0x00d0a0,coop_object_observe) &&
        interp_bridge_add_pre_opcode_hook(0x00d107,coop_object_observe),"native owned-object observation registers");
  check(interp_bridge_add_pre_opcode_hook(0x08d752,coop_contact_observe) &&
        interp_bridge_add_pre_opcode_hook(0x08d79a,coop_contact_observe),"native contact observation registers");
  check(interp_bridge_add_pre_opcode_hook(0x08cb5f,coop_terrain_query),"native landing-query observation registers");
  check(interp_bridge_add_pre_opcode_hook(0x01d8db,coop_item_side_observe),"native item side-contact observation registers");
  check(interp_bridge_add_pre_opcode_hook(0x00cfad,coop_item_update_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00cfd1,coop_item_update_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"native shared world/item-update observation registers");
  if(getenv("MMX2_FIRST_CONTACT_PROBE"))coop_first_scan_register();
  if(getenv("MMX2_INDEPENDENT_VISIT_PROBE"))coop_visit_register();
  if(getenv("MMX2_BUBBLE_PRECHARGE_PROBE") || getenv("MMX2_BUBBLE_OWNER_PROBE"))coop_bubble_trace_register();
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"game runtime attaches verified original Zero resources");
  if(getenv("MMX2_FIRST_CONTACT_PROBE"))coop_first_scan_register_after();
  for(unsigned i=0;i<120 && coop_context.players[1].status==X2_COOP_ABSENT;++i)frame(0);
  printf("co-op enrollment: partner=%u anchor=%u max_hp=%u native_queries=%u action=%u script=%u/%u freezes=%u/%u\n",
      coop_context.players[1].status,coop_context.anchor,g_ram[0x1fd1],coop_native_terrain_queries,
      g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+0x6e],g_ram[X2_COOP_BODY+0xa3],g_ram[0x1f24],g_ram[0x1f2b]);
  check(coop_context.players[1].status==X2_COOP_ALIVE,"partner enrolls through verified live safe landing");
  unsigned initial=coop_word(coop_context.players[1].body+5);
  for(unsigned i=0;i<30;++i) frame(SNES_PAD_RIGHT<<12);
  unsigned p1=coop_word(g_ram+0x9dd),p2=coop_word(coop_context.players[1].body+5);
  printf("co-op native controller fixture: p1=%u p2=%u initial=%u entries=%u returns=%u\n",
         p1,p2,initial,coop_entries,coop_returns);
  check(coop_entries>=20 && coop_returns==coop_entries && !X2CoopRuntimeController()->pass,
        "both native controller passes finish through one shared epilogue");
  check(p2>initial && p2>p1,"seat 2 native input moves its own body");
  check(coop_partner_terrain>=20,"partner runs native post-enemy terrain pass");
  check(coop_zero_geometry>=20,"native Zero geometry follows each player projection");
  check(coop_partner_objects>=60 && coop_partner_shots>=20,"partner runs native owned shot and auxiliary loops");
  check(coop_native_terrain_queries>20,"live landing queries match original ROM collision lookups");
  printf("co-op native floor: p1_y=%u p2_y=%u partner_passes=%u\n",coop_word(g_ram+0x9e0),
         coop_word(coop_context.players[1].body+8),coop_partner_terrain);
  if(coop_zero_assets) {
    check(coop_context.players[zero].zero_animation.valid,"Zero keeps original animation state in either roster");
    if(!roster)check(coop_context.players[1].zero_animation.pose>=3 &&
          coop_context.players[1].zero_animation.pose<=12,"moving seat uses original Zero running animation");
    unsigned zero_planes=0;
    for(size_t i=0;i<g_ppu->extraObjectCount;++i)zero_planes+=g_ppu->extraObjects[i].oamSlot==127;
    check(zero_planes==1,"original Zero surface binds to existing PPU compositor");
    check(coop_zero_chr_skipped>0,"Zero animation changes preserve the native X CHR owner");
    const char *shot=getenv("MMX2_COOP_SCREENSHOT");
    if(shot) {
      char path[1024];
      if(roster) {check(snprintf(path,sizeof(path),"%s.reverse.ppm",shot)<(int)sizeof(path),"reverse capture path fits");shot=path;}
      FILE *f=fopen(shot,"wb");check(f!=NULL,"native fixture capture opens");
      unsigned width=256+g_ppu->extraLeftRight*2;
      fprintf(f,"P6\n%u 224\n255\n",width);
      for(unsigned y=0;y<224;++y) for(unsigned x=0;x<width;++x) {
        const uint8_t *p=g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4;
        uint8_t rgb[3]={p[2],p[1],p[0]};fwrite(rgb,1,3,f);
      }
      fclose(f);
    }
    if(getenv("MMX2_NETPLAY_EXPORT")) {
      const char *role=getenv("MMX2_NETPLAY_EXPORT_ROSTER");if(!role)role="zero";
      check(!strcmp(role,"x") || !strcmp(role,"zero"),"grounded export names a supported original roster");
      unsigned selected=!strcmp(role,"zero")?X2_COOP_ZERO:X2_COOP_X;
      if(roster==selected)check(RtlSaveSnapshot(getenv("MMX2_NETPLAY_EXPORT")),
          "current grounded co-op prerequisite exports for the requested roster");
    }
    bool boss_focus=getenv("MMX2_BOSS_FOCUS")!=NULL,vehicle_focus=getenv("MMX2_VEHICLE_FOCUS")!=NULL;
    bool rematch_focus=getenv("MMX2_REMATCH_FOCUS")!=NULL;
    bool death_focus=getenv("MMX2_DEATH_ART_PROBE")!=NULL;
    bool heart_focus=getenv("MMX2_HEART_LOCK_PROBE")!=NULL || getenv("MMX2_SUBTANK_EARNED_PROBE")!=NULL;
    bool refill_focus=getenv("MMX2_REFILL_AIRBORNE_PROBE")!=NULL;
    bool pickup_focus=getenv("MMX2_PICKUP_SIZES_PROBE")!=NULL;
    bool zero_audio_focus=getenv("MMX2_ZERO_AUDIO_PROBE")!=NULL;
    bool burner_focus=getenv("MMX2_BURNER_OWNER_PROBE")!=NULL;
    bool silk_focus=getenv("MMX2_SILK_ITEM_PROBE")!=NULL;
    bool friendly_focus=getenv("MMX2_FRIENDLY_FIRE_PROBE")!=NULL;
    bool pool_focus=getenv("MMX2_POOL_PRESSURE_PROBE")!=NULL;
    bool overlap_visual_focus=getenv("MMX2_OVERLAP_VISUAL_PROBE")!=NULL;
    bool render_replay_focus=getenv("MMX2_RENDER_REPLAY_PROBE")!=NULL;
    bool independent_focus=getenv("MMX2_INDEPENDENT_VIEW_PROBE")!=NULL || getenv("MMX2_INDEPENDENT_VISIT_PROBE")!=NULL;
    bool human_checkpoint_focus=getenv("MMX2_HUMAN_CHECKPOINT")!=NULL;
    bool suspend_focus=getenv("MMX2_NATIVE_SUSPEND_PROBE")!=NULL;
    bool handoff_focus=getenv("MMX2_INDEPENDENT_DOOR_PROBE")!=NULL;
    bool dash_art_focus=getenv("MMX2_DASH_ART_PROBE")!=NULL || getenv("MMX2_LOW_ROOF_PROBE")!=NULL || getenv("MMX2_ZERO_ROOF_FUNCTIONAL_PROBE")!=NULL;
    bool stage_reset_focus=getenv("MMX2_STAGE_RESET_PROBE")!=NULL;
    bool retry_scan_focus=getenv("MMX2_RETRY_SCAN_PROBE")!=NULL;
    bool rewind_focus=getenv("MMX2_REWIND_UI_PROBE")!=NULL;
    bool bubble_focus=getenv("MMX2_BUBBLE_OWNER_PROBE")!=NULL;
    bool intro_focus=getenv("MMX2_INTRO_ART_PROBE")!=NULL || getenv("MMX2_ITEM_SOLID_CHECK")!=NULL;
    bool vertical_focus=getenv("MMX2_VERTICAL_PROBE")!=NULL;
    bool voluntary_focus=getenv("MMX2_VOLUNTARY_PROBE")!=NULL;
    bool midpoint_focus=getenv("MMX2_MIDPOINT_PROBE")!=NULL;
    bool giga_focus=getenv("MMX2_ZERO_STATE_LOCK_PROBE")!=NULL || getenv("MMX2_MINE_OWNER_PROBE")!=NULL || getenv("MMX2_LIFECYCLE_GUARD_PROBE")!=NULL || getenv("MMX2_SHARED_HIT_PROBE")!=NULL || getenv("MMX2_CRYSTAL_TIME_PROBE")!=NULL || getenv("MMX2_SHORYUKEN_PROBE")!=NULL || getenv("MMX2_GIGA_ENERGY_PROBE")!=NULL || getenv("MMX2_GIGA_CAST_PROBE")!=NULL || getenv("MMX2_GIGA_WORLD_PROBE")!=NULL;
    bool charge_landing_focus=getenv("MMX2_CHARGE_LANDING_PROBE")!=NULL;
    bool interaction_focus=getenv("MMX2_PLAYER_OVERLAP_PROBE")!=NULL;
    bool crystal_rider_focus=getenv("MMX2_CRYSTAL_RIDER_PROBE")!=NULL || getenv("MMX2_CRYSTAL_LADDER_SOURCE")!=NULL || getenv("MMX2_CRYSTAL_CALLER_PROBE")!=NULL;
    bool charged_pair_focus=getenv("MMX2_CHARGED_PAIR_PROBE")!=NULL;
    bool charged_native_focus=getenv("MMX2_CHARGED_NATIVE_PROBE")!=NULL;
    bool platform_timing_focus=getenv("MMX2_PLATFORM_TIMING_PROBE")!=NULL || getenv("MMX2_PLATFORM_JOIN_PROBE")!=NULL || getenv("MMX2_PLATFORM_DROP_PROBE")!=NULL || getenv("MMX2_CRUSH_CONTACT_PROBE")!=NULL || getenv("MMX2_LIFT_PROBE")!=NULL;
    bool cadence_focus=getenv("MMX2_COOP_CADENCE_PROBE")!=NULL && strcmp(getenv("MMX2_COOP_CADENCE_PROBE"),"claw");
    bool hunter_focus=getenv("MMX2_HUNTER_AWARD_PROBE")!=NULL;
    bool intro_finish_focus=getenv("MMX2_INTRO_FINISH_PROBE")!=NULL;
    bool focused=human_checkpoint_focus || handoff_focus || suspend_focus || independent_focus || silk_focus || intro_finish_focus || hunter_focus || zero_audio_focus || burner_focus || cadence_focus || platform_timing_focus || charged_native_focus || charged_pair_focus || crystal_rider_focus || render_replay_focus || retry_scan_focus || overlap_visual_focus || dash_art_focus || stage_reset_focus || rewind_focus || bubble_focus || pool_focus || friendly_focus || pickup_focus || charge_landing_focus || interaction_focus || boss_focus || vehicle_focus || death_focus || heart_focus || refill_focus || intro_focus || giga_focus || rematch_focus || vertical_focus || voluntary_focus || midpoint_focus;
    if(boss_focus)check(getenv("MMX2_BOSS_CHECK") && getenv("MMX2_STORY_EXIT_CHECK"),
        "focused qualification requires the real normal boss/result checks");
    if(vehicle_focus)check(getenv("MMX2_VEHICLE_CHECK")!=NULL,"focused vehicle qualification requires native vehicle checks");
    /* Reuse this native host for individual campaign decisions. The common
     * fresh-process/reset/plugin tail remains; settled mechanic checks need
     * not run again when only an encounter prerequisite changes. */
    if(!focused) {
      coop_withdraw_check();
      coop_weapon_check();
      coop_camera_check();
      coop_hud_check();
      coop_x_palette_check();
      coop_weapon_hud_check();
      coop_pickup_check();
      coop_menu_check(false,0);
      coop_shot_check();
      coop_reused_shot_check();
      coop_weapon_picture_check();
      coop_zero_combat_check(zero);
      if(getenv("MMX2_AIR_COMBAT_CHECK"))coop_zero_air_combat_check(zero);
      coop_zero_movement_check(zero);
      coop_platform_check();
      coop_vehicle_check();
      coop_intro_arrival_check();
      coop_boss_check(true);
    }
    if(rematch_focus) {
      check(getenv("MMX2_BOSS_CHECK")!=NULL,"focused rematch qualification requires the original encounter gate");
      coop_boss_check(true);
    }
    if(cadence_focus)coop_cadence_check(600,60,-1,0);
    if(platform_timing_focus)coop_platform_check();
    if(charge_landing_focus)coop_zero_charge_landing_check(zero);
    if(interaction_focus)coop_player_overlap_check();
    if(vehicle_focus)coop_vehicle_check();
    if(intro_focus)coop_intro_arrival_check();
    if(giga_focus)coop_contact_check();
    if(crystal_rider_focus)coop_contact_check();
    if(charged_pair_focus)coop_charged_pair_check();
    if(charged_native_focus)coop_charged_native_check();
    if(vertical_focus)coop_vertical_check();
    if(voluntary_focus)coop_withdraw_check();
    if(midpoint_focus) {coop_midpoint_check();coop_vertical_check();}
    if(death_focus)coop_contact_check();
    if(heart_focus) {
      if(!getenv("MMX2_SUBTANK_EARNED_PROBE"))coop_upgrade_lock_probe(false);
      if(!getenv("MMX2_HEART_HUD_PROBE"))coop_upgrade_lock_probe(true);
    }
    if(refill_focus || pickup_focus)coop_pickup_check();
    if(zero_audio_focus)coop_zero_audio_check(zero);
    if(suspend_focus)coop_native_suspend_check();
    if(human_checkpoint_focus)coop_human_checkpoint_export();
    if(burner_focus)coop_burner_owner_check();
    if(silk_focus)coop_silk_item_check();
    if(friendly_focus) {coop_friendly_weapon_check();coop_zero_combat_check(zero);}
    if(pool_focus)coop_pool_pressure_check();
    if(stage_reset_focus) {coop_hud_check();coop_stage_reset_check();}
    if(retry_scan_focus)coop_retry_scan_check();
    if(hunter_focus)coop_hunter_award_check();
    if(intro_finish_focus)coop_intro_finish_check();
    if(dash_art_focus) {if(getenv("MMX2_LOW_ROOF_PROBE") || getenv("MMX2_ZERO_ROOF_FUNCTIONAL_PROBE"))coop_low_roof_check();else coop_dash_art_check();}
    if(overlap_visual_focus)coop_overlap_visual_check();
    if(render_replay_focus)coop_render_replay_check();
    if(getenv("MMX2_INDEPENDENT_VIEW_PROBE"))coop_independent_native_check();
    if(getenv("MMX2_INDEPENDENT_VISIT_PROBE"))coop_independent_visit_check();
    if(rewind_focus)coop_rewind_ui_check();
    if(bubble_focus && !getenv("MMX2_BUBBLE_BOSS_PROBE"))coop_bubble_owner_check(0);
    if(handoff_focus || getenv("MMX2_STORY_EXIT_CHECK"))coop_boss_check(false);
    if(!focused) {
      frame(SNES_PAD_Y<<12);
      for(unsigned i=0;i<5;++i)frame(0);
      unsigned own=0,partner=0;
      for(unsigned i=0;i<X2_COOP_SHOT_BYTES;i+=0x40) {
        own+=g_ram[X2_COOP_SHOTS+i]!=0;
        partner+=coop_context.players[1].shots[i]!=0;
      }
      printf("co-op native buster: anchor_slots=%u partner_slots=%u partner_loops=%u\n",own,partner,coop_partner_shots);
      check(partner>0 && !own,"seat 2 creates and advances its own native buster slots");
      coop_snapshot_check();
      coop_contact_check();
    }
    if(roster==X2_COOP_ZERO) {
      const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*expected=malloc(cap);
      check(saved && expected,"fresh co-op process buffers allocate");size_t n=RtlSaveSnapshotToMemory(saved,cap);
      check(n && RtlSaveSnapshot("saves/coop.sav"),"active co-op saves for a fresh process");
      for(unsigned i=0;i<8;++i)frame((i<4?SNES_PAD_Y:0)|(SNES_PAD_RIGHT<<12));
      size_t en=RtlNetplaySnapshotToMemory(expected,cap);en=RtlNetplaySnapshotHashedBytes(en);
      FILE *f=fopen("saves/coop_expected.bin","wb");check(f && en && fwrite(expected,1,en,f)==en,"fresh co-op replay reference saves");fclose(f);
      check(RtlLoadSnapshotFromMemory(saved,n),"fresh co-op fixture returns to its checkpoint");free(saved);free(expected);
    }
    check(X2CoopRuntimeDetach(),"co-op runtime detaches after balanced native passes");
    X2ZeroAssetsFree(coop_zero_assets);coop_zero_assets=NULL;
  }
}
static void coop_fresh_process_check(void) {
  char error[256];
  check(X2CoopSessionEnable(getenv("MMX2_COOP_ZERO_ROM"),X2_COOP_ZERO,error,sizeof(error)),
        "fresh startup imports X3 and attaches the configured co-op profile");
  check(X2CoopSessionReady() && RtlLoadSnapshot("saves/coop.sav"),"fresh process loads active co-op before entering its stage");
  for(unsigned i=0;i<8;++i)frame((i<4?SNES_PAD_Y:0)|(SNES_PAD_RIGHT<<12));
  const size_t cap=2u*1024u*1024u;uint8_t *expected=malloc(cap),*actual=malloc(cap);
  check(expected && actual,"fresh active co-op comparison allocates");
  FILE *f=fopen("saves/coop_expected.bin","rb");check(f!=NULL,"fresh co-op replay reference opens");
  size_t en=fread(expected,1,cap,f);check(!ferror(f) && fgetc(f)==EOF,"fresh co-op reference reads");fclose(f);
  size_t an=RtlNetplaySnapshotToMemory(actual,cap);
  same(expected,en,actual,RtlNetplaySnapshotHashedBytes(an),"fresh-process active co-op replay matches canonical state");
  RtlReset(1);check(X2CoopSessionReady() && !X2CoopRuntimeActive(),"hardware reset retains the profile and suspends gameplay ownership");
  for(unsigned i=0;i<160;++i)frame(0);
  check(g_snes->nmiEnabled && g_cpu.master_cycles>50000000,"co-op hardware reset executes the real boot and arms NMI");
  en=RtlNetplaySnapshotToMemory(expected,cap);
  RtlReset(1);for(unsigned i=0;i<160;++i)frame(0);
  an=RtlNetplaySnapshotToMemory(actual,cap);
  if(en==an && memcmp(expected,actual,RtlNetplaySnapshotHashedBytes(an))) {
    size_t wram;RtlSnapshotGuestLayout(NULL,&wram);
    printf("reset comparison: WRAM offset=%zu guest=%zu nmi=%u master=%llu\n",wram,RtlSnapshotGuestSize(NULL),g_snes->nmiEnabled,(unsigned long long)g_cpu.master_cycles);
    unsigned shown=0;
    for(size_t i=0;i<RtlNetplaySnapshotHashedBytes(an) && shown<12;++i)if(expected[i]!=actual[i]) {
      printf("reset difference: offset=%zu wram_delta=%lld before=%02x after=%02x\n",i,(long long)i-(long long)wram,expected[i],actual[i]);++shown;
    }
  }
  same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"repeated co-op hardware resets boot identically");
  check(X2CoopSessionDisable(),"fresh co-op startup profile detaches cleanly");free(expected);free(actual);
}
static RecompLauncherCNetplayLaunch policy_launch;
static int policy_slots,policy_spectators;
static int policy_fill(void *ctx,RecompLauncherCNetplayLaunch *out) {(void)ctx;*out=policy_launch;return 1;}
static int policy_allow_spectators(void *ctx,int enabled) {(void)ctx;policy_spectators=enabled;return 1;}
static int policy_create(void *ctx,const char *name,char *endpoint,const char *password,
    const RecompLauncherCSettings *settings,int lan,int slots) {
  (void)ctx;(void)name;(void)endpoint;(void)password;(void)settings;(void)lan;policy_slots=slots;return 0;
}
static void coop_netplay_policy_check(const char *x2_rom) {
  const char *package="megaman-x2.coop",*feature="coop";
  RecompLauncherCNetplayCallbacks base={0};
  base.fill_launch=policy_fill;base.create=policy_create;base.allow_spectators_set=policy_allow_spectators;
  RecompLauncherCGameInfo info={0};info.mods=snes_mod_runtime_launcher_provider_c();info.netplay=&base;info.netplay_supported=1;
  X2NetplayConfigureLauncher(&info);
  check(info.netplay_mode_changed && info.mods->commit_netplay,"title installs the X1-derived co-op netplay policy");
  const RecompLauncherCModProvider *p=info.mods;RecompLauncherCModOption option;
  check(p->feature_option_get(p->ctx,package,feature,0,&option) && !strcmp(option.id,"player1") &&
        !p->feature_option_get(p->ctx,package,feature,1,&option),"offline settings hide the room-only fixed view");
  check(!p->feature_set_option(p->ctx,package,feature,"online-view","21:9"),"offline settings reject room-only view mutations");
  check(!p->feature_set_option(p->ctx,package,feature,"online-cameras","independent"),"offline settings reject room-only camera policy mutations");
  info.netplay_mode_changed(1);char reason[512]={0};
  check(X2NetplayActive() && X2NetplayPrepare(1,reason,sizeof(reason)),"entering Netplay prepares a temporary required co-op plan");
  check(!p->feature_enable(p->ctx,package,feature,0) &&
        !p->feature_enable(p->ctx,"megaman-x2.enhancement.widescreen","widescreen",0),"room policy prevents disabling co-op or bypassing its fixed view");
  check(!X2NetplayReady(reason,sizeof(reason)),"netplay cannot link before the required profile activates");
  static const char *const views[]={"native","16:9","21:9","32:9"};
  static const int widths[]={256,342,448,682};
  char identity[8192];
  for(unsigned v=0;v<4;++v) {
    check(p->feature_set_option(p->ctx,package,feature,"online-view",views[v]) &&
          p->feature_set_option(p->ctx,package,feature,"online-cameras",v&1?"independent":"unified") &&
          p->feature_set_option(p->ctx,package,feature,"player1",v&1?"zero":"x") &&
          p->commit_netplay(p->ctx,x2_rom),"online commit retains the required co-op and host choices");
    snes_mod_runtime_activate_plugins_c();
    check(X2NetplayReady(reason,sizeof(reason)),"required original X3 profile activates before network linking");
    check(X2CoopViewsIndependent()==(bool)(v&1),"activation applies the agreed camera policy before frame0");
    for(unsigned w=0;w<3;++w) {
      static const int dw[]={960,1280,3840},dh[]={720,720,1080};
      check(X2Display_ComputeFrameWidth(dw[w],dh[w],X2Display_IsWidescreenEnabled())==widths[v],
          "room simulation width stays fixed across different peer window sizes");
    }
    check(X2Display_ComputeFrameWidth(0,0,X2Display_IsWidescreenEnabled())==widths[v],
        "minimizing a peer window cannot change the agreed simulation width");
    int bytes=snes_mod_runtime_effective_set_c(identity,sizeof(identity));
    printf("co-op room identity: view=%s width=%d bytes=%d\n",views[v],widths[v],bytes);
    check(bytes>0 && bytes<(int)sizeof(identity) && strstr(identity,package) && strstr(identity,"online-view") && strstr(identity,views[v]) &&
          strstr(identity,"online-cameras") && strstr(identity,v&1?"independent":"unified") &&
          !strstr(identity,"F:/Projects") && !strstr(identity,"F:\\Projects"),
          "room identity includes host choices while keeping donor paths local");
    RecompLauncherCModResource source;
    check(p->feature_resource_get(p->ctx,package,feature,0,&source) && source.required && source.verified,
        "online activation independently verifies the one allowed original X3 donor hash");
  }
  policy_launch=(RecompLauncherCNetplayLaunch){0};policy_launch.max_slots=2;policy_launch.player_count=2;policy_launch.occupied_mask=3;
  RecompLauncherCNetplayLaunch launch;
  check(info.netplay->fill_launch(info.netplay->ctx,&launch),"room policy accepts two occupied player seats");
  policy_launch.is_spectator=1;check(!info.netplay->fill_launch(info.netplay->ctx,&launch),"room policy rejects spectator launch");policy_launch.is_spectator=0;
  policy_launch.player_count=1;check(!info.netplay->fill_launch(info.netplay->ctx,&launch),"room policy rejects an incomplete pair");policy_launch.player_count=2;
  policy_launch.max_slots=3;check(!info.netplay->fill_launch(info.netplay->ctx,&launch),"room policy rejects extra seats");policy_launch.max_slots=2;
  policy_launch.local_slot=2;check(!info.netplay->fill_launch(info.netplay->ctx,&launch),"room policy rejects a non-player local seat");policy_launch.local_slot=0;
  char endpoint[64]="127.0.0.1:7777";policy_spectators=1;
  check(info.netplay->create(info.netplay->ctx,"policy test",endpoint,"",NULL,1,8)==0 && policy_slots==2 && !policy_spectators,
        "room creation delegates exactly two slots with spectators disabled");
  info.netplay_mode_changed(0);
  check(!X2NetplayActive() && !snes_mod_runtime_feature_enabled_c(package,feature) &&
        !snes_mod_runtime_feature_enabled_c("megaman-x2.enhancement.widescreen","widescreen"),
        "leaving Netplay restores the offline feature selections");
  check(X2Display_ComputeFrameWidth(960,720,true)==256 && X2Display_ComputeFrameWidth(1280,720,true)==342,
        "leaving Netplay restores adaptive offline simulation width");
  check(p->commit(p->ctx,x2_rom),"restored offline plan commits");snes_mod_runtime_activate_plugins_c();
  check(!X2CoopSessionReady(),"offline plugin cleanup detaches the temporary online profile");
  /* No replay frame may run: this tests the title-specific cold-start gate,
   * before the shared host can mistake playback for a normal netplay launch. */
  FILE *replay=fopen("offline-replay-gate.replay","w");check(replay!=NULL,"cold-start replay gate fixture opens");fclose(replay);
  check(MmxReplayPlayback("offline-replay-gate.replay") && !X2NetplayPrepare(0,reason,sizeof(reason)) &&
        strstr(reason,"diagnostic replay"),"netplay refuses title-specific diagnostic playback before frame0");
  MmxReplayShutdown();remove("offline-replay-gate.replay");
}
static void coop_mod_startup_check(const char *x2_rom) {
  const char *root=getenv("MMX2_COOP_CATALOG");if(!root)return;
  const char *package="megaman-x2.coop",*feature="coop";
  check(snes_mod_runtime_initialize_c(root,"megaman-x2-us",
        "f3246755f608a1e1dc9c848b61da3b824c7853b29b3be40df6fc7f2793a887ed"),"development co-op catalog parses through the real mod runtime");
  const RecompLauncherCModProvider *p=snes_mod_runtime_launcher_provider_c();
  check(p && p->feature_resource_set_path && p->feature_set_option,"launcher exposes co-op resource and roster controls");
  /* Clear only this disposable profile, so the gate is repeatable. */
  check(p->feature_enable(p->ctx,package,feature,0) &&
        p->feature_resource_set_path(p->ctx,package,feature,"x3-rom","") &&
        p->commit(p->ctx,x2_rom),"disabled co-op starts without requiring the donor ROM");
  snes_mod_runtime_activate_plugins_c();check(!X2CoopSessionReady(),"disabled co-op leaves the stock game detached");
  check(p->feature_enable(p->ctx,package,feature,1) && !p->commit(p->ctx,x2_rom),"launcher blocks enabled co-op with no X3 ROM");
  check(p->feature_resource_set_path(p->ctx,package,feature,"x3-rom",x2_rom) &&
        !p->commit(p->ctx,x2_rom),"launcher blocks a wrong donor ROM before activation");
  /* Keep the copied source inside this wrapper's disposable profile. The
   * filename exercises UTF-8 and a non-BMP character through the real
   * resource provider, importer and repeated plugin activation. */
  const char *donor="Zero-\xe9\x9b\xaa-\xf0\x9f\x9a\x80.sfc";
  FILE *input=fopen(getenv("MMX2_COOP_ZERO_ROM"),"rb");
#ifdef _WIN32
  FILE *output=_wfopen(L"Zero-\u96ea-\U0001f680.sfc",L"wb");
#else
  FILE *output=fopen(donor,"wb");
#endif
  check(input && output,"non-ASCII donor copy opens inside the disposable profile");
  uint8_t chunk[16384];size_t length;bool copied=true;
  while((length=fread(chunk,1,sizeof(chunk),input)))if(fwrite(chunk,1,length,output)!=length)copied=false;
  copied=copied && !ferror(input) && !ferror(output);fclose(input);copied=fclose(output)==0 && copied;
  check(copied,"non-ASCII source copy preserves the original ROM bytes");
  check(p->feature_resource_set_path(p->ctx,package,feature,"x3-rom",donor),"launcher accepts the non-ASCII local X3 path");
  RecompLauncherCModResource resource;
  check(p->feature_resource_count(p->ctx,package,feature)==1 &&
        p->feature_resource_get(p->ctx,package,feature,0,&resource) && resource.required && resource.verified,
        "launcher verifies the required normalized X3 USA resource");
  check(!p->feature_set_option(p->ctx,package,feature,"player1","modern"),"launcher rejects an unsupported Zero variant");
  size_t size=X2CoopRuntimeStateSize();uint8_t *state=malloc(size);check(state!=NULL,"startup context inspection allocates");
  for(unsigned role=0;role<2;++role) {
    check(p->feature_set_option(p->ctx,package,feature,"player1",role?"zero":"x") &&
          p->commit(p->ctx,x2_rom),"launcher commits the selected original X/Zero roster");
    char verified_path[4096];
    check(snes_mod_runtime_resource_path_c(package,feature,"x3-rom",verified_path,sizeof(verified_path)) && strstr(verified_path,donor),
        "committed resource provider retains the non-ASCII UTF-8 source path");
    RtlReset(1);snes_mod_runtime_activate_plugins_c();
    check(X2CoopSessionReady() && !X2CoopRuntimeActive(),"trusted plugin attaches before the first boot frame");
    for(unsigned i=0;i<160;++i)frame(0);
    check(g_snes->nmiEnabled && g_cpu.master_cycles>50000000,"launcher-selected co-op executes the original boot");
    /* Enter through the original title/intro first, so retail code installs
     * the starting inventory and player constants before selecting a stage. */
    for(unsigned press=0;press<24 && (g_ram[0xd0]!=2 || g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++press) {
      for(unsigned i=0;i<6;++i)frame(SNES_PAD_START);
      for(unsigned i=0;i<120;++i)frame(0);
    }
    for(unsigned i=0;i<1800 && (g_ram[0xd0]!=2 || g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++i)frame(0);
    for(unsigned i=0;i<240;++i)frame(0);
    printf("launcher before stage: pc=%06x scene=%u/%u/%u/%u stage=%u checkpoint=%u body=%u/%u script=%u/%u freezes=%u/%u\n",
        interp_bridge_lle_resume_pc(),g_ram[0xd0],g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x1fad],g_ram[0x1fb4],
        g_ram[0x9d9],g_ram[0x9da],g_ram[0xa46],g_ram[0xa7b],g_ram[0x1f24],g_ram[0x1f2b]);
    check(g_ram[0xd0]==2 && g_ram[0xd1]==4 && g_ram[0xd2]==4 && g_ram[0x9d9]==2,
          "original Start input enters gameplay rather than the attract demo");
    memset(g_ram+0x1f00,0,0x50);
    g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=1;g_ram[0x1fae]=0;
    g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;
    g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
    for(unsigned i=0;i<3000 && (g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x9d9]!=2);++i)frame(0);
    for(unsigned i=0;i<120;++i)frame(0);
    X2CoopContext before,after;
    check(X2CoopRuntimeStateSave(state,size)==size && X2CoopContextLoad(&before,state+8,X2CoopContextSize()),"launcher startup context decodes");
    printf("launcher enrollment: role=%u scene=%u/%u/%u body=%u hp=%u max=%u active=%u seats=%u/%u x=%u/%u\n",
        role,g_ram[0xd0],g_ram[0xd1],g_ram[0xd2],g_ram[0x9d9],g_ram[0x9ff]&127,g_ram[0x1fd1],
        X2CoopRuntimeActive(),before.players[0].status,before.players[1].status,
        coop_word(before.players[0].body+5),coop_word(before.players[1].body+5));
    printf("launcher stage cursor: pc=%06x cpu=%02x:%04x S=%04x D=%04x checkpoint=%u stage=%u script=%u/%u freezes=%u/%u\n",
        interp_bridge_lle_resume_pc(),g_cpu.PB,g_cpu.A,g_cpu.S,g_cpu.D,g_ram[0x1fb4],g_ram[0x1fad],
        g_ram[0xa46],g_ram[0xa7b],g_ram[0x1f24],g_ram[0x1f2b]);
    check(X2CoopRuntimeActive() && before.players[0].character==role && before.players[1].character==(role^1) &&
          before.players[0].status==X2_COOP_ALIVE && before.players[1].status==X2_COOP_ALIVE,
          "configured roster auto-enrolls both live players through native stage initialization");
    for(unsigned i=0;i<30;++i)frame(SNES_PAD_RIGHT<<12);
    check(X2CoopRuntimeStateSave(state,size)==size && X2CoopContextLoad(&after,state+8,X2CoopContextSize()),"launcher movement context decodes");
    check(coop_word(after.players[1].body+5)>coop_word(before.players[1].body+5) &&
          coop_word(after.players[0].body+5)==coop_word(before.players[0].body+5),"launcher-started co-op isolates the two native input seats");
    if(!role)check(!RtlLoadSnapshot("saves/coop.sav"),"active Zero-first state rejects a mismatched configured roster");
  }
  check(p->feature_enable(p->ctx,package,feature,0) && p->commit(p->ctx,x2_rom),"launcher commits co-op disabled again");
  snes_mod_runtime_activate_plugins_c();check(!X2CoopSessionReady(),"trusted plugin cleanup returns to stock ownership");free(state);
  coop_netplay_policy_check(x2_rom);
}
#include "mmx_netplay_test.inc"
int main(int argc,char **argv) {
  /* Reuse the very same compiled desktop host for muted two-peer checks.
   * Keep this dispatch in the QA executable; the release entry is unchanged. */
  if(argc>1 && !strcmp(argv[1],"--desktop")) {
    for(int i=1;i<argc;++i)argv[i]=argv[i+1];
    return MmxDesktopMain(argc-1,argv);
  }
  RtlEnableExtendedFrameTiming();
  int result=MmxStateChecksMain(argc,argv);
#if defined(SNES_HAS_LOBBY_CLIENT) && defined(SNESRECOMP_NET_ROLLBACK)
  if(!result && argc==2 && getenv("MMX2_NETPLAY_PAIR_ROOT")) {
    coop_netplay_pair(argv[1]);return 0;
  }
#endif
  if(!result && argc==3 && getenv("MMX2_COOP_CONTROLLER_CHECK")) {
    coop_fresh_process_check();coop_mod_startup_check(argv[1]);
  }
  if(!result && argc==2) {
    /* Exercise adaptive native/wide bounds in the same diagnostic stream. */
    for(int i=0;i<120;++i) {
      g_last_drawable_width=i<40?960:i<80?1920:1280;
      g_last_drawable_height=720;
      frame(i<60?SNES_PAD_RIGHT:0);
    }
    MmxReplayShutdown();
    if(getenv("MMX2_COOP_CONTROLLER_CHECK")) {
      coop_native_check(X2_COOP_X);coop_native_check(X2_COOP_ZERO);
      if(getenv("MMX2_LIFT_PROBE"))check(coop_lift_seen==3 && !coop_lift_bad,
          getenv("MMX2_LIFT_ITEM") && !strcmp(getenv("MMX2_LIFT_ITEM"),"17")?
          "both rosters retain original item17 initial horizontal support/carry; later parent-controlled phases remain unverified":
          "both rosters retain genuine custom-lift boarding, isolated carry and resources");
      if(getenv("MMX2_CRUSH_CONTACT_PROBE"))check(coop_crush_seen==15 && !coop_crush_bad,"both characters and seats retain actual native crush geometry, victim isolation and resources");
      if(getenv("MMX2_CRUSH_CLASS51_SUSPEND"))check((coop_suspend_seen[0]&3072)==3072 && (coop_suspend_seen[1]&3072)==3072,
          "both rosters retain exact current-build native class51 RTS futures through both real predicate passes");
      if(getenv("MMX2_SPIKE_CONTACT_PROBE"))check(coop_spike_seen==15 && !coop_spike_bad,"both characters and seats retain actual native spike geometry, victim isolation and resources");
      if(getenv("MMX2_JOIN_HAZARD_PROBE")) {
        unsigned kind=!strcmp(getenv("MMX2_JOIN_HAZARD_PROBE"),"oneway");
        check(coop_join_hazard_seen[kind]==15 && !coop_join_hazard_bad[kind],kind?
            "both seats and rosters provide native one-way landing/applicability evidence only; transient-floor join acceptance remains unverified":
            "both seats and rosters reject actual living spike joins with original safe-admission controls");
      }
      if(getenv("MMX2_WHEEL_DROP_PROBE"))check(coop_drop_seen==63 && !coop_drop_bad,"both rosters retain native floor-loss/drop/landing and landing-frame input timing for both players");
      if(getenv("MMX2_CAPSULE_INTERRUPT_PROBE"))check(!coop_capsule_interrupt_bad,"actual capsule fatal interruption retains its living survivor, native roles and team lives");
      if(getenv("MMX2_INDEPENDENT_FALLEN_TARGET_PROBE"))check(coop_fallen_target_seen==15,
          "both actual fallen victims and rosters exercise native independent targeting and caller restoration");
      if(getenv("MMX2_SUBTANK_ENTRY_PROBE"))check(coop_subtank_entry_seen==3,"both rosters qualify original and remote-only native one-shot first admission");
      if(getenv("MMX2_SUBTANK_INDEPENDENT_PROBE"))check(coop_subtank_visit_seen==15,
          "both actual SubTank collectors and rosters preserve native collected flags through independent view visits");
      if(getenv("MMX2_CAPTURE_INDEPENDENT_PROBE"))check(coop_capture_independent_seen==3,
          "both rosters exercise actual independent capture targeting and caller restoration");
      if(getenv("MMX2_CAPSULE_PAN_PROBE") && getenv("MMX2_CAPSULE_COOP"))check(capsule_pan_seen==3,
          "both roster assignments qualify actual independent native capsule pans and release");
      if(getenv("MMX2_ZERO_FIRELOCK_PROBE"))check(!coop_zero_firelock_missing,"actual Zero attacks remain blocked by the original stage-clear lock in both rosters");
      if(getenv("MMX2_CAPTURE_CHILD_PROBE"))check(!coop_capture_child_missing,"actual native capture child retains its eligible victim and release through partner approach in both rosters");
      if(getenv("MMX2_MACHINE_RIDER_PROBE") && !getenv("MMX2_HUMAN_SCENE_EXPORT"))check(coop_machine_seen==3 && !coop_machine_bad,"both rosters earn the stationary native ledge, support either or both riders and retain actual zero carry without moving separated non-riders");
      if(getenv("MMX2_WEATHER_CHECK"))check(coop_weather_seen==3 && !coop_weather_bad,"actual weather preserves native center and co-op HUD through adaptive views and actual world ownership changes in both rosters");
      if(getenv("MMX2_ZERO_STATE_LOCK_PROBE"))check(!coop_zero_state_lock_missing,"actual Zero buster/saber inputs remain blocked by either personal menu and actual dying/fallen states in both rosters");
      if(getenv("MMX2_ZERO_CAPSULE_LOCK"))check(!coop_zero_capsule_lock_bad,"actual capsule recorded input blocks Zero's real buster and saber requests in both rosters");
      if(getenv("MMX2_ZERO_CAPTURE_LOCK"))check(coop_zero_capture_lock_seen==3 && !coop_zero_capture_lock_bad,"actual native capture blocks Zero's real buster and saber requests in both rosters");
      if(getenv("MMX2_ZERO_DOOR_LOCK"))check(coop_zero_door_lock_seen==3 && !coop_zero_door_lock_bad,"actual Zero-owned door scripts block real buster and saber Fire in both rosters");
      if(getenv("MMX2_INDEPENDENT_DOOR_PROBE"))check(coop_door_view_seen==3,"both roster assignments adopt the actual remote door entrant's current and previous camera origins and limits");
      if(getenv("MMX2_JOIN_CLEARANCE_PROBE"))check(coop_join_clearance_seen==15 && !coop_join_clearance_bad,"actual hazardous Select joins are refused in both seats and rosters with resources intact");
      if(getenv("MMX2_HEAD_CONTACT_PROBE"))check(coop_head_seen==3,"both rosters qualify actual native head-only contact geometry");
      if(getenv("MMX2_PLATFORM_JOIN_PROBE"))check(coop_platform_join_seen==15,"both seats and rosters refuse moving-support joins with real static-ground admission controls");
      if(getenv("MMX2_PLATFORM_DROP_PROBE"))check(coop_platform_drop_seen==3,"both rosters retain same-frame native first-drop carry for both actual riders");
      if(getenv("MMX2_ZERO_AUDIO_PROBE")) {
        if(getenv("MMX2_ZERO_AUDIO_MOVEMENT"))check(coop_zero_audio_movement_seen==3,"both rosters qualify actual original-positive movement cue phases, owners, source pans and native SPC delivery");
        else if(getenv("MMX2_ZERO_AUDIO_OVERLAP"))check(coop_zero_audio_overlap_seen==3,"both rosters qualify actual overlapping charge/release/cancel cue, pan and native voice ownership");
        else check(!coop_zero_audio_missing,"actual Zero saber emits its native attack sound in both rosters");
      }
      if(getenv("MMX2_BURNER_CONTINUATION_PROBE"))check(coop_continuation_distinct[0] && coop_continuation_distinct[1],"the actual Burner workload reaches a suspended native pass in both rosters");
      if(getenv("MMX2_BURNER_FINITE_PROBE"))check((coop_suspend_seen[0]&0x2f000)==0x2f000 && (coop_suspend_seen[1]&0x2f000)==0x2f000,
          "both rosters retain all five actual E103 terrain and live owned-object continuation futures through explicit native cuts");
      if(getenv("MMX2_NATIVE_SUSPEND_PROBE"))check(coop_suspend_seen[0]==991 && coop_suspend_seen[1]==991,
          "both rosters retain every requested actual controller/contact/draw/solid/item suspension and its complete canonical/picture/PCM future");
      if(getenv("MMX2_BURNER_OWNER_PROBE")) {check(!coop_burner_owner_bad,"charged Burner movement and native trails retain creator ownership in both rosters");check(coop_burner_wall_positive==3,"original and co-op charged Burner reaches actual native wall contact");}
      if(getenv("MMX2_MINE_OWNER_PROBE")) {check(!coop_mine_owner_bad,"native Mine creator input and lifecycle match controls in both rosters");check(coop_mine_terrain_positive==3,"original and co-op Mines genuinely reach native terrain response");}
      if(getenv("MMX2_FIRST_CONTACT_PROBE"))check(!coop_first_return_missing,"native first-contact caller A/V results survive owner projection");
      if(getenv("MMX2_COOP_CADENCE_PROBE"))check(!coop_cadence_missing,"co-op preserves native hardware-frame world cadence within a single boundary update");
      if(getenv("MMX2_CHARGED_NATIVE_PROBE")) {
        if(getenv("MMX2_CHARGED_NATIVE_WITHDRAW"))check(coop_native_charge_withdraw_seen==3,
            "both native X seats qualify held pre-emission pixels and actual withdrawal/return retirement");
        else {
          printf("Native charged art failure mask: %02x\n",coop_native_charged_missing);
          check(!coop_native_charged_missing,"actual native charged weapon pixels match original Cx4/OAM/VRAM in both X seats");
        }
      }
      if(getenv("MMX2_CHARGED_PAIR_PROBE")) {
        printf("Native charged-pair failure mask: %02x\n",coop_charged_pair_bad);
        check(!coop_charged_pair_bad,"simultaneous native charged-buster poses and pixels match each own single-shooter control");
      }
      if(getenv("MMX2_CRYSTAL_RIDER_PROBE") && !getenv("MMX2_CRYSTAL_LADDER_SOURCE") && !getenv("MMX2_CRYSTAL_CALLER_PROBE")) {
        printf("Native Crystal support failure mask: %02x\n",coop_crystal_rider_missing);
        check(!coop_crystal_rider_missing,"actual native frozen-enemy support admits creator and teammate riders in both rosters");
      }
      if(getenv("MMX2_CRYSTAL_CALLER_PROBE")) {
        printf("Native Crystal genuine caller qualification: rosters=%02x\n",coop_crystal_caller_seen);
        check(coop_crystal_caller_seen==3,"both actual X seats refuse Crystal support on a genuine ladder while their eligible teammate and occupied native pools survive caller8F77/pass2 save and rollback");
      }
      if(getenv("MMX2_RETRY_SCAN_PROBE")){printf("Native retry scanner failure mask: %02x\n",coop_retry_bad);check(!coop_retry_bad,"same-stage native retry rearms both native/wide scans with either owner in both rosters");}
      if(getenv("MMX2_ARMOR_VISUAL_PROBE")) {
        printf("Native earned armor visibility failure mask: %02x\n",coop_armor_visual_missing);
        check(!coop_armor_visual_missing,"earned native X armor remains drawn after return and either personal menu in both rosters");
      }
      if(getenv("MMX2_DASH_ART_PROBE")) {
        printf("Native dash flame failure mask: %02x\n",coop_dash_missing);
        check(!coop_dash_missing,"either actual co-op dash creates its native visible flame at its creator in both rosters");
      }
      if((getenv("MMX2_LOW_ROOF_PROBE") || getenv("MMX2_ZERO_ROOF_FUNCTIONAL_PROBE")) && !getenv("MMX2_HUMAN_SCENE_EXPORT")) {
        printf("Native low-roof control failure mask: %02x seen=%02x\n",coop_roof_bad,coop_roof_seen);
        check(coop_roof_seen==(getenv("MMX2_ZERO_ROOF_FUNCTIONAL_PROBE")?6u:15u) && !coop_roof_bad,"both imported Zero seats retain native short dash, direction and speed while standing is blocked");
      }
      if(getenv("MMX2_CHASER_REJOIN_PROBE")) {
        printf("Native Chaser P1 return failure mask: %02x\n",coop_chaser_rejoin_fail);
        check(!coop_chaser_rejoin_fail,"P1 can return to a real cleared native Chaser floor in either roster");
      }
      if(getenv("MMX2_REWIND_UI_PROBE")) {
        printf("Co-op rewind visible-history failure mask: %02x\n",coop_rewind_ui_fail);
        check(!coop_rewind_ui_fail,"co-op rewind renders every retained history entry at its oldest selection");
      }
      if(getenv("MMX2_INDEPENDENT_VIEW_PROBE"))check(coop_view_native_seen==3 && !coop_view_native_bad,"both actual independent X seats retain source pictures, native separation and rollback without presentation writes");
      if(getenv("MMX2_INDEPENDENT_EFFECTS_PROBE"))check(coop_view_effects_seen==3,
          "both rosters retain both native creators' effects through actual separated-view canonical and picture replay");
      if(getenv("MMX2_INDEPENDENT_VISIT_PROBE"))check(coop_visit_seen==3,"both independent X seats retain the one native record's allocation, culling, visits and reentry");
      if(getenv("MMX2_BUBBLE_PRECHARGE_PROBE")) {
        printf("Bubble simultaneous held-input failure mask: %02x\n",coop_bubble_precharge_fail);
        check(!coop_bubble_precharge_fail,"two held Bubble charges retain matched native reserves and each owner's actual shared-RNG lifecycle in both rosters");
      }
    }
  }
  return result;
}

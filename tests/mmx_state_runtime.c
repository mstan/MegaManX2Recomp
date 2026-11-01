/* Run the shared real-ROM state checks with the desktop timing contract. */
#define main MmxStateChecksMain
#ifndef MMX_SHARED_STATE_RUNTIME
#define MMX_SHARED_STATE_RUNTIME "../snesrecomp/runner/tests/mmx_state_runtime.c"
#endif
#include MMX_SHARED_STATE_RUNTIME
#undef main
#include "x2_coop_runtime.h"
#include "x2_coop_terrain.h"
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
static void coop_terrain_query(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(!X2CoopControllerRoutingEnabled())return;
  int type=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
                             (int)coop_word(g_ram),(int)coop_word(g_ram+2));
  if(type!=(cpu->A&63))check(0,"landing query matches the original X2 collision lookup");
  ++coop_native_terrain_queries;
}
static void coop_contact_observe(CpuState *cpu,uint32_t pc) {
  if(coop_context.current==1)++coop_partner_contact;
  unsigned d=cpu->D;
  if((pc&65535)==0xd752 && d>=0xd18 && d<0x10d8 && !((d-0xd18)%64) &&
      g_ram[d] && (g_ram[d+0x27]&127) && g_ram[d+0x26] && !(g_ram[d+0x26]&128))
    coop_enemy=d;
}
static void coop_place(uint8_t *body,unsigned x,unsigned y) {
  body[5]=(uint8_t)x;body[6]=(uint8_t)(x>>8);
  body[8]=(uint8_t)y;body[9]=(uint8_t)(y>>8);
}
static void coop_contact_check(void) {
  /* Reach a real loaded enemy through normal world updates. Teleport only
   * the disposable test bodies for the contact; never write its damage, HP,
   * overlap return or the player's damage/invulnerability/result flags. */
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
  frame(SNES_PAD_SELECT<<12);frame(0);
  check(coop_context.players[1].status==X2_COOP_FALLEN,"Select cannot revive a fallen partner");
  check(RtlLoadSnapshotFromMemory(ready,n),"fatal anchor setup restores");
  coop_place(g_ram+X2_COOP_BODY,ex,ey);g_ram[X2_COOP_BODY+0x27]=2;
  coop_place(coop_context.players[1].body,ex-80,ey);
  for(unsigned i=0;i<4 && coop_context.players[0].status==X2_COOP_ALIVE;++i)frame(0);
  check(coop_context.players[0].status==X2_COOP_FALLEN && coop_context.anchor==1 && coop_context.current==1 &&
      g_ram[0x1fb3]==lives,"fatal anchor contact transfers the living world actor without a lost life");
  frame(SNES_PAD_SELECT);frame(0);
  check(coop_context.players[0].status==X2_COOP_FALLEN,"Select cannot revive fallen P1");
  check(RtlLoadSnapshotFromMemory(ready,n),"team wipe setup restores");
  coop_place(g_ram+X2_COOP_BODY,ex,ey);g_ram[X2_COOP_BODY+0x27]=2;
  coop_place(coop_context.players[1].body,ex,ey);coop_context.players[1].body[0x27]=2;
  for(unsigned i=0;i<4 && (coop_context.players[0].status==X2_COOP_ALIVE ||
      coop_context.players[1].status==X2_COOP_ALIVE);++i)frame(0);
  check(coop_context.players[0].status==X2_COOP_FALLEN && coop_context.players[1].status==X2_COOP_FALLEN,
        "one actual enemy hit can wipe both overlapping seats");
  for(unsigned i=0;i<1800 && (g_ram[0x1fb3]==lives || coop_context.players[1].status!=X2_COOP_ALIVE);++i)frame(0);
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
static void coop_withdraw_check(void) {
  uint8_t energy[X2_COOP_ENERGY_BYTES];
  memcpy(energy,coop_context.players[1].energy,sizeof(energy));
  unsigned hp=coop_context.players[1].body[0x27]&127;
  for(unsigned i=0;i<89;++i)frame(SNES_PAD_SELECT<<12);
  check(coop_context.players[1].status==X2_COOP_ALIVE,"partner remains enrolled before 90 Select frames");
  frame(SNES_PAD_SELECT<<12);
  check(coop_context.players[1].status==X2_COOP_ABSENT,"90 Select frames withdraw partner");
  frame(0);frame(SNES_PAD_SELECT<<12);
  check(coop_context.players[1].status==X2_COOP_ALIVE &&
      (coop_context.players[1].body[0x27]&127)==hp &&
      !memcmp(energy,coop_context.players[1].energy,sizeof(energy)),"safe partner rejoin retains personal HP and energy");
  frame(0);
  for(unsigned i=0;i<89;++i)frame(SNES_PAD_SELECT);
  check(coop_context.players[0].status==X2_COOP_ALIVE,"P1 remains enrolled before 90 Select frames");
  frame(SNES_PAD_SELECT);
  check(coop_context.players[0].status==X2_COOP_ABSENT && coop_context.anchor==1 && coop_context.current==1,
        "P1 withdrawal hands the native world actor to P2");
  unsigned x=coop_word(g_ram+X2_COOP_BODY+5);
  for(unsigned i=0;i<10;++i)frame(SNES_PAD_RIGHT<<12);
  check(coop_word(g_ram+X2_COOP_BODY+5)>x,"sole P2 world actor retains seat 2 input");
  frame(SNES_PAD_SELECT);
  check(coop_context.players[0].status==X2_COOP_ALIVE && !coop_context.anchor && !coop_context.current,
        "P1 rejoins safely and recovers the native world anchor");
  frame(0);
}
static void coop_terrain_observe(CpuState *cpu,uint32_t pc) {
  (void)cpu;(void)pc;
  if(coop_context.current==1)++coop_partner_terrain;
}
static void coop_animation_observe(CpuState *cpu,uint32_t pc) {
  if(cpu->D!=X2_COOP_BODY)return;
  if((pc&65535)==0xc690 && coop_animation_starts++<16)
    printf("co-op animation start: seat=%u group=%u sequence=%u pose=%u bounds=%04x\n",
           coop_context.current,g_ram[X2_COOP_BODY+0x16],cpu->A&255,
           g_ram[X2_COOP_BODY+0x17]&127,coop_word(g_ram+X2_COOP_BODY+0x20));
}
static void coop_boundary(CpuState *cpu,uint32_t pc) {
  (void)cpu;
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
  /* Select Wire Sponge through the original stage loader (same prerequisite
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
  check(X2CoopContextInit(&coop_context,g_ram,roster),"co-op context initializes");
  /* Partner begins absent. Production enrollment must select safe live ground
   * and initialize its native action fields before any paired update. */
  unsigned zero=roster==X2_COOP_ZERO?0:1;
  coop_entries=coop_returns=coop_animation_starts=coop_zero_chr_skipped=0;
  coop_partner_terrain=coop_zero_geometry=coop_partner_objects=coop_partner_shots=0;
  coop_partner_contact=coop_enemy=0;
  coop_native_terrain_queries=0;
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
  check(interp_bridge_add_pre_opcode_hook(0x00cf80,coop_object_observe) &&
        interp_bridge_add_pre_opcode_hook(0x00d0a0,coop_object_observe) &&
        interp_bridge_add_pre_opcode_hook(0x00d107,coop_object_observe),"native owned-object observation registers");
  check(interp_bridge_add_pre_opcode_hook(0x08d752,coop_contact_observe) &&
        interp_bridge_add_pre_opcode_hook(0x08d79a,coop_contact_observe),"native contact observation registers");
  check(interp_bridge_add_pre_opcode_hook(0x08cb5f,coop_terrain_query),"native landing-query observation registers");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"game runtime attaches verified original Zero resources");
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
    check(g_ppu->extraObjectCount==1,"original Zero surface binds to existing PPU compositor");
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
    coop_withdraw_check();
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
    check(X2CoopRuntimeDetach(),"co-op runtime detaches after balanced native passes");
    X2ZeroAssetsFree(coop_zero_assets);coop_zero_assets=NULL;
  }
}
int main(int argc,char **argv) {
  RtlEnableExtendedFrameTiming();
  int result=MmxStateChecksMain(argc,argv);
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
    }
  }
  return result;
}

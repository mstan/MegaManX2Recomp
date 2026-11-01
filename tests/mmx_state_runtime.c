/* Run the shared real-ROM state checks with the desktop timing contract. */
#define main MmxStateChecksMain
#ifndef MMX_SHARED_STATE_RUNTIME
#define MMX_SHARED_STATE_RUNTIME "../snesrecomp/runner/tests/mmx_state_runtime.c"
#endif
#include MMX_SHARED_STATE_RUNTIME
#undef main
#include "x2_coop_controller.h"
#include "snes/interp_bridge.h"
static X2CoopContext coop_context;
static X2CoopController coop_controller;
static unsigned coop_entries, coop_returns;
static unsigned coop_word(const uint8_t *p) { return p[0]|(unsigned)p[1]<<8; }
static void coop_boundary(CpuState *cpu,uint32_t pc) {
  if ((pc&0xffff)==0x9430 && !coop_controller.pass) {
    coop_context.players[1].input=RtlGetPadState(1);
    ++coop_entries;
  }
  int route=X2CoopControllerBoundary(&coop_controller,&coop_context,cpu,g_ram,pc);
  if(route<0) check(0,"co-op native controller frame remains balanced");
  if(route>0) interp_bridge_pre_opcode_redirect((uint32_t)route);
  else if((pc&0xffff)==0x94c3 && !coop_controller.pass) ++coop_returns;
}
static void coop_native_check(void) {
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
  printf("co-op fixture: scene=%u/%u/%u player=%u/%u hp=%u\n",g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x9d9],g_ram[0x9da],g_ram[0x9ff]&127);
  check(g_ram[0x9d9]==2,"co-op fixture has initialized native player");
  check(X2CoopContextInit(&coop_context,g_ram,X2_COOP_X),"co-op context initializes");
  /* A controller-only fixture: clone native X's initialized context. This
   * bypasses enrollment/landing and does not claim Zero or rendering works. */
  coop_context.players[1]=coop_context.players[0];
  coop_context.players[1].character=X2_COOP_ZERO;
  check(interp_bridge_add_pre_opcode_hook(0x089430,coop_boundary) &&
        interp_bridge_add_pre_opcode_hook(0x0894c3,coop_boundary),"co-op native hooks register");
  X2CoopControllerSetRoutingEnabled(true);
  unsigned initial=coop_word(coop_context.players[1].body+5);
  for(unsigned i=0;i<30;++i) frame(SNES_PAD_RIGHT<<12);
  unsigned p1=coop_word(g_ram+0x9dd),p2=coop_word(coop_context.players[1].body+5);
  printf("co-op native controller fixture: p1=%u p2=%u initial=%u entries=%u returns=%u\n",
         p1,p2,initial,coop_entries,coop_returns);
  check(coop_entries>=20 && coop_returns==coop_entries && !coop_controller.pass,
        "both native controller passes finish through one shared epilogue");
  check(p2>initial && p2>p1,"seat 2 native input moves its own body");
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
    if(getenv("MMX2_COOP_CONTROLLER_CHECK")) coop_native_check();
  }
  return result;
}

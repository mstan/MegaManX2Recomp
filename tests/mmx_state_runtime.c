/* Run the shared real-ROM state checks with the desktop timing contract. */
#define main MmxStateChecksMain
#ifndef MMX_SHARED_STATE_RUNTIME
#define MMX_SHARED_STATE_RUNTIME "../snesrecomp/runner/tests/mmx_state_runtime.c"
#endif
#include MMX_SHARED_STATE_RUNTIME
#undef main
#include "x2_coop_runtime.h"
#include "snes/interp_bridge.h"
#include "x2_zero_animation.h"
#include "snes/cart.h"
static X2CoopContext coop_context;
static unsigned coop_entries, coop_returns;
static unsigned coop_animation_starts;
static unsigned coop_zero_chr_skipped;
static unsigned coop_partner_terrain;
static unsigned coop_zero_geometry;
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
  if((pc&65535)==0x9430 && coop_context.current==1) {
    const uint8_t *g=g_snes->cart->rom+0x32153;
    if((int8_t)g[6]-g[8]!=-26 || (int8_t)g[6]+g[8]!=16)
      check(0,"Zero native terrain shape is taller with the same foot origin");
    ++coop_zero_geometry;
  }
  if((pc&65535)==0x94c3 && pass->pass==2 && coop_context.current==1)++coop_returns;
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
   * bypasses enrollment/landing; full collision/combat/lifecycle remain separate. */
  coop_context.players[1]=coop_context.players[0];
  coop_context.players[1].character=X2_COOP_ZERO;
  const char *zero_rom=getenv("MMX2_COOP_ZERO_ROM");
  check(zero_rom!=NULL,"native Zero fixture requires owner X3 ROM");
  {
    char error[256];
    check(X2ZeroAssetsBuild(zero_rom,"zero-coop-test.bin",error,sizeof(error)),"owner X3 ROM imports for native fixture");
    coop_zero_assets=X2ZeroAssetsLoad("zero-coop-test.bin",error,sizeof(error));
    check(coop_zero_assets!=NULL,"native fixture loads original Zero resources");
    check(X2ZeroAnimationMapBuild(&coop_zero_map,g_snes->cart->rom,g_snes->cart->romImageSize,coop_zero_assets),"native X2 animations map to original Zero graphs");
    check(X2ZeroAnimationStart(&coop_zero_map,coop_zero_assets,0x49,&coop_context.players[1].zero_animation),"Zero idle initializes from original graph");
  }
  check(interp_bridge_add_pre_opcode_hook(0x089430,coop_boundary) &&
        interp_bridge_add_pre_opcode_hook(0x0894c3,coop_boundary),"co-op native hooks register");
  check(interp_bridge_add_pre_opcode_hook(0x08c690,coop_animation_observe) &&
        interp_bridge_add_pre_opcode_hook(0x08c673,coop_animation_observe),"native animation observation registers");
  check(interp_bridge_add_pre_opcode_hook(0x08c9b9,coop_zero_chr),"Zero keeps native X CHR isolated");
  check(interp_bridge_add_pre_opcode_hook(0x08c31d,coop_terrain_observe),"native partner terrain observation registers");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"game runtime attaches verified original Zero resources");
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
  printf("co-op native floor: p1_y=%u p2_y=%u partner_passes=%u\n",coop_word(g_ram+0x9e0),
         coop_word(coop_context.players[1].body+8),coop_partner_terrain);
  if(coop_zero_assets) {
    check(coop_context.players[1].zero_animation.valid && coop_context.players[1].zero_animation.pose>=3 &&
          coop_context.players[1].zero_animation.pose<=12,"moving seat uses original Zero running animation");
    check(g_ppu->extraObjectCount==1,"original Zero surface binds to existing PPU compositor");
    check(coop_zero_chr_skipped>1,"Zero animation changes preserve the native X CHR owner");
    const char *shot=getenv("MMX2_COOP_SCREENSHOT");
    if(shot) {
      FILE *f=fopen(shot,"wb");check(f!=NULL,"native fixture capture opens");
      unsigned width=256+g_ppu->extraLeftRight*2;
      fprintf(f,"P6\n%u 224\n255\n",width);
      for(unsigned y=0;y<224;++y) for(unsigned x=0;x<width;++x) {
        const uint8_t *p=g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4;
        uint8_t rgb[3]={p[2],p[1],p[0]};fwrite(rgb,1,3,f);
      }
      fclose(f);
    }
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
    if(getenv("MMX2_COOP_CONTROLLER_CHECK")) coop_native_check();
  }
  return result;
}

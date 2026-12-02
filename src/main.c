/* Title identity and render hooks for the engine desktop host. */
#include "desktop/host_main.h"
#include "desktop/config.h"
#include "snesrecomp_rom_identity.h"
#include "snes/ppu.h"
#include "widescreen.h"
#include "x2_rtl.h"
#include "x2_display.h"
#include "x2_spc_player.h"
#include "replay_adapter.h"
#include <stdlib.h>
extern const RtlGameInfo kX2GameInfo;

static void prepare_frame(int dw,int dh,int *w,int *h) {
  *w=X2Display_ComputeFrameWidth(dw,dh,g_config.widescreen && !X2UseNativeFrame()); *h=224;
  int extra; X2ReplayViewport(w,&extra);
}
static void begin_frame(unsigned number) {
  (void)number; X2ConfigureWsHud();
  static int overlay_enabled=-1;
  if(overlay_enabled<0) { const char *e=getenv("SNESRECOMP_WS_BG3"); overlay_enabled=!(e && e[0]=='0'); }
  bool overlay=overlay_enabled && g_ppu->screenEnabled[1]==0x04 && !(g_ppu->screenEnabled[0]&0x04);
  PpuSetWidescreenLayerRepeat(g_ppu,overlay?0x04:0x00);
  PpuSetWidescreenLineEnhancer(g_ppu,NULL,NULL); X2ConfigureWsBgMargins();
}
void X2Display_SetWidescreenEnabled(bool enabled) { snesrecomp_desktop_set_widescreen(enabled); }
bool X2Display_IsWidescreenEnabled(void) { return g_config.widescreen; }
bool X2Display_IsWidescreenActive(void) { return g_ws_active; }
int X2Display_GetCurrentFrameWidth(void) { return snesrecomp_desktop_frame_width(); }
#ifndef MMX_DESKTOP_ENTRY
#define MMX_DESKTOP_ENTRY main
#endif
int MMX_DESKTOP_ENTRY(int argc,char **argv) {
  ConfigUseStateMenuDefaults();
  static const SnesDesktopHostGame game={
    .display_name="Mega Man X2",.window_title="Mega Man X2 (Recompiled)",
    .launcher_title="Mega Man X2 — Launcher",.region="(USA)",
    .rom_file=SNESRECOMP_ROM_FILE,.expected_sha256_hex=SNESRECOMP_ROM_EXPECTED_SHA256,
    .expected_crc32_hex=SNESRECOMP_ROM_EXPECTED_CRC32,.game_id=SNESRECOMP_ROM_GAME_ID,
    .build_version=SNESRECOMP_BUILD_VERSION,.env_prefix="MMX",.game_info=&kX2GameInfo,
    .debug_port=4383,.widescreen_supported=1,.native_widescreen=1,.state_menu_hotkeys=1,
    .simulation_hz=60.0,.create_spc_player=SmwSpcPlayer_Create,.prepare_frame=prepare_frame,
    .begin_sim_frame=begin_frame,.window_base_width=X2Display_GetWindowBaseWidth,
    .window_base_height=X2Display_GetWindowBaseHeight,.replay_session=&kX2ReplaySession,
  };
  return snesrecomp_desktop_main(&game,argc,argv);
}

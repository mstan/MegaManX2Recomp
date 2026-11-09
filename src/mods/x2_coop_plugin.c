#include "mod_runtime.h"
#include "x2_coop_session.h"
#include "x2_netplay.h"
#include "x2_display.h"
#include "x2_coop_runtime.h"
#include "sdl_compat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void failed(const char *error) {
  fprintf(stderr,"[x2-coop] %s\n",error);
  SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Cannot start X2 co-op",error,NULL);
  exit(EXIT_FAILURE); /* Never advertise co-op that silently runs stock. */
}
static void reset(void) {
  if(!X2CoopSessionDisable())failed("Cannot change characters during an unfinished game update. Restart the game.");
  X2Display_SetFixedAspect(NULL);
  X2CoopRuntimeSetCompactHud(false);
}
static void activate(void) {
  char path[4096],role[16]={0},hud[16]={0},error[256];
  if(!snes_mod_runtime_resource_path_c("megaman-x2.coop","coop","x3-rom",path,sizeof(path)))
    failed("Select the original Mega Man X3 USA ROM in co-op settings.");
  snes_mod_runtime_feature_option_value_c("megaman-x2.coop","coop","player1",role,sizeof(role));
  if(strcmp(role,"x") && strcmp(role,"zero"))failed("Choose X or Zero for Player 1.");
  if(!X2CoopSessionEnable(path,!strcmp(role,"zero"),error,sizeof(error)))failed(error);
  snes_mod_runtime_feature_option_value_c("megaman-x2.coop","coop","hud-layout",hud,sizeof(hud));
  X2CoopRuntimeSetCompactHud(!strcmp(hud,"compact"));
  if(!X2NetplayApplyView())failed("Cannot apply the room's fixed online view.");
  fprintf(stderr,"[x2-coop] original X3 Zero ready; Player 1=%s, Player 2=%s\n",
      !strcmp(role,"zero")?"Zero":"X",!strcmp(role,"zero")?"X":"Zero");
}
SNES_MOD_CONSTRUCTOR(x2_register_coop_plugin) {
  (void)snes_mod_register_reset_callback(reset);
  (void)snes_mod_register_activation_plugin("megaman-x2.coop",activate);
}

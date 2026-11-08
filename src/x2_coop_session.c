#include "x2_coop_session.h"
#include "x2_coop_runtime.h"
#include "x2_coop_view.h"
#include <stdio.h>
#include <string.h>
extern uint8_t g_ram[0x20000];
static X2CoopContext state;
static X2ZeroAssets *assets;
static unsigned character;
bool X2CoopSessionEnable(const char *rom,unsigned role,char *error,size_t size) {
  if(assets || role>1) {if(error && size)snprintf(error,size,"Invalid or already active co-op profile.");return false;}
  X2ZeroAssets *prepared=X2ZeroAssetsFromRom(rom,error,size);if(!prepared)return false;
  if(!X2CoopContextInit(&state,g_ram,role) || !X2CoopRuntimeAttach(&state,prepared)) {
    X2ZeroAssetsFree(prepared);if(error && size)snprintf(error,size,"Cannot initialize X2 co-op on this machine.");return false;
  }
  assets=prepared;character=role;if(error && size)error[0]=0;return true;
}
bool X2CoopSessionDisable(void) {
  if(assets && !X2CoopRuntimeDetach())return false;
  X2ZeroAssetsFree(assets);assets=NULL;X2CoopViewsConfigure(false);return true;
}
bool X2CoopSessionReady(void) {return assets && X2CoopRuntimeAttached();}
bool X2CoopSessionAssetIdentity(uint8_t digest[32]) {
  return X2CoopSessionReady() && X2ZeroAssetsFingerprint(assets,digest);
}
void X2CoopSessionMachineReset(void) {
  /* RuntimeMachineReset invalidates old pointers before this releases
   * resources belonging to the previous machine. */
  X2ZeroAssetsFree(assets);assets=NULL;memset(&state,0,sizeof(state));
}
bool X2CoopSessionHardwareReset(void) {
  if(!assets)return true;
  return X2CoopContextInit(&state,g_ram,character) && X2CoopRuntimeAttach(&state,assets);
}

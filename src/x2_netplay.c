/* X1 session policy at 8a1806c, restricted to original X3 Zero and X2 weapons.
 * Transport, resource agreement, cold boot and rollback remain shared. */
#include "x2_netplay.h"
#include "x2_coop_session.h"
#include "x2_display.h"
#include "mmx_replay.h"
#include "mod_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(SNESRECOMP_NET)
#include "netplay/snes_netplay.h"
#include "common_rtl.h"
#include "sdl_compat.h"
static int save_sandbox;
static void profile_settled(uint32_t profile,uint32_t transcript) {
  /* Namespace X2C1 admits only the portable C simulation and original X3 USA
   * Zero, alongside the existing build/content checks. No SIMD simulation
   * profile is advertised. The immutable wire transcript includes both
   * peers' actual CPU/backend offers and the selected profile before frame0. */
  if(profile!=0)abort();
  fprintf(stderr,"[x2-coop] execution profile=portable-c-v1 transcript=%08x X3=65b03268afac296330e8ff8d60dd0825879e13ed658b37713c034a3bd074f1d7\n",transcript);
}
static void prepare_profile(void) {
  uint32_t cpu=(SDL_HasSSE2()?1u:0u)|(SDL_HasAVX2()?2u:0u)|(SDL_HasNEON()?4u:0u);
  uint32_t backend=1,architecture=0;
#if defined(SNESRECOMP_HAS_GENERATED_CODE) && SNESRECOMP_HAS_GENERATED_CODE
  backend|=2;
#endif
#if defined(__x86_64__) || defined(_M_X64)
  architecture=2;
#elif defined(__i386__) || defined(_M_IX86)
  architecture=1;
#elif defined(__aarch64__) || defined(_M_ARM64)
  architecture=3;
#elif defined(__arm__) || defined(_M_ARM)
  architecture=4;
#endif
  snes_netplay_set_profile_caps(0x58324331u,cpu,backend,1,architecture,profile_settled);
}
#endif

#if defined(RECOMP_LAUNCHER)
#include "recomp_launcher.h"
static const char *const coop="megaman-x2.coop",*const wide="megaman-x2.enhancement.widescreen";
static const RecompLauncherCModProvider *mods;
static const RecompLauncherCNetplayCallbacks *net;
static RecompLauncherCModProvider provider;
static RecompLauncherCNetplayCallbacks callbacks;
static int active;
static char error[512];
int X2NetplayActive(void) {return active;}
static int fail(const char *message) {snprintf(error,sizeof(error),"%s",message);return 0;}
static int view(char value[32]) {
  return snes_mod_runtime_feature_option_value_c(coop,"coop","online-view",value,32) &&
      (!strcmp(value,"native") || !strcmp(value,"16:9") || !strcmp(value,"21:9") || !strcmp(value,"32:9"));
}
static int apply_wide(void) {
  char value[32]={0};
  if(!view(value))return fail("Choose a fixed online view in co-op settings.");
  return mods->feature_enable(mods->ctx,wide,"widescreen",strcmp(value,"native")!=0);
}
static int validate(void) {
  if(!active || !snes_mod_runtime_feature_enabled_c(coop,"coop"))
    return fail("Netplay requires the development X / Zero Co-op package and your Mega Man X3 USA ROM.");
  char value[32]={0},role[16]={0};
  if(!view(value))return fail("Choose a fixed online view in co-op settings.");
  snes_mod_runtime_feature_option_value_c(coop,"coop","player1",role,sizeof(role));
  if(strcmp(role,"x") && strcmp(role,"zero"))return fail("Choose X or original Zero for Player 1.");
  if((snes_mod_runtime_feature_enabled_c(wide,"widescreen")!=0)!=(strcmp(value,"native")!=0))
    return fail("The online view and widescreen selection disagree. Choose the room's online view again.");
  error[0]=0;return 1;
}
static const char *mod_error(void *ctx) {return error[0]?error:mods->last_error(ctx);}
static const char *net_error(void *ctx) {return error[0]?error:net->last_error?net->last_error(ctx):"";}
static void clear_error(void *ctx) {error[0]=0;if(net->clear_last_error)net->clear_last_error(ctx);}
static void mode_changed(int enabled) {
  error[0]=0;
  if(!enabled) {
    snes_mod_runtime_end_temporary_c();active=0;X2Display_SetFixedAspect(NULL);return;
  }
  if(active)return;
  mods=snes_mod_runtime_launcher_provider_c();
  if(!mods || !snes_mod_runtime_begin_temporary_c()) {fail("Cannot prepare the co-op netplay settings.");return;}
  active=1;
  if(!mods->feature_enable(mods->ctx,coop,"coop",1)) {fail("Restore the development X / Zero Co-op package.");return;}
  if(!apply_wide())fail("Cannot prepare the room's fixed view. Restore the bundled widescreen package.");
}
static int feature_enable(void *ctx,const char *pkg,const char *feature,int enabled) {
  error[0]=0;
  if(active && !strcmp(pkg,coop) && !enabled)return fail("Two-player netplay requires X / Zero Co-op.");
  if(active && !strcmp(pkg,wide))return fail("Choose the room's online view in co-op settings.");
  return mods->feature_enable(ctx,pkg,feature,enabled);
}
static int set_enabled(void *ctx,const char *pkg,int enabled) {
  error[0]=0;
  if(active && ((!strcmp(pkg,coop) && !enabled) || !strcmp(pkg,wide)))
    return fail("Use the required co-op profile and its online view for netplay.");
  return mods->set_enabled(ctx,pkg,enabled);
}
static int feature_get(void *ctx,int index,RecompLauncherCModFeature *out) {
  if(!mods->feature_get(ctx,index,out))return 0;
  if(!strcmp(out->package_id,coop)) {
    if(!active)--out->option_count;
    else if(!out->has_error)snprintf(out->status,sizeof(out->status),"Required for two-player netplay (development)");
  }
  if(active && !strcmp(out->package_id,wide))out->hidden=1;
  return 1;
}
static int option_get(void *ctx,const char *pkg,const char *fid,int index,RecompLauncherCModOption *out) {
  if(!active && !strcmp(pkg,coop)) {
    int visible=0;
    for(int i=0;mods->feature_option_get(ctx,pkg,fid,i,out);++i) {
      if(!strcmp(out->id,"online-view"))continue;
      if(visible++==index)return 1;
    }
    return 0;
  }
  return mods->feature_option_get(ctx,pkg,fid,index,out);
}
static int set_option(void *ctx,const char *pkg,const char *fid,const char *option,const char *value) {
  error[0]=0;
  if(!strcmp(pkg,coop) && !strcmp(option,"online-view")) {
    if(!active)return fail("Open Netplay to choose the room's fixed online view.");
    if(!mods->feature_set_option(ctx,pkg,fid,option,value))return 0;
    return apply_wide();
  }
  return mods->feature_set_option(ctx,pkg,fid,option,value);
}
static int commit_netplay(void *ctx,const char *rom) {return validate() && mods->commit(ctx,rom);}
static int no(void *ctx) {(void)ctx;return 0;}
static int create(void *ctx,const char *name,char *endpoint,const char *password,
    const RecompLauncherCSettings *settings,int lan,int slots) {
  (void)slots;mode_changed(1);if(!validate())return -1;
  if(net->allow_spectators_set)net->allow_spectators_set(ctx,0);
  return net->create(ctx,name,endpoint,password,settings,lan,2);
}
static int fill_launch(void *ctx,RecompLauncherCNetplayLaunch *out) {
  if(!net->fill_launch(ctx,out))return 0;
  if(out->is_spectator || out->host_spectates || out->max_slots!=2 || out->player_count!=2 ||
      (out->occupied_mask && out->occupied_mask!=3) || out->local_slot<0 || out->local_slot>1)
    return fail("Mega Man X2 co-op netplay requires exactly two seated players.");
  return 1;
}
void X2NetplayConfigureLauncher(RecompLauncherCGameInfo *info) {
  if(!info || !info->mods || !info->netplay_supported || !info->netplay)return;
  mods=info->mods;provider=*mods;
  provider.feature_enable=feature_enable;provider.set_enabled=set_enabled;
  provider.feature_get=feature_get;provider.feature_option_get=option_get;
  provider.feature_set_option=set_option;provider.commit_netplay=commit_netplay;
  provider.last_error=mod_error;info->mods=&provider;info->netplay_mode_changed=mode_changed;
  net=info->netplay;callbacks=*net;callbacks.create=create;callbacks.fill_launch=fill_launch;
  callbacks.last_error=net_error;callbacks.clear_last_error=clear_error;
  callbacks.allow_spectators_get=NULL;callbacks.allow_spectators_set=NULL;
  callbacks.host_can_spectate=no;callbacks.automatch_available=no;info->netplay=&callbacks;
}
int X2NetplayPrepare(int from_lobby,char *reason,size_t capacity) {
  if(MmxReplayPlaying()) {
    snprintf(reason,capacity,"Start netplay from a cold boot without diagnostic replay.");return 0;
  }
  if(!from_lobby)mode_changed(1);
  if(validate())return 1;
  snprintf(reason,capacity,"%s",error);return 0;
}
int X2NetplayApplyView(void) {
  char value[32]={0};
  return !active || (view(value) && X2Display_SetFixedAspect(value));
}
int X2NetplayReady(char *reason,size_t capacity) {
  if(active && X2CoopSessionReady() && validate()) {
#if defined(SNESRECOMP_NET)
    prepare_profile();
#endif
    return 1;
  }
  snprintf(reason,capacity,"%s",error[0]?error:"The required original X3 Zero profile did not activate.");return 0;
}
#else
int X2NetplayActive(void) {return 0;}
void X2NetplayConfigureLauncher(struct RecompLauncherCGameInfo *info) {(void)info;}
int X2NetplayPrepare(int from_lobby,char *reason,size_t capacity) {
  (void)from_lobby;snprintf(reason,capacity,"This build has no netplay launcher integration.");return 0;
}
int X2NetplayReady(char *reason,size_t capacity) {return X2NetplayPrepare(0,reason,capacity);}
int X2NetplayApplyView(void) {return 1;}
#endif
void X2NetplayBeforeFrame(void) {
#if defined(SNESRECOMP_NET)
  if(X2NetplayActive() && snes_netplay_active() && !save_sandbox) {
    RtlSetSaveRoot(snes_netplay_local_slot()==0?"saves/netplay-x2-host":"saves/netplay-x2-guest");
    RtlEnsureSaveDir();save_sandbox=1;
    fprintf(stderr,"[x2-coop] session save root -> %s\n",RtlSaveRoot());
  }
#endif
}
void X2NetplayShutdown(void) {
#if defined(SNESRECOMP_NET)
  if(save_sandbox) {RtlSetSaveRoot(NULL);save_sandbox=0;}
#endif
}

#include "x2_zero_assets.h"
#include "x2_zero_animation.h"
#include "x2_zero_geometry.h"
#include "x2_zero_combat.h"
#include "sha256.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Also the private offline importer used while the gameplay port is under
 * development. It never enables co-op or accepts an arbitrary source ROM. */
int main(int argc,char **argv) {
  char error[256];
  if(argc==3 && !strcmp(argv[1],"fingerprint")) {
    X2ZeroAssets *a=X2ZeroAssetsLoad(argv[2],error,sizeof(error));uint8_t digest[32];
    if(!a || !X2ZeroAssetsFingerprint(a,digest)) {fprintf(stderr,"%s\n",error);X2ZeroAssetsFree(a);return 1;}
    for(unsigned i=0;i<32;++i)printf("%02x",digest[i]);puts("");
    X2ZeroAssetsFree(a);return 0;
  }
  if(argc==4 && !strcmp(argv[1],"compare-rom")) {
    X2ZeroAssets *a=X2ZeroAssetsFromRom(argv[2],error,sizeof(error)),*b=X2ZeroAssetsLoad(argv[3],error,sizeof(error));
    if(!a || !b) {fprintf(stderr,"%s\n",error);X2ZeroAssetsFree(a);X2ZeroAssetsFree(b);return 1;}
    int ok=1;
    for(unsigned i=0;i<152;++i)ok=ok && !memcmp(X2ZeroAssetsPose(a,i),X2ZeroAssetsPose(b,i),128*128);
    for(unsigned i=0;i<66;++i)ok=ok && !memcmp(X2ZeroAssetsChargePose(a,i),X2ZeroAssetsChargePose(b,i),128*128);
    for(unsigned i=0;i<128;++i)ok=ok && X2ZeroAssetsColor(a,i)==X2ZeroAssetsColor(b,i);
    for(unsigned i=0;i<48;++i)ok=ok && X2ZeroAssetsChargeColor(a,i/16,i%16)==X2ZeroAssetsChargeColor(b,i/16,i%16);
    for(unsigned i=0;i<256;++i)ok=ok && X2ZeroAssetsHudColor(a,i%16,i/16)==X2ZeroAssetsHudColor(b,i%16,i/16);
    ok=ok && !memcmp(X2ZeroAssetsAnimation(a),X2ZeroAssetsAnimation(b),X2_ZERO_ANIMATION_BYTES) &&
        !memcmp(X2ZeroAssetsMuzzle(a),X2ZeroAssetsMuzzle(b),X2_ZERO_MUZZLE_BYTES) &&
        !memcmp(X2ZeroAssetsSaberBounds(a),X2ZeroAssetsSaberBounds(b),40) &&
        !memcmp(X2ZeroAssetsSoundData(a),X2ZeroAssetsSoundData(b),143);
    X2ZeroAssetsFree(a);X2ZeroAssetsFree(b);return ok?0:1;
  }
  if(argc==4 && !strcmp(argv[1],"map")) {
    X2ZeroAssets *a=X2ZeroAssetsLoad(argv[3],error,sizeof(error));
    if(!a) {fprintf(stderr,"%s\n",error);return 1;}
    FILE *f=fopen(argv[2],"rb");if(!f){X2ZeroAssetsFree(a);return 1;}
    fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);
    if(size<=0 || size>8*1024*1024){fclose(f);X2ZeroAssetsFree(a);return 1;}
    uint8_t *rom=malloc((size_t)size);
    if(!rom || fread(rom,1,(size_t)size,f)!=(size_t)size){free(rom);fclose(f);X2ZeroAssetsFree(a);return 1;}
    fclose(f);
    uint8_t digest[32];sha256_compute(rom,(size_t)size,digest);
    static const uint8_t expected[32]={0xf3,0x24,0x67,0x55,0xf6,0x08,0xa1,0xe1,
      0xdc,0x9c,0x84,0x8b,0x61,0xda,0x3b,0x82,0x4c,0x78,0x53,0xb2,0x9b,0x3b,0xe4,0x0d,
      0xf6,0xfc,0x7f,0x27,0x93,0xa8,0x87,0xed};
    X2ZeroAnimationMap map;
    int ok=!memcmp(digest,expected,32) && X2ZeroAnimationMapBuild(&map,rom,(size_t)size,a);
    if(!ok){free(rom);X2ZeroAssetsFree(a);return 1;}
    X2ZeroGeometry geometry;
    ok=X2ZeroGeometryInit(&geometry,rom,(size_t)size) && X2ZeroGeometrySelect(&geometry,true);
    ok=ok && (int8_t)rom[0x32153+6]-rom[0x32153+8]==-26 &&
       (int8_t)rom[0x32153+6]+rom[0x32153+8]==16 &&
       (int8_t)rom[0x33045+6]-rom[0x33045+8]==-18 &&
       X2ZeroGeometrySelect(&geometry,false);
    ok=ok && X2ZeroCombatInstallBounds(rom,(size_t)size,a);
    X2ZeroCombatRemoveBounds(rom);
    sha256_compute(rom,(size_t)size,digest);ok=ok && !memcmp(digest,expected,32);
    /* Original X2 group0 directory2F:A222, selected through2F:A000.
     * These entries are actual interior records, not guessed Zero aliases.
     * The native vehicle presenter handles every pose in either tail with
     * the same original X3 idle helmet/shoulders used by qualified7B. */
    unsigned root=0x2f*32768;
    unsigned base=rom[root+0x2000]|(unsigned)rom[root+0x2001]<<8;
    const uint8_t *pilot=rom+root+(base&32767);
    unsigned p7b=pilot[0x7b*2]|(unsigned)pilot[0x7b*2+1]<<8;
    unsigned p7c=pilot[0x7c*2]|(unsigned)pilot[0x7c*2+1]<<8;
    unsigned p7d=pilot[0x7d*2]|(unsigned)pilot[0x7d*2+1]<<8;
    static const uint8_t native_pilot_records[]={8,0,0x68,8,0,0x6a,8,128,0x69,0xfd,0xff};
    ok=ok && base==0xa222 && p7b==0x13b && p7c==p7b+3 && p7d==p7b+6 &&
        !memcmp(pilot+p7b,native_pilot_records,sizeof(native_pilot_records)) &&
        !map.offsets[0x7b] && !map.offsets[0x7c] && !map.offsets[0x7d];
    printf("native_zero_pilot_tails: 7B=%04x 7C=%04x 7D=%04x original_Zero_presenter_pose=00\n",p7b,p7c,p7d);
    free(rom);
    if(!ok){X2ZeroAssetsFree(a);return 1;}
    printf("native_sequences=%u exact_zero_graphs=%u resolved_zero_graphs=%u\n",map.native_sequences,map.exact,map.matched);
    printf("animation_offsets=");for(unsigned i=0;i<map.native_sequences;++i)printf("%s%04x",i?",":"",map.offsets[i]);puts("");
    X2ZeroAnimation animation={0};
    ok=map.native_sequences==133 && map.exact==100 && map.matched==127 &&
       X2ZeroAnimationStart(&map,a,0x52,&animation) && animation.pose==3 && animation.timer==2;
    for(unsigned i=0;i<200 && ok;++i)ok=X2ZeroAnimationAdvance(a,&animation) && X2ZeroAnimationValid(&animation);
    ok=ok && X2ZeroAnimationStart(&map,a,0x66,&animation) && animation.pose==81 &&
       !X2ZeroAnimationStart(&map,a,255,&animation) && X2ZeroAnimationValid(&animation) && !animation.valid;
    ok=ok && X2ZeroAnimationStart(&map,a,0x70,&animation) && animation.pose==61 && animation.timer==2;
    for(unsigned i=0;i<7 && ok;++i)ok=X2ZeroAnimationAdvance(a,&animation);
    ok=ok && animation.pose==0 && animation.timer==255 && animation.flags==128;
    ok=ok && X2ZeroAnimationStart(&map,a,0x79,&animation) && animation.pose==82 && animation.timer==2 &&
        X2ZeroAnimationStart(&map,a,0x7a,&animation) && animation.pose==85 && animation.timer==7;
    ok=ok && X2ZeroAnimationStart(&map,a,0x81,&animation) && animation.pose==29 && animation.timer==3 &&
        X2ZeroAnimationStart(&map,a,0x82,&animation) && animation.pose==24 && animation.timer==4 &&
        X2ZeroAnimationStart(&map,a,0x83,&animation) && animation.pose==25 && animation.timer==4 &&
        X2ZeroAnimationStart(&map,a,0x84,&animation) && animation.pose==28 && animation.timer==3;
    static uint8_t ram[0x20000];ram[0xd1]=ram[0xd2]=4;ram[0x9d9]=2;
    ram[0x9ff]=16;ram[0xa03]=4;ram[0xa0f]=64;
    X2ZeroCombat combat={0};
    for(unsigned i=1;i<=201;++i) {
      ram[0xa0f]=64;ram[0xa13]=i==1?64:0;
      X2ZeroCombatBegin(&combat,a,ram);X2ZeroCombatEnd(&combat,ram);
      ok=ok && combat.charge==i && X2ZeroCombatValid(&combat);
    }
    ram[0xa0f]=ram[0xa13]=0;
    unsigned emitted=0,terminal=0,recovered=0;
    for(unsigned i=1;i<=19;++i) {
      X2ZeroCombatBegin(&combat,a,ram);X2ZeroCombatEnd(&combat,ram);
      if(!emitted && ram[0x10d8])emitted=i;
      if(!terminal && combat.end)terminal=i;
      if(i>1 && !recovered && !combat.burst)recovered=i;
    }
    printf("original_zero_first_burst: emission=%u terminal=%u recovered=%u\n",emitted,terminal,recovered);
    ok=ok && emitted==8 && recovered==18 && !combat.burst && combat.combo==1 && combat.ready;
    /* Reproduce the native door-entry boundary: the actor still runs while
     * its pending forced action owns the upcoming controller dispatch. */
    memset(ram+0x10d8,0,0x240);ram[0xa0d]=0;
    combat.shot_mask=0;combat.combo=2;combat.ready=1;
    ram[0x9da]=4;ram[0xa7b]=0x98;ram[0xa0f]=ram[0xa13]=64;
    X2ZeroCombatBegin(&combat,a,ram);X2ZeroCombatEnd(&combat,ram);
    ok=ok && !combat.slash && !combat.combo && !combat.ready && !ram[0x10d8] && !ram[0xa0d];
    /* The native request is still pending; the hook must not consume it or
     * force the player into the script on the guest controller's behalf. */
    ok=ok && ram[0xa7b]==0x98 && ram[0x9da]==4 && X2ZeroCombatValid(&combat);
    X2ZeroAssetsFree(a);return ok?0:1;
  }
  if (argc==4 && !strcmp(argv[1],"build")) {
    if (!X2ZeroAssetsBuild(argv[2],argv[3],error,sizeof(error))) {
      fprintf(stderr,"%s\n",error); return 1;
    }
    puts("Imported original X3 Zero assets."); return 0;
  }
  if(argc==3 && (!strcmp(argv[1],"check") || !strcmp(argv[1],"check-rom"))) {
    X2ZeroAssets *a=!strcmp(argv[1],"check")?X2ZeroAssetsLoad(argv[2],error,sizeof(error)):
        X2ZeroAssetsFromRom(argv[2],error,sizeof(error));
    if (!a) { fprintf(stderr,"%s\n",error); return 1; }
    unsigned visible=0, pixels=0;
    static uint16_t right[128*128],left[128*128];
    for (unsigned i=0;i<X2_ZERO_POSES;++i) {
      const uint8_t *p=X2ZeroAssetsPose(a,i);
      if(!X2ZeroAssetsRenderPose(a,i,0,right,128) || !X2ZeroAssetsRenderPose(a,i,1,left,128))return 1;
      for (unsigned j=0;j<128*128;++j) {
        pixels+=p[j]!=0;
        if(right[j]!=(p[j]?(X2ZeroAssetsColor(a,p[j])|0x8000):0) || left[(j/128)*128+127-j%128]!=right[j])return 1;
      }
    }
    for (unsigned y=0;y<16;++y) for(unsigned x=0;x<16;++x)
      visible+=X2ZeroAssetsHudColor(a,x,y)>=0;
    int ok=pixels && visible==218 && !X2ZeroAssetsPose(a,152) &&
      !X2ZeroAssetsChargePose(a,66) && X2ZeroAssetsHudColor(a,16,0)==-1 &&
      X2ZeroAssetsAnimation(a) && X2ZeroAssetsMuzzle(a) && X2ZeroAssetsSaberBounds(a) && X2ZeroAssetsSoundData(a);
    printf("poses=152 charge_poses=66 body_pixels=%u badge_pixels=%u\n",pixels,visible);
    X2ZeroAssetsFree(a); return ok ? 0 : 1;
  }
  fprintf(stderr,"Usage: x2_zero_import build X3-ROM PACK | check PACK\n");
  return 2;
}

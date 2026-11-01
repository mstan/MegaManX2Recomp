#include "x2_zero_assets.h"
#include <stdio.h>
#include <string.h>

/* Also the private offline importer used while the gameplay port is under
 * development. It never enables co-op or accepts an arbitrary source ROM. */
int main(int argc,char **argv) {
  char error[256];
  if (argc==4 && !strcmp(argv[1],"build")) {
    if (!X2ZeroAssetsBuild(argv[2],argv[3],error,sizeof(error))) {
      fprintf(stderr,"%s\n",error); return 1;
    }
    puts("Imported original X3 Zero assets."); return 0;
  }
  if (argc==3 && !strcmp(argv[1],"check")) {
    X2ZeroAssets *a=X2ZeroAssetsLoad(argv[2],error,sizeof(error));
    if (!a) { fprintf(stderr,"%s\n",error); return 1; }
    unsigned visible=0, pixels=0;
    for (unsigned i=0;i<X2_ZERO_POSES;++i) {
      const uint8_t *p=X2ZeroAssetsPose(a,i);
      for (unsigned j=0;j<128*128;++j) pixels+=p[j]!=0;
    }
    for (unsigned y=0;y<16;++y) for(unsigned x=0;x<16;++x)
      visible+=X2ZeroAssetsHudColor(a,x,y)>=0;
    int ok=pixels && visible==218 && !X2ZeroAssetsPose(a,152) &&
      !X2ZeroAssetsChargePose(a,66) && X2ZeroAssetsHudColor(a,16,0)==-1 &&
      X2ZeroAssetsAnimation(a) && X2ZeroAssetsMuzzle(a) && X2ZeroAssetsSaberBounds(a);
    printf("poses=152 charge_poses=66 body_pixels=%u badge_pixels=%u\n",pixels,visible);
    X2ZeroAssetsFree(a); return ok ? 0 : 1;
  }
  fprintf(stderr,"Usage: x2_zero_import build X3-ROM PACK | check PACK\n");
  return 2;
}

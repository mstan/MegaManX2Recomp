#include "x2_zero_assets.h"
#include "x2_zero_audio.h"
#include "sha256.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

enum {
  HEADER = 20, PALETTE = HEADER, BOUNDS = PALETTE + 256,
  HUD = BOUNDS + 40, HUD_COLORS = HUD + 128,
  ANIMATION = HUD_COLORS + 32, MUZZLE = ANIMATION + X2_ZERO_ANIMATION_BYTES,
  POSES = MUZZLE + X2_ZERO_MUZZLE_BYTES,
  POSE_BYTES = X2_ZERO_WIDTH * X2_ZERO_HEIGHT,
  CHARGE_COLORS = POSES + X2_ZERO_POSES * POSE_BYTES,
  CHARGE = CHARGE_COLORS + 96,
  SOUNDS = CHARGE + X2_ZERO_CHARGE_POSES * POSE_BYTES,
  PACK_BYTES = SOUNDS + X2_ZERO_AUDIO_BYTES
};
struct X2ZeroAssets { uint8_t bytes[PACK_BYTES]; };
static unsigned word(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }
static void fail(char *error, size_t size, const char *message) {
  if (error && size) snprintf(error, size, "%s", message);
}
static FILE *open_pack(const char *path) {
#ifdef _WIN32
  int count=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,path,-1,NULL,0);
  if (!count) return NULL;
  wchar_t *wide=malloc((size_t)count*sizeof(*wide));
  if (!wide) return NULL;
  FILE *f=NULL;
  if (MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,path,-1,wide,count)) f=_wfopen(wide,L"rb");
  free(wide);return f;
#else
  return fopen(path,"rb");
#endif
}
static X2ZeroAssets *validate(X2ZeroAssets *a,char *error,size_t size) {
  const uint8_t *b=a->bytes;
  int ok = !memcmp(b,"MMXZERO8",8) && word(b+8)==128 && word(b+10)==128 &&
       word(b+12)==64 && word(b+14)==64 && word(b+16)==117 && word(b+18)==35;
  /* Sprite pixels index the original 128-color OBJ palette. */
  for (size_t i=POSES; ok && i<CHARGE_COLORS; ++i) ok=b[i]<128;
  for (size_t i=CHARGE; ok && i<SOUNDS; ++i) ok=b[i]<16;
  static const uint8_t sound_identity[32]={0xe2,0x8b,0xe0,0x74,0x0c,0x2d,0xeb,0x19,
    0xd0,0x5e,0xbc,0x4a,0x88,0xb3,0xde,0x39,0xe5,0xbd,0x53,0xd1,0x09,0x34,0xd7,0x19,
    0xf4,0xa7,0xf0,0x14,0xaa,0x6c,0x09,0xea};
  uint8_t digest[32];sha256_compute(b+SOUNDS,X2_ZERO_AUDIO_BYTES,digest);
  ok=ok && !memcmp(digest,sound_identity,sizeof(digest));
  for (unsigned i=0; ok && i<40; i+=4)
    ok=b[BOUNDS+i+2] && b[BOUNDS+i+2]<=64 && b[BOUNDS+i+3] && b[BOUNDS+i+3]<=64;
  for (unsigned i=0; ok && i<136; ++i) {
    unsigned p=word(b+ANIMATION+i*2);
    ok=p>=272 && p+3<=X2_ZERO_ANIMATION_BYTES && b[ANIMATION+p] && b[ANIMATION+p+2]<117;
  }
  for (unsigned i=0; ok && i<117; ++i) ok=!(b[MUZZLE+i]&1) && b[MUZZLE+i]<=74;
  if (!ok) { free(a); fail(error,size,"Invalid Zero asset pack."); return NULL; }
  if (error && size) error[0]=0;
  return a;
}
X2ZeroAssets *X2ZeroAssetsLoad(const char *path,char *error,size_t size) {
  if(!path || !*path) {fail(error,size,"Select a local Zero asset pack.");return NULL;}
  FILE *f=open_pack(path);
  if(!f) {fail(error,size,"Cannot open Zero asset pack.");return NULL;}
  X2ZeroAssets *a=malloc(sizeof(*a));
  int ok=a && fread(a->bytes,1,PACK_BYTES,f)==PACK_BYTES && fgetc(f)==EOF && !ferror(f);
  fclose(f);
  if(!ok) {free(a);fail(error,size,"Incomplete or oversized Zero asset pack.");return NULL;}
  return validate(a,error,size);
}
X2ZeroAssets *X2ZeroAssetsLoadBytes(const void *data,size_t bytes,char *error,size_t size) {
  if(!data || bytes!=PACK_BYTES) {fail(error,size,"Incomplete or oversized Zero asset pack.");return NULL;}
  X2ZeroAssets *a=malloc(sizeof(*a));
  if(!a) {fail(error,size,"Cannot allocate Zero assets.");return NULL;}
  memcpy(a->bytes,data,bytes);return validate(a,error,size);
}
void X2ZeroAssetsFree(X2ZeroAssets *a) { free(a); }
int X2ZeroAssetsFingerprint(const X2ZeroAssets *a,uint8_t digest[32]) {
  if(!a || !digest)return 0;
  sha256_compute(a->bytes,sizeof(a->bytes),digest);return 1;
}
const uint8_t *X2ZeroAssetsPose(const X2ZeroAssets *a,unsigned pose) {
  return a && pose<X2_ZERO_POSES ? a->bytes+POSES+pose*POSE_BYTES : NULL;
}
const uint8_t *X2ZeroAssetsChargePose(const X2ZeroAssets *a,unsigned pose) {
  return a && pose<X2_ZERO_CHARGE_POSES ? a->bytes+CHARGE+pose*POSE_BYTES : NULL;
}
int X2ZeroAssetsRenderPose(const X2ZeroAssets *a,unsigned pose,int facing_left,uint16_t *pixels,size_t stride) {
  const uint8_t *source=X2ZeroAssetsPose(a,pose);
  if(!source || !pixels || stride<128 || stride>SIZE_MAX/sizeof(*pixels)/128)return 0;
  for(unsigned y=0;y<128;++y)for(unsigned x=0;x<128;++x) {
    unsigned color=source[y*128+(facing_left?127-x:x)];
    pixels[y*stride+x]=color ? (uint16_t)(X2ZeroAssetsColor(a,color)|0x8000) : 0;
  }
  return 1;
}
uint16_t X2ZeroAssetsColor(const X2ZeroAssets *a,unsigned index) {
  return a && index<128 ? (uint16_t)(word(a->bytes+PALETTE+index*2)&0x7fff) : 0;
}
uint16_t X2ZeroAssetsChargeColor(const X2ZeroAssets *a,unsigned phase,unsigned index) {
  return a && phase<3 && index<16 ? (uint16_t)(word(a->bytes+CHARGE_COLORS+phase*32+index*2)&0x7fff) : 0;
}
int X2ZeroAssetsHudColor(const X2ZeroAssets *a,unsigned x,unsigned y) {
  if (!a || x>=16 || y>=16) return -1;
  unsigned tile=(x/8)+(y/8)*2, row=y%8, col=x%8, color=0;
  const uint8_t *p=a->bytes+HUD+tile*32+row*2;
  for (unsigned plane=0;plane<4;++plane)
    color|=((p[plane/2*16+plane%2]>>(7-col))&1)<<plane;
  return color ? (int)(word(a->bytes+HUD_COLORS+color*2)&0x7fff) : -1;
}
const uint8_t *X2ZeroAssetsAnimation(const X2ZeroAssets *a) { return a ? a->bytes+ANIMATION : NULL; }
const uint8_t *X2ZeroAssetsMuzzle(const X2ZeroAssets *a) { return a ? a->bytes+MUZZLE : NULL; }
const uint8_t *X2ZeroAssetsSaberBounds(const X2ZeroAssets *a) { return a ? a->bytes+BOUNDS : NULL; }
const uint8_t *X2ZeroAssetsSoundData(const X2ZeroAssets *a) { return a ? a->bytes+SOUNDS : NULL; }

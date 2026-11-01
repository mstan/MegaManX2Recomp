#include "x2_zero_geometry.h"
#include <string.h>
enum { NORMAL=0x32153, DASH=0x33045 };
/* Original X3 $86:B40E/$B422, translated -8 vertically to X2's foot
 * origin, as in X1's qualified import. Keep X2's native dash terrain
 * clearance: the taller standing shape must not enlarge low passages. */
static const uint8_t zero_normal[10]={0,0xfb,6,18,0,0,0xfb,6,21,8};
static const uint8_t zero_dash[10]={0,2,6,11,0,0,0xff,6,17,8};
bool X2ZeroGeometryInit(X2ZeroGeometry *g,uint8_t *rom,size_t size) {
  static const uint8_t native_normal[10]={0,255,6,14,0,0,255,6,17,8};
  static const uint8_t native_dash[10]={0,5,6,8,0,0,255,6,17,8};
  if(!g || !rom || size<DASH+10 || memcmp(rom+NORMAL,native_normal,10) ||
      memcmp(rom+DASH,native_dash,10))return false;
  memset(g,0,sizeof(*g));g->rom=rom;g->valid=1;
  memcpy(g->normal,rom+NORMAL,10);memcpy(g->dash,rom+DASH,10);return true;
}
bool X2ZeroGeometrySelect(X2ZeroGeometry *g,bool zero) {
  if(!g || !g->valid || !g->rom)return false;
  if(g->zero!=(unsigned)zero) {
    memcpy(g->rom+NORMAL,zero?zero_normal:g->normal,10);
    memcpy(g->rom+DASH,zero?zero_dash:g->dash,10);
    g->zero=(uint8_t)zero;
  }
  return true;
}

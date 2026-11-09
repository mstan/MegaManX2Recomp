#include "x2_zero_geometry.h"
#include "x2_coop_terrain.h"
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
  memset(g,0,sizeof(*g));g->rom=rom;g->size=size;g->valid=1;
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
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
static void putword(uint8_t *p,unsigned value) {p[0]=(uint8_t)value;p[1]=(uint8_t)(value>>8);}
static bool standing_blocked(const X2ZeroGeometry *g,const uint8_t *r) {
  const uint8_t *b=r+0x9d8;
  if(!g || !g->valid || !g->zero || !g->rom || b[1]!=2 || !(b[0x27]&127) ||
      !((b[0x2b]|b[0x2c])&4) || b[0x30] || b[0x6e] || b[0xa3] ||
      r[0x1f24] || r[0x1f2b] || r[0x1f63])return false;
  /* CD95's standing ceiling is -26; CE4C's upper standing side row
   * is -18. Check the center and both six-pixel edges against the same
   * authored classes33..3D, whose native side/ceiling handlers are solid.
   * Dash's side rows (-1,-10,+8) still run through native terrain work. */
  int x=(int)word(b+5),y=(int)word(b+8);
  for(int dx=-6;dx<=6;dx+=6)for(int dy=-26;dy<=-18;dy+=8) {
    int type=X2CoopTerrainClass(r,g->rom,g->size,x+dx,y+dy);
    if(type>=0x33 && type<=0x3d)return true;
  }
  return false;
}
void X2ZeroGeometrySlideTick(const X2ZeroGeometry *g,uint8_t r[0x20000]) {
  if(!r || !standing_blocked(g,r))return;
  uint8_t *b=r+0x9d8;
  /* Recover a stopped/standing body through native14's own initializer.
   * Do not replace hurt, airborne, ladder, vehicle or scripted controllers. */
  if((b[2]==0 || b[2]==4 || b[2]==0x20) && word(b+0x20)==0xa153) {
    b[2]=0x14;b[3]=0;
  }
}
unsigned X2ZeroGeometrySlideHold(const X2ZeroGeometry *g,uint8_t r[0x20000],unsigned pc) {
  if(!r || !standing_blocked(g,r) || r[0x9da]!=0x14)return 0;
  uint8_t *b=r+0x9d8;
  switch(pc&0x7fffff) {
    case 0x089cc3:return 0x9ccf; /* No standing jump into this roof. */
    case 0x089cec:return 0x9cef; /* Release/reverse/wall must not select20. */
    case 0x089cef: {
      /* Native C610 integrates1A and terrain resolves the actual wall.
       * Update on every held-short step, including a restart from zero;
       * testing only the native exit branch strands an already stopped
       * slide when the forward direction becomes legal again. */
      unsigned direction=b[0x37]&3;
      if(direction==1 || direction==2) {
        unsigned speed=word(b+0x1a);if(speed&0x8000)speed=0x10000-speed;
        if(!speed)speed=word(b+0x5c);
        b[0x69]=(uint8_t)((b[0x69]&~64)|(direction==1?64:0));
        putword(b+0x1a,direction==1?speed:0x10000-speed);
      } else putword(b+0x1a,0);
      return 0;
    }
    case 0x089cf2:
      /* Skip DEC52/BMI9CEC while headroom is absent. Leaving52 at zero
       * lets the original expiry/recovery run as soon as standing is safe. */
      b[0x52]=0;return 0x9cf6;
    default:return 0;
  }
}

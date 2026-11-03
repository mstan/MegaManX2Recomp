#include "x2_coop_terrain.h"
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
int X2CoopTerrainClass(const uint8_t r[0x20000],const uint8_t *rom,size_t size,int x,int y) {
  if(!r || !rom || x<0 || x>=8192 || y<0 || y>=8192)return -1;
  unsigned screen=r[0xe800+(y>>8)*32+(x>>8)];
  unsigned cell=0x2800+((screen*512+((y&240)<<1)+((x&240)>>3))&65535);
  unsigned address=(word(r+0x9c2)|(unsigned)r[0x9c4]<<16)+word(r+cell);
  if((address&65535)<32768 || address>0xffffff)return -1;
  size_t offset=((address>>16)&127)*32768+(address&32767);
  return offset<size?rom[offset]&63:-1;
}
/* Same half/quarter slopes as the native floor handlers $08:D26A..D431.
 * Landing excludes one-way/transient tiles and both native spike classes. */
static int surface(int type,int x) {
  unsigned u=(x&15)+1;
  if(type==1)return 16-(int)(u/2);
  if(type==2)return 8-(int)(u/2);
  if(type==3)return 8+(int)(u/2);
  if(type==4)return (int)(u/2);
  if(type>=5 && type<=8)return 16-(type-5)*4-(int)(u/4);
  if(type>=9 && type<=12)return 12-(type-9)*4+(int)(u/4);
  if(type==0x13 || (type>=0x34 && type<=0x38) || (type>=0x3b && type<=0x3d))return 0;
  return -1;
}
static bool blocked(int type,int x,int y) {
  if(type<0 || type>=0x33)return true;
  int h=surface(type,x);return h>=0 && h<=(y&15);
}
/* Common clearance for ground enrollment and an already living scene return.
 * Keep the whole body visible and clear of terrain, hazards and actors. */
static bool clear_placement(const uint8_t *r,const uint8_t *rom,size_t size,
                            int px,int py,int x,int floor,int height,unsigned support) {
  int camera_x=(int)word(r+0x1e5d),camera_y=(int)word(r+0x1e60);
  if(x-12<camera_x || x+12>=camera_x+256 || floor-height<camera_y || floor>camera_y+224)return false;
  for(int cx=px;cx!=x;cx+=x>px?1:-1)
    if(blocked(X2CoopTerrainClass(r,rom,size,cx,py-8),cx,py-8))return false;
  for(int y=floor-height;y<floor;++y)for(int dx=-10;dx<=10;dx+=5)
    if(blocked(X2CoopTerrainClass(r,rom,size,x+dx,y),x+dx,y))return false;
  for(unsigned d=0xcc8;d<0x10d8;d+=d==0xcc8?0x50:64)if(r[d] && d!=support) {
    int dx=(int)word(r+d+5)-x,dy=(int)word(r+d+8)-(floor-16);
    if(dx>-28 && dx<28 && dy>-40 && dy<32)return false;
  }
  return true;
}
/* Original class45's87CC lookup is the arena's collision floor, separate
 * from ordinary tiles. Require a live native support witness before using
 * its current map; stale/uninitialized maps and generic moving supports
 * never become enrollment ground. No floor AI or shared timer runs here. */
static unsigned height_floor_support(const uint8_t *r) {
  if(!(r[0xa04]&4) || r[0x9d9]!=2 || !(r[0x9ff]&127))return 0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(r[d] && r[d+10]==0x45 && r[d+1])return d;
  return 0;
}
static int height_floor_y(const uint8_t *r,int x,int reference) {
  unsigned index=(((x&255)>>1)+r[0x1f57])&127;
  int floor=(reference&~255)|((r[0x6b00+index]+0xd0)&255);
  if(floor<reference-128)floor+=256;
  if(floor>reference+128)floor-=256;
  return floor;
}
bool X2CoopHasFloorBelow(const uint8_t r[0x20000],const uint8_t *rom,size_t size,int x,int y) {
  if(!r || !rom || x<0 || x>=8192 || y<0 || y>=8192)return false;
  int bottom=(int)word(r+0x1e6c)+256;if(bottom>8192)bottom=8192;
  for(int tile=y&~15;tile<bottom;tile+=16) {
    int h=surface(X2CoopTerrainClass(r,rom,size,x,tile),x);
    if(h>=0 && tile+h>=y && tile+h<bottom)return true;
  }
  if(height_floor_support(r)) {
    int floor=height_floor_y(r,x,y+16);
    if(floor>=y && floor<bottom)return true;
  }
  return false;
}
bool X2CoopFindLandingNear(const uint8_t r[0x20000],const uint8_t *rom,size_t size,
                            unsigned character,int px,int py,uint16_t *out_x,uint16_t *out_y) {
  if(!r || !rom || !out_x || !out_y || character>1 || px<0 || px>=8192 || py<0 || py>=8192)return false;
  int camera_x=(int)word(r+0x1e5d),camera_y=(int)word(r+0x1e60);
  int height=character?44:36;
  unsigned support=height_floor_support(r);
  const int gaps[]={32,-32,48,-48,64,-64};
  for(unsigned i=0;i<sizeof(gaps)/sizeof(gaps[0]);++i) {
    int x=px+gaps[i];if(x-12<camera_x || x+12>=camera_x+256)continue;
    for(int offset=-16;offset<=24;++offset) {
      int floor=py+16+offset;
      int h=surface(X2CoopTerrainClass(r,rom,size,x,floor),x);
      if(h<0 || h!=(floor&15) || floor-height<camera_y || floor>=camera_y+224)continue;
      if(clear_placement(r,rom,size,px,py,x,floor,height,0)) {
        *out_x=(uint16_t)x;*out_y=(uint16_t)(floor-16);return true;
      }
    }
    if(support) {
      int floor=height_floor_y(r,x,py+16);bool clear=true;
      /* Use a clear crest/flat footprint, rather than embedding an edge
       * of the taller imported body in the live height field. */
      for(int dx=-10;dx<=10;dx+=5)if(height_floor_y(r,x+dx,floor)<floor)clear=false;
      if(clear && floor>=py && floor<=py+40 &&
          clear_placement(r,rom,size,px,py,x,floor,height,support)) {
        *out_x=(uint16_t)x;*out_y=(uint16_t)(floor-16);return true;
      }
    }
  }
  return false;
}
bool X2CoopFindLanding(const uint8_t r[0x20000],const uint8_t *rom,size_t size,
                        unsigned character,uint16_t *out_x,uint16_t *out_y) {
  return r && X2CoopFindLandingNear(r,rom,size,character,word(r+0x9dd),word(r+0x9e0),out_x,out_y);
}

bool X2CoopFindSceneReturn(const uint8_t r[0x20000],const uint8_t *rom,size_t size,
                            unsigned character,uint16_t *out_x,uint16_t *out_y) {
  if(X2CoopFindLanding(r,rom,size,character,out_x,out_y))return true;
  if(!r || !rom || !out_x || !out_y || character>1)return false;
  /* A released door must not park a living partner until the owner lands.
   * Resume native gravity in clear space beside the owner. This never joins
   * an absent player or revives a fallen player; the scene owns those checks. */
  int px=(int)word(r+0x9dd),py=(int)word(r+0x9e0),height=character?44:36;
  const int gaps[]={32,-32,48,-48,64,-64,16,-16,0};
  for(unsigned i=0;i<sizeof(gaps)/sizeof(gaps[0]);++i) {
    int x=px+gaps[i];
    if(clear_placement(r,rom,size,px,py,x,py+16,height,0)) {
      *out_x=(uint16_t)x;*out_y=(uint16_t)py;return true;
    }
  }
  return false;
}

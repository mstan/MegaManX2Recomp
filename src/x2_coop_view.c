/* Native X1 independent-camera follow/pan/history policy, adapted to the
 * verified X2 USA camera block and02:EB53 region command interpreter. */
#include "x2_coop_view.h"
#include <string.h>
#include <limits.h>
static bool independent;
static X2CoopViewState state;
static const uint8_t *rom;
static size_t rom_size;
static const unsigned targets[4]={0x1e6e,0x1e70,0x1e78,0x1e7e};
static unsigned word(const uint8_t *r){return r[0]|(unsigned)r[1]<<8;}
static void putword(uint8_t *r,unsigned v){r[0]=(uint8_t)v;r[1]=(uint8_t)(v>>8);}
static int clamp(int v,int lo,int hi){if(hi<lo)hi=lo;return v<lo?lo:v>hi?hi:v;}
static unsigned rom_word(unsigned a){size_t p=0x10000+(a&32767);return rom && a>=32768 && p+2<=rom_size?word(rom+p):0;}
static unsigned rom_byte(unsigned a){size_t p=0x10000+(a&32767);return rom && a>=32768 && p<rom_size?rom[p]:0;}
static const uint8_t *body(const uint8_t *r,const X2CoopContext *p,unsigned seat){return seat==p->current?r+X2_COOP_BODY:p->players[seat].body;}
static bool living(const uint8_t *r,const X2CoopContext *p,unsigned seat){const uint8_t *b=body(r,p,seat);return p->players[seat].status==X2_COOP_ALIVE && (b[0x27]&127) && b[2]!=12 && !p->players[seat].transport.phase;}
void X2CoopViewsConfigure(bool value){independent=value;if(!value)X2CoopViewsReset();}
bool X2CoopViewsIndependent(void){return independent;}
bool X2CoopViewsBossClass(unsigned k){return k==0x1d || k==0x1e || k==0x23 || k==0x34 || k==0x35 || k==0x38 || k==0x3b || k==0x3c || k==0x4b || k==0x61 || k==0x68;}
void X2CoopViewsSetRom(const uint8_t *r,size_t size){rom=r;rom_size=size;}
void X2CoopViewsReset(void){memset(&state,0,sizeof(state));}
const X2CoopViewState *X2CoopViewsState(void){return &state;}
bool X2CoopViewsValidState(const X2CoopViewState *s){
  if(!s || s->valid>3 || s->camera_valid>3 || s->stage>12 || s->initialized>1)return false;
  for(unsigned seat=0;seat<2;++seat){
    for(unsigned i=0;i<4;++i)if(s->limits[seat][i]>8192 || s->current[seat][i]>8192)return false;
    for(unsigned i=0;i<2;++i)if(s->camera[seat][i]>8192)return false;
    if((s->valid&(1u<<seat)) && (s->limits[seat][0]>s->limits[seat][1] || s->limits[seat][2]>s->limits[seat][3]))return false;
  }
  return true;
}
void X2CoopViewsSetState(const X2CoopViewState *s){state=*s;}
void X2CoopViewsPlayerLimits(const uint8_t *r,const X2CoopContext *p,unsigned seat,int out[4]){
  for(unsigned i=0;i<4;++i)out[i]=word(r+0x1e66+i*2);
  if(independent && p->initialized && seat<2 && state.stage==r[0x1fad] && (state.valid&(1u<<seat)))
    for(unsigned i=0;i<4;++i)out[i]=state.limits[seat][i];
}
void X2CoopViewsUpdate(const uint8_t *r,const X2CoopContext *p,bool scene,bool menu){
  if(!independent || !p->initialized || r[0x1fad]>12)return;
  unsigned stage=r[0x1fad];
  if(!state.initialized || state.stage!=stage){X2CoopViewsReset();state.stage=(uint8_t)stage;state.initialized=1;}
  if(scene || r[0xd1]!=4 || r[0xd2]!=4){state.valid=0;return;}
  if(menu)return;
  /* Native shared encounter locks supersede authored region targets. */
  if(r[0x1f63]){state.valid=0;return;}
  for(unsigned d=0xd18;d<0x10d8;d+=64)
    if(r[d] && !r[d+11] && X2CoopViewsBossClass(r[d+10])){state.valid=0;return;}
  unsigned data=rom_word(rom_word(0xebe9));
  unsigned first=rom_word(0xebe9+stage*2),end=stage<12?rom_word(0xebeb+stage*2):data;
  if(data<0xec03 || data>=0xfae4 || first<0xec03 || end<first || end>data || ((end-first)&1))return;
  for(unsigned seat=0;seat<2;++seat){
    unsigned bit=1u<<seat;
    if(!living(r,p,seat)){state.valid&=(uint8_t)~bit;continue;}
    if(!(state.valid&bit)){for(unsigned i=0;i<4;++i)state.limits[seat][i]=(uint16_t)word(r+targets[i]);state.valid|=(uint8_t)bit;}
    const uint8_t *b=body(r,p,seat);unsigned x=word(b+5),y=word(b+8);
    for(unsigned e=first;e<end;e+=2){
      unsigned rec=rom_word(e);
      if(rec<data || rec+8>=0xfae4 || x>=rom_word(rec) || x<rom_word(rec+2) || y>=rom_word(rec+4) || y<rom_word(rec+6))continue;
      for(unsigned n=8;n<64 && rec+n<0xfae4;++n){
        unsigned cmd=rom_byte(rec+n);if(!cmd)break;
        unsigned address=rom_word(0xfae4+(cmd-1)*4),value=rom_word(0xfae6+(cmd-1)*4);
        if(value>8192)continue;
        for(unsigned i=0;i<4;++i)if(address==targets[i])state.limits[seat][i]=(uint16_t)value;
      }
    }
  }
}
static int follow(int b,int c,int lo,int hi,int speed){int d=b-c,want=d<lo?b-lo:d>hi?b-hi:c;return clamp(want,c-speed,c+speed);}
static int limit_step(int target,int current,int camera,int b,int previous,int zone,int speed,bool minimum){
  if(target==current)return current;
  if(minimum?target>=camera:target<camera)return minimum?(camera+speed<target?camera+speed:target):(camera-speed>=target?camera-speed:target);
  if((uint16_t)(b-camera-zone+2)<4)return target;
  int movement=(int16_t)(b-previous);
  if(minimum){if(movement>0)movement=0;}else if(movement<0)movement=0;
  int next=camera+movement+(minimum?-speed:speed);
  return minimum?(next>=target?next:target):(next<target?next:target);
}
void X2CoopViewsEndFrame(const uint8_t *r,const X2CoopContext *p,bool scene,bool menu){
  if(!independent || !p->initialized || scene || r[0xd1]!=4 || r[0xd2]!=4){state.camera_valid=0;return;}
  if(menu)return;
  int zones[4]={word(r+0x1e84),word(r+0x1e86),word(r+0x1e80),word(r+0x1e82)};
  int tracking=word(r+0x1e64),pan=word(r+0x1e62);
  for(unsigned seat=0;seat<2;++seat){
    unsigned bit=1u<<seat;const uint8_t *b=body(r,p,seat);
    if(!living(r,p,seat)){state.camera_valid&=(uint8_t)~bit;continue;}
    if(seat==p->anchor || !(state.valid&bit)){
      state.camera[seat][0]=(uint16_t)word(r+0x1e5d);state.camera[seat][1]=(uint16_t)word(r+0x1e60);
      for(unsigned i=0;i<4;++i)state.current[seat][i]=(uint16_t)word(r+0x1e66+i*2);
      state.camera_valid|=(uint8_t)bit;continue;
    }
    int x=word(b+5),y=word(b+8);
    if(!(state.camera_valid&bit)){
      for(unsigned i=0;i<4;++i)state.current[seat][i]=state.limits[seat][i];
      state.camera[seat][0]=(uint16_t)clamp(x-zones[0],state.current[seat][0],state.current[seat][1]);
      state.camera[seat][1]=(uint16_t)clamp(y-zones[2],state.current[seat][2],state.current[seat][3]);
      state.camera_valid|=(uint8_t)bit;
    }
    int cx=clamp(follow(x,state.camera[seat][0],zones[0],zones[1],tracking),state.current[seat][0],state.current[seat][1]);
    int cy=clamp(follow(y,state.camera[seat][1],zones[2],zones[3],tracking),state.current[seat][2],state.current[seat][3]);
    state.camera[seat][0]=(uint16_t)cx;state.camera[seat][1]=(uint16_t)cy;
    for(unsigned i=0;i<4;++i)state.current[seat][i]=(uint16_t)limit_step(state.limits[seat][i],state.current[seat][i],i<2?cx:cy,i<2?x:y,word(b+(i<2?0x22:0x24)),zones[i],pan,!(i&1));
  }
}
X2CoopView X2CoopViewsForPlayer(const uint8_t *r,const X2CoopContext *p,unsigned seat,bool scene){
  X2CoopView v={(int)word(r+0x1e5d),(int)word(r+0x1e60),p->anchor};
  if(!independent || !p->initialized || seat>1 || scene || r[0xd1]!=4 || r[0xd2]!=4)return v;
  if(!living(r,p,seat))seat=p->anchor;v.seat=seat;
  if(state.stage==r[0x1fad] && (state.camera_valid&(1u<<seat))){v.x=state.camera[seat][0];v.y=state.camera[seat][1];return v;}
  if(seat==p->anchor)return v;
  int limits[4];X2CoopViewsPlayerLimits(r,p,seat,limits);const uint8_t *b=body(r,p,seat);
  v.x=clamp(word(b+5)-128,limits[0],limits[1]);v.y=clamp(word(b+8)-160,limits[2],limits[3]);return v;
}
void X2CoopViewsAdoptPlayer(uint8_t *r,const X2CoopContext *p,unsigned seat,bool scene){
  if(!independent || seat>1 || seat==p->anchor || scene || !(state.valid&(1u<<seat)) || !living(r,p,seat))return;
  X2CoopView v=X2CoopViewsForPlayer(r,p,seat,false);
  for(unsigned i=0;i<4;++i){putword(r+0x1e66+i*2,state.current[seat][i]);putword(r+targets[i],state.limits[seat][i]);}
  putword(r+0x1e5d,(unsigned)v.x);putword(r+0x1e7a,(unsigned)v.x);putword(r+0x1e60,(unsigned)v.y);putword(r+0x1e7c,(unsigned)v.y);
}
bool X2CoopViewsContains(const uint8_t *r,const X2CoopContext *p,int x,int y,int left,int right,int top,int bottom,int margin,bool scene){
  for(unsigned seat=0;seat<2;++seat){
    if(!living(r,p,seat) || (scene && seat!=p->anchor))continue;
    X2CoopView v=X2CoopViewsForPlayer(r,p,seat,scene);int dx=(int16_t)(x-v.x),dy=(int16_t)(y-v.y);
    if(dx>=-left-margin && dx<right+margin && dy>=-top && dy<bottom)return true;
  }
  return false;
}
bool X2CoopViewsSeen(unsigned flag){return flag>=0xf800 && flag<=0xffff && (state.seen[(flag-0xf800)>>3]&(1u<<(flag&7)));}
void X2CoopViewsMark(unsigned flag,bool seen){if(flag<0xf800 || flag>0xffff)return;unsigned i=(flag-0xf800)>>3,bit=1u<<(flag&7);if(seen)state.seen[i]|=(uint8_t)bit;else state.seen[i]&=(uint8_t)~bit;}
unsigned X2CoopViewsNearest(const uint8_t *r,const X2CoopContext *p,int x,int y){
  unsigned chosen=p->anchor;uint64_t best=UINT64_MAX;
  for(unsigned seat=0;seat<2;++seat){const uint8_t *b=body(r,p,seat);if(!living(r,p,seat) || !b[0xe] || b[0x30] || b[0x6e] || b[0xa3])continue;
    int64_t dx=(int)word(b+5)-x,dy=(int)word(b+8)-y;uint64_t distance=(uint64_t)(dx*dx+dy*dy);if(distance<best){best=distance;chosen=seat;}}
  return chosen;
}
void X2CoopViewsSave(void *out){uint8_t *p=out;*p++=state.valid;*p++=state.camera_valid;*p++=state.stage;*p++=state.initialized;
  for(unsigned seat=0;seat<2;++seat){for(unsigned i=0;i<4;++i){putword(p,state.limits[seat][i]);p+=2;}for(unsigned i=0;i<4;++i){putword(p,state.current[seat][i]);p+=2;}for(unsigned i=0;i<2;++i){putword(p,state.camera[seat][i]);p+=2;}}
  memcpy(p,state.seen,sizeof(state.seen));
}
bool X2CoopViewsLoad(const void *bytes,size_t size,bool apply){
  if(!bytes || size!=X2_COOP_VIEW_STATE_BYTES)return false;const uint8_t *p=bytes;X2CoopViewState next={0};next.valid=*p++;next.camera_valid=*p++;next.stage=*p++;next.initialized=*p++;
  for(unsigned seat=0;seat<2;++seat){for(unsigned i=0;i<4;++i){next.limits[seat][i]=(uint16_t)word(p);p+=2;}for(unsigned i=0;i<4;++i){next.current[seat][i]=(uint16_t)word(p);p+=2;}for(unsigned i=0;i<2;++i){next.camera[seat][i]=(uint16_t)word(p);p+=2;}}
  memcpy(next.seen,p,sizeof(next.seen));if(!X2CoopViewsValidState(&next))return false;if(apply)state=next;return true;
}

#include "x2_zero_combat.h"
#include "x2_zero_audio.h"
#include <string.h>
enum { BODY=0x9d8,SHOTS=0x10d8,END_SHOTS=0x1318,BOUNDS=0x37fb0 };
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
static void putword(uint8_t *p,unsigned v) {p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}
static void sound(uint8_t *r,unsigned command) {
  /* Original X2 $00:851E..8567 spatial argument and guest-owned SPC ring.
   * Resolve the actual projected source against the canonical shared view;
   * per-host independent presentation cannot alter guest SPC/net state. */
  int dx=(int)word(r+BODY+5)-((int)word(r+0x1e5d)+128);
  int pan=dx>=0?dx/2:-((-dx+1)/2);if(pan>127)pan=127;if(pan< -127)pan=-127;
  unsigned i=r[0x9d3]&30;r[0x9a2+i]=(uint8_t)command;r[0x9a3+i]=(uint8_t)pan;r[0x9d3]=(uint8_t)((i+2)&30);
}
bool X2ZeroCombatOwns(const uint8_t *r,unsigned d) {
  return r && d>=SHOTS && d<END_SHOTS && !((d-SHOTS)%64) && r[d] && word(r+d+0x3e)==0x5a53;
}
static unsigned free_shot(const uint8_t *r) {
  for(unsigned d=SHOTS;d<END_SHOTS;d+=64)if(!word(r+d))return d;
  return 0;
}
static void clear_charge(uint8_t *r) {
  uint8_t *b=r+BODY;
  if(b[0x87]&64) {sound(r,3);b[0x87]&=191;}
  memset(b+0x57,0,5);b[0x82]=0;
}
void X2ZeroCombatCancel(X2ZeroCombat *s,uint8_t *r) {
  if(!s || !r)return;
  if(s->charge || s->combo || s->burst || s->slash)clear_charge(r);
  if(X2ZeroCombatOwns(r,s->projectile)) {
    memset(r+s->projectile,0,64);if(r[BODY+0x35])--r[BODY+0x35];
  }
  memset(s,0,sizeof(*s));
}
static unsigned sequence(const X2ZeroCombat *s) {
  return s->burst==1?(s->air?0x43:0x30):(s->air?0x49:0x36);
}
static bool record(X2ZeroCombat *s,const X2ZeroAssets *a,unsigned seq) {
  const uint8_t *anim=X2ZeroAssetsAnimation(a);
  if(!anim || seq>=136)return false;
  unsigned off=word(anim+seq*2);
  if(off<272 || off+3>X2_ZERO_ANIMATION_BYTES || !anim[off] || anim[off+2]>=117)return false;
  s->burst_offset=(uint16_t)off;s->burst_timer=anim[off];return true;
}
static void start_burst(X2ZeroCombat *s,const X2ZeroAssets *a,uint8_t *r,unsigned which) {
  s->burst=(uint8_t)which;s->end=s->transition=s->fired=0;
  s->air=!(r[BODY+0x2b]&4);s->facing=r[BODY+0x69]&64;
  if(!record(s,a,sequence(s))) {X2ZeroCombatCancel(s,r);return;}
  if(which==2 && s->air)++s->burst_timer;
  clear_charge(r);
}
static void emit(X2ZeroCombat *s,uint8_t *r) {
  unsigned d=free_shot(r);if(!d)return;
  memset(r+d,0,64);r[d]=1;r[d+10]=3;
  ++r[BODY+0x35];r[0x1f1e]=5;sound(r,5);
  s->shot_mask|=(uint16_t)(1u<<((d-SHOTS)/64));
}
static bool holds_air(const X2ZeroCombat *s,const X2ZeroAssets *a) {
  const uint8_t *anim=X2ZeroAssetsAnimation(a);
  return s->burst && s->air && (s->end ||
      (s->burst==2 && s->burst_offset==word(anim+0x49*2) && s->burst_timer==2));
}
static void advance_burst(X2ZeroCombat *s,const X2ZeroAssets *a,uint8_t *r) {
  const uint8_t *anim=X2ZeroAssetsAnimation(a);
  unsigned flags=anim[s->burst_offset+1];
  if(s->transition) {
    if(!record(s,a,sequence(s)+(flags&7))) {X2ZeroCombatCancel(s,r);return;}
    s->transition=0;flags=anim[s->burst_offset+1];
  }
  if(flags&128) {s->end=1;return;}
  if((flags&64) && !s->fired) {emit(s,r);s->fired=1;}
  bool air=!(r[BODY+0x2b]&4);
  if(air!=!!s->air) {s->air=air;s->transition=1;return;}
  if(!--s->burst_timer) {
    unsigned next=s->burst_offset+3;
    if(next+3>X2_ZERO_ANIMATION_BYTES || !anim[next] || anim[next+2]>=117) {X2ZeroCombatCancel(s,r);return;}
    s->burst_offset=(uint16_t)next;s->burst_timer=anim[next];
  }
}
static bool start_slash(X2ZeroCombat *s,uint8_t *r) {
  unsigned d=free_shot(r);if(!d)return false;
  clear_charge(r);s->combo=s->ready=0;s->slash=1;
  s->air=!(r[BODY+0x2b]&4);s->facing=r[BODY+0x69]&64;s->hits=0;s->projectile=(uint16_t)d;
  memset(r+d,0,64);r[d]=1;r[d+1]=2;r[d+10]=3;r[d+0x11]=r[BODY+0x11];
  putword(r+d+0x3e,0x5a53);++r[BODY+0x35];return true;
}
void X2ZeroCombatBegin(X2ZeroCombat *s,const X2ZeroAssets *a,uint8_t *r) {
  if(!s || !a || !r)return;
  uint8_t *b=r+BODY;unsigned action=b[2];
  /* $08:9611..962D consumes pending native forced actions only after this
   * hook. A door may therefore own $A3=98 while $02 still says run04. Do
   * not construct an attack during that entry interval. Test the request
   * bit, as the native dispatcher does, rather than every nonzero value. */
  bool stage=r[0xd1]==4 && r[0xd2]==4 && b[1]==2 && (b[0x27]&127) &&
      !r[0x1f24] && !b[0x33] && !(b[0xa3]&128);
  bool playable=stage && (action<=0x0a || action==0x10 || action==0x12 || action==0x14 || action==0x20);
  if(!playable && stage && action==0x0e && s->charge && !s->combo && !s->burst && !s->slash)return;
  if(!playable) {X2ZeroCombatCancel(s,r);return;}
  bool held=(b[0x37]&64)!=0,pressed=(b[0x3b]&64)!=0;
  /* X3 AF13/AF62 tests the previous charge issue state: 5B=1,8E=0,
   * (8F|B7)!=0. 8F retains beam two; B7 retains a fully charged saber.
   * The first release clears8E after that test, so readiness begins on the
   * following update. Use the original world phase, without a private timer. */
  bool ready_sound=s->combo && (s->combo==1 || s->ready);
  /* Native fire still supplies the initial uncharged shot. Subsequent held
   * frames use X3's charge clock and private original charging presentation. */
  memset(b+0x57,0,5);b[0x82]=0;
  if(s->charge>=21 || (s->combo && s->ready))s->phase=(uint8_t)((s->phase+1)%88);else s->phase=0;
  unsigned mask=0;
  for(unsigned i=0;i<9;++i)if((s->shot_mask&(1u<<i)) && r[SHOTS+i*64] && r[SHOTS+i*64+10]==3 &&
      !X2ZeroCombatOwns(r,SHOTS+i*64))mask|=1u<<i;
  s->shot_mask=(uint16_t)mask;
  if(s->end) {s->burst=s->end=0;if(b[0x2b]&4)b[3]=0;}
  if(s->slash) {
    if(++s->slash>44) {X2ZeroCombatCancel(s,r);if(b[0x2b]&4)b[3]=0;return;}
    if(s->slash==7)sound(r,X2_ZERO_AUDIO_SABER);
  } else if(!s->burst && s->combo && pressed) {
    if(s->combo==1) {
      if(free_shot(r) && !r[0x1f1e]) {s->combo=s->ready?2:0;start_burst(s,a,r,2);}
    } else if(s->ready && !s->shot_mask && !b[0x7d])start_slash(s,r);
  } else if(!s->burst && !s->combo) {
    if(held) {
      if(s->charge<201)++s->charge;
      if(s->charge==21) {sound(r,X2_ZERO_AUDIO_CHARGE);b[0x87]|=64;}
    } else {
      if(s->charge>=141 && free_shot(r) && !r[0x1f1e]) {
        s->combo=1;s->ready=s->charge>=201;start_burst(s,a,r,1);
      } else if(s->charge>=21) {
        unsigned command=s->charge>=81?4:2;clear_charge(r);b[0x59]=(uint8_t)command;
      }
      s->charge=0;
    }
  }
  /* AF13 runs before the native projectile pass: a simultaneous beam05
   * retains its original priority over this readiness request. */
  if(ready_sound && !s->slash && s->combo && (s->combo==1 || s->ready) && !(r[0x9cc]&15))
    sound(r,7);
  if(s->burst) {
    s->held_vy=(uint16_t)word(b+0x1c);advance_burst(s,a,r);clear_charge(r);
    if(!s->air) {b[0x36]=b[0x3a]=0;b[0x37]&=252;b[0x3b]&=252;}
    else if(holds_air(s,a)) {s->gravity=b[0x1e];putword(b+0x1c,0);b[0x1e]=0;b[0x36]=b[0x3a]=0;b[0x37]&=252;}
    b[0x69]=(uint8_t)((b[0x69]&191)|s->facing);
  }
  /* Replace native buster charging; X2 special weapons bypass this module. */
  if(s->charge>1 || s->combo || s->burst) {b[0x37]&=191;b[0x3b]&=191;}
  if(s->slash) {
    /* Start remains a native menu action while the saber filters movement
     * and firing. Its held/edge bits must reach the original menu hook. */
    b[0x36]=b[0x3a]=0;b[0x3b]&=16;b[0x37]&=144;putword(b+0x1a,0);
    b[0x69]=(uint8_t)((b[0x69]&191)|s->facing);clear_charge(r);
    if(!s->air && action) {b[2]=b[3]=0;}
    unsigned d=s->projectile;
    if(X2ZeroCombatOwns(r,d)) {
      putword(r+d+5,word(b+5));putword(r+d+8,word(b+8));
      unsigned age=s->slash>=7?s->slash-7:99,phase=age<12?age/3:4;
      putword(r+d+0x20,age<19?0xffb0+(s->air?20:0)+phase*4:0);r[d+0x30]=0;
    }
  }
}
void X2ZeroCombatEnd(X2ZeroCombat *s,uint8_t *r) {
  if(!s || !r)return;
  /* Held motion is restored after native terrain integration. */
  if(s->burst && ((!s->air && (r[BODY+0x2b]&4)) || s->gravity))putword(r+BODY+0x1c,s->held_vy);
  if(s->gravity) {r[BODY+0x1e]=s->gravity;s->gravity=0;}
}
bool X2ZeroCombatAlreadyHit(const X2ZeroCombat *s,const uint8_t *r,unsigned enemy,unsigned shot) {
  return s && X2ZeroCombatOwns(r,shot) && shot==s->projectile && enemy>=0xd18 && enemy<0x10d8 &&
      !((enemy-0xd18)%64) && (s->hits&(1u<<((enemy-0xd18)/64)));
}
unsigned X2ZeroCombatDamage(X2ZeroCombat *s,const uint8_t *r,unsigned enemy,unsigned shot,unsigned value) {
  if(s && s->slash && X2ZeroCombatOwns(r,shot) && shot==s->projectile && enemy>=0xd18 && enemy<0x10d8 &&
      !((enemy-0xd18)%64) && value && value<128) {
    unsigned bit=1u<<((enemy-0xd18)/64);
    if(s->hits&bit)return 0;
    s->hits|=(uint16_t)bit;return 16;
  }
  return value;
}
unsigned X2ZeroCombatPose(const X2ZeroCombat *s,const X2ZeroAssets *a,unsigned native) {
  if(!s)return native;
  if(s->slash) {
    static const uint8_t duration[]={3,3,1,2,3,3,6,16,3,3,3},pose[]={0,1,2,2,3,4,5,6,4,1,0};
    unsigned age=s->slash;
    for(unsigned i=0;i<sizeof(duration);++i) {if(age<duration[i])return 117+pose[i]+(s->air?7:0);age-=duration[i];}
  }
  if(s->burst) {const uint8_t *anim=X2ZeroAssetsAnimation(a);if(anim)return anim[s->burst_offset+2];}
  return native;
}
int X2ZeroCombatBlade(const X2ZeroCombat *s) {
  if(!s || s->slash<7 || s->slash>31)return -1;
  static const uint8_t duration[]={3,3,3,3,7,3,3};
  unsigned age=s->slash-7,pose=0;
  while(pose<6 && age>=duration[pose])age-=duration[pose++];
  return 138+(int)pose+(s->air?7:0);
}
int X2ZeroCombatChargePose(const X2ZeroCombat *s) {
  return !s || s->slash || s->burst || s->combo || s->charge<21?-1:
      (s->charge<81?0:s->charge<141?22:44)+s->phase%22;
}
int X2ZeroCombatFlash(const X2ZeroCombat *s) {
  return !s || s->slash || (s->charge<25 && !(s->combo && s->ready)) || (s->phase&2)?-1:
      s->ready || s->charge>=201?2:s->charge>=141?1:0;
}
bool X2ZeroCombatInstallBounds(uint8_t *rom,size_t size,const X2ZeroAssets *a) {
  if(!rom || size<BOUNDS+40 || !a)return false;
  for(unsigned i=0;i<40;++i)if(rom[BOUNDS+i]!=255)return false;
  memcpy(rom+BOUNDS,X2ZeroAssetsSaberBounds(a),40);return true;
}
void X2ZeroCombatRemoveBounds(uint8_t *rom) {if(rom)memset(rom+BOUNDS,255,40);}

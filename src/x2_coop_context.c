#include "x2_coop_context.h"
#include <string.h>

static void putword(uint8_t *p,unsigned value) { p[0]=(uint8_t)value; p[1]=(uint8_t)(value>>8); }
bool X2CoopContextValid(const X2CoopContext *s) {
  if (!s || s->initialized!=1 || s->current>1 || s->anchor>1) return false;
  if (s->players[0].character>1 || s->players[1].character!=(s->players[0].character^1)) return false;
  for (unsigned seat=0;seat<2;++seat) {
    const X2CoopPlayer *p=&s->players[seat];
    if (p->status>X2_COOP_FALLEN || p->input>4095) return false;
    if (!X2ZeroAnimationValid(&p->zero_animation)) return false;
    if (!X2ZeroCombatValid(&p->zero_combat)) return false;
    const X2CoopTransport *t=&p->transport;
    if(t->phase>5 || t->tick>6 || t->y>0 || t->y < -8448 ||
        (t->phase && p->status!=X2_COOP_ALIVE &&
          !(p->status==X2_COOP_ABSENT && t->phase<=2)) ||
        (!t->phase && (t->tick || t->y || t->fraction)) ||
        (t->phase!=2 && t->fraction) ||
        ((t->phase==1 || t->phase==3 || t->phase==5) && t->y) ||
        ((t->phase==2 || t->phase==3 || t->phase==4) && t->tick))return false;
    /* Unlock bits belong to the shared native inventory, never the seat. */
    for (unsigned i=1;i<X2_COOP_ENERGY_BYTES;i+=2) if (p->energy[i]&192) return false;
  }
  return true;
}
void X2CoopContextCapture(X2CoopContext *s,const uint8_t r[0x20000]) {
  if (!s || !r || s->initialized!=1 || s->current>1) return;
  X2CoopPlayer *p=&s->players[s->current];
  memcpy(p->body,r+X2_COOP_BODY,sizeof(p->body));
  memcpy(p->auxiliaries,r+X2_COOP_AUX,sizeof(p->auxiliaries));
  memcpy(p->shots,r+X2_COOP_SHOTS,sizeof(p->shots));
  memcpy(p->energy,r+X2_COOP_ENERGY,sizeof(p->energy));
  for (unsigned i=1;i<sizeof(p->energy);i+=2) p->energy[i]&=63;
  p->shot_command=r[0x1f1e];
  p->projectile_mask=r[0x1f64];
}
bool X2CoopContextInit(X2CoopContext *s,const uint8_t r[0x20000],unsigned character) {
  if (!s || !r || character>1) return false;
  memset(s,0,sizeof(*s));s->initialized=1;
  s->players[0].character=(uint8_t)character;
  s->players[1].character=(uint8_t)(character^1);
  s->players[0].status=X2_COOP_ALIVE;
  s->players[0].previous_actions=(uint16_t)(r[X2_COOP_BODY+0x36]|r[X2_COOP_BODY+0x37]<<8);
  X2CoopContextCapture(s,r);
  return true;
}
static bool select_context(X2CoopContext *s,uint8_t r[0x20000],unsigned seat,unsigned status) {
  if (!r || !X2CoopContextValid(s) || seat>1 || s->players[seat].status!=status) return false;
  if (seat==s->current) return true;
  X2CoopContextCapture(s,r);
  const X2CoopPlayer *p=&s->players[seat];
  memcpy(r+X2_COOP_BODY,p->body,sizeof(p->body));
  memcpy(r+X2_COOP_AUX,p->auxiliaries,sizeof(p->auxiliaries));
  memcpy(r+X2_COOP_SHOTS,p->shots,sizeof(p->shots));
  for (unsigned i=0;i<sizeof(p->energy);++i) {
    unsigned shared=(i&1) ? r[X2_COOP_ENERGY+i]&192 : 0;
    r[X2_COOP_ENERGY+i]=(uint8_t)(p->energy[i]|shared);
  }
  s->current=(uint8_t)seat;
  r[0x1f1e]=p->shot_command;
  r[0x1f64]=p->projectile_mask;
  return true;
}
bool X2CoopContextSelect(X2CoopContext *s,uint8_t r[0x20000],unsigned seat) {
  return select_context(s,r,seat,X2_COOP_ALIVE);
}
bool X2CoopContextSelectFallen(X2CoopContext *s,uint8_t r[0x20000],unsigned seat) {
  return select_context(s,r,seat,X2_COOP_FALLEN);
}
uint16_t X2CoopActions(uint16_t input,const uint8_t masks[6]) {
  if (!masks) return 0;
  unsigned native=0;
  for(unsigned bit=0;bit<12;++bit) if(input&(1u<<bit)) native|=0x8000u>>bit;
  unsigned buttons=((native&255)>>2&0x3c)|(native>>8&0xc0)|(native>>12&3);
  static const uint16_t bits[6]={0x4000,0x8000,0x0080,0x0020,0x0010,0x1000};
  unsigned actions=native&0x0f00;
  for(unsigned i=0;i<6;++i) if(masks[i] && (buttons&masks[i])==masks[i]) actions|=bits[i];
  return (uint16_t)actions;
}
void X2CoopApplyActions(uint8_t body[X2_COOP_BODY_BYTES],uint16_t actions,uint16_t previous) {
  if (!body) return;
  putword(body+0x36,actions);putword(body+0x38,previous);
  putword(body+0x3a,actions&~previous);
}
enum { PLAYER_BYTES=X2_COOP_BODY_BYTES+X2_COOP_AUX_BYTES+X2_COOP_SHOT_BYTES+X2_COOP_ENERGY_BYTES+4,
       STATE_BYTES=8+(PLAYER_BYTES+41)*2 };
size_t X2CoopContextSize(void) { return STATE_BYTES; }
size_t X2CoopContextSave(const X2CoopContext *s,void *out,size_t capacity) {
  if (!out || capacity<STATE_BYTES || !X2CoopContextValid(s)) return 0;
  uint8_t *b=out;
  memcpy(b,"X2CC",4);b[4]=11;b[5]=s->initialized;b[6]=s->current;b[7]=s->anchor;b+=8;
  for(unsigned seat=0;seat<2;++seat) {
    const X2CoopPlayer *p=&s->players[seat];
    memcpy(b,p->body,sizeof(p->body));b+=sizeof(p->body);
    memcpy(b,p->auxiliaries,sizeof(p->auxiliaries));b+=sizeof(p->auxiliaries);
    memcpy(b,p->shots,sizeof(p->shots));b+=sizeof(p->shots);
    memcpy(b,p->energy,sizeof(p->energy));b+=sizeof(p->energy);
    putword(b,p->input);b[2]=p->character;b[3]=p->status;b+=4;
    putword(b,p->zero_animation.offset);b[2]=p->zero_animation.timer;
    b[3]=p->zero_animation.flags;b[4]=p->zero_animation.pose;b[5]=p->zero_animation.valid;b+=6;
    *b++=p->shot_command;
    *b++=p->weapon_lock;
    *b++=p->projectile_mask;
    putword(b,p->previous_actions);b+=2;
    const X2ZeroCombat *z=&p->zero_combat;
    const uint16_t words[]={z->charge,z->slash,z->projectile,z->hits,z->burst_offset,z->shot_mask,z->held_vy};
    for(unsigned i=0;i<7;++i) {putword(b,words[i]);b+=2;}
    const uint8_t bytes[]={z->combo,z->phase,z->air,z->facing,z->burst_timer,z->burst,z->end,z->ready,z->gravity,z->transition,z->fired};
    memcpy(b,bytes,sizeof(bytes));b+=sizeof(bytes);
    putword(b,(uint16_t)p->transport.y);b[2]=p->transport.phase;
    b[3]=p->transport.tick;b[4]=p->transport.fraction;b+=5;
  }
  return STATE_BYTES;
}
bool X2CoopContextLoad(X2CoopContext *s,const void *data,size_t size) {
  if (!s || !data || size!=STATE_BYTES) return false;
  const uint8_t *b=data;
  if(memcmp(b,"X2CC",4) || b[4]!=11) return false;
  X2CoopContext next={0};next.initialized=b[5];next.current=b[6];next.anchor=b[7];b+=8;
  for(unsigned seat=0;seat<2;++seat) {
    X2CoopPlayer *p=&next.players[seat];
    memcpy(p->body,b,sizeof(p->body));b+=sizeof(p->body);
    memcpy(p->auxiliaries,b,sizeof(p->auxiliaries));b+=sizeof(p->auxiliaries);
    memcpy(p->shots,b,sizeof(p->shots));b+=sizeof(p->shots);
    memcpy(p->energy,b,sizeof(p->energy));b+=sizeof(p->energy);
    p->input=(uint16_t)(b[0]|b[1]<<8);p->character=b[2];p->status=b[3];b+=4;
    p->zero_animation.offset=(uint16_t)(b[0]|b[1]<<8);p->zero_animation.timer=b[2];
    p->zero_animation.flags=b[3];p->zero_animation.pose=b[4];p->zero_animation.valid=b[5];b+=6;
    p->shot_command=*b++;
    p->weapon_lock=*b++;
    p->projectile_mask=*b++;
    p->previous_actions=(uint16_t)(b[0]|b[1]<<8);b+=2;
    X2ZeroCombat *z=&p->zero_combat;
    uint16_t *words[]={&z->charge,&z->slash,&z->projectile,&z->hits,&z->burst_offset,&z->shot_mask,&z->held_vy};
    for(unsigned i=0;i<7;++i) {*words[i]=(uint16_t)(b[0]|b[1]<<8);b+=2;}
    z->combo=*b++;z->phase=*b++;z->air=*b++;z->facing=*b++;z->burst_timer=*b++;
    z->burst=*b++;z->end=*b++;z->ready=*b++;z->gravity=*b++;z->transition=*b++;z->fired=*b++;
    p->transport.y=(int16_t)(b[0]|(unsigned)b[1]<<8);p->transport.phase=b[2];
    p->transport.tick=b[3];p->transport.fraction=b[4];b+=5;
  }
  if(!X2CoopContextValid(&next)) return false;
  *s=next;return true;
}

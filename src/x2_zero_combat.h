#pragma once
#include "x2_zero_assets.h"
#include <stdbool.h>
typedef struct X2ZeroCombat {
  uint16_t charge,slash,projectile,hits,burst_offset,shot_mask,held_vy;
  uint8_t combo,phase,air,facing,burst_timer,burst,end,ready,gravity,transition,fired;
} X2ZeroCombat;
/* Original X3 charge thresholds, burst records and saber phases, ported from
 * the frozen X1 implementation at 8a1806c. X2 owns movement, native special
 * weapons and the full buster projectile's real update/retirement. */
void X2ZeroCombatBegin(X2ZeroCombat *state,const X2ZeroAssets *assets,uint8_t *ram);
void X2ZeroCombatEnd(X2ZeroCombat *state,uint8_t *ram);
void X2ZeroCombatCancel(X2ZeroCombat *state,uint8_t *ram);
bool X2ZeroCombatOwns(const uint8_t *ram,unsigned shot);
bool X2ZeroCombatAlreadyHit(const X2ZeroCombat *state,const uint8_t *ram,unsigned enemy,unsigned shot);
unsigned X2ZeroCombatDamage(X2ZeroCombat *state,const uint8_t *ram,unsigned enemy,unsigned shot,unsigned native);
unsigned X2ZeroCombatPose(const X2ZeroCombat *state,const X2ZeroAssets *assets,unsigned native);
int X2ZeroCombatBlade(const X2ZeroCombat *state);
int X2ZeroCombatChargePose(const X2ZeroCombat *state);
int X2ZeroCombatFlash(const X2ZeroCombat *state);
bool X2ZeroCombatInstallBounds(uint8_t *rom,size_t size,const X2ZeroAssets *assets);
void X2ZeroCombatRemoveBounds(uint8_t *rom);
static inline bool X2ZeroCombatValid(const X2ZeroCombat *s) {
  return s && s->charge<=201 && s->slash<=44 && (!s->projectile ||
      (s->projectile>=0x10d8 && s->projectile<0x1318 && !((s->projectile-0x10d8)%64))) &&
      s->shot_mask<512 && s->combo<=2 && s->phase<88 && s->air<=1 && !(s->facing&191) &&
      s->burst<=2 && s->end<=1 && s->ready<=1 && s->transition<=1 && s->fired<=1 &&
      (!s->burst || (s->burst_offset>=272 && s->burst_offset+3<=X2_ZERO_ANIMATION_BYTES && s->burst_timer));
}

#pragma once
#include "x2_zero_assets.h"
#include <stdbool.h>

typedef struct X2ZeroAnimation {
  uint16_t offset;
  uint8_t timer, flags, pose, valid;
} X2ZeroAnimation;
typedef struct X2ZeroAnimationMap {
  uint16_t offsets[256];
  uint16_t native_sequences, matched, exact;
} X2ZeroAnimationMap;

/* Match complete native X2 animation graphs to original X3 Zero graphs, with
 * verified X3 X -> Zero sequence aliases for Zero's additional hair frames
 * and the original landing transition's terminal hold.
 * Source Zero graphs retain their original poses, loops, flags and durations.
 * Unresolved X2-specific sequences remain explicit zeros, never guessed poses.
 * Call once with the verified X2 USA image, before runtime ROM patches. */
bool X2ZeroAnimationMapBuild(X2ZeroAnimationMap *out, const uint8_t *rom,
                              size_t size, const X2ZeroAssets *assets);
bool X2ZeroAnimationStart(const X2ZeroAnimationMap *map, const X2ZeroAssets *assets,
                           unsigned sequence, X2ZeroAnimation *state);
bool X2ZeroAnimationAdvance(const X2ZeroAssets *assets, X2ZeroAnimation *state);
static inline bool X2ZeroAnimationValid(const X2ZeroAnimation *s) {
  if(!s || s->valid>1)return false;
  if(!s->valid)return !s->offset && !s->timer && !s->flags && !s->pose;
  return s->offset>=272 && s->offset+3<=X2_ZERO_ANIMATION_BYTES && s->timer && s->pose<117;
}

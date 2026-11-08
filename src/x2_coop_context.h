#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "x2_zero_animation.h"
#include "x2_zero_combat.h"

/* Verified X2 USA ownership windows. Never substitute X1's offsets here.
 * The scheduler at $00:CE73 updates the world once; callers project a seat
 * only around the relevant native player, weapon or contact routine. */
enum {
  X2_COOP_BODY = 0x09d8, X2_COOP_BODY_BYTES = 0x110,
  X2_COOP_AUX = 0x0ae8, X2_COOP_AUX_BYTES = 0x1e0,
  X2_COOP_SHOTS = 0x10d8, X2_COOP_SHOT_BYTES = 0x240,
  /* Eight special weapons plus native Giga Crush at1FCA/1FCB. The high
   * inventory bits remain shared; all nine charge amounts are personal. */
  X2_COOP_ENERGY = 0x1fba, X2_COOP_ENERGY_BYTES = 18,
  X2_COOP_X = 0, X2_COOP_ZERO = 1,
  X2_COOP_ABSENT = 0, X2_COOP_ALIVE = 1, X2_COOP_FALLEN = 2
};
/* Original X2 formation/flight timing, separate from the parked controller.
 * Signed pixel offset and its fractional byte retain the native $0AA6 rise. */
typedef struct X2CoopTransport {int16_t y;uint8_t phase,tick,fraction;} X2CoopTransport;
typedef struct X2CoopPlayer {
  uint8_t body[X2_COOP_BODY_BYTES];
  uint8_t auxiliaries[X2_COOP_AUX_BYTES];
  uint8_t shots[X2_COOP_SHOT_BYTES];
  uint8_t energy[X2_COOP_ENERGY_BYTES];
  uint16_t input;
  uint16_t previous_actions;         /* before NMI remaps the projected body */
  uint8_t character, status;
  X2ZeroAnimation zero_animation;
  X2ZeroCombat zero_combat;
  uint8_t shot_command;             /* $1F1E, native per-seat fire latch */
  uint8_t weapon_lock;              /* weapon-only INC/DEC of $1F45 */
  uint8_t projectile_mask;          /* $1F64, native per-pool Bubble slot bits */
  X2CoopTransport transport;
} X2CoopPlayer;
typedef struct X2CoopContext {
  X2CoopPlayer players[2];
  uint8_t initialized, current, anchor;
} X2CoopContext;

/* Does not spawn or enroll the partner. A later safe-landing/lifecycle owner
 * must initialize and mark that player alive before projecting it. */
bool X2CoopContextInit(X2CoopContext *state, const uint8_t ram[0x20000], unsigned p1_character);
void X2CoopContextCapture(X2CoopContext *state, const uint8_t ram[0x20000]);
bool X2CoopContextSelect(X2CoopContext *state, uint8_t ram[0x20000], unsigned seat);
bool X2CoopContextValid(const X2CoopContext *state);

/* Only the native death presentation may project a fallen actor. */
bool X2CoopContextSelectFallen(X2CoopContext *state, uint8_t ram[0x20000], unsigned seat);
/* $00:E52E..E5E1 conversion: engine's 12-bit pad -> configurable X2 actions.
 * Includes compound masks and disabled bindings. The caller supplies the
 * previous action word from before native NMI mapping overwrote that seat. */
uint16_t X2CoopActions(uint16_t input, const uint8_t masks[6]);
void X2CoopApplyActions(uint8_t body[X2_COOP_BODY_BYTES], uint16_t actions, uint16_t previous);

/* Pointer-free, padding-free current-build payload. Decode is transactional;
 * malformed input leaves the destination unchanged. This is context storage,
 * not a complete save: capture live WRAM first and serialize native CPU/pass
 * ownership alongside it. */
size_t X2CoopContextSize(void);
size_t X2CoopContextSave(const X2CoopContext *state, void *out, size_t capacity);
bool X2CoopContextLoad(X2CoopContext *state, const void *data, size_t size);

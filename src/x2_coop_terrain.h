#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Original X2 $08:CB60/CC3C live layout -> block -> collision class.
 * Unknown or uninitialized data returns -1 and is never considered clear. */
int X2CoopTerrainClass(const uint8_t ram[0x20000],const uint8_t *rom,size_t size,int x,int y);
/* Original walkable floor below a living body, stopping before the native
 * level-bottom death boundary. Hazards and unknown/out-of-map cells do not
 * turn a real pit into a camera rescue. Uses the current body's native
 * support witness for the existing live arena height-map fallback. */
bool X2CoopHasFloorBelow(const uint8_t ram[0x20000],const uint8_t *rom,size_t size,int x,int y);
bool X2CoopFindLanding(const uint8_t ram[0x20000],const uint8_t *rom,size_t size,
                        unsigned character,uint16_t *x,uint16_t *y);
/* The native Rabbit carries its pilot above the normal standing origin.
 * Retain the same terrain/actor/viewport clearance at an explicit reference. */
bool X2CoopFindLandingNear(const uint8_t ram[0x20000],const uint8_t *rom,size_t size,
                            unsigned character,int reference_x,int reference_y,uint16_t *x,uint16_t *y);
/* After native door release, resume a living partner on ground or in clear
 * visible space beside the owner; voluntary joins still require a landing. */
bool X2CoopFindSceneReturn(const uint8_t ram[0x20000],const uint8_t *rom,size_t size,
                            unsigned character,uint16_t *x,uint16_t *y);

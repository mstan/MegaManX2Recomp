#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Original X2 $08:CB60/CC3C live layout -> block -> collision class.
 * Unknown or uninitialized data returns -1 and is never considered clear. */
int X2CoopTerrainClass(const uint8_t ram[0x20000],const uint8_t *rom,size_t size,int x,int y);
bool X2CoopFindLanding(const uint8_t ram[0x20000],const uint8_t *rom,size_t size,
                        unsigned character,uint16_t *x,uint16_t *y);
/* After native door release, resume a living partner on ground or in clear
 * visible space beside the owner; voluntary joins still require a landing. */
bool X2CoopFindSceneReturn(const uint8_t ram[0x20000],const uint8_t *rom,size_t size,
                            unsigned character,uint16_t *x,uint16_t *y);

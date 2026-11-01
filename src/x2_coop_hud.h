#pragma once
#include "x2_coop_context.h"
#include "x2_coop_shot_art.h"
#include "snes/ppu.h"
enum { X2_COOP_HUD_WIDTH=64,X2_COOP_HUD_HEIGHT=96 };
/* Native bar strips/badges and the imported original Zero badge. Four fixed
 * columns: seat 1 HP/weapon, seat 2 HP/weapon. Buster reserves a blank column. */
bool X2CoopHudPresent(const Ppu *ppu);
void X2CoopHudRender(const Ppu *ppu,const X2CoopContext *state,const X2ZeroAssets *zero,
                      const uint8_t *rom,size_t size,unsigned maximum,
                      uint16_t *pixels);

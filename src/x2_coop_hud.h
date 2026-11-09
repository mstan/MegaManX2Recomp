#pragma once
#include "x2_coop_context.h"
#include "x2_coop_shot_art.h"
#include "snes/ppu.h"
enum { X2_COOP_HUD_WIDTH=64,X2_COOP_HUD_HEIGHT=96,
       X2_COOP_HUD_COMPACT_WIDTH=32,X2_COOP_HUD_COMPACT_HEIGHT=196 };
/* Native bar strips/badges and the imported original Zero badge. Four fixed
 * columns: seat 1 HP/weapon, seat 2 HP/weapon. Buster reserves a blank column. */
bool X2CoopHudPresent(const Ppu *ppu);
void X2CoopHudRender(const Ppu *ppu,const X2CoopContext *state,const X2ZeroAssets *zero,
                      const uint8_t *rom,size_t size,unsigned maximum,
                      uint16_t *pixels);
/* seat=-1 draws the shared layout; seat0/1 draws that logical player's two
 * upright columns at stride32. Compact shared output has stride32/height196,
 * with Zero's inverted meters below X regardless of roster order. */
void X2CoopHudRenderLayout(const Ppu *ppu,const X2CoopContext *state,const X2ZeroAssets *zero,
                      const uint8_t *rom,size_t size,unsigned maximum,
                      int seat,bool compact,uint16_t *pixels);

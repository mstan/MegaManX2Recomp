#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Private copies of the native pose DMA destination. Partial/empty uploads
 * intentionally retain earlier bytes, exactly as native VRAM does. These are
 * current-build state, not a second graphics-resource pipeline. */
enum { X2_SHOT_TILE_BYTES=8192, X2_SHOT_CANVAS=256 };
typedef struct X2ShotArt {uint8_t tiles[X2_SHOT_TILE_BYTES];} X2ShotArt;
typedef struct X2ShotImage {int x,y;unsigned width,height;} X2ShotImage;
void X2ShotArtInit(X2ShotArt *art,const uint16_t vram[0x8000]);
/* Original X2 $08:BF6C weapon bulk list and $01:8000 palette lists. */
bool X2ShotArtWeapon(X2ShotArt *art,const uint8_t *rom,size_t size,unsigned weapon);
bool X2NativePalette(const uint8_t *rom,size_t size,unsigned key,unsigned offset,uint16_t colors[256]);
bool X2ShotArtUpload(X2ShotArt *art,const uint8_t *rom,size_t size,
                     const uint8_t *ram,const uint8_t *body);
bool X2ShotArtRender(const X2ShotArt *art,const uint8_t *rom,size_t size,
                     const uint8_t *body,const uint16_t *colors,
                     uint16_t *pixels,X2ShotImage *image);

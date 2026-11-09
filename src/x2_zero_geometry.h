#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct X2ZeroGeometry {
  uint8_t *rom;
  size_t size;
  uint8_t normal[10], dash[10];
  uint8_t valid, zero;
} X2ZeroGeometry;
/* X2 USA's native standing/dash tables, signature-checked before use.
 * The owner must restore X before releasing the live private ROM image. */
bool X2ZeroGeometryInit(X2ZeroGeometry *geometry, uint8_t *rom, size_t size);
bool X2ZeroGeometrySelect(X2ZeroGeometry *geometry, bool zero);
/* Projected Zero only: keep the original short dash while real terrain
 * denies the imported standing shape. State lives in the native body. */
void X2ZeroGeometrySlideTick(const X2ZeroGeometry *geometry,uint8_t ram[0x20000]);
unsigned X2ZeroGeometrySlideHold(const X2ZeroGeometry *geometry,uint8_t ram[0x20000],unsigned pc);

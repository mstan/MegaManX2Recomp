#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Owner-supplied X3 USA ROM -> private MMXZERO8 pack. Visual data retains
 * X1's original extraction; the tail adds original charge/saber SPC scripts.
 * Headered dumps accepted. Failure preserves an existing pack.
 * No ROM path or extracted bytes belong in a network agreement. */
int X2ZeroAssetsBuild(const char *rom, const char *output,
                      char *error, size_t error_size);

enum { X2_ZERO_WIDTH = 128, X2_ZERO_HEIGHT = 128,
       X2_ZERO_POSES = 152, X2_ZERO_CHARGE_POSES = 66,
       X2_ZERO_ANIMATION_BYTES = 0x474, X2_ZERO_MUZZLE_BYTES = 196 };
typedef struct X2ZeroAssets X2ZeroAssets;
/* All views remain valid until Free. Failed loads return NULL and never
 * publish partially initialized resources. Only the current pack is accepted. */
X2ZeroAssets *X2ZeroAssetsLoad(const char *path, char *error, size_t error_size);
/* Startup imports directly into private memory; no writable cache directory
 * is required. Uses the same verified ROM/extractor/pack validation. */
X2ZeroAssets *X2ZeroAssetsFromRom(const char *path,char *error,size_t error_size);
X2ZeroAssets *X2ZeroAssetsLoadBytes(const void *data,size_t bytes,char *error,size_t error_size);
void X2ZeroAssetsFree(X2ZeroAssets *assets);
/* Complete validated pack content, including native SPC scripts. */
int X2ZeroAssetsFingerprint(const X2ZeroAssets *assets,uint8_t digest[32]);
const uint8_t *X2ZeroAssetsPose(const X2ZeroAssets *assets, unsigned pose);
const uint8_t *X2ZeroAssetsChargePose(const X2ZeroAssets *assets, unsigned pose);
/* RGB15 with bit 15 marking opacity, as consumed by PpuExtraObject. */
int X2ZeroAssetsRenderPose(const X2ZeroAssets *assets, unsigned pose, int facing_left,
                            uint16_t *pixels, size_t stride);
uint16_t X2ZeroAssetsColor(const X2ZeroAssets *assets, unsigned index);
/* BGR555, or -1 for a transparent original X3 badge pixel. */
int X2ZeroAssetsHudColor(const X2ZeroAssets *assets, unsigned x, unsigned y);
const uint8_t *X2ZeroAssetsAnimation(const X2ZeroAssets *assets);
const uint8_t *X2ZeroAssetsMuzzle(const X2ZeroAssets *assets);
const uint8_t *X2ZeroAssetsSaberBounds(const X2ZeroAssets *assets);
/* Original native X3 SFX02/46 definitions,57+86 bytes; validated on load. */
const uint8_t *X2ZeroAssetsSoundData(const X2ZeroAssets *assets);
uint16_t X2ZeroAssetsChargeColor(const X2ZeroAssets *assets,
                                unsigned phase, unsigned index);
#ifdef __cplusplus
}
#endif

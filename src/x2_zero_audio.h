#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
typedef struct Apu Apu;
enum { X2_ZERO_AUDIO_BYTES=143, X2_ZERO_AUDIO_CHARGE=0x7d, X2_ZERO_AUDIO_SABER=0x7e };
/* Install only into the original X2 driver's unused SFX entries and verified
 * upload-free tail before its sample directory. Caller holds the APU lock;
 * the original guest driver still executes every sound/BRR/DSP instruction. */
bool X2ZeroAudioInstall(Apu *apu,const uint8_t data[X2_ZERO_AUDIO_BYTES]);
bool X2ZeroAudioHostLayoutValid(const uint8_t *rom,size_t size);
bool X2ZeroAudioPrepareOriginal(Apu *apu,const uint8_t *rom,size_t size);

/* Offline/private import only. Executes the original verified X3 SPC driver
 * and its original sample/sequence uploads in the shared native SPC/DSP core.
 * The caller validates the original X3 USA ROM before calling. No device is
 * opened, and no synthesized or replacement waveform is used. */
bool X2ZeroAudioRenderOriginal(const uint8_t *rom,size_t size,unsigned command,
                               int16_t *stereo,unsigned frames);
bool X2ZeroAudioRenderImported(const uint8_t *rom,size_t size,const uint8_t *data,unsigned command,
                               int16_t *stereo,unsigned frames);

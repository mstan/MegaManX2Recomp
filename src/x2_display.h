#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Host-only display controls. These never modify emulated SNES state. */
void X2Display_SetWidescreenEnabled(bool enabled);
bool X2Display_IsWidescreenEnabled(void);
bool X2Display_IsWidescreenActive(void);
int X2Display_GetCurrentFrameWidth(void);
/* A room fixes simulation width before frame0. NULL restores adaptive view. */
bool X2Display_SetFixedAspect(const char *aspect);
/* Borrowed name for the exact current override; NULL means adaptive. */
const char *X2Display_GetFixedAspect(void);
/* Presentation identity is local and never enters simulation decisions. */
void X2Display_SetPresentationSeat(int seat);
int X2Display_PresentationSeat(void);
/* Explicit offline launch policy; two native fields share one presentation. */
void X2Display_SetLocalSplit(bool enabled);
bool X2Display_LocalSplit(void);
int X2Display_SimulationMargin(void);
struct Ppu;
/* Native scanout state still advances once per line. The independent view
 * resolves the two retail world streams without replacing guest resources. */
bool X2Display_BeginIndependentFrame(struct Ppu *ppu);
void X2Display_DrawIndependentLine(struct Ppu *ppu,int line);
bool X2Display_BeginLocalSplitFrame(struct Ppu *ppu);
void X2Display_DrawLocalSplitLine(struct Ppu *ppu,int line);
void X2Display_CaptureLocalSplitNative(const struct Ppu *ppu);
int X2Display_DrawLocalSplit(uint8_t *dst,size_t pitch,const uint8_t *field,
                            int width,int height,double alpha);

typedef struct X2DisplayViewport {
  int x, y, width, height;
} X2DisplayViewport;

/* Pure geometry: SNES active pixels have a 7:6 horizontal pixel aspect. */
int X2Display_ComputeFrameWidth(int drawable_width, int drawable_height,
                                 bool widescreen);
void X2Display_ComputePresentationSize(int frame_width, int frame_height,
                                        int *width, int *height);
void X2Display_ComputeViewport(int source_width, int source_height,
                                int drawable_width, int drawable_height,
                                bool ignore_aspect, bool integer_scale,
                                X2DisplayViewport *viewport);
int X2Display_GetWindowBaseWidth(int frame_width);
int X2Display_GetWindowBaseHeight(void);

/* Reattach a streamed PPU tilemap's 8-bit phase to MMX's full world camera. */
int X2Display_ExpandStageScroll(uint16_t camera, uint16_t ppu_scroll);

#ifdef __cplusplus
}
#endif

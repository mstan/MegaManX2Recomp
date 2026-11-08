#pragma once
#include "x2_coop_context.h"

typedef struct X2CoopView {int x,y;unsigned seat;} X2CoopView;
/* Negotiated simulation policy. A display-seat change never touches it. */
void X2CoopViewsConfigure(bool independent);
bool X2CoopViewsIndependent(void);
bool X2CoopViewsBossClass(unsigned kind);
void X2CoopViewsSetRom(const uint8_t *rom,size_t size);

typedef struct X2CoopViewState {
  uint16_t limits[2][4],current[2][4],camera[2][2];
  uint8_t valid,camera_valid,stage,initialized;
  uint8_t seen[256];
} X2CoopViewState;
void X2CoopViewsReset(void);
const X2CoopViewState *X2CoopViewsState(void);
bool X2CoopViewsValidState(const X2CoopViewState *state);
void X2CoopViewsSetState(const X2CoopViewState *state);
void X2CoopViewsUpdate(const uint8_t *ram,const X2CoopContext *players,bool scene,bool menu);
void X2CoopViewsEndFrame(const uint8_t *ram,const X2CoopContext *players,bool scene,bool menu);
X2CoopView X2CoopViewsForPlayer(const uint8_t *ram,const X2CoopContext *players,unsigned seat,bool scene);
void X2CoopViewsPlayerLimits(const uint8_t *ram,const X2CoopContext *players,unsigned seat,int limits[4]);
void X2CoopViewsAdoptPlayer(uint8_t *ram,const X2CoopContext *players,unsigned seat,bool scene);
bool X2CoopViewsContains(const uint8_t *ram,const X2CoopContext *players,
    int x,int y,int left,int right,int top,int bottom,int margin,bool scene);
bool X2CoopViewsSeen(unsigned flag);
void X2CoopViewsMark(unsigned flag,bool seen);
unsigned X2CoopViewsNearest(const uint8_t *ram,const X2CoopContext *players,int x,int y);
enum {X2_COOP_VIEW_STATE_BYTES=4+40+256};
void X2CoopViewsSave(void *out);
bool X2CoopViewsLoad(const void *bytes,size_t size,bool apply);

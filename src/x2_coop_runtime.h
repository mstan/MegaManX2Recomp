#pragma once
#include "x2_coop_controller.h"
#include "x2_coop_shot_art.h"

/* Gameplay integration checkpoint. Caller supplies a context for the current
 * machine and verified owner-imported assets. Before gameplay, ownership stays
 * suspended until retail code initializes the native anchor. A partner enrolls
 * only after the runtime finds a clear landing in the live collision map.
 * Supports either X/Zero roster. Combat, lifecycle, effects and campaign
 * interactions must be qualified before a public co-op package is enabled.
 * Caller retains ownership of context and assets. */
bool X2CoopRuntimeAttach(X2CoopContext *context, const X2ZeroAssets *assets);
/* SnesInit has constructed a new cart. Discard old-machine host ownership
 * without dereferencing or restoring the previous cart's allocation. */
void X2CoopRuntimeMachineReset(void);
void X2CoopRuntimeHardwareReset(void);
bool X2CoopRuntimeAttached(void);
/* False while native stage initialization or the sole retail team retry owns
 * the actor. Configuration remains attached across those original routines. */
bool X2CoopRuntimeActive(void);
/* Shared compiled/interpreted native B5F6/B5F7 load adapter. Actual Zero
 * creators use imported X3 muzzle offsets; other owners retain the ROM byte.
 * axis0 is positive X before native mirroring; axis1 is signed Y. */
unsigned X2CoopRuntimeMuzzleOffset(unsigned object,unsigned native_index,unsigned axis,unsigned original);
/* Zero outside the native pause menu, otherwise the owning seat plus one. */
unsigned X2CoopRuntimeMenuOwner(void);
/* Refuses to abandon a suspended native pass. Reset/load integration must
 * handle that state explicitly before freeing the owner's context/assets. */
bool X2CoopRuntimeDetach(void);
const X2CoopController *X2CoopRuntimeController(void);
/* Rebuild host-only presentation after simulation, before native scanout.
 * Uses the existing PPU object compositor in both renderer implementations. */
void X2CoopRuntimePrepareFrame(void);
/* Latch the same completed update that native NMI has just presented. */
void X2CoopRuntimeLatchFrame(void);
/* Drawing only; caller saves/restores the real CGRAM around native scanout. */
bool X2CoopRuntimeRenderPalette(uint16_t colors[256]);
bool X2CoopRuntimeHasHud(void);
struct PpuExtraObject;
/* Presentation-only setting; the standard four-column layout is the default. */
void X2CoopRuntimeSetCompactHud(bool compact);
/* Stable per-seat plane prepared with the current frame. Local split omits
 * the shared HUD and appends this plane without camera translation. NULL
 * means this seat has no HUD; it never substitutes the other player's bars. */
const struct PpuExtraObject *X2CoopRuntimeLocalHud(unsigned seat);
/* Draw-only native intro helmet replacement; restore this OAM word after scanout. */
int X2CoopRuntimeHiddenPilot(void);
const X2CoopContext *X2CoopRuntimeVisibleContext(void);
bool X2CoopRuntimePresentationView(unsigned seat,int *x,int *y);
typedef struct X2CoopWorldDraw {uint8_t address[2],body[32],owner;} X2CoopWorldDraw;
typedef struct X2CoopWorldDrawList {uint8_t count;X2CoopWorldDraw actors[128];} X2CoopWorldDrawList;
/* True for submitted shots, linked parts and dash flames using a seat's CHR. */
bool X2CoopRuntimePrivateDraw(const X2CoopWorldDraw *draw);
/* Private planes share slot108. order=(one-based native submission<<1)|seat:
 * the native index decides global ties; its low bit identifies the creator.
 * Return -1 for a non-private object or an invalid finite-list encoding. */
struct PpuExtraObject;
int X2CoopRuntimePrivateObjectOwner(const struct PpuExtraObject *object);
const X2CoopWorldDrawList *X2CoopRuntimeVisibleWorld(void);
const X2ShotArt *X2CoopRuntimeVisibleShotArt(unsigned seat);
/* Current-build snapshot suffix, including suspended native passes. An active
 * state requires the matching roster and verified resources already attached. */
size_t X2CoopRuntimeStateSize(void);
size_t X2CoopRuntimeStateSave(void *data,size_t capacity);
bool X2CoopRuntimeStateValid(const void *data,size_t size);
bool X2CoopRuntimeStateLoad(const void *data,size_t size);
void X2CoopRuntimeStateLoaded(void);

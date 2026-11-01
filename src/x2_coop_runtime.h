#pragma once
#include "x2_coop_controller.h"

/* Controller/presentation integration checkpoint. The lifecycle owner supplies
 * initialized, safely placed contexts and verified owner-imported assets.
 * Currently qualifies X in seat 1 and Zero in seat 2; reverse-roster drawing,
 * combat, lifecycle and pass snapshots must be implemented before a public
 * co-op package is enabled. Caller retains ownership of context and assets. */
bool X2CoopRuntimeAttach(X2CoopContext *context, const X2ZeroAssets *assets);
/* Refuses to abandon a suspended native pass. Reset/load integration must
 * handle that state explicitly before freeing the owner's context/assets. */
bool X2CoopRuntimeDetach(void);
const X2CoopController *X2CoopRuntimeController(void);
/* Rebuild host-only presentation after simulation, before native scanout.
 * Uses the existing PPU object compositor in both renderer implementations. */
void X2CoopRuntimePrepareFrame(void);

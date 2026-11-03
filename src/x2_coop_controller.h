#pragma once
#include "x2_coop_context.h"
#include "cpu_state.h"

typedef struct X2CoopRegisters {
  uint16_t a,x,y,s,d;
  uint8_t db,p;
} X2CoopRegisters;
X2CoopRegisters X2CoopRegistersCapture(CpuState *cpu);
void X2CoopRegistersRestore(CpuState *cpu, const X2CoopRegisters *registers);
typedef struct X2CoopController {
  X2CoopRegisters entry, result;
  uint8_t pass, fire_command;
} X2CoopController;
/* Startup policy for generated entry routing. False in stock gameplay.
 * The gameplay owner must meet the caller requirements below before enabling. */
bool X2CoopControllerRoutingEnabled(void);
void X2CoopControllerSetRoutingEnabled(bool enabled);
enum { X2_COOP_PARTNER_PARKED, X2_COOP_PARTNER_LIVE, X2_COOP_PARTNER_DEATH };
enum { X2_COOP_PRIMARY_PAUSED = 4 };

/* Native boundary adapter, used by the forthcoming hook/renderer integration.
 * $08:9430 is AFTER PHP/PHD/SEP/PEA/PLD; $08:94C3 precedes PLD/PLP/RTL.
 * Returns 0 to execute the original opcode, positive PC24 to redirect, or
 * -1 on an inconsistent native stack/context. Never pushes a guest frame,
 * runs the scheduler, rewinds clocks, or enrolls a player.
 *
 * Caller requirements: route the native controller through the interpreter;
 * suppress the partner's duplicate native draw pointer; serialize this pass
 * alongside the context/CPU before allowing snapshots. This adapter alone
 * is not a playable co-op mode. PARKED retains scene ownership; DEATH runs
 * a fallen partner's original controller without applying live input. The
 * caller shadows its shared death flags and owns global retry completion.
 * PRIMARY_PAUSED preserves input history and returns through the original
 * epilogue before considering the secondary mode. */
int X2CoopControllerBoundary(X2CoopController *pass, X2CoopContext *context,
                              CpuState *cpu, uint8_t ram[0x20000], uint32_t pc,
                              unsigned partner_mode);

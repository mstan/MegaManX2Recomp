/* Mega Man X2 — LLE-first bring-up runtime.
 *
 * The faithful floor per PRINCIPLES.md: boot the real RESET vector through the
 * interpreter bridge, inject NMI only once the game arms NMITIMEN, service
 * IRQs as they latch, and cap each host frame at one NTSC frame of master
 * clocks so a boot clear-loop cannot monopolize the bridge.
 *
 * AOT coverage is an optimization layered on top: whatever the recomp configs
 * declares gets emitted into src/gen and the bridge calls it; everything else
 * runs the real ROM bytes on the interpreter tier. There is deliberately no
 * host-side task scheduler here — Mega Man X 1's fiber scheduler is an MMX1
 * finding and must not be assumed for this title.
 */
#include "x2_rtl.h"
#include "mmx_replay.h"
#include "x2_coop_runtime.h"
#include "x2_coop_session.h"
#include "x2_display.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "common_cpu_infra.h"
#include "cpu_state.h"
#include "cpu_trace.h"
#include "snes/cart.h"
#include "snes/interp_bridge.h"
#include "snes/snes.h"
#include "snes/dma.h"
#include "snes/ppu.h"
#include "snes/saveload.h"
#include "snes/ws_shadow.h"
#include "snes/mmx23_background.h"
#include "types.h"
#include "widescreen.h"

extern Snes *g_snes;
extern Dma *g_dma;
extern Ppu *g_ppu;
extern uint8_t g_ram[0x20000];

/* NTSC: 1364 master clocks/scanline x 262 scanlines/frame. */
enum { kX2MasterClocksPerFrame = 1364u * 262u };

static bool s_lle_did_reset = false;
static uint32_t s_lle_resume_pc = 0;
static unsigned s_lle_host_frames = 0;
static bool s_lle_extra_loaded = false;
static bool s_execution_loaded;
static uint64_t s_pending_start,s_pending_end,s_current_end,s_suspend_deadline;
static uint32_t s_pending_inputs;
static bool s_executing,s_main_bridge;
static void x2_patch_ws_interp_obj_windows(void);
bool X2NativeFramePending(uint32_t *inputs) {
  if(inputs) {if(s_pending_end)*inputs=s_pending_inputs;else s_pending_inputs=*inputs;}
  return s_pending_end!=0;
}
bool X2NativeSnapshotAllowed(void) {return !s_executing;}
bool X2NativeRequestSuspend(void) {
  if(!s_main_bridge || s_suspend_deadline || cpu_hardware_master(&g_cpu)+1>=s_current_end)return false;
  s_suspend_deadline=g_cpu.master_cycles+1;
  interp_bridge_set_native_suspend_deadline(s_suspend_deadline);return true;
}

/* Read a 16-bit CPU vector out of bank $00's vector table. */
static uint32_t x2_read_vector_pc24(uint16_t vec_addr) {
  uint8 lo = cpu_read8(&g_cpu, 0x00, vec_addr);
  uint8 hi = cpu_read8(&g_cpu, 0x00, (uint16)(vec_addr + 1));
  return ((uint32_t)hi << 8) | lo; /* bank $00 */
}

static void x2_run_interrupt(uint16_t vec_addr, uint64_t deadline) {
  cpu_push_interrupt_frame(&g_cpu);
  interp_bridge_set_master_deadline(deadline);
  (void)interp_bridge_run_interrupt(&g_cpu,
                                    x2_read_vector_pc24(vec_addr));
  interp_bridge_set_master_deadline(0);
}

static void x2_run_nmi(uint64_t deadline) {
  const uint16 s_entry = g_cpu.S;
  cpu_push_interrupt_frame(&g_cpu);
  interp_bridge_set_master_deadline(deadline);
  const int ok = interp_bridge_run_interrupt(&g_cpu,
                                            x2_read_vector_pc24(0xFFEA));
  interp_bridge_set_master_deadline(0);
  if (!ok) {
    static unsigned reports;
    if (reports < 8) {
      reports++;
      fprintf(stderr, "[x2_rtl] NMI bail S=$%04X (restore $%04X)\n",
              (unsigned)g_cpu.S, (unsigned)s_entry);
    }
    g_cpu.S = s_entry;
  }
}

static int x2_boot_log_enabled(void) {
  static int v = -1;
  if (v < 0) {
    /* Opt-IN. This used to default on, so release builds wrote a boot/heartbeat
     * line to stderr every 60 frames for the whole session. */
    const char *e = getenv("SNESRECOMP_X2_BOOTLOG");
    v = (e && e[0] && e[0] != '0') ? 1 : 0;
  }
  return v;
}

void RunOneFrameOfGame(void) {
  const bool resuming=s_pending_end!=0;
  /* Generated bodies route viewport constants through X2WsObjWin*.
   * Interpreter fallbacks fetch the original ROM bytes, so mirror the same
   * dynamic constants into the private runtime ROM copy before either tier
   * runs this frame. */
  if(!resuming)x2_patch_ws_interp_obj_windows();

  if (!s_lle_did_reset) {
    cpu_state_init(&g_cpu, g_ram);
    s_lle_resume_pc = x2_read_vector_pc24(0xFFFC);
    fprintf(stderr, "[x2_rtl] LLE boot from RESET vector $%06X\n",
            (unsigned)s_lle_resume_pc);
    s_lle_did_reset = true;
    s_lle_host_frames = 0;
  }

  const uint64_t frame_start=resuming?s_pending_start:cpu_hardware_master(&g_cpu);
  const uint64_t frame_end=resuming?s_pending_end:
      cpu_hardware_master(&g_cpu)+(uint64_t)kX2MasterClocksPerFrame;
  s_pending_start=s_pending_end=0;s_current_end=frame_end;s_executing=true;

  /* Hardware NMI is gated by NMITIMEN — firing before the game arms it
   * corrupts the SEI boot window. */
  if (!resuming && s_lle_host_frames > 0 && g_snes->nmiEnabled) {
    g_snes->inNmi = true;
    x2_run_nmi(frame_end);
  }
  if(!resuming)X2CoopRuntimeLatchFrame();

  /* Slice cap: a backstop, not the loop's normal exit. The exit is the master
   * deadline. Sized so the deadline is reachable even when each slice is short
   * (the quiescence detector needs ~64 instructions to trip, so a slice is
   * never tiny), and a hit is reported rather than silently throttling. */
  enum { kMaxSlices = 8192 };
  int slices = 0;
  while (cpu_hardware_master(&g_cpu) < frame_end && slices < kMaxSlices) {
    slices++;
    interp_bridge_set_master_deadline(frame_end);
    s_main_bridge=true;
    (void)interp_bridge_run_until_quiescent(&g_cpu, s_lle_resume_pc);
    s_main_bridge=false;
    interp_bridge_set_master_deadline(0);
    s_lle_resume_pc = interp_bridge_lle_resume_pc();

    /* Deliver an IRQ only when the guest has interrupts ENABLED. The latch in
     * g_snes->inIrq is the hardware IRQ *line*, which stays asserted until
     * $4211 is read or H/V IRQ is disabled; the 65816 only takes it while
     * P.I is clear. Skipping this check delivers interrupts the hardware would
     * not: Mega Man X2 installs `NOP / BRA self` at its WRAM IRQ entry as the
     * un-armed state and patches it when it actually wants the raster IRQ, so
     * an early delivery parks the guest in that spin loop for the rest of the
     * host frame (visible as interp step-cap bails plus master_cycles running
     * tens of frames ahead of the deadline). */
    if (g_snes->inIrq && !g_cpu._flag_I) {
      x2_run_interrupt(0xFFEE, frame_end);
      if(!s_suspend_deadline)continue;
    }
    /* WAI means "sleep until the next interrupt" — end the host frame so the
     * leading NMI on the next RtlRunFrame wakes it one vblank later. */
    if (interp_bridge_lle_took_wai())
      break;
    if(s_suspend_deadline && g_cpu.master_cycles>=s_suspend_deadline && cpu_hardware_master(&g_cpu)<frame_end) {
      s_pending_start=frame_start;s_pending_end=frame_end;
      s_suspend_deadline=s_current_end=0;s_executing=false;return;
    }
    /* Otherwise the bridge returned because its quiescence detector saw a poll
     * loop, NOT because the frame is over. Keep slicing until the master
     * deadline: the guest may be polling something that only changes as master
     * cycles advance (H/V counter, DMA-done, an APU port), and while NMI is
     * disabled nothing else will move it along. Breaking out here handed the
     * guest ~0.5% of a frame per host frame — a ~200x slowdown that looks like
     * "the interpreter is slow" and is not. */
  }
  if (slices >= kMaxSlices) {
    static unsigned reports;
    if (reports < 8) {
      reports++;
      fprintf(stderr,
              "[x2_rtl] slice cap hit (%d) at master=%llu — guest advanced "
              "%llu of %u cycles this frame\n",
              slices, (unsigned long long)g_cpu.master_cycles,
              (unsigned long long)(cpu_hardware_master(&g_cpu) + (uint64_t)kX2MasterClocksPerFrame - frame_end),
              (unsigned)kX2MasterClocksPerFrame);
    }
  }

  s_suspend_deadline=s_current_end=0;s_pending_inputs=0;s_executing=false;
  s_lle_host_frames++;

  if (x2_boot_log_enabled() &&
      (s_lle_host_frames <= 10 || (s_lle_host_frames % 60) == 0)) {
    const uint8 inidisp = g_ppu ? g_ppu->inidisp : 0;
    fprintf(stderr,
            "[x2_rtl] host_frame=%u resume=$%06X master=%llu hardware=%llu supplemental=%llu slices=%d "
            "nmiEn=%d irqEn=%d/%d inidisp=$%02X hdmaen=$%02X\n",
            s_lle_host_frames, (unsigned)s_lle_resume_pc,
            (unsigned long long)g_cpu.master_cycles,(unsigned long long)cpu_hardware_master(&g_cpu),
            (unsigned long long)cpu_supplemental_master(&g_cpu),slices,
            (int)g_snes->nmiEnabled, (int)g_snes->vIrqEnabled,
            (int)g_snes->hIrqEnabled, (unsigned)inidisp,
            (unsigned)g_snesrecomp_last_hdmaen);
  }
}


/* ── 16:9 HUD anchoring ───────────────────────────────────────────────────
 *
 * Measured OAM slot map (docs/OAM_SURVEY.md), confirmed in gameplay against
 * owner-supplied save states:
 *
 *   HP bar      slots  0-5   screen X 8     attr 0x34   anchors LEFT
 *   weapon bar  slots  7-13  screen X 24    attr 0x36   anchors LEFT
 *   boss bar    slots 16-22  screen X 232   attr 0x34   anchors RIGHT
 *   actors      slots 24+
 *
 * The bars anchor to OPPOSITE edges, so they cannot be shifted as one block.
 * PpuAdjustWidescreenHudOamX already handles that: it pushes sprites left of
 * wsHudLeftEnd outward by extraLeftCur and sprites at/after wsHudRightStart
 * outward by extraRightCur. So this only has to configure it correctly.
 *
 * The layout is symmetric -- HP's left edge is 8px from the left, and the boss
 * bar at X=232 is 16px wide so its right edge is 8px from the right -- so both
 * sides move by the same margin and stay symmetric at any width.
 */
enum {
  kX2HudSlotFirst = 0,        /* HP / weapon occupy 0..15 */
  kX2HudBandHeight = 96,      /* measured HUD Y extent is 0..80       */
  kX2HudLeftEnd = 64,         /* HP X=8 and weapon X=24 are below this */
  kX2HudRightStart = 192,     /* boss X=232 is at/above this          */
};

/* True when the health bar's measured signature is present in live OAM.
 *
 * Cutscenes reuse slots 0-23 for actors, so the shift MUST NOT be applied
 * whenever those slots merely happen to be populated. Gating on the HUD's own
 * fingerprint avoids inventing a WRAM game-state byte and fails safe: no
 * signature, no shift, authentic placement. Requires only the HP bar -- the
 * weapon bar is absent until a special weapon is equipped, and the boss bar
 * only exists during a fight. */
static int x2_ws_hud_present(void) {
  if (!g_ppu) return 0;

  /* Slot 0 is the bar's "X" icon: tile 0x86, palette 0x34, hard against the
   * left edge. Distinctive enough that a cutscene actor will not impersonate it. */
  const unsigned icon_x = g_ppu->oam[0] & 0xFFu;
  const unsigned icon_y = g_ppu->oam[0] >> 8;
  const unsigned icon_tile = g_ppu->oam[1] & 0xFFu;
  const unsigned icon_attr = g_ppu->oam[1] >> 8;
  const unsigned icon_xhi = g_ppu->highOam[0] & 1u;
  if (icon_x != 8u || icon_xhi || icon_attr != 0x34u ||
      icon_tile != 0x86u || icon_y >= kX2HudBandHeight)
    return 0;

  /* Corroborate with the bar frame, slots 0-4. Do NOT demand an exact count:
   * the bar's length varies with max health and slot 5 parks at Y=224 in most
   * of the stage. An earlier version required all of 0-5 and therefore
   * evaluated 5/6 and disabled itself nearly everywhere -- the HUD stayed at
   * 4:3, which is the failure this tolerance exists to prevent. */
  unsigned frame_slots = 0;
  for (unsigned slot = 0; slot <= 4; slot++) {
    const unsigned w = slot * 2u;
    const unsigned x = g_ppu->oam[w] & 0xFFu;
    const unsigned y = g_ppu->oam[w] >> 8;
    const unsigned attr = g_ppu->oam[w + 1] >> 8;
    const unsigned xhi = (g_ppu->highOam[w >> 3] >> (w & 7)) & 1u;
    if (x == 8u && !xhi && attr == 0x34u && y < kX2HudBandHeight)
      frame_slots++;
  }
  return frame_slots >= 4u;
}

static bool x2_ws_boss_hud_present(void) {
  unsigned matches=0;
  for (unsigned slot=16; slot<23; ++slot) {
    unsigned w=slot*2;
    unsigned x=g_ppu->oam[w]&255, y=g_ppu->oam[w]>>8;
    unsigned attr=g_ppu->oam[w+1]>>8;
    unsigned xhi=(g_ppu->highOam[slot>>2]>>((slot&3)*2))&1;
    matches += x==232 && !xhi && attr==0x34 && y<kX2HudBandHeight;
  }
  return matches>=4;
}

/* Call once per frame from the host's frame-prep, after g_ws_extra is known. */
void X2ConfigureWsHud(void) {
  extern bool g_ws_active;
  if (!g_ppu) return;
  /* X2's bars are sprites. BG3 carries the rocket scenery/masks, so shifting
   * its top corners as HUD creates black rectangles inside the native view.
   * Use the same independent OAM anchor already used by X3. */
  PpuSetWidescreenHudSplit(g_ppu, 0, 0, 0);
  if (!g_ws_active || !x2_ws_hud_present()) {
    PpuSetWsHudOamShiftRange2(g_ppu, 0, 0);
    PpuSetWsHudOamShiftRange(g_ppu, 0, 0);   /* off = authentic placement */
    return;
  }
  PpuSetWsHudOamBand(g_ppu, kX2HudBandHeight,
                           kX2HudLeftEnd, kX2HudRightStart);
  PpuSetWsHudOamShiftRange(g_ppu, kX2HudSlotFirst, 16);
  PpuSetWsHudOamShiftRange2(g_ppu, 16, x2_ws_boss_hud_present() ? 7 : 0);
}

/* Exact background source for the widescreen margins. */
void X2ConfigureWsBgMargins(void) {
  /* The authored Serges room ends at camera-max+256. Its foreground is the
   * repeating wall/spike backdrop; the moving machine is a separate BG2
   * canvas and the seat/pilot are OAM. Select the room from its authored
   * camera limit and resident machine, including the camera's approach to
   * the lock: its right boundary is already visible in a widescreen gutter
   * before the live scroll reaches the limit. Continue the backdrop there.
   * Preserve the real left gutter (including its door at wider aspects);
   * repeating the composed frame would also duplicate the boss/platforms. */
  uint16_t repeat_right=0;
  if (g_ws_active && g_ppu && g_ram[0x1fad] == 10 &&
      (g_ppu->bgmode & 0x37) == 1 &&
      (g_ram[0x1e70] | g_ram[0x1e71] << 8) == 0x0a80) {
    for (unsigned object=0xd18; object<0x1518; object+=0x40) {
      if (g_ram[object] && g_ram[object+10] == 0x61 && !g_ram[object+11]) {
        repeat_right=0x0b80;
        break;
      }
    }
  }
  /* This actor's BG2 art is already in its local map before the native
   * streamer uploads the full front. Resolve gutters from that live map,
   * including cannon destruction, even while the native view is empty. */
  Mmx23ConfigureWsBgMarginsForRoom(g_snes,g_ppu,g_ram,g_ws_active,
                                  repeat_right,repeat_right != 0);
  /* The arena's BG2 is a complete circular parallax canvas. Its HDMA scroll
   * exposes columns beyond the finite world-source layout (for example
   * worldX768), where an exact-source query returns black padding instead
   * of the scenery already present in VRAM. Keep the real hardware canvas
   * for this layer, including per-line scroll. The ride retains its policy. */
  if (g_ws_active && g_ram[0x1fad] == 7 &&
      g_ram[0xd1] == 4 && g_ram[0xd2] == 4 &&
      (g_ram[0x1e60] | g_ram[0x1e61] << 8) == 0x0318 &&
      g_ram[0x9da] != 0x40)
    WsShadowUseVram(1);
  /* The real stage start has no negative world columns. Extend a short
   * authored edge strip instead of wrapping an unpopulated VRAM page. The
   * hardware phase may differ by a whole512-pixel map, so express the world
   * boundary in that same phase before the per-line compositor reads it.
   * Validated streams also become visible during the native retry fade-in,
   * before submode4 starts player control. Cover that arrival phase as well;
   * only validated level streams participate, so BG object canvases stay native.
   * Check each layer's own origin: the slower parallax stream can still expose
   * negative world columns after the foreground has left the stage edge. */
  if (g_ws_active && g_ppu && g_ram[0xd1] == 4 &&
      (g_ppu->bgmode & 0x37) == 1) {
    static const unsigned origins[2] = {0x1e5d,0x1e9d};
    for (unsigned layer=0;layer<2;++layer) if (WsShadowLayerActive(layer)) {
      int source=g_ram[origins[layer]] | g_ram[origins[layer]+1] << 8;
      int delta=(g_ppu->hScroll[layer]-source)&511;
      if (delta>=256)delta-=512;
      source+=delta;
      if (source>=g_ppu->extraLeftCur)continue;
      int boundary=(int)g_ppu->hScroll[layer]-source;
      if (boundary<0 || boundary>65535-8192)continue;
      PpuSetWidescreenLayerWorldRepeatBand(g_ppu,(uint8_t)layer,0,224,
          (uint16_t)boundary,(uint16_t)(boundary+8192),32);
    }
  }
  /* The fixed final arena has no authored scenery outside its side walls.
   * Extend only the wall-edge pixels with the existing elastic compositor;
   * retain the native room 1:1 and contain the BG2 boss canvas so its circular
   * map cannot echo a second head into a gutter. Bounds, rather than the live
   * scroll, keep the policy stable through the original camera shake. */
  static const uint8_t sigma_bounds[10] = {
      0x00,0x0e,0x00,0x0d,0x00,0x0d,0x00,0x0e,0x00,0x0e};
  if (g_ws_active && g_ppu && g_ram[0x1fad] == 5 &&
      (g_ram[0x1fae] == 4 || g_ram[0x1fae] == 5) && g_ram[0xd1] == 4 &&
      (g_ppu->bgmode & 7) == 1 &&
      (g_ppu->bgXsc[0] & 0xfc) == 0x50 && (g_ppu->bgXsc[1] & 0xfc) == 0x58 &&
      (!memcmp(g_ram+0x1e68,sigma_bounds,sizeof(sigma_bounds)) ||
       (!memcmp(g_ram+0x1e66,g_ram+0x1e68,2) &&
        !memcmp(g_ram+0x1e6a,g_ram+0x1e6c,2)))) {
    PpuSetWidescreenLayerElasticSplitBandSlot(g_ppu,0,0,0,224,0,1,255,256);
    if (!memcmp(g_ram+0x1e68,sigma_bounds,sizeof(sigma_bounds)))
      PpuSetWidescreenLayerClamp(g_ppu,2);
    else
      /* The earlier locked Zero room has a static BG2 backdrop rather than
       * Sigma's large boss canvas. Extend its edge, retaining transparency
       * behind BG1, without exposing adjacent authored rooms. OAM is untouched. */
      PpuSetWidescreenLayerElasticSplitBandSlot(g_ppu,0,1,0,224,0,1,255,256);
  }
}

bool X2UseNativeFrame(void) {
  return g_ram[0x1fad] == 12 && g_ram[0xd1] == 4;
}

/* ── 16:9 object windows (spawn/activation/draw) ──────────────────────────
 *
 * X2's resident section objects ($1818+, world coords at dp$05/$08), plus
 * large actors after DC50/DCE9 allocate them, pass through three shared
 * bank-00 window checks against the camera anchor $1E5D/$1E60:
 *
 *   $00:D813  activation  (objX - cam + $40) < $180    cam-64..+320
 *   $00:D834  visibility  (objX - cam + $60) < $1C0    cam-96..+352
 *   $00:D859  draw        (objX - cam + $20) < $140    cam-32..+288
 *
 * tools/apply_overrides.py reroutes the X-axis add/limit constants of those
 * three bodies through the helpers below (marker WS-OBJ-WIN), widening each
 * side by the live margin so objects act and render out to the 16:9 edges
 * instead of popping at the native ones. Y windows untouched. Vanilla-
 * identical when widescreen is off; kill-switch SNESRECOMP_WS_SPAWN=0. */
static int x2_ws_spawn_margin(void) {
  static int s_enabled = -1;
  if (s_enabled < 0) {
    const char *e = getenv("SNESRECOMP_WS_SPAWN");
    s_enabled = (e && e[0] == '0') ? 0 : 1;
  }
  if (!s_enabled || !g_ws_active)
    return 0;
  /* Margin alone is not enough: a window widened by exactly the margin
   * activates objects ON the outermost visible wide column — the pop-in
   * just moves to the 16:9 edge (owner-observed; WIDESCREEN.md's "+32"
   * rule). Add slack so activation happens beyond the visible edge; 32px
   * matches MMX1 and covers most sprite half-widths. */
  return g_ws_extra + 32;
}

uint16 X2WsObjWinAdd(uint16 base) {
  return (uint16)(base + x2_ws_spawn_margin());
}

uint16 X2WsObjWinLimit(uint16 base) {
  return (uint16)(base + 2 * x2_ws_spawn_margin());
}

/* $00:DC50 streams dynamic object records one 32-pixel column at a time.
 * Vanilla samples the native camera edges, so large actors can be allocated
 * only after entering a widescreen gutter even when their later
 * activation/draw windows are already widened. Keep the stream grid aligned
 * and move it beyond the visible margin plus the same 32-pixel wake slack. */
static int x2_ws_spawn_stream_margin(void) {
  int margin = x2_ws_spawn_margin();
  if (!margin)
    return 0;

  /* Boss Rush packs separate arenas beside one another. The wide frontier
   * allocates the neighbouring Magna Centipede while X fights Wire Sponge;
   * his script interferes with that encounter and its return teleporter.
   * All room records in this stage retain native allocation timing. */
  unsigned stage = g_ram[0x1fad];
  if (stage == 0x0c)
    return 0;

  /* Wire Sponge ($29:DDFD, enemy $23 at X=$1880) must also retain the
   * native door frontier. At21:9 the enlarged pre-door window allocates
   * him from camera$1700 before the original room transition; the native
   * stream consumes that record and leaves the eventual arena empty.
   * Serges' platform ($29:FA19, enemy $61 at X=$0A40) and final-stage
   * Zero ($29:E704, enemy $08 -> $68 at X=$0E78) must be allocated after
   * the preceding door has advanced the native camera. An
   * early gutter allocation consumes its level record while the encounter
   * is still outside the arena, leaving an empty, locked room. Protect the
   * complete look-ahead interval at every aspect, including the initial
   * vertical sweep. Resident-object visibility and rendering stay wide. */
  unsigned extra = (unsigned)((margin + 31) & ~31);
  unsigned camera = g_ram[0x1e5d] | (unsigned)g_ram[0x1e5e] << 8;
  unsigned door_actor_x = stage == 2 ? 0x1880u : stage == 0x0a ? 0x0a40u :
      stage == 5 && g_ram[0x1fae] == 4 ? 0x0e78u : 0;
  if (door_actor_x && camera <= door_actor_x &&
      camera + 0x100u + extra >= door_actor_x)
    return 0;
  return margin;
}

static uint16_t x2_ws_spawn_stream_left_extra(void) {
  int margin = x2_ws_spawn_stream_margin();
  return margin ? (uint16_t)((margin + 31) & ~31) : 0;
}

static uint16_t x2_ws_spawn_stream_right_extra(void) {
  int margin = x2_ws_spawn_stream_margin();
  /* Round outward, not inward. The slot-3 frog can sit near the far end of
   * its 32-pixel record bucket and needs several initialization frames before
   * it emits OAM; rounding down allocated it at screen X=336 in a 342px view. */
  return margin ? (uint16_t)((margin + 31) & ~31) : 0;
}

uint16 X2WsSpawnStreamLeft(uint16 camera) {
  return (uint16)(camera - x2_ws_spawn_stream_left_extra());
}

uint16 X2WsSpawnStreamRightAdd(uint16 base) {
  return (uint16)(base + x2_ws_spawn_stream_right_extra());
}

uint16 X2WsSpawnStreamGridPad(uint16 base) {
  uint16_t extra = x2_ws_spawn_stream_left_extra();
  return extra ? extra : base;
}

uint16 X2WsSpawnStreamColumns(uint16 base) {
  uint16_t left = x2_ws_spawn_stream_left_extra();
  uint16_t right = x2_ws_spawn_stream_right_extra();
  if (!left)
    return base;
  /* Inclusive grid lines from camera-left through camera+$100+right.
   * The native ten lines already include camera-$20. At 342px this is
   * fifteen lines: three outward buckets on each side. */
  return (uint16)(9 + (left >> 5) + (right >> 5));
}

/* Interpreter and full-LLE execution need the same DC50 frontier changes.
 * Three sites are ordinary 16-bit operands. The seven-byte left arm has no
 * immediate, but arrives with A=(camera&$FFE0), C=0; an equal-length
 * SBC/NOP/JMP sequence subtracts the live grid padding and rejoins at the
 * existing STA $00 with the original 12-cycle timing. DCE9 masks dp$00 to a
 * 32-pixel bucket before using it. */
typedef struct X2WsSpawnStreamRom {
  uint8_t *left_arm;
  uint8_t *right_operand;
  uint8_t *grid_operand;
  uint8_t *columns_operand;
} X2WsSpawnStreamRom;

static X2WsSpawnStreamRom s_x2_ws_stream_rom;
static bool s_x2_ws_stream_scanned;
static bool s_x2_ws_stream_valid;

static void x2_scan_ws_spawn_stream(void) {
  if (!g_snes || !g_snes->cart || !g_snes->cart->rom)
    return;

  uint8_t *rom = g_snes->cart->rom;
  size_t size = g_snes->cart->romSize;
  uint8_t *body = cart_getRomPtr(g_snes->cart, 0x00, 0xDC50);
  static const uint8_t kEntry[] = {
      0x8B, 0x0B, 0x08, 0xC2, 0x30, 0xA9, 0x00, 0x00,
      0x5B, 0xAD, 0x7A, 0x1E, 0xCD, 0x5D, 0x1E, 0x30,
      0x16,
  };
  static const uint8_t kLeftState[] = {
      0xAD, 0x5D, 0x1E, 0x29, 0xE0, 0xFF, 0xC5, 0x00,
      0xF0, 0x30,
      0xAD, 0x5D, 0x1E, 0x85, 0x00, 0x80, 0x18,
  };
  static const uint8_t kRight[] = {
      0xAD, 0x5D, 0x1E, 0x18, 0x69, 0x00, 0x01, 0x85,
      0x00,
  };
  static const uint8_t kGrid[] = {
      0xAD, 0x5D, 0x1E, 0x38, 0xE9, 0x20, 0x00, 0x85,
      0x00, 0xA9, 0x0A, 0x00, 0x85, 0x06,
  };
  static const uint8_t kWalkerMask[] = {
      0xA5, 0x00, 0x29, 0xE0, 0xFF,
  };
  size_t body_offset = body ? (size_t)(body - rom) : size;
  bool valid =
      body && body_offset <= size && size - body_offset >= 0xA7 &&
      memcmp(body, kEntry, sizeof(kEntry)) == 0 &&
      memcmp(body + 0x16, kLeftState, sizeof(kLeftState)) == 0 &&
      memcmp(body + 0x36, kRight, sizeof(kRight)) == 0 &&
      memcmp(body + 0x78, kGrid, sizeof(kGrid)) == 0 &&
      memcmp(body + 0xA2, kWalkerMask, sizeof(kWalkerMask)) == 0;
  s_x2_ws_stream_scanned = true;
  s_x2_ws_stream_valid = valid;
  if (!valid) {
    fprintf(stderr,
            "[x2_ws] $00:DC50 spawn-stream signature mismatch; "
            "leaving its interpreter bytes unchanged\n");
    return;
  }
  s_x2_ws_stream_rom.left_arm = body + 0x20;
  s_x2_ws_stream_rom.right_operand = body + 0x3B;
  s_x2_ws_stream_rom.grid_operand = body + 0x7D;
  s_x2_ws_stream_rom.columns_operand = body + 0x82;

  const char *debug = getenv("SNESRECOMP_WS_SPAWN_DEBUG");
  if (debug && debug[0] != '0')
    fprintf(stderr, "[x2_ws] interpreter spawn-stream signature: exact\n");
}

static void x2_patch_ws_interp_spawn_stream(void) {
  if (!s_x2_ws_stream_scanned)
    x2_scan_ws_spawn_stream();
  if (!s_x2_ws_stream_scanned || !s_x2_ws_stream_valid)
    return;

  static const uint8_t kLeftOriginal[] = {
      0xAD, 0x5D, 0x1E, 0x85, 0x00, 0x80, 0x18,
  };
  uint16_t left = x2_ws_spawn_stream_left_extra();
  uint16_t right = x2_ws_spawn_stream_right_extra();
  if (!left) {
    memcpy(s_x2_ws_stream_rom.left_arm, kLeftOriginal,
           sizeof(kLeftOriginal));
  } else {
    uint16_t operand = (uint16_t)(left - 1);
    uint8_t patched[] = {
        0xE9, (uint8_t)operand, (uint8_t)(operand >> 8),
        0xEA, 0x4C, 0x8D, 0xDC,
    };
    memcpy(s_x2_ws_stream_rom.left_arm, patched, sizeof(patched));
  }

  uint16_t right_add = (uint16_t)(0x100 + right);
  uint16_t grid_pad = left ? left : 0x20;
  uint16_t columns = X2WsSpawnStreamColumns(0x0A);
  s_x2_ws_stream_rom.right_operand[0] = (uint8_t)right_add;
  s_x2_ws_stream_rom.right_operand[1] = (uint8_t)(right_add >> 8);
  s_x2_ws_stream_rom.grid_operand[0] = (uint8_t)grid_pad;
  s_x2_ws_stream_rom.grid_operand[1] = (uint8_t)(grid_pad >> 8);
  s_x2_ws_stream_rom.columns_operand[0] = (uint8_t)columns;
  s_x2_ws_stream_rom.columns_operand[1] = (uint8_t)(columns >> 8);
}

/* The LLE-first runtime can execute any non-emitted M/X variant directly from
 * ROM. Generated-code injection therefore cannot, by itself, cover every
 * object class. Find the same pair-confirmed horizontal windows and dp+$05
 * camera triggers in the private cart ROM copy, then rewrite only their
 * 16-bit immediate operands each frame. This is semantically identical to
 * X2WsObjWinAdd/Limit and never modifies mmx2.sfc on disk.
 *
 * Besides interpreter variants of emitted functions, this finds exact window
 * routines with no emitted body at all (for example $00:DDB5), which is the
 * key gap behind whole object pumps retaining native-width behavior. */
typedef struct X2WsRomImm {
  uint8_t *operand;
  uint16_t base;
  uint8_t margin_scale;
} X2WsRomImm;

enum { kX2WsRomImmMax = 64, kX2WsRomImmExpected = 44 };
static X2WsRomImm s_x2_ws_rom_imms[kX2WsRomImmMax];
static int s_x2_ws_rom_imm_count;
static bool s_x2_ws_rom_scanned;
static bool s_x2_ws_rom_valid;

static uint16_t x2_ws_rom_u16(const uint8_t *p) {
  return (uint16_t)(p[0] | (uint16_t)p[1] << 8);
}

static bool x2_ws_rom_anchor_at(const uint8_t *p) {
  return (p[0] == 0xAD && p[1] == 0x5D && p[2] == 0x1E) ||
         (p[0] == 0xAD && p[1] == 0x60 && p[2] == 0x1E);
}

static bool x2_ws_trigger_add(uint16_t value) {
  switch (value) {
  case 0x20:
  case 0x40:
  case 0x60:
  case 0x80:
  case 0xA0:
  case 0xC0:
  case 0x100:
  case 0x110:
  case 0x120:
  case 0x140:
    return true;
  default:
    return false;
  }
}

static void x2_ws_add_rom_imm(uint8_t *operand, uint16_t base,
                              uint8_t margin_scale) {
  for (int i = 0; i < s_x2_ws_rom_imm_count; i++) {
    if (s_x2_ws_rom_imms[i].operand == operand)
      return;
  }
  if (s_x2_ws_rom_imm_count >= kX2WsRomImmMax) {
    static bool warned;
    if (!warned) {
      warned = true;
      fprintf(stderr, "[x2_ws] interpreter window-site table full\n");
    }
    return;
  }
  X2WsRomImm *site = &s_x2_ws_rom_imms[s_x2_ws_rom_imm_count++];
  site->operand = operand;
  site->base = base;
  site->margin_scale = margin_scale;
}

static void x2_scan_ws_rom_imms(void) {
  if (!g_snes || !g_snes->cart || !g_snes->cart->rom)
    return;

  uint8_t *rom = g_snes->cart->rom;
  size_t size = g_snes->cart->romSize;
  for (size_t i = 3; i + 64 < size; i++) {
    uint8_t *p = rom + i;

    /* Standard symmetric window:
     *   [SEC] LDA dp+$05 / [SEC] SBC $1E5D / CLC / ADC #add /
     *   CMP #($100 + 2*add), followed by the matching Y-axis check. */
    if (p[0] == 0xED && p[1] == 0x5D && p[2] == 0x1E &&
        p[3] == 0x18 && p[4] == 0x69 && p[7] == 0xC9) {
      bool object_x =
          (p[-2] == 0xA5 && (p[-1] == 0x05 || p[-1] == 0x33)) ||
          (p[-3] == 0xA5 && p[-2] == 0x05 && p[-1] == 0x38);
      uint16_t add = x2_ws_rom_u16(p + 5);
      uint16_t limit = x2_ws_rom_u16(p + 8);
      if (object_x && add <= 0x140 &&
          limit == (uint16_t)(0x100 + 2 * add)) {
        x2_ws_add_rom_imm(p + 5, add, 1);
        x2_ws_add_rom_imm(p + 8, limit, 2);
      }
    }

    /* Bounding-box form used by $02:EB99:
     * camera-add -> lower, then lower+limit -> upper. */
    if (p[0] == 0xAD && p[1] == 0x5D && p[2] == 0x1E &&
        p[3] == 0x38 && p[4] == 0xE9 &&
        p[7] == 0x85 && p[8] == 0x08 &&
        p[9] == 0x18 && p[10] == 0x69 &&
        p[13] == 0x85 && p[14] == 0x06) {
      uint16_t add = x2_ws_rom_u16(p + 5);
      uint16_t limit = x2_ws_rom_u16(p + 11);
      if (add <= 0x140 && limit == (uint16_t)(0x100 + 2 * add)) {
        x2_ws_add_rom_imm(p + 5, add, 1);
        x2_ws_add_rom_imm(p + 11, limit, 2);
      }
    }

    /* Symmetric distance form:
     * camera+K - objectX + bias < limit. Widen the leading offset by m and
     * the final limit by 2m; changing only K shifts the window instead. */
    if (p[0] == 0xAD && p[1] == 0x5D && p[2] == 0x1E &&
        p[3] == 0x69 && p[6] == 0x38 &&
        p[7] == 0xE5 && p[8] == 0x05 &&
        p[9] == 0x18 && p[10] == 0x69 && p[13] == 0xC9) {
      uint16_t add = x2_ws_rom_u16(p + 4);
      uint16_t limit = x2_ws_rom_u16(p + 14);
      if (add == 0x80 && limit == 0x1C0) {
        x2_ws_add_rom_imm(p + 4, add, 1);
        x2_ws_add_rom_imm(p + 14, limit, 2);
      }
    }

    /* Per-type wake/attack line: LDA $1E5D, ADC #K, then CMP dp+$05.
     * This mirrors apply_overrides.py's trigger pass. */
    if (p[0] == 0xAD && p[1] == 0x5D && p[2] == 0x1E) {
      bool found = false;
      for (size_t j = i + 3; j < i + 48 && !found; j++) {
        if (x2_ws_rom_anchor_at(rom + j))
          break;
        if (rom[j] != 0x69)
          continue;
        uint16_t add = x2_ws_rom_u16(rom + j + 1);
        if (!x2_ws_trigger_add(add))
          continue;
        for (size_t k = j + 3; k < j + 33 && k < i + 56; k++) {
          if (x2_ws_rom_anchor_at(rom + k))
            break;
          if (rom[k] == 0xC5 && rom[k + 1] == 0x05) {
            x2_ws_add_rom_imm(rom + j + 1, add, 1);
            found = true;
            break;
          }
        }
      }
    }
  }

  s_x2_ws_rom_scanned = true;
  s_x2_ws_rom_valid = s_x2_ws_rom_imm_count == kX2WsRomImmExpected;
  if (!s_x2_ws_rom_valid) {
    fprintf(stderr,
            "[x2_ws] expected %d interpreter viewport immediates, found %d; "
            "leaving ROM constants unchanged because the layout may not match "
            "the supported revision\n",
            kX2WsRomImmExpected, s_x2_ws_rom_imm_count);
  }
  const char *debug = getenv("SNESRECOMP_WS_SPAWN_DEBUG");
  if (debug && debug[0] != '0') {
    fprintf(stderr, "[x2_ws] interpreter viewport immediate census: %d\n",
            s_x2_ws_rom_imm_count);
    for (int i = 0; i < s_x2_ws_rom_imm_count; i++) {
      const X2WsRomImm *site = &s_x2_ws_rom_imms[i];
      size_t offset = (size_t)(site->operand - rom);
      fprintf(stderr, "[x2_ws]   $%02X:%04X base=$%04X scale=%u\n",
              (unsigned)(offset >> 15),
              (unsigned)(0x8000 + (offset & 0x7FFF)),
              (unsigned)site->base, (unsigned)site->margin_scale);
    }
  }
}

static void x2_patch_ws_interp_obj_windows(void) {
  if (!s_x2_ws_rom_scanned)
    x2_scan_ws_rom_imms();
  if (s_x2_ws_rom_scanned && s_x2_ws_rom_valid) {
    uint16_t margin = (uint16_t)x2_ws_spawn_margin();
    for (int i = 0; i < s_x2_ws_rom_imm_count; i++) {
      X2WsRomImm *site = &s_x2_ws_rom_imms[i];
      uint16_t value =
          (uint16_t)(site->base + site->margin_scale * margin);
      site->operand[0] = (uint8_t)value;
      site->operand[1] = (uint8_t)(value >> 8);
    }
  }
  x2_patch_ws_interp_spawn_stream();
}

void X2DrawPpuFrame(void) {
  if(X2Display_LocalSplit())X2Display_SetPresentationSeat(0);
  X2CoopRuntimePrepareFrame();
  uint16_t original_colors[256],draw_colors[256],original_hud[16];
  memcpy(original_colors,g_ppu->cgram,sizeof(original_colors));memcpy(draw_colors,original_colors,sizeof(draw_colors));
  bool palette=X2CoopRuntimeRenderPalette(draw_colors),hud=X2CoopRuntimeHasHud();
  int pilot=X2CoopRuntimeHiddenPilot();uint16_t original_pilot=0;
  if(palette)memcpy(g_ppu->cgram+144,draw_colors+144,16*sizeof(uint16_t));
  if(hud)for(unsigned i=0;i<16;++i) {original_hud[i]=g_ppu->oam[i*2];g_ppu->oam[i*2]=(g_ppu->oam[i*2]&255)|0xe000;}
  if(pilot>=0) {original_pilot=g_ppu->oam[pilot*2];g_ppu->oam[pilot*2]=(original_pilot&255)|0xe000;}
  bool split=X2Display_BeginLocalSplitFrame(g_ppu);
  bool independent=!split && X2Display_BeginIndependentFrame(g_ppu);
  /* Presentation only. IRQs are serviced inside RunOneFrameOfGame while the
   * bridge advances the beam — never mutate g_cpu here. */
  SimpleHdma hdma_chans[8];
  dma_startDma(g_dma, g_snesrecomp_last_hdmaen, true);
  for (int ch = 0; ch < 8; ch++)
    SimpleHdma_Init(&hdma_chans[ch], &g_dma->channel[ch]);

  for (int line = 0; line <= 224; line++) {
    if(split) {
      ppu_runLineState(g_ppu,line);
      X2Display_DrawLocalSplitLine(g_ppu,line);
    } else if(independent) {
      ppu_runLineState(g_ppu,line);
      X2Display_DrawIndependentLine(g_ppu,line);
    } else ppu_runLine(g_ppu, line);
    for (int ch = 0; ch < 8; ch++)
      SimpleHdma_DoLine(&hdma_chans[ch]);
  }
  if(X2Display_LocalSplit() && !split)X2Display_CaptureLocalSplitNative(g_ppu);
  if(palette)memcpy(g_ppu->cgram+144,original_colors+144,16*sizeof(uint16_t));
  if(hud)for(unsigned i=0;i<16;++i)g_ppu->oam[i*2]=original_hud[i];
  if(pilot>=0)g_ppu->oam[pilot*2]=original_pilot;
}

/* ── save-state extras: the LLE host cursor ───────────────────────────── */
enum { kX2LleSaveMagic = 0x78324C4Cu }; /* 'x','2',"LL" */

typedef struct X2LleSaveChunk {
  uint32_t magic;
  uint32_t resume_pc24;
  uint16_t A, X, Y, S, D;
  uint8_t DB, PB, P, m_flag, x_flag, emulation;
  uint8_t flag_N, flag_V, flag_Z, flag_C, flag_I, flag_D;
  uint64_t cycles;
  uint64_t master_cycles;
  uint32_t host_frames;
  uint32_t ws_extra;
  uint64_t frame_start,frame_end;
  uint32_t frame_inputs,reserved;
  uint64_t supplemental_master;
} X2LleSaveChunk;
_Static_assert(sizeof(X2LleSaveChunk)==88,"X2 finite-frame state layout");
static bool x2_frame_chunk_valid(const X2LleSaveChunk *c) {
  if(c->reserved || c->resume_pc24>0xffffffu || c->supplemental_master>c->master_cycles)return false;
  if(!c->frame_end)return !c->frame_start && !c->frame_inputs;
  return c->resume_pc24 && c->frame_end>c->frame_start &&
      c->frame_end-c->frame_start==kX2MasterClocksPerFrame &&
      c->master_cycles-c->supplemental_master>=c->frame_start && c->master_cycles-c->supplemental_master<c->frame_end;
}

void X2StateSaveExtra(SaveLoadInfo *sli) {
  X2LleSaveChunk c;
  memset(&c, 0, sizeof(c));
  c.magic = kX2LleSaveMagic + 5;
  c.resume_pc24 = s_lle_resume_pc;
  c.A = g_cpu.A; c.X = g_cpu.X; c.Y = g_cpu.Y; c.S = g_cpu.S; c.D = g_cpu.D;
  c.DB = g_cpu.DB; c.PB = g_cpu.PB; c.P = g_cpu.P;
  c.m_flag = g_cpu.m_flag; c.x_flag = g_cpu.x_flag;
  c.emulation = g_cpu.emulation;
  c.flag_N = g_cpu._flag_N; c.flag_V = g_cpu._flag_V;
  c.flag_Z = g_cpu._flag_Z; c.flag_C = g_cpu._flag_C;
  c.flag_I = g_cpu._flag_I; c.flag_D = g_cpu._flag_D;
  c.cycles = g_cpu.cycles;
  c.master_cycles = g_cpu.master_cycles;
  c.supplemental_master=cpu_supplemental_master(&g_cpu);
  c.host_frames = (uint32_t)s_lle_host_frames;
  /* The next native tick uses this margin for its object spawn windows.
   * Presentation derives the following margin after that simulation tick. */
  c.ws_extra = g_ws_active ? (uint32_t)g_ws_extra : 0;
  if(s_pending_end) {c.frame_start=s_pending_start;c.frame_end=s_pending_end;c.frame_inputs=s_pending_inputs;}
  sli->func(sli, &c, sizeof(c));
  RtlSaveExecutionState(sli);
  size_t n=X2CoopRuntimeStateSize();uint8_t *coop=malloc(n);
  if(!coop || X2CoopRuntimeStateSave(coop,n)!=n)RtlStateStreamFail(sli);
  else sli->func(sli,coop,n);
  free(coop);
}

void X2StateLoadExtra(SaveLoadInfo *sli, uint32_t version) {
  (void)version;
  X2LleSaveChunk c;
  memset(&c, 0, sizeof(c));
  sli->func(sli, &c, sizeof(c));
  s_execution_loaded = false;
  if (c.magic != kX2LleSaveMagic + 5 || c.ws_extra > kWsExtraMax || !x2_frame_chunk_valid(&c)) {
    fprintf(stderr,
            "[x2_rtl] save extra: bad magic $%08X — ignoring LLE chunk\n",
            (unsigned)c.magic);
    s_lle_extra_loaded = false;RtlStateStreamFail(sli);
    return;
  }
  g_cpu.A = c.A; g_cpu.X = c.X; g_cpu.Y = c.Y; g_cpu.S = c.S; g_cpu.D = c.D;
  g_cpu.DB = c.DB; g_cpu.PB = c.PB; g_cpu.P = c.P;
  g_cpu.m_flag = c.m_flag; g_cpu.x_flag = c.x_flag;
  g_cpu.emulation = c.emulation;
  g_cpu._flag_N = c.flag_N; g_cpu._flag_V = c.flag_V;
  g_cpu._flag_Z = c.flag_Z; g_cpu._flag_C = c.flag_C;
  g_cpu._flag_I = c.flag_I; g_cpu._flag_D = c.flag_D;
  g_cpu.host_return_valid = 0;
  g_cpu.cycles = c.cycles;
  g_cpu.master_cycles = c.master_cycles;
  g_cpu.supplemental_master_cycles=c.supplemental_master;
  g_cpu.ram = g_ram;
  s_lle_resume_pc = c.resume_pc24 & 0xFFFFFFu;
  s_lle_host_frames = c.host_frames;
  s_pending_start=c.frame_start;s_pending_end=c.frame_end;s_pending_inputs=c.frame_inputs;
  s_suspend_deadline=s_current_end=0;s_main_bridge=s_executing=false;
  g_ws_extra = (int)c.ws_extra;
  g_ws_active = c.ws_extra != 0;
  s_lle_extra_loaded = true;
  s_execution_loaded = RtlLoadExecutionState(sli);
  if(!s_execution_loaded)RtlStateStreamFail(sli);
  size_t n=X2CoopRuntimeStateSize();uint8_t *coop=malloc(n);
  if(!coop)RtlStateStreamFail(sli);
  else {
    sli->func(sli,coop,n);
    if(!X2CoopRuntimeStateLoad(coop,n))RtlStateStreamFail(sli);
  }
  free(coop);
  fprintf(stderr, "[x2_rtl] LLE load extra resume=$%06X master=%llu\n",
          (unsigned)s_lle_resume_pc,
          (unsigned long long)g_cpu.master_cycles);
}

void X2OnStateLoaded(uint32_t version) {
  MmxReplayStateLoaded();
  (void)version;
  /* Renderer history belongs to the abandoned timeline, not this snapshot. */
  WsShadowReset();
  if (s_execution_loaded) RtlApplyExecutionState();
  s_execution_loaded = false;
  X2CoopRuntimeStateLoaded();
  if (s_lle_extra_loaded) {
    /* Frame-zero captures precede the first RESET. Keep that cold cursor
     * distinct from a machine that has executed a guest frame. */
    s_lle_did_reset = s_lle_host_frames != 0 || s_pending_end != 0;
  } else {
    /* Snapshot carries WRAM/PPU but no LLE cursor — cold boot rather than
     * splice mid-game WRAM onto a RESET PC. */
    s_lle_did_reset = false;
    s_lle_resume_pc = 0;
    s_lle_host_frames = 0;
    fprintf(stderr,
            "[x2_rtl] state loaded without LLE chunk — cold booting\n");
  }
  s_lle_extra_loaded = false;
  if(s_pending_end)x2_patch_ws_interp_obj_windows();
}
bool X2StatePreflight(const void *data,size_t size) {
  size_t n=X2CoopRuntimeStateSize();
  uint32_t version,header[2];X2LleSaveChunk chunk;
  size_t wram,guest=RtlSnapshotGuestLayout(&version,&wram);
  if(!guest || wram>guest || guest-wram<0x20000)return false;
  if(!data || size<n+sizeof(X2LleSaveChunk)+guest)return false;
  memcpy(header,data,sizeof(header));memcpy(&chunk,(const uint8_t *)data+guest,sizeof(chunk));
  if(header[1]!=version || chunk.magic!=kX2LleSaveMagic+5 || chunk.ws_extra>kWsExtraMax || !x2_frame_chunk_valid(&chunk))return false;
  if(!RtlExecutionStateValid((const uint8_t *)data+guest+sizeof(chunk),size-guest-sizeof(chunk),(const uint8_t *)data+wram))return false;
  if(!RtlExecutionStateClocksMatch((const uint8_t *)data+guest+sizeof(chunk),size-guest-sizeof(chunk),chunk.master_cycles,chunk.supplemental_master))return false;
  return X2CoopRuntimeStateValid((const uint8_t *)data+size-n,n);
}
static void x2_reset_execution_clock(void) {
  s_pending_start=s_pending_end=s_current_end=s_suspend_deadline=0;
  s_pending_inputs=0;s_main_bridge=s_executing=false;
  /* X2 boots its RESET vector with a new CPU clock, unlike hosts whose soft
   * reset keeps a monotonic clock. Rebase the shared pacing anchors at that
   * same boundary, before the first opcode can observe the old machine. */
  cpu_state_init(&g_cpu,g_ram);
  g_memsel=0;g_snesrecomp_last_hdmaen=0;
  g_snes->beamMasterLast=0;
  rtl_reset_host_pacing();
  interp_bridge_reset_dynamic_cache();
  interp_bridge_set_lle_resume_pc(0);
  interp_bridge_set_master_deadline(0);
  (void)interp_bridge_lle_took_wai();
}
void X2RomLoaded(void) {
  X2CoopRuntimeMachineReset();
  X2CoopSessionMachineReset();
  x2_reset_execution_clock();
  s_lle_did_reset=false;s_lle_resume_pc=0;s_lle_host_frames=0;
  s_lle_extra_loaded=s_execution_loaded=false;
  s_x2_ws_stream_scanned=s_x2_ws_stream_valid=false;
  memset(&s_x2_ws_stream_rom,0,sizeof(s_x2_ws_stream_rom));
  s_x2_ws_rom_scanned=s_x2_ws_rom_valid=false;s_x2_ws_rom_imm_count=0;
  MmxReplayRomLoaded();
}
void X2HardwareReset(void) {
  x2_reset_execution_clock();
  /* These counters are in the shared snapshot tail. A hardware reset must
   * start them at the same values as a newly allocated machine. */
  memset(&g_snes->dbgIrqLatches,0,
         offsetof(Snes,inVblank)-offsetof(Snes,dbgIrqLatches));
  X2CoopRuntimeHardwareReset();
  if(s_x2_ws_rom_valid)for(int i=0;i<s_x2_ws_rom_imm_count;++i) {
    s_x2_ws_rom_imms[i].operand[0]=(uint8_t)s_x2_ws_rom_imms[i].base;
    s_x2_ws_rom_imms[i].operand[1]=(uint8_t)(s_x2_ws_rom_imms[i].base>>8);
  }
  if(s_x2_ws_stream_valid) {
    static const uint8_t original[]={0xad,0x5d,0x1e,0x85,0,0x80,0x18};
    memcpy(s_x2_ws_stream_rom.left_arm,original,sizeof(original));
    s_x2_ws_stream_rom.right_operand[0]=0;s_x2_ws_stream_rom.right_operand[1]=1;
    s_x2_ws_stream_rom.grid_operand[0]=0x20;s_x2_ws_stream_rom.grid_operand[1]=0;
    s_x2_ws_stream_rom.columns_operand[0]=10;s_x2_ws_stream_rom.columns_operand[1]=0;
  }
  s_lle_did_reset=false;s_lle_resume_pc=0;s_lle_host_frames=0;
  s_lle_extra_loaded=s_execution_loaded=false;
  s_x2_ws_stream_scanned=s_x2_ws_stream_valid=false;
  s_x2_ws_rom_scanned=s_x2_ws_rom_valid=false;s_x2_ws_rom_imm_count=0;
  if(!X2CoopSessionHardwareReset())abort();
  MmxReplayStateLoaded();
}

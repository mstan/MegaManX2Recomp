#include "common_cpu_infra.h"
#include "mmx_replay.h"
#include "x2_rtl.h"

/* .title drives coverage-artifact naming (tier2_<title>_*.json) — keep it
 * unique per ROM so sibling Mega Man X ports never collide. */
const RtlGameInfo kX2GameInfo = {
  .title = "x2",
  .initialize = &X2RomLoaded,
  .frame_begin = &MmxReplayBegin,
  .frame_end = &MmxReplayEnd,
  .frame_pending = &X2NativeFramePending,
  .run_frame = &RunOneFrameOfGame,
  .draw_ppu_frame = &X2DrawPpuFrame,
  .save_name_prefix = "save",
  .state_save_extra = &X2StateSaveExtra,
  .state_load_extra = &X2StateLoadExtra,
  .on_state_loaded = &X2OnStateLoaded,
  .snapshot_preflight = &X2StatePreflight,
  .snapshot_allowed = &X2NativeSnapshotAllowed,
  .hardware_reset = &X2HardwareReset,
};

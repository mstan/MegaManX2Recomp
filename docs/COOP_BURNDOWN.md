# X2 X/Zero co-op burndown

Tracking: `beads-8wg.18.4`. Branch: `feat/x2-coop`.
X2 base: `68caca6` (published v0.2.1). X1 reference:
`8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c`.
Engine/UI pins are recorded in `framework_pins.txt`.

## Required outcome

Two-player local and online X/Zero co-op, using X1's implemented behavior as
the acceptance reference. P1 chooses either character; P2 gets the counterpart.
Import original X3 USA Zero art and reference behavior from the owner's ROM.
Use X2's eight native special weapons. Exclude Modern Zero, imported weapon
sets and single-player exchange. Preserve X2 story Zero, parts, events and endings.

Independent controls, HP, weapon selection/energy; shared upgrades, maximum HP,
subtanks and team lives. Collector-only healing/refills, shared full-HP overflow.
Auto-enroll at safe stage entry; 90 gameplay-frame Select withdrawal and safe
Select rejoin preserve inventory. Fallen players wait for stage/team restart;
one life per team wipe. Either player owns their pause menu. No friendly fire
or player collision. Four fixed HUD columns, including empty buster columns.
Keep both players on screen locally. Handle doors, scenes, captures, vehicles
and moving platforms for both seats and sole survivors without reviving the dead.

Netplay uses the shared stack and host-agreed options/assets, two seats,
local ROM paths, cold boot and isolated session saves. Unified by default;
independent cameras explicitly experimental online. Fixed online aspect choices,
adaptive offline. Serialize all simulation ownership/state for current-build
save/load, rewind and actual rollback. Old save-state compatibility is not required.

## Acceptance status (2026-11-01)

| Area | State | Evidence / next acceptance |
| --- | --- | --- |
| X3 Zero extraction and validated asset reader | Tested, Windows component accepted | Real X3 USA and copier-header imports byte-identical to frozen X1 Python extractor; all 152 body/blade/teleport and 66 charge poses, source animation/muzzle/bounds/palettes, 218 badge pixels. Five ROM-backed tests pass. Wrong/missing/truncated ROMs preserve prior cache; source cannot be overwritten; malformed packs rejected; failed publish removes its temporary file. Launcher activation remains separate. |
| Native player/controller adaptation | Investigating | Verified controller `$08:9428`, body entry `$08:9430`, common epilogue `$08:94C3`; main frame `$00:CE73`; native input conversion `$00:E52E`; post-enemy terrain `$08:C314`. Implement and qualify two contexts, preserving one world tick. |
| Zero gameplay fidelity | Unimplemented | Port X3 charge/buster/saber sequence, collision, innate dash and X2-specific combat responses; compare with X3. |
| Second-player rendering/HUD/effects | Unimplemented | Immutable seat graphics and independent resources, correct fades/priorities and four-column HUD. |
| Co-op lifecycle, resources, menus | Unimplemented | Both rosters, collector ownership, shared subtanks/upgrades/lives, safe joins, deaths/team wipes and menu ownership. |
| Campaign interactions/story | Unverified | Content-table-derived routes through intro, eight stages, X-Hunters, fortress, vehicles, upgrades, checkpoints and both story outcomes. |
| Launcher/package/controller settings | Unimplemented | Default-disabled co-op package, X3 path/import validation, both roster assignments and two input seats. Do not advertise unfinished co-op. |
| Save/rewind/rollback | Unverified for co-op | Full-state immediate restore and deterministic replay, including suspended second passes, scenes and menus. Preserve native saves. |
| Netplay/cameras | Unimplemented | Real prediction correction/replay, state operations, session restoration, both cameras; distinguish local pair, two-machine LAN and WAN evidence. |
| Stock/runtime/platform regression | Unverified | Stock X2 matched workload, Cx4, native/wide resizing, frame times; Windows/Linux builds. |
| Owner handoff/delivery | Not ready | Normal-window/audio checklist with persisted observations; one verified current build. No automatic merge or release publication. |

No complete co-op gameplay area has been accepted yet. Asset import is a
completed prerequisite, not a playable co-op result.

## Reproduce the asset check

Configure `tests` with CMake and `SNESRECOMP_ROOT` pointing to the pinned engine,
then build `x2_zero_import`. Run:

```text
python tests/test_zero_import.py --exe build-coop-checks/x2_zero_import.exe --rom <private-X3-USA-ROM> --reference <frozen-X1-tools/extract_zero.py> --scratch build-coop-checks
```

`x2_zero_import build <X3-ROM> <private-cache>` and `check <private-cache>`
exercise the same importer/reader compiled into the title. No derived assets
are tracked. Tests clean their own temporary inputs and output packs.

## Work and storage discipline

Work solo. Reuse existing native state/debug/replay and build paths. Test through
the game debug interface without disturbing focus; unattended runs muted.
Use measured host capacity and bounded build parallelism. Keep prepared/built/
tested/accepted separate; do not replace candidate evaluation with tooling.
An unavailable target changes the next useful work, not the acceptance criteria.

Worktree and retained build/check evidence: `G:/Temp/Codex/mmx2-coop`.
`build-coop-checks` is agent-created disposable scratch, retained for continued
qualification and to be removed at final completion. Original X1/X2 checkouts,
owner ROMs, settings and saves are untouched.

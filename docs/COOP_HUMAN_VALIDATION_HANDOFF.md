# Mega Man X2 co-op: resume through prepared human validation

Prepared at the owner's request on 2026-11-07. This file is both the session
handoff and the complete instructions for the referencing `/goal`. Preparing
this file does not activate a goal. The previous full-burndown goal is paused.

## Objective and stopping condition

Burn down the remaining X2 X/Zero co-op work until the current Windows build
is ready for a prepared human validation session. Finish independent unverified
checks, repair the accumulated implementation gaps, qualify affected behavior,
and prepare a tested, isolated candidate package and concrete owner playtest.
Use the actual X1 co-op fixes as the regression reference and require the
owner's original X3 USA ROM for original Zero assets/reference behavior.

This continuation ends at human-validation readiness, before owner observations
and final release delivery. This stopping condition supersedes the broader
completion/release endpoint in `COOP_REMAINING_GOAL.md` for this new goal only.
It does not waive any acceptance criterion or make the full burndown complete.
Do not close the owning issue or mark the older full-burndown objective complete
while required owner/release gates remain. Later, after all outstanding issues
and required observations are resolved and validated, the owner's automatic
release requirement still applies through the established destination/channel.

## Expedited prepared-validation gate

Retain the full feature scope, including experimental independent cameras.
Use representative functional validation and prepared human observation for
this handoff. This gate supersedes stricter exhaustive automated requirements
elsewhere in this file for human-validation readiness; full release acceptance
and the item ledger remain separate.

- Require meaningful gameplay/control checks in both rosters, private input/HP/
  weapon-resource isolation, shared-world/life behavior and representative
  current-build save/load/rollback checks. Fix demonstrated gameplay, state,
  input and resource defects rather than assigning them to visual review.
- Reuse accepted evidence. Exact pixel/frame parity, every native suspension
  cut and extra edge-case combinations are diagnostic rather than automatic
  blockers unless they demonstrate an actual functional or determinism defect.
- Failed approach fixtures and artificial reference expectations are not game
  failures. Prefer a reproducible current-build human scenario over further
  tooling or repeated attempts to force an original-game setup.
- Prepare visual, complex-interaction and rare-edge checks as a few runnable
  human bundles with per-item expected results, persisted Pass/Fail/deferred
  notes and explicit caveats. Keep their ledger items open until observed;
  do not convert prepared or deferred work into passed acceptance.
- Keep independent cameras available for their human checks. Preserve the
  default unified-screen offline/online behavior and all original import,
  native-save, normal-window/audio and release requirements.

Read these existing records rather than rebuilding the inventory:

- [COOP_CHECKLIST.md](COOP_CHECKLIST.md): authoritative item IDs, acceptance
  contracts, current counts and bounded evidence.
- [COOP_BURNDOWN.md](COOP_BURNDOWN.md): exact original/native setups, source and
  binary identities, bypasses, failures and accepted measurements through E152.
- [COOP_X1_GOTCHAS.md](COOP_X1_GOTCHAS.md): X1 regression crosswalk.
- [COOP_REMAINING_GOAL.md](COOP_REMAINING_GOAL.md): retained full requirements
  and historical checkpoints. Its old starting head, old counts, solo-only
  delegation paragraph and full-release endpoint are superseded here; use the
  current item ledger and the explicit authorization below.

## Current follow-up checkpoint (E196)

Use targeted co-op smoke sessions to find obvious bugs before an actual local
or online two-player handoff. Actual netplay validation is deferred for this
round; retain the feature and independent-camera scope, without claiming a
peer-play result. The passed combined-combat observation is preserved.

The moving west-background strip and living-survivor white fade are repaired
and qualified. Production79c01377bb69d2f9bf499bcd048c13b856e11fb9, engine4237;
GUI SHA256d1ac163dd8191f453adf04eff5461aa7dc808bff90cece72c046b2d4698bd173.
The verified21-entry private QA archive SHA256 is
8d2af9d426923bd1ae8cbdae8d1603dedaead328e0e5baf758db4bd669621acd.
Native regression testa6597b0 additionally repairs its obsolete serialized-view
observer; production format remains X2RS23/X2CC11, with unchanged state sizes.

The current guide offers two local smoke sessions: move/fight with both heroes
while the camera scrolls, and play the boss encounter through one-survivor and
full-team retry behavior. Both current-GUI masters actually save/load with two
healthy idle unprotected heroes; all four real boss cannons remain intact.
Only explicit Start/Restart changes the owned game. No live owner game is
restarted during preparation; normal window/audio and saved settings remain.

Both-roster matched movement images preserve the native center/unaffected
margins and all WRAM; only the22-pixel parallax strip changes. Actual GUI
one-survivor progression keeps normal colors/control/countdown; twelve native
contact-death cases retain the palette guard, native full-team fade/bursts,
one-life retry and current rollback. See E196 in COOP_BURNDOWN.md. LIF-011 was
reopened for the concrete failure and requalifies; current247PASS/7I/30U=37open.
General session labels do not close unvisited mechanics or final release gates.

## Earlier follow-up checkpoint (E195)

Current ledger is247PASS/7I/30U=37open. The completed current-GUI physical
disconnect/reconnect/released-input checks in both roster roles complete
REL-006 with the retained mapper coverage. Other contracts remain separate.

The private guide now offers four broad co-op sessions: ordinary stage play,
combined combat with unlocked abilities, a full boss encounter with death/retry,
and real-peer online play with shared/experimental independent cameras. Each
session gathers one overall result plus individual problem notes. Keep basic
controller microchecks in the preserved history rather than the main flow.
Use session observations for the behavior actually played; a broad Pass does
not establish every referenced mechanism or hidden-state acceptance clause.

The existing E193 binary/package are reused. Two additional actual current-GUI
sources round-trip with both heroes living/HP16, idle input and no scripted
protection: unlocked combat with reversed hero assignment, and the original
Serges encounter with all four32HP cannons intact. The boss session is the full
encounter, not the rejected pre-earned-ledge diagnostic. Ordinary stage play
reuses an already-verified current source. Online opens the real lobby without
local debug commands and requires a compatible second PC/player.

Normal window/audio and existing owner saves/settings/observations remain.
Only explicit Start/Restart changes the owned game; updating the selector does
not restart an active playtest. See E195 in COOP_BURNDOWN.md.

## Earlier follow-up checkpoint (E194)

The current private guide uses short questions for remaining acceptance work.
Two physical disconnect/reconnect questions are prepared in the current GUI,
one with each controller hero. Both starting points actually load, save and
round-trip, retain both grounded living players at HP16 with idle input, and
verify isolated ordinary P2 movement. Physical hotplug/released-input behavior
is the remaining observation; no verdict is supplied by source preparation.
Earlier questions, scoped verdicts and history are preserved privately.

The unchanged38 open items comprise25 local gameplay/presentation,4 network/
independent-view and9 launcher/controller/release contracts. Group related
visible observations into small prepared questions. Keep transient native-state
and timing checks, known code gaps and final packaging qualification with the
agent; short human observations do not establish their unexercised clauses.
Only advertise scenes that have an actual ready-to-act current-GUI source.
Do not restart or command a live owner game while updating the selector.

The current binary/package identities remain those of E193 below. Preparation
does not change the246PASS/7I/31U ledger or make the final release complete.

## Earlier follow-up checkpoint (E193)

Current ledger remains246PASS/7I/31U=38open. Source9818b17/engine4237 fixes a
finite-stage left gutter during native death/retry arrival: background streams
are already validated in submode2, before normal control in submode4. The
existing edge extension now covers that visible arrival interval. Eight matched
GUI captures preserve the native image, right gutter and complete WRAM/VRAM;
both players respawn at HP16 and current save/load passes. See E193 in
COOP_BURNDOWN.md for the bounded native route and exact comparison.

Current GUI SHA256 is b3f70266c8b5a399699d54f5273d9f323c00821bd93f325753937d66546c73e5.
The verified private QA archive SHA256 is
19a1dcb92d2b6c69869933d808c79645f91e2d612924a8707aa8f69cc6322ade.
The guide now has one optional ready-to-watch respawn setup, with no manual
death or positioning required. Earlier local guide questions, original results
and prior candidate states are retained privately. No live owner game was
restarted or commanded for the update. Other release/peer/scene clauses stay open.

## Earlier follow-up checkpoint (E192)

The current ledger is246PASS/7I/31U=38open. Actual physical seat isolation and
the normal-window/audio observation workflow qualify REL-005/007; combined
sourceac059f7/engine4237 additionally qualifies corrected Zero weapon origins
and real low-roof stop/restart/escape in VIS-004/ZER-011. Wall-stopped variants,
weapon damage/latches, other scene paths, missing content, real-peer and final
release clauses stay separately open.

The updated frozen GUI is52a345a8acfd3fe98dfce6f68d258d133356fbc8cf0052309868e0e9c23d5ac6.
Native60/source8260f9f verifies both Zero roof seats/current save/rollback;
actual GUI44 origin/control casts and active saves verify muzzle binding.
Five matched margin frames retain the complete native image and WRAM/VRAM,
changing only the intended gutters. Details are in E192 of COOP_BURNDOWN.md.

The private guide advances to three targeted retests, preserving the completed
eight-question records. It supplies an actual naturally stopped roof source,
a current unlocked weapon source and an already-admitted story room. Each
Start selects the source/roster automatically; no precision setup is asked of
the owner. New step histories include the exact candidate identity. No prior
failure is overwritten by an agent or a broader Pass label. Read the private
observation histories before deciding follow-up. Earlier interface/build/count
checkpoints below are historical.

## Current human interface: guided quick playtest (E190)

`Validation.ps1` now opens eight sequential local questions. Each presents
short actions and one observable expected result, with Looks right, Problem
or Skip and an optional note. Start test automatically chooses the matching
scene/roster, restores a source when needed and resumes play. Chain checks
select Strike Chain through six ordinary P2 shoulder-button cycles; no attack,
hit, damage, latch or success result is supplied. Opening/closing the guide
does not launch, reset or close a game; only its explicit Start/restart action
changes the owned game. Normal window/audio and the frozen candidate remain.

The detailed41-item backing data and prior per-ID observations are preserved.
New private step observations retain exact scene, roster, referenced criteria,
limited scope and verdict history. A question's Looks right never automatically
passes an entire acceptance contract. Follow-up must read both old observations
and new step histories, retaining failures and caveats. Other mechanisms and
real-peer/independent-camera work stay open for separately prepared sessions;
the short local sequence is not complete campaign coverage. Counts remain
243PASS/7I/34U=41open. Do not copy private owner notes into this repository.

Use the new guide's Start test button; the old bundle/roster navigation below
is historical E189 interface detail rather than the current owner workflow.

## Current prepared-validation checkpoint (2026-11-08, E189)

The original81-open starting state below is historical. The current ledger is
**243 PASS /7 I /34 U =41 open**;39 closures were followed by E188's real
Crystal caller-refusal closure, for40 net closures since this handoff.

The private station is `G:/Temp/Codex/mmx2-coop-human-validation`. Its selector
has five bundles and per-ID/roster/scene observations. The frozen Windows GUI
candidate is title a8814ebd3363757864dcde4ad3ee5ffb7b834cbf, engine4237fa3790816d498d1759a7dc73c016c3b155de,
EXE SHA25604c133e77dd0eeef45b128990d95dd44e71ff4c578515a513ad44e56857044c0.
The package dependency closure and portable private QA archive are verified;
ROMs, cached ROM paths, owner selections, native saves and loading mods are
excluded. This TRACE-enabled local-preparation candidate is not a release.

Both grounded rosters actually load in that GUI, retain HP16/16 and save current
GUI masters. Twenty real native Right inputs per seat move only that seat:
P1 X128->152 while P2 remains135; P2 X135->159 while P1 remains152, in both
rosters. The running host identifies the connected DualSense and assigns P2;
physical presses/reconnect are the first human observations, not an automated
physical-controller pass. At the final normal-window startup SDL reports no
joystick, so wake/connect the DualSense before resuming. Its P2 route is
reserved; do not represent a disconnected device as a completed physical test.

Native59's six source exports finish child0/two completion markers each. All12
roster states then actually load, save and round-trip in the frozen GUI: admitted
lower roof, released Serges machine, unlocked weapons, stage4 force-route entry,
intro checkpoint1 route and stage7 checkpoint1 Chaser route. These are prepared
sources, not mechanism passes. The machine still has four real full-HP cannons;
the owner must defeat them to earn the later ledge. Route sources do not claim
that the claw, rising boundary or Chaser interaction has already been reached.

Wind, stun/shock, currents/conveyors, dual captures and unvisited map-wrap
sources remain explicitly setup-deferred where absent. NAT-014 is limited to
its actual supplied mechanism; a rising boundary is not wind. Two additional actual GUI pre-door states also round-trip in both rosters:
stage5/variant4/checkpoint0, both living at3408/3440,Y447, no Hunter collection
flags, intro actor or parked seat. Native loader/pre-door positioning and real
P2 Select rejoin prepare the source; no encounter outcome is supplied.

Online cards
retain experimental independent cameras and use the real lobby, with actual
compatible LAN/WAN peers still human prerequisites. Delivery-only criteria stay
open. Keep individual caveats; neither a prepared card nor one bundle Pass
closes these41 items. Review private observations before any follow-up work.

To reopen the selector without automatically launching another game:
`powershell.exe -NoProfile -STA -File G:/Temp/Codex/mmx2-coop-human-validation/Validation.ps1 -NoAutoOpen`.
Start with bundle5 / Local input, then use scene/roster selection and Open/restart.
The backend preserves masters by copying consumed resume inputs. Keep normal
window/audio for the human handoff; no further background launches once the
owner begins playing. Private run copies, profiles and retained master/evidence
storage are listed in the station; clean disposable data after useful results
and recordings are retained.

## Safe stopping point and exact starting state

- Worktree: `G:/Temp/Codex/mmx2-coop`; branch: `feat/x2-coop`.
- Last engineering/evidence checkpoint: `aab45e1`, E152. The handoff is a later
  documentation-only commit; inspect `git log -3` and `git status` on arrival.
  Preserve any later owner/agent changes; do not reset to the checkpoint.
- At preparation, no task build/test was running; the focus helper had finished.
  The prior goal `finish unverified checks and known gaps` was explicitly paused.
  No production changes or new qualification run were started for this handoff.
- Active ledger: **284 criteria = 203 PASS + 41 I + 40 U = 81 open**.
  The 64 historical OUT records are scope removals, not passes. Some I items
  share a repair; neither the 81 nor the 41 is a count of distinct bugs or hours.
- The deferred production repair sweep has **not started**. Production code,
  formats and pins remain at `9929f22`, **X2RS19 / X2CC10**. Later commits are
  native qualification/test/documentation work, not a completed co-op fix pass.
- Complete areas: X3 import/activation 12/12; resources/progression/personal
  menus 16/16; bosses 16/16; story/Hunters/final branches/endings 14/14.
  Reuse these checks unless an implementation change affects them.
- Central issue: **`beads-8wg.18.4`**, in progress, MatthewStanley. Keep this
  existing issue/hierarchy; do not create a local Beads database or duplicate task.

### Remaining acceptance IDs at this checkpoint

Read each row's full contract and partial subcases before assigning work.
An I includes any still-unqualified subcases of that contract.

| Area | Known implementation gaps (I) | Partial/unverified (U) |
| --- | --- | --- |
| NAT | none | 013, 014 |
| LIF | 008 | 002 |
| VIS | 009, 010, 011, 014, 017 | 016, 018 |
| ZER | 012, 016, 017, 028 | 011, 025, 026 |
| WPN | 003, 006, 007, 009, 010, 012, 015, 018, 021, 024, 027, 032 | 019, 022, 033 |
| DMG | 011, 015 | 012, 013, 014, 016 |
| OBJ | 004 | 003, 006, 008, 010, 011, 017, 020 |
| CAM | 010, 013, 014, 015, 016 | 006, 008, 011, 012 |
| SCN | 016 | 007 |
| NET | 008, 021, 022, 025, 026, 027, 028, 029, 030 | 009, 018, 020 |
| REL | 012 | 004, 005, 006, 007, 009, 010, 013, 014, 015, 016 |

These group into 11 native/lifecycle/Zero, 22 weapon/rendering, 14 damage/
mechanism/vehicle, 11 camera/script, 12 network/state/rewind, and 11 controls/
owner/package criteria. Keep counts honest as the ledger changes.

## Explicit authorization for parallel subagents

The owner authorizes **up to five subagents working in parallel for this
continuation**, in addition to the coordinating agent, when useful. This
supersedes the older solo/default and focus-audit-only limits for this task.
It is a maximum, not a requirement to keep five agents busy. Respect actual
runtime/quota limits: the preparing session exposes four total agent slots,
so if that limit persists the coordinator can run at most three helpers.
Do not claim five helpers are active when the runtime cannot support them.

The coordinator owns scope/counts, the central issue, integration, source/pin
identity, combined validation, and the final human handoff. Assign bounded
acceptance IDs and exact file ownership. Prefer disjoint changes; when work
touches the same runtime/test files, use isolated worktrees/branches and let
the coordinator integrate serially. Never let workers edit the shared checkout
concurrently or rebuild/overwrite an executable being tested. Do not duplicate
a worker's investigation. Shared QA fixtures, final integration and qualification
have one owner at a time; parallel investigation does not waive serial gates.

Useful lanes, adjusted to available slots and actual dependencies:

1. Native mechanisms, forces, custom platforms/vehicles and damage U checks.
2. Remaining Zero movement/weapon U checks, with genuine original positives.
3. Rendering/camera/script U checks and bounded, isolated repair preparation.
4. Online independent-view/state/rewind repair preparation and later qualification.
5. Other coherent deferred weapon/Zero/ownership fixes, or a brief independent
   focus review at a meaningful decision boundary.

Do not create a fifth lane merely to fill capacity or assign all lanes shared
files without isolation. Reassign helpers as decisions close. Workers may
prepare isolated repairs while independent U evaluation proceeds, but preserve
the owner's order: evaluate independent checks first, record additional I,
then integrate and qualify the repair sweep and dependent gates. Human-only or
repair-dependent U does not require waiting for the owner before that sweep.
Use event-driven completion/error messages; do not restart healthy helpers
because a wait timed out. Brief focus reviews must yield a concrete next action,
not another audit framework.

## Required scope and acceptance discipline

Support both P1 X/P2 Zero and P1 Zero/P2 X. Require verified original X3 USA
import, original Zero combat/geometry/art/effects/audio and X2's eight native
special weapons. Preserve original single-player behavior, shared progression,
story Zero, X-Hunter parts, both final Zero branches, Sigma fights and endings.

Maintain independent input, HP, selected weapons/energy and personal menus;
shared upgrades, maximum HP, subtanks and team lives; collector healing with
shared full-HP overflow. Keep safe enrollment/Select withdrawal/rejoin,
fallen-seat native restart and one-life team wipes, fixed four-column HUD,
no friendly fire/player collision, and correct either-seat/sole/fallen/script/
vehicle/platform/capture ownership. Do not revive dead seats through scripts.

Offline is unified shared screen. Online is unified by default, with explicitly
experimental host-agreed independent cameras. The latter is required work:
finish independent simulation, activation/culling, targeting, native pans,
visit history, resource bounds, rendering, state and pre-frame-zero agreement.
Preserve common validated profiles, compatibility identities and portable
fallbacks. Current-build save/load, rewind and rollback must work; old snapshot
compatibility/migration is never required. Native saves/settings must survive.

Approved exclusions remain Modern/Saber extensions, imported weapon sets,
single-player exchange, paid Select revival/Learner behavior, optional offline
split screen and X1 custom endless Boss Rush. Do not add later X1 electives.

Use **Windows only** for this qualification. Do not add duplicate Linux passes.
Qualify representative distinct co-op mechanisms, not every collectible,
SubTank location, stage route, enemy, boss pattern/weakness or music track.
Expand for a distinct affected path or observed regression. An X1 pass/source
similarity, loaded stage, screenshot, hook/counter or successful build is not
an X2 gameplay pass. A rejected original/setup prerequisite stays U, not I.
U-to-I is a finding, not completion. Keep prepared/built/tested/accepted distinct.

Use actual native controls/allocation/contact/terrain/scripts/awards. Cheats,
teleports and descriptor seeds may prepare approach; record bypasses. Never
supply the collision, phase, damage, award, death or success result being
tested. Original/reference positives must precede co-op comparisons. Preserve
private reserves/lives and appropriate rollback/save-load checks in affected
cases. Retain measured subcases without claiming their entire parent row.

Reuse existing checks and accepted evidence. Add only the smallest adaptation
needed for a concrete unresolved decision; if tool design takes over ten
minutes, simplify and return to a built evaluation. Do not expand fixture
inventories, dashboards, receipt pipelines or benchmark matrices. After two
failed experiments, reconsider the approach rather than adding variants.
No new approval checkpoints are needed for authorized reversible work.

## Next concrete independent candidate: OBJ-006 custom lift

This is **source-only investigation, not an implemented probe, test result or
demonstrated defect**. No lift source edit/build/run occurred before stopping.
Use it only if it supplies the smallest productive original-positive decision;
the new coordinator may choose a more decision-ready independent U instead.

- Small item dispatcher `00:CFA1/CFF1`, table `00:F59A`, uses slots
  `1518..1818`, stride `0x30`. Item `0x12` dispatches `02:DF75`, a custom
  descending lift/pillar; item `0x17` dispatches `02:E0E5`, a separate moving
  platform not evaluated here. These are not large class51/54 actors.
- Item12 init reads native graphics caches `7F8258/7F8358`, adds Y `0x58`,
  selects box `06:E6BA` (Y offset -6, half-height90, top=actorY-96), sets
  native phase/timer and velocity. Live code sets `2C=80`, calls `08:CC7F`,
  tests the native body through `08:D865`, and enters phase2 from real boarding.
  After delay10 it sets VY `FF00`, derives travel count from actorY, enters
  phase4 and moves through `00:D9AF`; `DFEF` calls native carry `08:CD2E`.
  Do not seed boarding/phase/ground/carry results.
- Source lead: production `solid_slot()` recognizes large `0D18..10D8`,
  whereas item12 is in the small pool and is not the special `01:D822` claw
  route. This warrants a real original-positive comparison, not a bug claim.
- A bounded starting setup could seed an unused item12 descriptor at160,892;
  native init would make actorY980/top884, rider foot placement bodyY871.
  This reuses E147's known region160,871, with the non-rider at real ground
  64,943. These coordinates remain **unvalidated for this lift**. Check original
  graphics/collision/proximity prerequisites first; do not force phase flags
  or start a broad coordinate hunt if they fail.
- Compare quiet/non-rider and original X/imported-Zero rider controls, then
  P1-only/P2-only/both/neither in both rosters. Observe actual boarding and
  initial carry before the floor below can interfere; initial positions and
  protection prepare approach only. Preserve HP5/9, private reserves/lives2.
- Existing routed `00:CFB0` can observe a completed item update; existing
  `08:CC7F/CCE7` can observe genuine support. Avoid frame-end mid-item false
  conclusions. No new production routing is justified just for counters.
  `coop_charged_native_frame` resets `coop_item_probe_slot`; inspect existing
  test interactions before choosing a tiny optional probe. Do not build a
  generic instrumentation framework.

## Reproductions and exhausted work to preserve

Read the cited E records for exact setup, limits and commands. Stop unchanged
reruns of these setups; rerun affected gates when an actual repair changes them.

- **E152 / DMG-011:** underside component passes; lateral pinch is a proven P2
  defect in both rosters. Native active class39 side flags reach mask03;
  original X/Zero and P1 die immediately, P2 stays HP5/ALIVE for8 actual pinch
  updates. Caller `2A:C8C3..D4` checks the projected absolute world body.
  Related `05:93B5` is source-only, not another proven defect/non-applicability.
  Ordinary class2C deliberately sets no-crush80; never clear it for a test.
- Qualified underside: source `1866817`,
  `build-coop-title/mmx_crush_underside_1866817.exe`, SHA256
  `c20f3a157802ab17ed539631a913b18033dc2345f46220dbcbe2945debbb1f77`.
  `crush-underside-{build,server}-result.json` exit0, full fresh/reset/plugin/
  resume tails,24 native body decisions and8 exercised canonical rollbacks.
- Failing active pinch: source `fcc245a`,
  `build-coop-title/mmx_crush_pinch_active_fcc245a.exe`, SHA256
  `a06285517cadf420b78b58674312fb31e17efd57c3ced93574c8e81dae933b5f`.
  `crush-pinch-active-build-result.json`0 / server result1 at final both-roster
  gate. Eight exercised rollbacks pass; no full lateral tail/resource pass.
  Native threshold activation and return/re-ground are already demonstrated.
  Stop new crush placements/fatal-writer inventories.
- **E150 / OBJ-004:** native Wheel floor clear89, original/P1 first down93
  and landing106; P2 first Y difference94/landing102 in both rosters.
  Reproduce from source `bec847e`, `mmx_floor_drop_bec847e.exe`, SHA256
  `78fdc28371d6500567061afa009e25e671c9a595c3991fe2cc41a33724a0fafe`,
  `floor-drop-{build,server}` jobs/results/logs. All three input lanes show
  P2 divergence; cause unassigned. Eleven rollbacks/resources pass but final
  strict gate fails. Stop repeated drops/support counters until repair.
- **E147/E149/E151/E143:** preserve native type2C first-down carry subset,
  actual Wheel block destruction WPN-016 PASS, spike and head-only damage
  components. No repeated location/height/checkpoint sweeps.
- **E148:**1384,943 is invalid for standing/slide/low-roof comparisons; native
  X and dash also hit solid34. E137 proves solid-obstruction join refusal,
  not usable roof traversal. LIF-002/ZER-011/025/026 remain U. Stop that point.
- **E146:** moving-support join refusal plus real safe-ground arrival controls
  are accepted subsets; do not repeat them. Hazard/transient/usable-roof cases
  remain separate. **E144:** VIS-018 boss-edge/west-gutter setup inconclusive;
  stop its view/control harness. Hidden-Y/independent-view acceptance remains.
- **E142:** native256-width P2 final-Zero entry fails both rosters; original/P1
  and448-width controls complete (CAM-010 I). Do not call this a proven
  permanent softlock or allocator cause; stop entry matrices until repair.
- **E145/E72:** Crystal P2 time hold persists1200/1199 versus original/P1
  expiry181/179; WPN-006/007 share this repair. Stop unchanged expiry runs.
- **E130:** DMG-015 actual victim struggle is ignored (160 vs original/fixed18)
  after valid world projection. Captor chooses its target at construction;
  do not change it after allocation. DMG-016 two-captor case stays U.
- **E135:** Zero-owned door can start saber despite script lock (ZER-028 I).
  Stage-clear, capture and capsule Fire-lock subsets elsewhere are accepted.
- **E104:** actual saber SFX is missing despite positive SPC controls;
  ZER-012 stays I. Stop more audio matrices. ZER-016/017 retain7C/7D requirements.
- **E100/E113/E114/E116/E121/E126:** retain native partner-deflection loss,
  charged weapon artwork/effect failures and Giga P2 streak loss; mechanics
  already qualified do not need re-inventories. Charged family items may share
  renderer/charge roots. Read each row; do not blanket-pass related families.
- **E90/E117/E125/E127:** Crystal friendly-rider, Chain latch, Slicer terrain
  and flight/Chaser fatal setups lack specific original positives. Do not
  repeat their rejected placements/default-ground/hook/clock variants.
  Find a genuinely different justified path or carry the unresolved contract
  into a targeted later qualification; do not relabel it non-applicable.
- **E87/E141:** wind-force original prerequisite and weather activation were
  not reached. Stop blind waits and forced activation/success flags.
- **E103 / NAT-013/NET-009:** five genuine terrain/owned-object continuation
  identities per roster pass state/rollback subsets; controller/contact/draw/
  solid/item remain unobserved. Stop general sampling/encounter/longer waits;
  require a concrete real interruptor or justified same-handler disposition.
- **E114 / VIS-016:** class59 priority event not activated; class3E's captured-
  body/script write does not establish a global priority broadcast.
- **E99 / NET-018:** real two-Windows-machine LAN720 ticks and110ms guest delay
  pass. WAN/longer transport loss remains unqualified, not implied by LAN.
- **E97/E132 / REL-012:** claw native progress57/54/57 vs quiet600/600/600;
  capsule cadence654 vs original765 with identical commands/grant/endpoint.
  These are native cadence findings, not attributed host throughput defects.
  Resolve and measure in the repair phase; avoid general benchmark tooling.
- Story/capsule/Hunter awards/password/ordinary doors/intro completion and
  accepted final-Zero rollback are already qualified; stop their old matrices.

## Existing build, runtime and source setup

Use the pinned supported generation/build flow; generated ignored `src/gen`
and ROM-derived private assets must not be committed or distributed.

- Python: `C:/Users/Matthew/.pyenv/pyenv-win/versions/3.12.5/python.exe`.
- Native CMake: `C:/msys64/mingw64/bin/cmake.exe`; Git:
  `C:/Program Files/Git/cmd/git.exe`. Invoke absolute executables to avoid shims.
- `build-coop-checks/state-job.json` builds `mmx_state_tests` in
  `build-coop-title`, currently parallel1. Inspect the actual JSON/cache first.
  Native state QA uses TRACE OFF / REVERSE OFF; desktop TCP QA needs TRACE ON.
  Do not reconfigure/rebuild while another owned run uses that build tree.
- Reuse `tests/mmx_state_runtime.c`, its existing component includes,
  `tools/apply_coop_hooks.py`, game debug/TCP and existing story/network tools.
  Freeze a uniquely named executable only after its source identity and
  successful build are known; hash it and retain exact input settings.
- Engine: `G:/Temp/Codex/mmx23-diagnostics-20261029/x2/snesrecomp`, commit
  `05786e50bca11dff1f09f76c0e7ac9d48072c440`; UI pin
  `0546fbcb0126bb14bf88d2128b4fe8a4229570a3`.
- Net: `G:/Temp/Codex/mmx2-coop-net/recomp-net`,
  `01b83e11bd8e0a7ccd627c477be3b33241ca170b`; rbengine pin
  `2a03e73693acee0fb78076ea058642c931bef12e`. Draft net PR48 remains unmerged
  at this checkpoint. Do not routinely update/fetch/merge dependencies.
- Frozen X1 reference: `G:/CodexWork/snes-local-coop-20261101/mmx`,
  `7592a2005ff833b196807c3f7671e2467cabf5bd`, read-only. Original F: checkouts
  may contain owner changes; preserve them and use committed references.
- X2 read-only ROM: `F:/Projects/snesrecomp/MegamanX2Recomp/mmx2.sfc`, SHA256
  `f3246755f608a1e1dc9c848b61da3b824c7853b29b3be40df6fc7f2793a887ed`.
- X3 read-only ROM: `F:/Projects/snesrecomp/MegamanX3SNESRecomp/mmx3.sfc`, SHA256
  `65b03268afac296330e8ff8d60dd0825879e13ed658b37713c034a3bd074f1d7`.

SERVER (`server` SSH alias, strict host-key checks) has the retained owned
Windows QA support folder `G:/Temp/Codex/mmx2-coop-qa-server` (~8.9MB support
plus retained EXEs), `owner.json`, `support-manifest.json`, SDL3/libiconv DLLs,
private ROM fixtures/catalog, `temp` and `run-state.py`. SERVER Python is
`C:/Python311/python.exe`. The wrapper runs fresh and `--resume` in one private
temporary directory (600s each) and cleans profiles. Reuse this; do not create
more general runtime bundles. Latest job templates are
`crush-underside-server-job.json` and `crush-pinch-active-server-job.json` under
`build-coop-checks`; their SHA guards, exact env and completion conditions matter.

Use `C:/Users/Matthew/.local/bin/benchmark_hosts.py` with installed Python:
`run --host local|server --os windows --owner beads-8wg.18.4 --job-file <JSON>`
and the existing appropriate class/cost arguments. Existing bounded jobs use
cpu1/gpu0/memory1.5GB, disk0.05GB build or0.1GB native QA. Probe actual CPU/RAM/
GPU/storage headroom before substantial work. Declarations and other leases
are advisory, not independent refusal conditions. Keep matched comparisons
on one host/configuration; do not kill unrelated work or force stale locks.
Continue independent useful preparation while capacity is truly unavailable.
Honor serial qualification and inspect child `exit_code` plus completion
markers, not wrapper success or file existence. Healthy yielded jobs must be
resumed, not relaunched. Keep progress commentary at least every60 seconds.

Unattended game launches use dummy/zero output audio, preserving audio
emulation when needed. Prefer native TCP/debug screenshots/input/state; do not
activate/move desktop windows for automated inspection. Native PowerShell
redirection logs may be UTF16LE; inspect BOM before reading in Python. Use
UTF8 without BOM for Python/job files. Avoid PowerShell NativeCommandError
misclassification when a healthy child emits stderr.

For native decoding, reuse the engine's `recompiler/snes65816.py`.
Track REP/SEP widths and stop at unconditional returns/jumps/tables. Native
box/path data commonly uses DB06, while code/jump-table banks differ. Do not
decode data as code. Actor/item dispatch trampolines use JSL+RTS, not JML.

## Repair, integration and human-readiness gates

1. Evaluate each independently actionable U against its actual contract;
   record qualified subcases, confirmed I and genuine applicability decisions.
   Keep human-only/dependent gates explicit. Do not loop on the exhausted
   fixtures above or postpone all useful fixes indefinitely because a dependent
   U cannot run before its repair. Retain the complete active scope.
2. Integrate coherent repairs from the isolated work, including independent
   cameras/world ownership, weapon/charge/art/armor effects, native victim/
   script/lifecycle ownership, Zero mappings/audio, floor-drop/lateral-pinch,
   rewind/render state and native cadence. Group shared roots without silently
   granting passes to every related item. No opt-in correctness fixes.
3. Build and run affected original/co-op controls, applicable seats/rosters,
   lifecycle and state/rollback/rewind cases on Windows. Run appropriate
   existing combined gates after integration. Reuse unaffected accepted paths;
   do not invent a second OS or exhaustive gameplay matrix. Measure native
   progress and actual runtime costs for REL-012 using matched workloads.
4. Prepare an isolated portable candidate package in staging, with approved
   catalog/options, verified imports/runtime dependencies, no developer PATH
   reliance, source ROMs/private caches/saves/credentials/workspace baggage.
   Verify restart/roster/offline-online/settings/native-save transitions and
   fresh packaged widescreen defaults (prefer adaptive Fit to screen), keeping
   saved aspect/mod choices. Final delivery-dependent REL clauses stay open
   until actual delivery; staged verification alone is not a delivered pass.
5. Bundle remaining human checks into a few meaningful reproducible setups,
   with an on-screen test selector/checklist, concise steps/expected results,
   easy switch/restart, and locally persisted Pass/Fail/deferred notes. Prepare
   current-build states and disposable saves/profiles, not owner progress.
   Include controller ownership/reconnect, visual/audio/art/movement checks,
   independent-view behavior and installed offline/online transitions as
   required by their rows. Read notes back before disposing any case.
6. Target the owner's actual requested controller; give the other player
   keyboard as appropriate. Discover/reuse the requested device from existing
   config/context. Verify actual running-build input isolation when hardware
   is available; config device IDs alone are insufficient. Ask only for a
   genuinely unavailable device/assignment or remote peer. Prepare everything
   independent first and identify the exact remaining prerequisites/IDs.
   Use an existing compatible second Windows machine for automated LAN gates;
   retain WAN as WAN until a real WAN peer/path is exercised.
7. Leave the first owner test paused in a **normal window with normal audio**,
   useful concise diagnostics and the prepared selector/notes path. Remove
   unattended dummy audio/zero volume for this handoff. Do not interrupt a live
   owner playtest or relaunch a cleared check. If sharing a video for review,
   select the clip in Windows Explorer as the owner requires.

The new goal may finish when the staged candidate passes the representative
functional automated gates above, demonstrated gameplay/state/input/resource
defects are repaired, and prepared human validation can start immediately
(or requires only a clearly named missing human device/peer). Visual judgments,
complex interactions and rare edge cases may remain for those prepared human
checks. Every remaining open ledger item must identify its exact observation,
external prerequisite or later release-promotion clause and runnable setup.
Keep known failures and diagnostic caveats explicit; a blanket bundle Pass is
not acceptance of its individual failed or deferred cases.

At this stopping point report source/dependency/binary identities, actual
fixes and measured outcomes, updated PASS/I/U counts, exact residual human/
release gates, candidate/checklist/notes locations and retained temporary data.
Do not publish/deliver a release before human-dependent acceptance. If the
owner then continues through all acceptance, deliver the next release without
requiring a separate release request, preserving normal explicit merge gates.

## Tracking, privacy, cleanup and session persistence

Read applicable AGENTS instructions and owner memories. Keep private intake,
messages, attribution and source attachments out of repository/public records;
record only independently verified software behavior/test results here.
Use the private central tracker for private context when relevant.

For central CLI operations set process-local `BEADS_DOLT_SERVER_PORT=30835`;
use `C:/Program Files/nodejs/bd.ps1 -C F:/Software/beads/issues`.
Search/reuse/claim `beads-8wg.18.4`; update meaningful decisions and integration
identities there and in the existing ledger, not routine receipt volume.
Sync durable changes with
`C:/Users/Matthew/.local/bin/Sync-CentralBeads.ps1 -Action push`.
Let healthy sync finish through its own deadlines; an initial yield is not a
failure. Pull before work on a new machine. Never terminate the shared server.

Preserve owner ROMs/native saves/settings, dirty worktrees, unrelated jobs and
delivery files. Search only the specific known repository/narrow paths with
bounded `rg`; no drive-wide or multiple-root crawls. Track created temporary
data/builds/recordings on all hosts. Retain the owned QA folder, failing repros
and evidence while needed for this continuation. Remove obsolete agent-owned
data only after exact ownership/hash/containment/reparse/running-process checks;
use native PowerShell `Remove-Item -LiteralPath` without `-Force`, never cmd
fallbacks. Keep only one verified current archive/game in delivery directories,
replacing an older archive only after verification; keep staging/history out.

If interrupted, preserve committed coherent changes, exact jobs/results,
ready-to-test items and residual dependencies. Stop safely on the owner's
request. Preparing this handoff did not resume the paused previous goal.

Final prepared handoff: selector and first package-controls/x-first test opened
in a normal1280x720 window with normal audio. Current frame2276 remained stable
across two read-only observations. All24 scene/roster choices are wired; local
master states remain intact. Physical wake/input, missing content, actual peers
and later delivery remain explicitly individual prerequisites/observations.

# X2 X/Zero co-op burndown

Tracking: `beads-8wg.18.4`. Branch: `feat/x2-coop`.

Itemized co-op acceptance: [COOP_CHECKLIST.md](COOP_CHECKLIST.md): **284 active
items,224 passes,60 open** (24 acceptance items awaiting known repairs and36
partial/unverified). Several I items share the same repair. The historical348-row inventory retains64 OUT records removed
by owner scope correction2026-11-05; those removals are not gameplay passes.
The [X1 gotcha crosswalk](COOP_X1_GOTCHAS.md) remains the co-op regression
reference. Counts represent acceptance contracts, not equal-sized work units.

Owner scope: test behavior affected by co-op using representative native
gameplay for distinct ownership/contact/rendering/script paths. No exhaustive
collectible-location, route, boss-pattern/weakness or music-track audit. Reuse
evidence for common handlers and expand only for distinct co-op paths or
observed regressions. RES-009 already passes shared SubTank grant/fill, both
personal menus, persistence and rollback; stop the last-location fixture.
Historical broader notes below preserve provenance and do not reinstate
retired gates. Use the current checklist/goal for required work.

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

## Acceptance status (2026-11-05)

| Area | State | Evidence / next acceptance |
| --- | --- | --- |
| X3 Zero extraction and validated asset reader | Tested prerequisite | Six ROM-backed checks pass on Windows and Linux. Imports match the frozen X1 extractor; all 152 body/blade/teleport and 66 charge poses, animation/muzzle/bounds/palettes and original badge are present. Every mirrored RGB15 pose matches the source palette. Bad input/publication checks preserve the owner's ROM and prior cache. Launcher activation remains separate. |
| Native player/controller adaptation | Both roster checkpoints tested; full gameplay unqualified | Native input mapper matches 12,288 cases on Windows/Linux. Both rosters safely enroll and complete 30 paired native controller/terrain passes (P1 X=128, P2 X=135). Native shot and charge/effect loops run once for each seat; P2 buster creates its own slot while P1 has none. Real class-17 enemy contact reduces only the overlapping seat HP. Generated routing defaults off until attachment. |
| Zero gameplay fidelity | Ground combat and ordinary movement checkpoints tested; broader combat incomplete | Among133 X2 sequences,100 match Zero's graphs exactly and20 use independently verified X3 X/Zero sequence correspondences, retaining Zero's extra hair/follow-through frames. The original landing70 now uses the independently validated X3 Zero7E transition, including its final idle hold. Native Giga79/7A and Shoryuken81..84 now use explicit original-X3 visual adaptations; native vehicle7B/7E..80 qualify through the vehicle presenter. Generic mapping remains127/133 because vehicle presentation is separate; E154 identifies and qualifies7C/7D as exact7B tails through the already-measured E30/E37 presenter. Real run/dash/jump/turn/airborne-fire sequences now keep valid source animation in both rosters (previously161 invalid frames in the tested path, now0). Native turning/running uses original Zero poses/cadence. Standing shape has X3's height and X2's foot origin; dash retains native X2 terrain clearance. Both rosters reach original saber charge at201 held frames, emit/recover the first burst at8/18 and second at10/29, and damage a real class-17 enemy on saber frame7 through native collision. Original charge/body/blade art and muzzle offsets are used. Private ROM geometry/saber tables restore the original hash on detachment. E60 qualifies native full-height jump/landing with retained charge and E63 qualifies ordinary hurt charge retention, burst/saber cancellation and already-fired beam survival in both rosters. Low-ceiling dash exit/turnaround, remaining animations and audio remain open. E128/E129/E132/E134 qualify representative menu/death/departure/recorded-script/capture fire locks; E135 defers actual Zero-owned door saber startup. Stun/force interaction remains DMG-012. |
| Second-player rendering/HUD/effects | Body, both-seat buster, HUD and normal-weapon isolation checkpoints tested | Original Zero plane uses the existing PPU compositor and skips native X CHR uploads. Native X descriptor is copied from the X seat into Cx4 RAM. Both seats now retain native shot DMA destinations privately and use the original visibility result, avoiding the aliased late pointer queue and shared weapon bulk uploads. All64 buster pixels, including36 opaque pixels, and presentation positions match an independent stock Cx4/OAM capture made with co-op detached, in both rosters. Thirty-six active projectile cases (buster plus eight weapons, both seats, both rosters) retain identical pixels/palettes/positions while the other seat changes weapons. Four fixed HP/weapon columns reserve blank buster columns, use the original Zero badge and actual rendered left margin. Twenty partial/full HP cases match native OAM pixels. Both personal meters/icons match all1536 native pixels for each of eight weapons in both rosters after real native shoulder-button cycling. X's private body palette matches240 native charge frames per roster. Other renderer implementation, OAM ordering, charged/special native fidelity, auxiliary weapon effects and broader viewport changes remain unqualified. |
| Co-op lifecycle, resources, menus | Enrollment, withdrawal, energy, menus, basic pickups and fatal-contact retry checkpoints tested | Both rosters auto-enroll on verified clear ground with working native action fields. Both seats remain alive at89 Select frames and withdraw at90; rejoin retains HP/energy. P1 withdrawal transfers world/input ownership to P2. All eight native special weapons spend only the firing seat's energy; shared unlock/dirty bits survive projection (native words1FBA..1FC9, flagsC0). Either seat owns its native weapon/subtank menu; other-seat cursor input is ignored and the original world anchor returns. Shared subtank heals only its menu owner. Twenty-four native pickup cases cover both seats/rosters: large HP +8 to collector only, selected/automatic weapon energy4 to12 while other stays10, full-HP overflow tank80 to82 while injured partner is untouched, and exactly one shared life even with both seats overlapping. Active native refill rollback matches. Fatal enemy contact leaves a survivor running without life loss; fallen Select cannot revive. A team wipe consumes exactly one retail life and safely re-enrolls both. Broader transitions, pit/spike/script deaths, death/teleport art, upgrades and remaining menus remain unqualified. |
| Campaign interactions/story | Native intro arrival, solids and large-actor platform checkpoints tested; full campaign unverified | Original scripted arrival now completes naturally in691 frames in both rosters, matching stock player4016/655 and camera3936/512. The canonical noninteractive sequence runs under original ownership; the selected co-op roster safely enrolls when control returns. Post-arrival P2 input isolation and rollback pass. Original type2C horizontal platform also carries both riders, either rider with a nearby non-rider, and either sole survivor:32/32 top samples and8px per rider,0px per non-rider. Its seeded descriptor check does not qualify authored placement, vehicles or scripts. The actual intro item3 claws now block both seats and either sole survivor through original body collision, with one object update per native world tick. Their top/rider carry remains unqualified. The final Zero fight/rescue-to-Sigma checkpoints now pass as detailed below. E61/E62 qualify actual native Sigma defeats and both original endings for all eight parts/roster/entrant cases, with explicit earlier-parts/health/1HP prerequisites. Remaining co-op checks concern distinct scene/contact handlers and shared part-progress ownership; complete native routes and boss-pattern inventories are not required. |
| Launcher/package/controller settings | Development plugin startup tested; public/controller handoff incomplete | Development-only, default-disabled package requires the exact normalized X3 USA ROM. Real launcher provider rejects missing/wrong ROMs and unsupported character variants. Trusted plugin imports in memory before frame1; both roster choices boot and safely enroll through the original stage loader, with P2 movement isolated from P1. Disabling detaches. Physical controller ownership and final public catalog remain unqualified. |
| Save/rewind/rollback | Both roster checkpoint replay and fresh-process active co-op pass | Canonical context, original Zero combat state and all native pass registers are included in title snapshots. Full immediate restore, 30-frame replay and actual rollback replay match for both rosters. Actual rollback at charged release, active first beam and active saber/hit ownership also matches canonical netplay state. A new process imports the configured X3 profile before loading an active co-op save and reproduces its canonical replay. Mismatched roster and malformed co-op suffix reject before guest mutation. Repeated hardware resets execute the real boot, arm NMI and produce identical canonical state. Suspended-pass captures, active co-op rewind UI, broader scenes and menus remain unqualified. Old builds are intentionally rejected. |
| Netplay/cameras | Unified, both-roster active gameplay and both-owner native-menu checkpoints tested | Real Windows and Linux pairs now complete720 ticks for X-first and Zero-first at21:9 under forced corrections. Original charge201, beams, saber, both fully active native menu owners, closed UI and restored world anchor all qualify, with matching positions/HP and no digest forks. Current menu evidence checks1ED9 plus runtime owner, beyond the earlier native entry flag. Prior cold boot/state-repair and Windows-to-Deck evidence is retained below. Representative online co-op weapons, vertical/pit/scenes, WAN, actual separate-machine Windows active matches and experimental independent cameras remain open. Windows is the sole gameplay qualification OS per the owner; earlier other-platform evidence is retained. |
| Stock/runtime/platform regression | Native QA and standalone story checkpoints pass; delivery remains pending | Real X2/Cx4 stock state/rewind, both-roster mechanics, fresh-process/reset/plugin gates pass. Current native suites also test native menus during an active saber and resume the real hit afterward. Earlier standalone boot/network checks are retained below; standalone functional story checks now pass on Windows and Linux; broader campaign gameplay, physical controls and matched runtime frame times remain unverified. |
| Owner handoff/delivery | Not ready | Normal-window/audio checklist with persisted observations; one verified current build. After every remaining criterion is resolved and validated, automatically cut/deliver the next release through the established X2 channel, retaining normal gates and one-current-build policy. |

Use the active checklist for completed co-op contracts and remaining release
gates. Full original-game content completion is not a qualification gate.

Original final-door ownership now qualifies at stage2/checkpoint2. Baseline
P1-only Right opens the door and spawns boss23; the same original checkpoint
with P2-only Right leaves camera5888, P2 blocked6121 and P1 at6016
(`door-objects.log`). The live door is item07 at1548, subtype83, x6136/y135;
its native entry test is01:DFC8..DFED and success beginsDFEE. Retry only that
test for the other living seat, then retain the successful seat as the world
owner. Animation, walk, camera, closing and boss streaming still run once.

Opening the door alone was insufficient: its trailing living partner could
remain outside the closed wall at6137/143. A serialized scene parks that
partner's simulation/art, clears its active shots, and safely places it beside
the owner after the original release01:E176. Private HP, energy and selection
are retained; absent/fallen seats are never enrolled by this scene. The native
closing phaseE126 must route through the interpreter for its release hook;
the first scene prototype omitted that route and is rejected as incomplete.
E05 initially parked/returned the body without the animated beam effect.
E41 below qualifies original departure/arrival presentation; broader door/script
variants and voluntary withdrawal/rejoin beams remain separately tracked.

`door-release.log` and `door-release-linux.log` both exit0: twelve cases per OS
cover both rosters, either entrant with both alive, either sole survivor after
real Select withdrawal, and either survivor with a zero-HP fallen prerequisite.
Every case triggers the real boss with no team-life charge, preserves partner
status and passes actual rollback during the original walk/camera script.
Both living players finish at6171/6203, y175 inside camera6144/0, instead of a
stranded partner. During transport, private HP5/energy7 are supplied and their
exact retention is checked at the first visible return before later HP guards.
The fallen prerequisite is not evidence for a specific death cause. Full
native/fresh-process/reset/plugin checks also pass, and both component tests
pass. X2RSv8 adds the scene byte and door-query pass tag. New-format active
network checks pass on Windows and Linux:520 ticks per peer, matching167/192
positions, HP16/16, original charge/beams/saber and P2 pause. Windows completes
27/27 episodes with29/27 replay ticks; Linux27/26 episodes with52/51 replay
ticks. Both load the same frozen Linux-produced621094-byte grounded fixture
SHA256 `bac7fe57a385a4dd2ce308683ccf978cf4d21c5dfaf849604edcd5246dfa1da7`.
That tests cross-platform fixture loading, not a mixed-platform active match.
The cold Windows save/load/cancel/divergence-repair gate also exits0, with
identical621094-byte slot12 and offline saves/settings preserved. Evidence:
`netplay-door-v8-{windows,linux,state}.log`. No complete campaign area is
accepted by these checks, and actual door crossing over a peer pair remains
separate from the original-script rollback qualification above.

The earlier01:F224 camera-region query prototype received zero calls in either
door run (`room-owner.log`), so it is rejected and removed. Its exact patch is
retained only as task scratch, not an adopted camera or scene implementation.

Actual21:9 peer crossing exposed a further original stream-window defect:
both players reach camera6144 but boss23 never appears. The original record
29:DDFD is at6272/135; the128px wide frontier reaches it from pre-door
camera5888. Reuse the existing scripted-door protection used for Serges and
story Zero: stage2 keeps native stream timing through that look-ahead interval.
Do not change object visibility/rendering or build another streaming system.
The720-tick baseline fails in `netplay-door-cross720-p1-windows.log`.
The candidate passes actual P1 and P2 entry in
`netplay-door-frontier-p{1,2}-windows.log`: both peers retain bossD18 and both
living players inside, at6171/6203 or6203/6171, y175, HP16/16. P1 completes
34/34 rollback episodes with35/67 replay ticks; P2 completes38/41 with62/59.
The prepared pre-door fixture is621094 bytes, SHA256
`6a0ffea3a754ef36645066c8b247bbb1bba87d87c5c7d58ff77d1117344d9744`.
Linux also passes both actual entrants in
`netplay-door-frontier-p{1,2}-linux.log`, using that same Windows-produced
fixture. Positions, room, boss and HP match the Windows result; these are
separate same-platform sessions, not a mixed-platform active match.
`door-frontier-native.log` exits0, including original single-player21:9 entry
with real bossD18 and no life loss, all12 co-op door cases, original reward
and complete native/fresh/reset/plugin checks. The matching
`door-frontier-native-linux.log` also exits0 with the same stock and co-op
door results and full native gates. Other prior widescreen room checks are
not repeated.

Stage1 first victory now qualifies on Windows and Linux in
`stage1-complete.log` and `stage1-complete-linux.log`, both exit0.
Its original boss is class3B, not23. Below12 HP,03:ABEE changes its form and
03:B05D restores12 HP;03:B2A7 then spawns actual class4B, transfers remaining
HP and removes3B. Removal alone is explicitly rejected as kill evidence.
The existing fixture follows the real successor and fights both forms with
native shots without reducing either form's HP as a prerequisite. P2 reaches
the successor at4391/5418 ticks and final zero HP at5246/6326 for the two
rosters. The original detached stock reference and both co-op rosters obtain
exact reward mask04/native weapon6, zero life delta, original result flow and
selection by both new actors after the next loader; actual rollback passes.
The earlier one-HP setup merely triggered transformation, and the6000-tick
Zero-first run stopped with6 HP remaining; both are rejected fixture results.
The7200-tick bound completes the real fight. Both full native/fresh/reset/plugin
suites pass. Normal first-victory/reward checkpoints are8/8 on Windows and8/8
on Linux;
this does not qualify either stage's complete route or every boss mechanic.

Stage3/checkpoint5 is rejected as a final-boss fixture: no large boss appears.
The original checkpoint table instead places checkpoint3 at3584/512's fixed
room; its parent boss is1E/sub0, with a separate1E/sub2 child at zero HP.
`stage3-transfer-windows.log` and `stage3-transfer-linux.log` both exit0:
stock and both rosters reach actual zero parent HP, receive exact original
reward mask02/native weapon4, retain team lives, finish the original result
continuation and enter a different stage1 through its original loader.
Both newly initialized players select weapon4, and actual rollback matches.
The earlier transfer reloaded stage3 and is not counted as cross-stage evidence.

The enemy-relative aiming prerequisite could leave P2 atY699/701, below the
clear landingY688. In the original Zero-first wait it lost a team life and
never reached the weapon result. That run is not a passing result/defeat gate.
After the independently checked killing blow, this fixture now uses the
existing native terrain landing query to position the disposable shooters on
verified clear ground, with zero velocity and matched previous coordinates.
No victory/progression flags are supplied. Both rosters then retain their
lives and reach the exact stock award. This supplies a result-flow prerequisite;
pit/survivor behavior during boss defeat and the complete route remain open.

Stage4/checkpoint2 qualifies in `stage4-boss.log` and `stage4-boss-linux.log`,
both exit0. Parent38/sub0 has32 HP; child38/sub2 has2 HP, so the existing
fixture now explicitly selects subtype0 instead of the last live class match.
Both seats damage the parent, P2 supplies the actual killing blow, and both
rosters match the detached original reward mask80/native weapon16 with zero
life delta, native result continuation, different-stage initialization, both
weapon selections and rollback. Complete native/fresh/reset/plugin gates pass.

Stage5/checkpoint3 qualifies in `stage5-boss.log` and
`stage5-boss-linux.log`, both exit0. The
original29:E918 record identifies parent34/sub0 at7616/1466; the runtime
confirms that living32-HP parent. Both rosters retain the same real-damage,
kill, original reward mask40/native weapon14, no-life-loss, result/next-stage,
selection and rollback checks. These are reward/transition checkpoints, not
full combat/route acceptance.

Stage6/checkpoint3 qualifies in `stage6-intro.log` (Windows full native suite)
and `stage6-focus-linux.log` (Linux focused native suite), both exit0. The
original class1D/sub0 intro performs its physical bounces and fills32 HP;
the fixture waits320..345 additional native frames rather than manufacturing
battle/health fields. Both rosters and both seats damage that real parent,
P2 supplies the killing blow, and the original award is mask01/native weapon2.
Native result continuation, zero life delta, different-stage initialization,
both weapon selections, actual rollback and fresh-process/reset/plugin checks
pass. The earlier Linux full-suite180-second timeout under contention is not
a game failure or passing evidence.

The existing native host now offers `MMX2_BOSS_FOCUS=1` with the existing boss
and story-result checks. It skips previously closed combat/HUD/rematch checks
while retaining the stock reward reference, both rosters/seats, real damage,
kill/result/transfer, rollback and common fresh-process/reset/plugin tail.
It is a focused qualification, not a repeated full mechanics-suite claim.
This applies the bounded focus audit's corrective next action: complete
Linux stage6 before further stage7 position experiments.

Stage7/checkpoint3 is the original class35/sub0 encounter (29:EFD1), not
class4D at the unrelated29:F06B record. The custom checkpoint2 ROM-table
position assist was rejected and removed; no owner ROM was changed.
The ordinary840-frame setup leaves P1 on sloped terrain with no acceptable
nearby partner landing.55 more frames of ordinary Right input reach clear
ground at6027/962 and production enrollment supplies P2 without relaxation.
`stage7-approach-windows.log` and `stage7-approach-linux.log` both exit0:
stock full-HP damage and killing blow,
both co-op rosters/seats, exact award mask10/native weapon8, zero life delta,
native result/different-stage initialization, both weapon selections,
actual rollback and fresh-process/reset/plugin checks pass on both OSes.
This qualifies that reward/transfer checkpoint, not the complete route or all
stationary/sloped enrollment positions.

Stage8/checkpoint3 (class3C/sub0) now qualifies in
`stage8-air-resources-windows.log`, `stage8-air-resources-linux.log` and
`stage8-air-resources-deck.log`, all exit0 including fresh/reset/plugin tails.
The native03:B9AC submerged phase lasts224 ticks, so the old180-tick attack
window was rejected. Stock full-HP damage and killing blow both occur at501;
co-op actual attacks land at519..585. Both rosters/seats damage the parent,
P2 supplies the real killing blow, and original reward08/native weapon10,
zero life delta, native result/different-stage initialization, both new weapon
selections and rollback match. All eight normal reward/transfer checkpoints
are qualified on Windows/Linux; complete routes/boss mechanics remain open.

The blocked-shooter investigation exposed an actual production return defect.
`stage8-settle-baseline-windows.log` preserves a neutral1800-frame failure:
canonical scene130 keeps P1 parked under P2 ownership at3862/1479 before aiming.
Native door completion was observed; waiting for map ground could park a
living player indefinitely while the owner remained airborne. The speculative
X1 narrow-floor/39..3A-clearance port did not resolve the interrupted setup
and was removed. The adopted return first prefers the existing ground query,
then validates the whole returning body in clear visible space beside its
living owner and resumes native gravity. Native control/script locks must be
released. Voluntary joins still require ground; absent/fallen seats remain
excluded. No serialized layout changes (X2RSv8).

The authored stage8 door now parks a real partner, seeds private HP5/energy7,
and returns that visible actor at frame756 (X-first) or755 (Zero-first),
position3899/1471, retaining both resources. Actual rollback during parking
and after return reproduces ownership and resumed physics. Subsequent native
attacks prove both returned players are controllable. Windows QA binary
9edec881201aa4e67a8f8bed71e2d3a161e6df58c48f5db42d1d4ed38b717d65;
Linux/Deck binary c1566b4be7ec97ed6788bd6360d5f33d45015b9bd5c02d5fc5aa47912e3e71f4.
The initial Windows candidate also passes in `stage8-air-return-windows.log`.

The generic stage2 doorway recipe remains rejected for stage8: immediate
Right, including an attempted120-frame neutral arrival prerequisite, loses
a life in detached original single-player and never reaches the boss
(`stage8-door-initial-linux.log`, `stage8-air-return-door-windows.log`).
It does not qualify either stage8 entrant. The authored boss setup above
qualifies its actual P2-owned return in both rosters. Other entry routes,
sole survivors and the stage's full route remain open.

Saber/pause correction: the custom slash filter cleared both held and edge
Start bits along with attacks/movement. Keep Start in body37/body3B so the
existing native menu hook can cancel combat and open its owner's menu.
The generic menu boundary and X2RSv8 layout remain intact. An unconditional
previous-action workaround was removed in favor of this direct filter fix.
Its failed two-owner result also used an invalid20-tick menu window; that
result is not evidence of an X-specific production regression.

`saber-start-full-server.log` and `saber-start-full-deck.log` both exit0.
The existing owner/cursor/subtank/rollback menu checks run again during a
real active saber in both rosters, restore the exact attack, and still reach
its actual native enemy hit. Full native/fresh/reset/plugin tails pass.
These slower-host functional runs use the private600-second wall-clock budget;
no performance result is claimed from them.

The real pair host now accepts `--roster x|zero`, observes the corresponding
Zero seat, and reports diagnostics even on a later assertion failure. Native
1F37 is a valid menu-entry flag (00:9F6C); it does not establish a fully active
UI, its owner or its closure. The stronger gate uses1ED9==2 plus both owner
bits. The old close request arrived during native startup (owner2 at451,
UI0/2 at471, UI2/0 at491). The720-tick schedule lets P2 open430/close500,
then P1 open570/close640; both menus must close and restore the original
world anchor. The Python driver additionally requires confirmed>=frames-70.

All four current pair jobs exit0; each peer reaches720 ticks, charge201,
beams/saber, menu mask3, closed UI, original anchor, positions167/192 and
HP16/16 under corrupt-row intervals20/19 and the existing110ms guest delay:

| Host / roster | Episodes host/guest | Replayed ticks host/guest | Confirmed through host/guest |
| --- | --- | --- | --- |
| SERVER Windows / X-first | 33/32 | 46/67 | 718/717 |
| SERVER Windows / Zero-first | 36/37 | 60/90 | 718/717 |
| Deck Linux / X-first | 36/36 | 48/100 | 713/719 |
| Deck Linux / Zero-first | 33/32 | 56/117 | 719/716 |

Job records are `netplay-{x,zero}-{server,deck}-qualified*`; raw peer logs
are retained in `build-coop-checks/netplay-qualified`. Qualified Windows QA
binary0557cc64336c3dfacccb83c55f128b8acfec03a8726776d55777626af2377a10;
Linux binarye78565eaab4dbf009a1740996dcc1e04036d22a0993437ca42b1578dcdef4928;
driver9023bcbd22f5b84bca47f4bd99d4fd9cc74a21727a665e743fdd7fb8829fb18a.
X-first prerequisite621094 bytes/SHA563cd12677514c55f006563573eaafb006324b76b31917d76c480b9bab9977e1
was exported during the current SERVER native gate; compatible Zero-first
v8 prerequisite/SHA bac7fe57a385a4dd2ce308683ccf978cf4d21c5dfaf849604edcd5246dfa1da7
is the existing grounded fixture. This establishes these particular inputs
and current runtime behavior, not a save-state compatibility promise.

All new remote QA bundles and temporary ROM copies have been verified removed
from SERVER `G:/Temp/Codex/mmx2-coop-air-return-20261101` and Deck
`/home/deck/.local/state/codex/mmx2-coop-air-return-20261101`. Local ROM-containing
ZIPs were removed too. Keep the needed logs, images, input fixtures and current
workspace build outputs for the remaining campaign. Portable Windows staging
requires SDL3.dll and its libiconv-2.dll dependency; the first private bundle
omitted the latter, which was a staging failure rather than a game regression.

Final Zero story checkpoint (bounded Windows/Linux checks): the
native stage5/variant4 loader supplies checkpoint0. A verified clear pre-door
landing and real Select withdrawal/rejoin prepare the disposable players.
No encounter actors, camera limits or story-result flags are supplied. The
original co-op-detached fight and rescued branches both reach Sigma67 at
camera0E00/0D00 in `zero-story-original` and `zero-rescue-original`.

The matched P2 baseline is a real ownership defect: after ordinary input brings
the follower alongside, P2 reaches3662 (past0E40), while P1 stays3438; camera3422
and native Zero68 remain dormant through360 frames (`zero-coop-x-p2-aligned`).
The first unaligned P2 setup instead hit the legitimate224px tether and is
rejected as evidence of the script defect. A snapshot saved after rejoining
already contained the naturally allocated dormant actor; that setup is also
rejected as a pre-allocation fixture. Rejoining now happens during the replay.

Original29:BA71 reads canonical player X and compares against0E40. Project a
living entrant before that read; retain the native comparison, arena limits,
actor update and script once. At the original successful29:BA79, reuse the
existing living-partner transport. Serialized scene bit6 identifies the story
sequence; it releases after the original intro/control gates, using the existing
clear-ground/air return. Decode requires its stage5 ownership. Native item07
transport and absent/fallen exclusion remain intact. Only compiled entry29:BA6F
is newly routed (48 entries total). X2RSv8 payload size is unchanged; no old-state
compatibility promise is made.

Four Windows co-op branch cases pass: `zero-story-{x,zero}-p2` cover the live
fight with either P2 character; `zero-rescue-{x,zero}-p1` cover the rescued branch
with either P1 character. Each preserves the native story actor, parks the living
partner, returns both alive and reaches the actual Sigma intro via the original
floor opening. The fight first observes original32HP, then explicitly supplies
HP1 and shooter positioning before real charged projectile damage causes native
mode8 recovery. This is not unassisted combat coverage. Rescued checks supply
three earlier collection prerequisites; actual X-Hunter collection remains open.
Both players use normal Right to follow the opened floor; vertical separation
with an idle partner remains unqualified.

After final ownership/decode guards, `zero-story-x-p2-replay` and
`zero-rescue-zero-p1-replay` also pass: loading a parked current-build snapshot
and replaying31 future frames matches all128KiB WRAM, private context/native
ownership and rendered pixels. Both then finish their full branch and Sigma
handoff with both players alive. This is current-build save/load replay, not a
new actual online-rollback qualification. The current Windows QA artifact is
SHA256 `c9d486c2a663261322ac791aee5790c7db8fbbbe041fdc68527b25ec4ba869e9`, built with the parent a8d797f development stamp;
the production code in this commit is the qualified source.

The existing Linux native/fresh-reset/plugin regression exits0 in
`zero-owner-regression-linux.log`, including all12 existing stage2 door cases.
Its binary predates only the final unrelated-scene/stage-validation guards;
Linux standalone story qualification now passes in
`zero-story-x-p2-linux-matched` and `zero-rescue-zero-p1-linux-matched`, both
job exit0 with no cleanup error. They use the exact Windows parked-scene
inputs: fight SHA256 `cc0f247c56a69dc7258f940f73fbbd465ee0a881a0f34ef13bb1826a7446e9a1`;
rescue SHA256 `a697eac7c37f1499d83a1347897e4dc6bb8e1b3b23061644b029ec1ccced7f50`.
After31 future frames, each Linux result also matches Windows in all128KiB
WRAM, private context/native ownership and complete BMP bytes. Both finish
their branch and actual Sigma handoff with identical positions/HP: fight
3721/3633 atY3503, HP4/16; rescue3632/3762 atY3503, HP16/16.
The Linux title SHA256 is
`71a60cb8a3dde1fbdafdd6616d1aef3c8eee2022955931970b6a41b98f8756f0`.
This qualifies those concrete cross-platform scene inputs and futures, not an
active mixed-platform network match or general old-save compatibility.

The initial independent Linux fight reached native recovery but its unprotected
partner died from real enemy damage, so that both-alive fixture failed. Keep its
`zero-story.json` observations. The initial rescued run completed gameplay.
Both wrappers then failed cleanup: SIGTERM queued an SDL quit while the debug
host was still stopped, and the15s wait prevented the final result file from
being written. Both private processes subsequently exited; their exact owned
PIDs were checked. The runner now resumes the debugger before terminating its
own child, retains a bounded fallback for an unresponsive private child, and
supports matched current-scene inputs. Automatic replay recording is disabled
for these muted tests; input journals, states, images and result records remain.
Do not report the failed wrapper jobs as passing full qualifications.

Normal boss reward and transfer checkpoints remain8/8 on both OSes. Complete routes, actual parts,
Sigma fights/endings, sole/fallen story variants and actual story-scene rollback
remain open. No complete campaign area is accepted by this checkpoint.

The first fresh standalone probe used TRACE OFF, which deliberately compiles
out the TCP server. Its timeout is a rejected QA configuration, not a game
failure. The isolated Windows QA title now has tracing enabled; no public
package, release or owner-facing playtest was produced.

Stage-label correction: the original stage1 enrollment capture is the robot
junkyard (`build-coop-checks/stage1-enrollment.png`), not the Wire Sponge stage
previously named in the inherited fixture notes. Numeric stage/checkpoint,
actor identities and recorded mechanics remain valid; their coverage must not
be expanded from that incorrect name. The ordinary first-victory probe at
stage1/checkpoint4 did not find rematch class23 and is rejected as a fixture.
Stage2/checkpoint2 then spawns the actual class23 boss at camera6144/0.
Its reward is checked against the original single-player path with co-op
detached, rather than accepting any newly unlocked weapon; qualification is
recorded below. Stage1's rejected class23 request does not establish a defect
in its actual boss encounter.

Current campaign checkpoint: the original stage12/variant3/checkpoint3 Wire
Sponge rematch now qualifies both seats in both rosters. Windows
`boss-kill.log` records real native buster damage32 to31 in2 frames (X-first)
or8 frames (Zero-first), with actual rollback. With one boss HP supplied only
as a prerequisite, P2's actual shot supplies the killing blow; the original
defeat script sets1FD9=02 and returns to hub checkpoint1. Both seats are alive
and team lives remain2/2 or1/1. Player HP is replenished during the long
encounter setup; no actor/live/contact/victory/return result is supplied.
An earlier Zero-first attempt lost both shooters to ordinary contact before
the firing case; its disappearing boss was rejected as damage evidence.
This is one rematch, not an eight-boss or campaign acceptance.

That stage visit exposed a real state defect: viewport margin drives native
object streaming before presentation recomputes it, but the old LLE save chunk
omitted it. Restoring a wide source stage from the native-framed rematch room
skipped a spawn boundary and changed the canonical future at offset65572.
The current chunk3 saves/restores the margin and rejects values above272
before guest mutation. Both rosters now restore margin43 and reproduce the
source stage's exact30-frame future, including the later original enemy spawn.
Malformed-margin rejection preserves the complete live state. Linux's full
native/fresh/reset/plugin suite and new-format active network pair pass;
Windows cold network save/load/cancel/repair agrees on identical621093-byte
slots, and its active pair also passes520ticks. Linux active peers complete
27/28 episodes, Windows25/27, with matching167/192 positions, HP16/16 and
original charge/beams/saber/P2 pause. Evidence: `viewport-linux-native.log`,
`netplay-viewport-state.log`, `netplay-viewport-{linux,windows}-active.log`.
The expanded Linux rematch check also passes (`boss-linux.log`, exit0),
including both-roster damage/kill/native hub return, exact cross-stage future,
malformed viewport rejection and the full native/fresh/reset/plugin suite.

The intro item3 segments are tall linked claw solids. A direct top/carry
attempt is rejected as a fixture: even P1 gets only one native top contact
and falls away (`item-top-baseline.log`); the lower segment is beneath another
segment. This does not qualify or disqualify a moving-platform implementation.
The actual visible side collision is decision-ready. With only player height
held over the gap, native right input leaves P1 at gap-16 with44 original side
contacts, while P2 gets0 contacts and passes to gap+15
(`item-solid-baseline.log`). The candidate repeats only original01:D822 body
collision, using the existing item's serialized pass and preserving the ROM
bank; the shared object/motion update is never replayed. Both rosters then
give gap-16 for both seats and pass actual collision rollback plus the full
Windows native suite (`item-solid-candidate.log`, exit0). X2RSv7 identifies the
new pass semantics. The earlier broader item rider/carry prototype remains
unadopted; this change resolves the measured original solid-body contact.

Original airborne combat check: both rosters emit the first air beam at8
ticks/recover21 and the second at8 measured ticks after its input/recover23.
Those are observed integration timings, not an independent X3 timing proof.
P2 Zero also completes the original air body/blade poses, actual rollback and
native landing. P1 Zero's initial saber attempt starts on the ground because
the fixture requests a new jump during native landing action0A. The corrected
prerequisite waits for original idle and verifies the native jump actually
leaves the floor before requesting the saber. No combat implementation change
is made from that invalid attempt.

Combined qualification now passes in `solid-combined-windows.log` and
`solid-combined-linux.log` (both exit0). Six original claw cases cover both
rosters, both living seats and either sole survivor reached through actual
withdrawal before the encounter spawns. Living seats remain at native side
gap-16/-17, withdrawn seats receive0 contact passes. The object's dispatch
count equals the original world scheduler count:56/56 for two players and
59/59 or60/60 for sole survivors over64 host frames. Host frames are not the
native gameplay clock. A separate lagged encounter withdrawal gave90 native
ticks over100 host frames; the pre-encounter setup takes102 world ticks and
only establishes real withdrawal, not an exact gameplay timing claim. The
existing89/90 eligible-frame checks remain. Reusing an already running claw
after90 ticks changed its pose and was rejected as a sole-contact fixture.

Both rosters now complete native-jump air beam/combo/saber transitions,
original body126/blade145 samples, actual rollback and natural landing. The
same combined runs retain rematch damage/kill/native hub return, exact
cross-stage future, malformed-state rejection, stock/active/fresh/reset and
real plugin/launcher checks. These are bounded mechanics, not campaign passes.

Updated-format netplay gates also pass. `netplay-item-v7-windows.log` completes
520ticks per peer,26/26 episodes,55/26 replay ticks and matching167/192 positions,
HP16/16, original charge/beams/saber/P2 pause. Linux's corresponding pair
completes24/24 episodes and43/32 replay ticks with the same final observations,
loading the same Windows-generated current-format grounded prerequisite.
This is not a mixed-platform active-match claim. `netplay-item-v7-state.log`
passes cold session repair plus synchronized save/load/cancel, with identical
621093-byte slot12 contents and preserved private offline saves/settings.

Ordinary first-victory/shared-reward checkpoint: `story-result-flow.log` on
Windows and `story-linux.log` on Linux both exit0. From the same authored
stage2/checkpoint2 class23 encounter, the original single-player game supplies
the specific weapon mask20, native ID12, life delta0 and result state4/10.
Co-op P2's real killing blow matches that exact award in both rosters. Original
Start input completes the result continuation to state0/1/4; an assisted native
stage3/checkpoint0 load then safely enrolls both actors at80/112,431. Both select
the actual awarded ID12 with native shoulder input. Reward/ownership rollback
and exact return-to-source future pass. The stage-select choice is bypassed,
so this does not qualify the full selection UI, other bosses, routes or endings.

The first attempt overwrote the loader request while the original result
continuation was outstanding and never reached the checkpoint hook. Finishing
that continuation through native input resolves the fixture, with no gameplay
implementation change. The victory beam-out also exposed an overbroad QA
comparison: original Y=-9 is outside the safe-landing helper's supported map.
It deliberately returns-1 there while the native script lookup returns0.
The check now requires exact native equality in-map and safe rejection outside;
no terrain collision behavior was changed. The bounded independent focus
review's corrective action—require this boss's specific original reward—was
applied through the detached original-game reference.

The independent input check executes the original ROM routine using the
existing `interp816` core and a bounded WRAM/LoROM bus; it does not replace
the game's runtime. A bare-controller experiment with zeroed scene RAM was
inadequate (out-of-window read at `$09:2CE5`) and is not gameplay evidence.
Further controller qualification must use an initialized scene through the
existing full host, rather than extending the input-only bus into another emulator.

The full-host test initially stayed in the attract/intro sequence. Its final
fixture uses the original stage-loader request already exercised by
`tools/test_widescreen_encounters.py` to enter native stage1's junkyard. It supplies
stage prerequisites and clones an initialized native context only; it never
writes movement/terrain outcomes. Hook counts stayed at zero until the
generated controller entry was routed through the interpreter, following X1's
established approach. `tools/apply_coop_hooks.py` is idempotent and is included
in the supported generation recipe. Its routing policy defaults to false.

## Reproduce the asset check

Configure `tests` with CMake and `SNESRECOMP_ROOT` pointing to the pinned engine,
then build `x2_zero_import`. Run:

```text
python tests/test_zero_import.py --exe build-coop-checks/x2_zero_import.exe --rom <private-X3-USA-ROM> --x2 <private-X2-USA-ROM> --reference <frozen-X1-tools/extract_zero.py> --scratch build-coop-checks
ctest --test-dir build-coop-checks --output-on-failure
build-coop-checks/x2_native_input_test <private-X2-USA-ROM>
```

For the native controller fixture, build `mmx_state_tests` with
`MMX_STATE_TESTS=ON`, set `MMX2_COOP_CONTROLLER_CHECK=1`, then use the engine's
`runner/tests/run_mmx_state_tests.py`. Set `SDL_VIDEODRIVER=dummy` and
`SDL_AUDIODRIVER=dummy`; use a task-local TEMP/TMP directory and disable replay
recording for this native checkpoint. Set `MMX2_COOP_ZERO_ROM` to the owner's
X3 ROM. Raw run output and capacity/build
records are retained in `build-coop-checks`. Never enable this fixture in a
release. Its latest version uses production safe enrollment instead of cloning
the partner. It qualifies one loaded stage1 junkyard setup, not the campaign.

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

`build-coop-title` and ignored `src/gen`/`recomp/funcs.h` are also task-owned
scratch. The generated C was copied from the original X2 checkout (same
verified ROM), without modifying it. Build uses the exact engine/UI pins from
`G:/Temp/Codex/mmx23-diagnostics-20261029/x2`. No source assets have been staged
in delivery folders. Linux component checks ran under Ubuntu WSL using GCC 13
and Clang 18; no data was installed on the Deck (its base environment lacks a
C/C++ build toolchain).

The importer preserves X1's pack coordinate convention, including its eight-pixel
saber-bound adjustment. Zero's body origin is translated eight pixels upward;
muzzle/saber broader gameplay still requires native comparison. The private 3.5 MB
reference pack/contact sheet and native frame captures in `build-coop-checks`
are retained for fidelity work and must be cleaned with the other scratch.

The original Zero ground-combat checkpoint uses the frozen X1 adaptation of
X3's animation graphs, charge thresholds and saber bounds. It adds no Modern
Zero behavior. Native special-weapon checks use all eight X2 weapon IDs, each
from an isolated current-build snapshot; they set unlock/energy prerequisites,
not expenditure results. The saber fixture positions both seats and a real
enemy inside the native camera. A first attempt left the anchor far away and
correctly failed the retail visibility prerequisite; moving the anchor into
view yielded the unmodified native hit on frame 7. Latest passing native run:
`build-coop-checks/state-active-combat.log` (exit 0), with Windows/Linux ROM
components also passing. The basic-buster presentation checkpoint passes in
`build-coop-checks/shot-state3.log` (exit 0). Native DMA destinations are copied
per shot; completed-update context/camera/art is latched after NMI, matching the
native presentation frame. Live and latched art/context are serialized, so
partial uploads survive current-build load/rollback. The original 8 KB suffix
buffer limit was removed after the expanded state check exposed it. No Cx4
engine changes or replacement command model were added. Broader special-weapon
projectile/effect isolation remains outstanding; the HUD checkpoint follows below.

Local shared-screen checkpoint: `build-coop-checks/camera-state3.log` (exit0).
The first walking-only setup stopped at native terrain before reaching the
distance limit, so it was insufficient. Native jumping then reached224 and
exposed compiled camera child helpers bypassing the midpoint hooks. Routing
those two existing helpers through the same native path fixed the demonstrated
camera failure (camera9 to121; out-of-bounds samples89 to0). No replacement
camera or room-bound tables were introduced.

Native pause/subtank checkpoint: `build-coop-checks/menu-state6.log` (exit0).
Opening/closing and equipment commit remain original X2 code. Menu ownership
survives the opening fade and is returned after native equipment restoration
at C3BF; the earlier 9F99 return precedes the actual menu. Menu state bytes can
remain set outside the menu, so qualification uses actual ownership as well
as cursor state. No replacement menu was introduced. Native menu and active
subtank healing replay through the actual rollback format in both rosters.

HUD/weapon-resource checkpoint: `build-coop-checks/hud-state3.log` (exit0).
Original X2 weapon bulk directory9664 and palette directory817A are decoded
from the verified ROM, following native BF6C/018000. Per-seat shot caches gain
the correct weapon base art and palette instead of borrowing the other seat's
last upload. The fixed HUD uses the original overlapping bar strips, native
weapon badge tile28 and imported Zero badge. Full-width capture and enlarged
HUD crop confirm both character bars, with their reserved weapon columns.
Native OAM/CGRAM are restored after the presentation-only HUD/body-palette
override; game state retains the original values. Native X charge flash cadence
matches for240 frames in each roster. Native shoulder cycling selects each
of the eight weapons for both seats; all bar/icon pixels match real native
OAM/VRAM/CGRAM at14 energy. Actual rollback, stock state checks and strict Linux
syntax checks pass. Partner/anchor special-projectile overlap and effects still
need separate qualification; this checkpoint does not establish those visuals.

Basic pickup checkpoint: `build-coop-checks/pickup-state.log` (exit0). Only
normal item descriptors are seeded into empty native pool slots; original
initialization, movement, collision, refill, freeze/unfreeze and removal run.
The first real overlap wins; a miss retries only the original overlap helper
for the other seat. Collector identity persists through the original item
continuation and is serialized with its suspended native contact/item frame.
Neither the world nor an item update is replayed twice. HP/weapon/overflow/life
cases pass for both seats and rosters, including coincident one-up contacts.
Actual rollback during active health and weapon refills matches. Native in-level
spawn/drop and artwork prerequisites, upgrades and scripted collectibles still
require campaign coverage.

Startup checkpoint: `build-coop-checks/session-resume.log` (exit0). The real
launcher provider parses the development manifest, blocks missing/wrong donor
ROMs, verifies X3 USA and commits either original roster. Trusted activation
imports directly into memory and attaches before boot. Native stage entry
enrolls both players at128/192; P2-only input moves P2 while P1 stays put.
The first setup requested a stage while still in the attract demo; qualification
now waits for real gameplay after original Start input. No result flags are set.
Fresh-process active co-op replay and repeated reset hashes match. X2 resets
its CPU clock to zero, so its reset callback also rebases shared pacing, clears
the existing interpreter dynamic cache and resets interrupt diagnostic counters.
Both resets run160 frames, execute more than50 million master clocks and arm
NMI. A stalled equal pair cannot pass. Windows/Linux importer checks include
byte-equivalence between memory import and the frozen-X1-reference file pack.

`-DMMX2_COOP_DEVELOPMENT=ON` stages the unfinished catalog from
`mods/development` for isolated QA. It is OFF by default; no release delivery
is authorized by this checkpoint. Use a fresh build/staging directory when
returning to a release catalog, because the shared catalog copy does not delete
previously staged packages. The task-owned `build-coop-checks/session-profile`
contains disposable native saves and launcher selections for targeted fresh-
process/reset checks; retain until those checks are no longer needed, then clean.

Independent weapon checkpoint: `build-coop-checks/weapons-final.log` (exit0).
Both seats use the existing private shot decoder; the stock reference is now
captured with co-op fully detached, before attaching either roster. All buster
pixels match, and both native presentation origins are-4/-4. Active weapon
picture hashes match in36 cases while the other player performs a real native
weapon change. The Strike Chain setup holds Fire, as required by original
`01:9964`; a retracted empty picture is not accepted. Player protection keeps
the long shoulder-cycling prerequisite independent of enemy contact.

The test demonstrated a real shared-latch defect: weapon14 set`1F45=1`, blocking
the healthy, un-scripted other player (`1F36=0`, freeze timers0/0). Retained raw
failure: `weapons-shared-lock-failure.log`. Only the six native weapon INC/DEC
sites now update a personal counter. The original`08:BEE5` global scene/capture
read remains authoritative; its guard also includes the current seat's counter.
No global scene bytes are projected as personal state. Current context format
is`X2CC v7`. Actual rollback preserves an active counter, native offscreen
retirement releases it, and the owner can then shoulder-switch again. Tests
also verify the owner's lock while active and the original global lock blocking
both seats. Windows component/native-input and Linux component/import/strict
runtime checks pass. The actual desktop descriptor now exposes two input seats;
physical controller ownership still needs its running-build handoff.

Ordinary Zero movement checkpoint: `build-coop-checks/movement-final.log`
(exit0). The original test path exposed161 visible frames with invalid source
animation, including native starts5C,4A,4D,06,01,4C and13. Stance byte6F did not
identify the actual failing animation-start argument. Comparing X2 X directly
to X3 Zero missed Zero's additional hair and follow-through records. Twenty
explicit aliases now use exact X2-X / X3-X graph matches, then the same original
X3 sequence key in Zero's directory. The independent ROM-backed test derives
those correspondences from both owner ROMs and verifies every mapped offset;
it does not mirror the alias table. The original100 exact matches remain.

Both roster movement runs now have0 invalid frames: P2 Zero has127 airborne
and36 ground-dash frames, P1 Zero126/19; jumps reach870/869 from943. Actual
rollback reproduces movement and source animation. All weapon, combat, menu,
pickup, lifecycle, stock, fresh-process and plugin checks still pass. Windows
and Linux component/import checks also pass. Remaining13 sequences are not
guessed; native70 was observed during a later death/retry path and still needs
its character-specific disposition.

The Windows development executable at28abbcc completed a real desktop smoke
with original X3 Zero activated before frame1 and600 simulated/presented frames,
using dummy video/audio and a disposable profile. Its SHA-256 was
`7b42a1f47831c9649204d71cc8ce5d1e0e3ea66d6c49124cf4cc20e6e8b3fa71`.
Evidence: `build-coop-checks/title-smoke-result.json` and the profile's existing
`last_run_report.json`. This boot-only smoke does not qualify gameplay frame
times, physical controllers or the subsequent animation change. The task-owned
`build-coop-checks/title-smoke` profile and generated build-folder keybinds are
retained with the other disposable scratch.

Large-platform checkpoint: `build-coop-checks/platform-riders.log` (exit0).
The baseline original type2C platform carried P1 for32/32 top samples and8px,
while P2 fell through (0 samples/0px); retained failure is
`platform-missing-rider-failure.log`. Only the original solid-contact helper
`08:CC7F` retries for the other live seat. Its actual top-contact instruction
`CCE7` records each rider independently; original carry `CD2E` applies once to
each recorded rider. The original world actor/motion update still runs once.
An unclassified scripted carry keeps original anchor ownership.

Ten native cases cover both rosters, two riders, either single rider with a
nearby non-rider, and either sole survivor after normal90-frame withdrawal.
All riders retain32/32 top samples and the original8px delta; nearby non-riders
receive0px. Actual rollback matches in every case. The rider mask and balanced
native pass are included in current-build `X2RS v6` state. The full stock,
both-roster co-op, fresh-process/reset and launcher suite passes, as do strict
Linux runtime/component and six ROM-backed import/animation checks. Only the
large world actor pool is adapted here; authored campaign placements and other
platform pools require separate decisions.

Item-platform candidate remains prepared, not adopted. Its patch is retained
at `build-coop-checks/item-platform-prepared.patch`; none of its runtime/test
changes are on the branch. Original item type3 uses contact `01:D822` and is
spawned by a linked type6 world actor (`01:B3C3`). Two descriptor setups failed
before obtaining that platform; the attempted type4 parent creates resident
effects, not the required item directly, and has authored coordinates. An
intro-loader/position-assist attempt stopped at camera4925 with type9 actors,
without the required linked platform. These failures do not establish either
player's platform behavior. Obtain the actual authored encounter/checkpoint
before applying and qualifying the candidate; do not broaden its acceptance
from the already passing large-actor fixture.

Netplay session checkpoint: `build-coop-checks/netplay-cold-gate.log` (exit0),
plus `netplay-cold-boot.log` and `netplay-state-rollback.log` (both exit0).
The X1-derived policy keeps the co-op mod on for two seated players, verifies
the one allowed X3 USA donor through the actual resource/import gate, preserves
the host roster and fixed view in the shared effective mod set, and restores
offline selections/adaptive view on exit. The shared effective-set API lists
versions/options; it does not list resource hashes. An initial test incorrectly
expected that hash in its text and was corrected to check the real resource
verification separately. Donor paths never enter the effective set.

Development builds now link the exact `framework_pins.txt` network revisions.
Session startup exchanges actual SDL CPU features and available backends under
namespace`X2C1`, advertises only portable C profile0, and waits for the immutable
acknowledged capability transcript before rollback boot capture/frame0. No
accelerated simulation profile or cross-build compatibility is claimed.
Both online seats use dedicated state folders, including the host; shared
cold-boot rules and a title-specific diagnostic-replay refusal protect session
input/state ownership. The diagnostic shutdown adapter now preserves the
title's cleanup callback.

The existing frozen-X1 desktop test is ported as `tools/test_netplay_desktop.py`.
It reuses `mmx_state_tests --desktop`, the same compiled game/desktop host, for
this initial gate. With dummy video/audio and real SPC emulation, the first pair
simulated600 frames each in10.067/9.990 seconds and agreed on boot digest
`3002f984` and capability transcript`844aadcf`. The Zero-first21:9 pair then
completed33/34 actual rollback episodes under forced late/corrupt rows. A
deliberately divergent guest pause was replaced by the host state; save/load/
cancel completed on both peers with identical621093-byte slot data. Both
offline state sentinels stayed unchanged. Native/launcher/reset checks and
strict Linux/component/six-ROM checks pass. The final standalone Windows title
and full Linux title are separate gates still being completed.

Network dependency worktrees at`G:/Temp/Codex/mmx2-coop-net` are task-owned,
detached at the exact pins, with no owner source edits. Retain them while the
builds need them, then remove through Git's worktree cleanup. Pair profiles,
copies, logs, session saves and captures remain task-owned scratch under
`build-coop-checks`. The first cold-boot test also generated a small replay
because the inherited test filtered the recording override; subsequent runs
explicitly disable recording. Full Linux output is`build-coop-linux`. WSL
configuration uses Windows Git to read the Windows worktree metadata correctly.

Standalone/platform follow-up at source`8703c04`:

- Windows executable SHA-256:
  `3bad22f289c81905aa79f7ae24a45481ffcbce20ff5e4199359670980c1a296e`.
- Linux executable SHA-256:
  `f1ded5a3968ddd4f4aaa835e63b8fe8616e13309599368b7ca5c7012aca1d057`.
- `netplay-standalone.log` and`netplay-linux-pair.log` pass actual standalone
  desktop boot, forced corrections and deliberate state repair with SPC audio
  emulation on and dummy output. The independent Windows/Linux synchronized
  slot files are byte-identical (621093 bytes, SHA-256
  `230812519cfbea38ad8a3de0d92e70a5ab9baa4bb3cef631da2a0f29f100b34d`).
- `netplay-mod-refusal.log` verifies different direct-IP roster/view choices
  refuse both peers at sim0. This shared-stack path requires a cold restart;
  it is not seamless in-session adoption. The first test expected adoption
  and failed; the final negative check asserts the actual refusal contract.
  Offline roster/view values remain local and unchanged.
- `lan-qualified.json`, `netplay-lan-pc/desktop.log` and
  `netplay-lan-deck-evidence` retain the real two-machine Windows/Deck LAN
  result. Both complete38 rollback episodes, agree on boot/resume digests
  `3002f984/317a708e/317a708e` and capability transcript`844aadcf`, and repair
  the deliberately different guest state. Three state-menu operations finish;
  host and guest slot bytes and host-supplied thumbnails match exactly.
  Personal slot0/11 bytes remain unchanged on both machines. The PC's first
  catalog load normalizes its TOML layout/package defaults; its feature choices
  and donor path remain unchanged. The Deck's already normalized settings file
  remains byte-identical too.

The Deck runtime was verified before the LAN run: x86_64/glibc2.41, existing
system dependencies and one task-local SDL3.4.14 library. No packages were
installed. After collecting logs, synchronized state, thumbnails and menu
captures, both the34.6MB private Deck bundle and its local transfer copy were
audited and removed. No copied ROMs or executable remain on the Deck. Keep
the small retained evidence and source/build trees for continued qualification.

The item-platform prerequisite investigation now uses the real intro record:
stage0's class4/subtype0 is at x1980/y02B0 in the original`29:D3D1` stream;
its linked type6 creates item type3. Earlier position assists also left P1
in native action5A (the scripted arrival), so normal directional input was
correctly ignored. No item-platform behavior has been accepted from those
attempts. The runtime candidate is restored out of the working source; a
bounded natural-arrival check is being evaluated before another position assist.

Intro arrival defect resolved: `build-coop-checks/intro-stock-comparison.log`
first proved stock finishes in691 frames at player4016/655, camera3936/512,
while co-op remained in action5A/phase2 after1800 frames at1296/660,
camera1280/512. This was an introduced co-op regression, not a stock failure.
Native action5A owns a noninteractive camera-relative arrival; midpoint/tether
and early partner projection must not take it over. Both lifecycle entry and
startup attachment now leave that original phase suspended, with the original
presentation. The selected roster takes ownership after native control returns.
This phase-specific rule does not suspend ordinary doors/scenes or revive fallen
players after arbitrary scripts.

`intro-arrival-fix.log` (exit0) verifies both rosters match all691 frames and
the final native player/camera coordinates, then auto-enroll both players,
isolate P2 movement and reproduce actual rollback. The complete native stock,
both-roster mechanics, fresh-process, reset and real-plugin suite also passes.
Strict Linux runtime/components and six ROM-backed checks pass in
`intro-arrival-linux.log`. This establishes the original arrival and subsequent
control handoff; the rest of the intro, its linked boss/platform encounter and
the broader campaign remain unqualified. The item-platform runtime patch stays
prepared outside the source until its real encounter prerequisite is valid.


Active-gameplay follow-up (source2e2d8ac plus QA-only port): the frozen X1
`tests/mmx_netplay_test.inc` and `tools/test_netplay_pair.py` now have an X2
port using the real shared LAN lobby and rollback loop. It imports the required
X3 ROM separately for each peer, loads one current-build grounded prerequisite
before connecting, and lets the guest adopt the host's Zero-first21:9 plan.
`netplay-gameplay-natural.log` passes520 frames on both peers with one real
rollback episode each after an intentional110ms guest delay. Final player
positions167/192 and HP16/16 match; confirmed-through519/515. Both peers observe
201-frame original Zero charge, native beams, saber and P2-owned native pause.
Each restores its own offline plan afterward. This is a bounded active
mechanics checkpoint, not full network campaign, special-weapon, LAN/WAN or
independent-camera acceptance.

The initial stronger corrupt-row run exposed a shared failure, tracked as
`beads-3qv.1.21` under the shared recomp-net project. At pinned8c76fb6 with
`RNET_RB_FORCE_MISPREDICT=20`, the follower accepts a correction beginning at
load100 while its predicted remote row99 still needs repair. The shared driver
logs `UNAPPLIED stage=sealing tick=99` outside span100..100, then a WRAM baseline
fork (`f9cf6aa0/a5c140fa`). Retain both peer logs under
`build-coop-checks/netplay-gameplay`; do not count the natural-delay result as
resolving that stronger failure. The qualified fix and its integration are recorded below.

The linked intro platform prerequisite is now valid. The original large-pool
record03/class4/subtype0 at1980/02B0 spawns both type6 arms, which create their
own six item3 solid segments after180 frames. The existing widescreen code
expands the forward spawn operand beyond native+100; the earlier assist skipped
the record because it assumed the native boundary. The corrected assist reads
the current operand, changes only player/camera positions and protection, and
never writes actor/live/contact/result flags. `intro-claws.log` passes both
rosters and the full native/fresh/reset/plugin suite. The dedicated
`MMX2_INTRO_ENCOUNTER_CHECK` case reproduces the original encounter prerequisites.
A later support probe gave32/32 height samples for both seats, but the bodies
were horizontally beyond the moving segment at the end: native map collision
can explain the height. That probe does not prove direct top contact/carry.
No item-pool runtime patch is adopted; contact/carry remains unqualified.


Shared correction fix: `fix/late-row-before-baseline`, first qualified as
45715b1 on8c76fb6, now rebased onto frozen upstream7a4d330 as
01b83e11bd8e0a7ccd627c477be3b33241ca170b. The new dual-seat shared scenarios
reproduce both baseline forks and chain stalls against the original driver.
Aborting an episode whose load misses an earlier correction removes the fork;
immediately retrying that already owed row removes the30-tick backoff stall.
Both scenarios then have0 forks/0 stalls with matching confirmed toy timelines.
The pre-existing shared driver suite and six input/rollback/control tests pass.
Raw baseline/candidate logs are retained in `build-coop-checks` and
`build-net-checks`; no criteria were weakened.

The X2 active pair `netplay-gameplay-fast.log` exercises this realignment at
input19/baseline20, completes520 actual simulation ticks per peer, and finishes
with positions167/192, HP16/16, original charge201/beams/saber and native pause.
Both complete28 episodes; host/guest replay41/28 ticks and confirm517/519.
The harness now ends on the driver's simulation tick rather than counting host
admissions, which can include replay work. The earlier admission-count run
stopped one peer prematurely and is retained as a harness failure.

`linux-native.log` (exit0) now qualifies the complete current native suite on
Linux too: stock state/rewind, both co-op rosters and mechanics, original intro
arrival/encounter prerequisites, fresh-process active-state replay, repeated
reset and real plugin/launcher policy. It does not establish a campaign pass,
physical input ownership, independent cameras, or runtime performance. The newer7a4d330-based pin passes its affected combined checks; no merge/release
is authorized.


Current pin01b83e1 qualification: both `netplay-gameplay-fast-current.log`
and `netplay-gameplay-linux-current-qualified.log` exit0. Windows peers complete
520ticks,26/27episodes and45/27 replay ticks; Linux peers complete520ticks,
26/25episodes and53/37 replay ticks. Final positions167/192, HP16/16 and all
four original combat/menu observations match. Current shared dual-seat checks
pass in `net-dual-current.log`. This integrates the existing newer upstream
boot-digest fixes without claiming new campaign or cross-build compatibility.
The exact tested dependency commit is published in draft upstream PR
https://github.com/RetroPortingToolKit/recomp-net/pull/48, assigned to
TechnicallyComputers. It remains unmerged. X2's development branch pins that
published commit for reproducibility; production co-op still defaults off.


Original landing animation resolved: `landing-phase-baseline.log` reproduces
8 native action22/phase4 samples with8 missing Zero animations after a real
fatal-contact team restart. The original X2 sequence70 and X3 Zero7E have the
same transition records, durations, control flags and final self-loop sentinel;
only the final held pose differs (X2 transition62 versus original Zero idle0).
Map construction validates that complete relationship before selecting Zero's
original graph. No source asset pack or native player timing is changed.
`landing-fixed.log` and `landing-linux-native.log` (both exit0) give8 samples
with0 missing, actual rollback during the landing and complete native suites.
The independent six-ROM check validates the alias against both ROMs on Windows
and Linux. Mapping is now121/133:100 exact,20 existing source-sequence aliases,
one validated landing hold; twelve79..84 gaps remain. This specifically covers
the observed Zero-first native retry landing, not all death/teleport effects.

Low-ceiling fixture decision: the strict full-solid32px passage query in the
loaded stage1 junkyard setup found no candidate (`low-ceiling-scan.log`). That is
a rejected fixture, not a gameplay failure or a passing low-ceiling check.
The bounded query is retained only as prepared scratch in
`build-coop-checks/low-ceiling-query-prepared.c`; no speculative slide hold or
new permanent query tool is adopted. Low-ceiling behavior remains unqualified.

The broader low-ceiling prerequisite query also finds0 authored32px corridors
in the frozen stage1 input (verified native128/943, original collision tables),
even when all safe flat solid classes replace the earlier3B-only filter. This
is a second rejected fixture search, not a low-ceiling gameplay result. Stop
expanding that query; the physical dash/stand transition remains unverified.

## X1 pending-pose / reused-shot decision (VIS-012)

The X1 audit identified later fix 5bedf28: an unconsumed pose can retain a DMA
directory from the previous slot occupant. X2 does not reconstruct shot CHR
from that field during rendering; its private cache changes only at the native
$08:C9B8 upload routine. The new regression uses actual charged shots on both
seats, retires them through native offscreen cleanup, verifies real directory
words survive, then lets normal native allocation create the next attacks.
Only the comparison lane clears inactive directory words; no live pose,
upload/result flags, visibility or pixels are supplied by the fixture.

`reused-shot-windows.log` and `reused-shot-linux.log` both finish the full
native/fresh-process/reset/plugin checks, with benchmark result `exit_code=0`.
Each OS compares 36 cases: nine native weapon selections x two seats x two
rosters, 12 rendered future samples per case (376 visible attack frames).
Both buster and Speed Burner expose actual pending poses with retained old
directories (72 samples); all rendered shot pixel/palette/position hashes
match the cleared-unused-directory lane. This closes VIS-012 with no
production patch. It does not close all charged poses, partial-DMA
inheritance, pool pressure or full weapon mechanics.

Exact QA binaries (production 01264b6 plus the committed regression):
Windows `e12eb6a91615416fa9e48d17d1f06058f3446910dafa7e90909b39ea0242e69d`;
Linux `4c90d654aa36535403aea4a7138684f36bfb28a59bb4119a8845a7bf02606bde`.
Builds retain the earlier x2-coop-a8d797f stamp; these are isolated QA binaries,
not release identities. Both builds used TRACE OFF / REVERSE OFF, dummy AV,
original X2/X3 sources and the recorded dependency pins. Current standalone
TCP QA executables remain unchanged; native test targets were rebuilt only.

The itemized ledger is now 348 items: 111 bounded passes, 237 open (27 known
implementation gaps and 210 partial/unverified). Next is OBJ-003 authored
intro-claw top support/carry, then vehicle ownership. No campaign area or
release is accepted by this checkpoint.

## Native Ride Armor ownership and input (2026-11-02, E12)

The measured baseline permits P1 entry in26 frames but P2 cannot board in120
(`armor-boarding-baseline.log`). The retained baseline executable SHA256 is
`14d7042bd81c05f321e05bab695248182ec8ac3217e22a27b7d5a6a8e8ccc6e8`;
it contains the native comparison fixture against f87ff97 production code.
Retry only the original read-only $03:8156 admission test for the partner,
then let original boarding select its actual pilot. The shared Rabbit remains
one world object. The first Linux candidate then proves a second real defect:
P1 NMI actions move a P2-piloted vehicle (`armor-candidate-linux.log`). Supply
the pilot's native mapped held/new actions at $03:8000, before the world
vehicle update; the ordinary controller later consumes previous_actions once.
No extra action cache or guest stack/cycle repair is added.

Native action2C plus occupied bit40 identifies the steady pilot; AC is only
the entry lock, and body+31 is a graphics directory, not an input pointer.
Lifecycle preserves that pilot's projection through P1 rejoin and rejects its
voluntary withdrawal. A read-only failed-rejoin measurement
(`armor-ground-query.log`) finds no standing landing from the elevated pilot
origin, but the same exact ground/actor/viewport checks at vehicle Y+32 find
201/928. The landing helper now accepts that explicit reference; actual native
return settles201/927 with P1 HP5/energy7 and P2 anchor1. There is no air-join
or supplied success flag.

`armor-final-windows-result.json` and `armor-final-linux-result.json` both
report exit0; their matching logs complete native/fresh-process/reset/plugin
checks. Each OS runs eight cases (four admission/lifecycle variants x both
rosters). Non-pilot Right leaves249 unchanged; pilot Right moves249 to272.
Every case holds Select for100 actual native controller updates, remains
mounted and then drives272 to230. Newly pressed edges cause jump900 to869,
dash230 to206 in original mode14/16, and mode6 punch with11 pilot-owned native
class19 attack-box samples, zero foreign samples. Actual movement and active
punch rollback match. This closes OBJ-014 and OBJ-016. OBJ-013 remains partial
because the Rabbit descriptor is seeded; OBJ-015 remains partial because
camera follow has not been measured. Pilot art, authored routes, punch damage,
exit/destruction/death and Ride Chaser are not accepted by this component run.

Current X2RS ABI is9 with unchanged layout/size; the existing suspended-pass
record also represents the read-only armor admission retry. No old-state
migration is required. The supported postprocessor routes50 compiled entries,
including $03:8000/$03:8128; generated sources are not committed.
Final native QA binary SHA256:
Windows `f21a427ec7542476b08fc0144408fae5e562cbe97ca119a5527fd74eab20ab17`;
Linux `266a05d0190721ed130b91b545d9e9d53d6964a272b039974d12aada187d1494`.
Both use Release, TRACE/REVERSE OFF, dummy AV and unchanged framework pins.
The earlier x2-coop-a8d797f stamp is not their source identity. Standalone TCP
executables have not been rebuilt and still use ABI8. New621094-byte native
peer prerequisites are `grounded-v9-x-windows.sav`
(`37c8ae14e5bf6646e6cf6dfad9a1a49e97daf62a7c6f5abaabcaa1d5fb7d0d95`)
and `grounded-v9-zero-linux.sav`
(`bc0a5d4b2e224a5986c384c008c430810318001c1bbc605a82b3495a22bf1c48`),
under build-coop-checks. These are prepared inputs, not current peer results.

The claw top prerequisites were rejected: passive waiting did not advance the
native intro prerequisite, and the detached-stock upper-claw comparison did
not establish unconditional carry in that phase (`claw-top-stock.log`). The
stage7 authored vehicle positioning also failed to instantiate its native
actor, so neither setup is a co-op gameplay failure or a pass. A bounded focus
review stopped further setup expansion and required actual pilot effects;
the native edges above supply that evidence. Retain the raw failures without
adopting speculative claw changes or a new query/harness project.

Current ledger:348 items,113 passed/235 open (27 implementation gaps,
208 partial/unverified). Next is observed mounted rejoin camera follow and
original pilot presentation, followed by authored admission/exits and Chaser.
No complete campaign area or release is accepted. Native harness temporary
profiles are cleaned by the existing runner; baseline, logs and current peer
prerequisites remain for the active goal.

## Mounted rejoin camera and original Zero helmet (2026-11-02, E13)

`armor-camera-{windows,linux}` full native runs both exit0. In both rosters,
P1 stands at217 after rejoining, P2 drives the armor249 to272 and the actual
native camera follows121 to144 inside limits0..2048. This supplies the camera
evidence missing from E12; anchor1 alone was not credited as camera proof.

The mounted capture then demonstrates a real art defect:
`armor-native.ppm.mounted-0.png` shows Zero's full idle body above the cockpit.
Adapt X1's original helmet/shoulders presentation from source7f49250: X3 Zero
has no authored vehicle-pilot poses, so retain original pose0 rows44..63 and
anchor them to X2's native pilot head in groups6A/6B. Do not use the first
piece, which can be an arm. X2 unarmored punch pose0A uniquely splits its head
into adjacent8px tiles0/1; validate their original adjacency and treat the pair
as one mirrored head box. No replacement sprite, action cache or new state is
introduced. The existing NMI-latched body supplies the displayed update.

`armor-facing-{windows,linux}-result.json` both exit0 with the existing
fresh-process/reset/plugin tail. Both facings, seats and rosters run actual
native jump/dash/punch and active-punch rollback. Each roster compares434
original Zero helmet samples against434 independently observed native X OAM
head samples:868 Zero comparisons per OS, identical source pixels/facing,
maximum head-position error0/0px. Right/left dashes actually move in opposite
directions. The final focused run also measures stationary P1=217, P2 armor
240 to272 and camera112 to144 in both rosters/OSes. Its smaller prerequisite
starts before unrelated settled mechanics; these values are separate from the
earlier full-suite camera run, not changed acceptance thresholds.
`armor-pilot-fixed.ppm.mounted-0.png` shows the seated original helmet.

The first two OAM reference attempts fail before comparing Zero: live body
pose09 had already advanced while NMI still presented the preceding pose.
Their logs (`armor-pilot-windows`, `armor-head-windows`) are rejected reference
selectors, not gameplay regressions. A bounded focus review required using
actual submitted OAM; that correction passes Windows before opposite-facing
and Linux qualification. Routine successes are aggregated rather than logged
per sample. A split stdout/stderr punch line in the final Linux log does not
remove its successful native assertion, samples or exit0 result.

Final QA binaries, SHA256: Windows
`f4dfb6b212136e51f10453b5a8222485c2d03e229da2c15099f2bc422a90e3ea`;
Linux `2d68707a95a985e9dda247f1e8a1cefc984a57b6f9007ef8f5bd9d0bc3f705a8`.
Release, TRACE/REVERSE OFF, dummy AV and the same framework pins; ABI9 layout
is unchanged. Current grounded X-first Windows fixture remains37c8ae14 above;
focused Linux Zero-first fixture is now
`923984dc3856ed05452d43f4a54ae8824e917dc2e9ae190f16c729b94a8fe63a`.
Mounted snapshots beside the captures are prepared ABI9 component inputs,
not authored-route or peer-match results. Standalone TCP builds are still old.

OBJ-015 and OBJ-018 now pass. Current ledger:348 items,115 passed/233 open
(27 implementation gaps,206 partial/unverified). Next: authored Rabbit
admission, actual exit/destruction/pilot death and Ride Chaser (OBJ-013/017/
019/020), retaining the full remaining goal scope. No campaign area, natural
armor acquisition/fades, route, release or current network match is accepted
by this component qualification.

## Native pilot departure and rejected authored prerequisite (2026-11-02, E14)

`armor-exit-transition-windows-result.json` and `armor-exit-linux-result.json`
both exit0 with fresh/reset/plugin completion. Each of eight cases per OS
compares the same mounted state with co-op detached, then restored/attached.
Every original and co-op first Up+B departure occurs on update2: native
action06/02, pilot230/895, armor230/900 and cockpit clear, retaining HP5,
energy7 and team lives2. Each co-op departure passes actual rollback. This
qualifies that bounded exit subcase; the120-frame replay returns aboard in
both lanes, so it does not establish permanent escape, destruction or pilot
death. The earlier38-frame TCP sample was inconclusive because it missed the
transient departure. A proposed handler-visit positive-count requirement was
also rejected; direct per-update action/cockpit observations answer the actual
exit decision without extra routing/instrumentation. OBJ-017 remains open and
counts stay115 passed/233 open (27I,206U).

Final exit QA binary SHA256: Windows
`ad74d076886b473810c4cf9173965a912da9a79d71d61ef92345516de7dd0fc9`;
Linux `2177d7fa8a0fa8061afe12b5288e1d00cf8a519dd01324a53438215e95c5e681`.
Both use the unchanged60979f0 production implementation plus this regression,
Release/TRACE OFF/REVERSE OFF/dummy AV and the recorded dependency pins.

The actual standalone titles were also refreshed from60979f0, TRACE ON and
REVERSE OFF: Windows SHA256
`4939ce247021808402edfb44f48b217a1832984cba226aa54562a80124a419e5`;
Linux `24eeb087358a5db0902fad23a7bd9eaf43d8593bd3bf854665ac3eb1a1ba979e`.
The Windows TCP host successfully loads the mounted ABI9 component state;
the isolated `vehicle-native-profile` retains its mounted/after-exit captures,
input journal and save for ongoing work. Its original-loader breakpoint
attempt requires reverse-debug support and timed out; do not repeat that
setup in this build. Native QA targets were subsequently rebuilt with TRACE
OFF; the standalone binaries remain the TRACE ON builds above.

The existing native loader hook then reaches original stage1/checkpoint2,
whose five-entry directory begins that record at3200/256. Its protected
720-frame approach stops at3064/239, camera2816/256 with X bounds2816..2816
and no vehicle. `armor-authored-windows` is a rejected locked-room prerequisite,
not an authored boarding pass or a co-op failure. Its test prototype was
removed; raw logs and `armor-authored-rejected-fixture.patch` retain the exact
rejected setup. A bounded focus check stopped further checkpoint/debugger
expansion and redirected work to the successful first-departure comparison.
The invalid scratch TCP runner/job were removed; its small isolated profile
and raw failure logs remain useful evidence for the active goal. No owner
saves/settings or delivery folders were changed. Destruction/pilot death,
authored admission, Chaser and the rest of the full remaining goal stay open.

## Authored Ride Chaser admission and pilot controls (2026-11-02, E15)

OBJ-019 passes. Current ledger:348 items,116 passed/232 open (27I,205U).
The original stage7/checkpoint1 record is directory06:A4C5+$513: player
576/5360, camera512/5360 and vertical maximum5404. Its original event
29:ED49, type1/id35/sub40 at824/5520, creates the reserved kind1 Chaser
through00:F7E0 ->03:F5E8; original gravity settles824/5523. The supported
native loader is the only checkpoint prerequisite. Both seats enroll normally;
the test positions each prospective rider above the empty saddle and protects
HP. It never supplies a vehicle, graphics resource, occupied flag, mounted
action or success result in this authored lane. Full routes remain unverified.

`chaser-composed-windows-result.json` and `chaser-composed-linux-result.json`
both exit0, retaining fresh-process/reset/plugin completion. Both seats and
both roster assignments board in25 native updates, action2C and occupied40,
with anchor equal to the actual rider. The original read-only admission at
02:A108 now retries the living partner before restoring a miss;02:A12B adopts
the original successful seat. The vehicle root02:A000 receives that pilot's
mapped held/new actions before original controller consumption, sharing the
existing Rabbit ownership and pending-pass machinery. No extra world update
or new input-history cache is introduced. Native Chaser direction40 auto-drives
right; Left brakes. It does not turn around on opposite input.

Matched12-update lanes per case give neutral/other-seat/forward peak960;
rider brake512; rider Dash1536. Seat0 ends882/866/902 (forward/brake/dash),
seat1 ends828/812/848. The respective matched states differ in location; only
within-case lanes are compared. Other-seat Left+Dash+Fire matches neutral
vehicle motion/actions exactly. Each Fire lane produces12 own moving original
class24 attack-box samples, foreign0, plus1170 submitted opaque sprite pixels.
Actual firing/pilot rollback passes in all four cases per OS. Submitted Fire
pixels are not a composed-visibility claim or projectile-damage qualification.

The native bike is visibly drawn: masking only its resource/palette OAM pieces
without advancing simulation changes399/568/529/466 final composed pixels in
the four cases, identically on both OSes, with13 native pieces each. Foreground
pillars made its chassis difficult to interpret in the initial captures; the
composed comparison resolves visibility without a production graphics change.
Original X3 Zero uses the idle head/upper-body crop (rows44..75) anchored on
X2's native group0/poses68..6B head. The torso can be listed before the head;
the highest16px head is selected. Each roster has72 actual native X OAM and72
Zero comparisons per OS, exact original source pixels/facing, maximum error
0/0px. The former3px test failure compared live next-update positions and
unmatched slope poses. The corrected check reads the existing serialized
NMI-latched presentation context and keys independent native head observations
by the actual pose/facing; no error tolerance was widened.

`armor-v10-windows-result.json` and `armor-v10-linux-result.json` both exit0:
the affected Rabbit ownership/art path retains both facings across jump/dash/
punch,434 native X and434 Zero samples per roster, zero source-pixel differences
and0/0px position error. Mounted100-native-update Select rejection, actual P2
controls, P1 rejoin inventory and P2-owned camera remain passing. E14 exit
semantics are unchanged; destruction/pilot death and survivor variants remain.

Runtime ABI is now X2RS10 (pending admission may refer to02:A108 as well as
03:8156), preserving the same layout/core prefix and621094-byte snapshots.
The story-state reader is updated; old snapshot compatibility is not required.
Supported generated routing covers51 entries;02:A000 uses the existing native
interpreter fallback, while compiled02:A0F8 routes its admission through it.
Dependencies remain exactly the recorded framework pins. Release builds,
TRACE/REVERSE OFF and dummy AV were used for native checks. Native QA SHA256:
Windows260db7f7f8d1125516eae558ca945e9e9e6871d04b23d20a15de39fbdf99bb96;
Linux62d58ef88068467f23b7b7f7948feaeb76602bc5268daa7a700c422e6d30d6f0.
The build label is the older x2-coop-a8d797f; these exact source/binary records,
not that label, identify this qualification. Grounded v10 component fixtures:
Windows X-first7c7ec7285227000928e07a41ba2f006dd11913fae8d3e9fde4c713b19e3dc25b;
Linux Zero-firstc56e40a87013b76bfa463356414be0bf15d6f63eaca4ee2a3ccff26a766e82c6.
These are prepared current-build inputs, not actual peer-match evidence.

Rejected prerequisites remain in the small raw logs underbuild-coop-checks:
`chaser-boarding-baseline-windows` shows native kind1 P1 boarding26 versus
P2's120-update miss. Seeded candidate controls first worked but did not establish
authored graphics. Checkpoint0 approaches stopped at the rock barrier761/5071;
the240-update detached probe reached only321/5039 and does not prove the same
barrier. Teleports toward the lower/second event were rejected by checkpoint0's
native camera limits4892/maxX1024. These are invalid prerequisites, not co-op
passes or new runtime defects. Reading the original checkpoint1 record replaced
them. Same-PPU detached rendering rejected a HUD mask hypothesis; an additional
8-update detached native continuation retained sprite81/6F, group22/pose80,
tile60 and resources60/2F. The final authored composed check is decisive.

OBJ-020 route/terrain/crush/fall/exit, Rabbit authored admission, destruction/
pilot death, X-specific scripts and the rest of the full remaining goal stay
open. No vehicle network match, campaign area, release or owner visual handoff
is accepted. All scratch/captures/current ABI9/10 states remain inside the
existing ignored build-coop-checks workspace for the ongoing goal; no delivery
folder or owner saves/settings were touched. Standalone TCP titles still have
the previous ABI9 implementation and must be rebuilt before using v10 inputs.

## X-only leg capsule and native recorded demonstration (2026-11-02, E16)

SCN-010 passes. Current ledger:348 items,117 passed/231 open (27I,204U).
`capsule-final-reference-windows-result.json`, `capsule-final-windows-result.json`,
`capsule-final-linux-result.json`, `capsule-core-windows-result.json` and
`capsule-core-linux-result.json` all exit0 with fresh/reset/plugin completion.
The original reference uses the existing pure native execution option; co-op
uses the normal compiled routing on both OSes. The ordinary gameplay suite
covers controller/input, menus, combat, state rejection/restore and plugin
lifecycle after the change. Unchanged vehicle paths retain E12-E15 evidence.

The actual authored Dr. Light actor is class4D, root29:9300, initializer
29:930B. It chooses native capsule positions from06:D6F1 and upgrade indices
from06:D721: normal capsules are in native stages1/6/7/8, with stage7 position
7112/4802 and index3 (boots, bit08). Contact at29:942D calls08:D752 and tests
A/Z before its original one-shot at29:9433. Its native recorded-input FF
terminator reaches29:9679 (STZ1F63, then1F45/control cleanup). The stage11
Shoryuken eligibility branch also reads the actual player's HP; it is not
qualified by this normal-capsule result.

The fixture reuses native stage7/checkpoint2 loading, temporarily changing
only the private runtime ROM record06:A4C5+$532 player/camera position words
to7112/4760 and6960. Original actor records, bounds, inventory, upgrade flags
and demo results are never supplied. The31-byte checkpoint is restored
immediately after native loading; the source ROM is untouched. The native
arrival lands on an upper platform, so a position assist bypasses that obstacle
into the real pod after area acquisition. The co-op enrollment prerequisite
uses the original demo's observed clear lower floor7014/4831; the upper
platform correctly lacks enough Zero clearance. Dialogue, the single native
jump into the raised pod, grant and command stream all run normally. These
are capsule-interaction passes with a traversal bypass, not MAP route passes.

Both co-op roster assignments first place only Zero at the pod while X stays
away: the real actor remains waiting, no dialogue/grant starts and bit08 stays
clear. Either X seat then owns the original successful contact. Both OSes grant
00->08, begin the actual recorded demonstration and match its652-update
endpoint7014/4831, action00/02, despite local Left+Dash+Fire. Actual rollback
within the running movie passes. The partner also holds Select during the
movie; Zero remains alive and returns7046/4831 with HP5/energy7 and visibility1.
X remains native owner/anchor0 or1 as appropriate. The pure original reference
observes85 native armor-effect updates and2 visits to01:CDDC; normal compiled
co-op does not expose those internal observer sites, so its zero observer
counts are not used as a failed gameplay condition. Its real bit08 grant,
652-update stream, endpoint, role, inventory and rollback are the evidence.

Implementation reuses the existing NativePass to borrow living X for the
original eligibility routine, including its already-owned cull, and runs one
native capsule contact against X instead of retrying it on Zero. Only native
successful contact adopts X and suspends the living counterpart. Capsule
scenes remain owned until the real command terminator or native cull; current
native input words remain authoritative while1F63 is active, partner input is
not replayed and safe return waits for the actual end. Gameplay joins/withdrawal
are gated during recorded input. No new sidecar fields or layout growth were
needed: ABI X2RS11 adds explicit pending-X/capsule-scene semantics, same3018
core prefix and621094-byte full snapshots. Current-state parsing is updated.
53 compiled entries route through supported generated postprocessing.

Native QA SHA256: Windows
`6417a3f0e47bc1b87fb5896d98ad3c635a2422ee190bc7baec574722455f8849`;
Linux `bcfebbb2274d66fb29ac270a8753002decc01aa38d1d11c37689fac3ed072dee`.
Release, TRACE ON, REVERSE OFF, dummy AV, build labelx2-coop-db1eafa and the
unchanged framework pins identify this qualification together with the source
commit. Windows actual v11 original-movie fixture SHA256
`6507e399432ff11b125ad3d567bb8aef7f9793142b0089769131c6559b194ed7`;
Windows Zero-first co-op movie fixture
`f909d78b17fa20444cee7fc849959a54a39fe89d32a25a2980c8d48442d31de8`.
These are current-build component states, not actual peer-match evidence.

Rejected location/teleport/sweep probes are consolidated in the small existing
`capsule-{location,native,swept,protected,living,loader,pod,grant}-windows` raw
logs. The type2/id1C location was not the capsule. Instant camera positioning
missed normal area acquisition; sweeps inherited an invalid death-phase body
or failed clear-air prerequisites. A source-backed positioned native loader
replaced them. Dialogue then correctly waited for movement and a jump onto the
raised pod. None of those earlier setup exits counts as capsule acceptance.
An independent bounded focus check confirms SCN-010's scope and directs the
next case to real X withdrawal, Zero contact without a forced X return, then
safe X rejoin and actual capsule reuse. Fallen-X/death variants stay separate.

SCN-005 (broader character-correct story), SCN-011..013 (other capsules),
SCN-014 (Shoryuken), SCN-015 (other recorded streams) and SCN-016 (unavailable-X/
death/interruption) remain open. No campaign area, current network match,
release or owner playtest is accepted. Scratch and useful captures/states remain
inside ignored build-coop-checks for the active goal, with ordinary wrapper
profiles automatically cleaned; no owner saves/settings or delivery folder
was changed.

Standalone titles have now been refreshed from936b45c, ABI11,
TRACE ON/REVERSE OFF, labelx2-coop-936b45c: Windows SHA256
`ab8796d1f3fa90ebbfefe39fab130cb08224ff4730b7e9c1782dc07758895652`;
Linux `e458e1af4d6564e1e7608b0c829da9b1ea45ab667ae2782aca9dc8db9461d9b4`.
The capsule-v11-title-{windows,linux} result JSONs both exit0.


### Withdrawn X and safe capsule reuse (E16 follow-up)

`capsule-absent-release-result.json` (Windows) and
`capsule-absent-release-linux-result.json` both exit0 with fresh/reset/plugin
completion. With either roster, actual Select withdraws X after90 eligible
updates;120 actual Zero-only capsule updates leave X absent, the capsule
waiting, armor unchanged and1F63 clear. Actual Select rejoins X in one update.
The same native capsule then grants bit08 and completes652 recorded updates
to7014/4831. Holding Select on both seats during that movie cannot withdraw
either actor; living Zero returns7046/4831 HP5/energy7 and X owns the world.
Actual movie rollback passes. This is a bounded SCN-016 subcase, not its full
acceptance: fallen X, native fatal interruption and other scripts remain open.
Counts remain117 passed/231 open.

The initial P2-only withdrawal refusal was a prerequisite error: the loop
started holding Select immediately after natural enrollment, before its first
released-input update. Enrollment intentionally clears edge arming. One real
neutral update corrects the setup; no gameplay code or eligibility was changed.
Earlier failed capsule-absent/guard logs remain setup evidence, not regressions.
Production remains936b45c/ABI11. Native QA binaries (TRACE ON/REVERSE OFF):
Windows SHA256`167548b04a70ca7e153de1b1a335719eea5e90d6d8f4da1a095dc83731d31658`;
Linux `a0443b115d91dd68af61a04e80f1fa1361d9d242cd15467ee8512f8399353824`.
The brief independent focus check recommends reusing this fixture for the
native arm capsule next; interruption cases require a separately valid native
fatal prerequisite. No new harness or inventory is needed.


## Native arm capsule (2026-11-02, E17)

SCN-011 passes. Ledger:348 total,118 passed/230 open (27I,203U).
`capsule-arms-floor-result.json` (detached original),
`capsule-arms-windows-result.json` and `capsule-arms-linux-result.json` all
exit0 with fresh/reset/plugin completion. Both compiled co-op rosters reject
Zero-only contact, grant armor bit02 to X, preserve the original814 recorded
updates despite opposing Left+Dash+Fire, and finish1439/687/action00. Actual
movie rollback passes. Zero resists Select and returns1375/687, visible with
HP5/energy7; the world belongs to X0/1. Production remains936b45c/ABI11; no new
runtime fix was required. Unchanged core gates reuse E16.

This fixture uses the actual stage8 class4D/native actor and original checkpoint0
record06:A4C5+$58F. Its private runtime copy changes player/camera positions
and extends camera X maximum from1024 to1792 to acquire the arm room. Retain
that temporary record through the120-update native arrival before restoring
all31 bytes: the original camera initialization reads it after the stage mode
first becomes4/4. Source ROM, actor records, upgrade state and movie stream are
untouched. Co-op enters at the observed original endpoint1439/687, then places
only the relevant player into the actual1480/658 capsule. Original dialogue,
raised-pod jump, native01:CDDC grant and recorded terminator are real. These are
interaction passes with explicit room/traversal bypasses, not MAP route passes.

Rejected prerequisites: capsule-arms-reference restored the temporary record
before camera initialization, leaving the capsule unacquired; capsule-arms-arrival
fixed camera loading but placed arrival at1382, which fell to800/native death.
The successful detached floor setup observed an814-update movie ending1439/687;
that actual endpoint supplies the cooperative standing prerequisite. No failure
of either rejected setup is claimed as a co-op regression.

Accepted arm QA binaries, TRACE ON/REVERSE OFF, labelx2-coop-936b45c:
Windows SHA256`9f2c20bb0c3c70275d25a092b0ad36eadfa3d54d705dfe88a82b1ed2fad913ec`;
Linux `94ac97fb9073d8124c94d9506d333f70d214f6d1ae49ef6d0e3023791d043918`.
No production changes, dependency changes, title rebuild, release, actual peer
match or owner handoff is implied by these native component checks.

The same fixture has measured detached-original head and body grants:
`capsule-head-reference-result.json` and `capsule-body-reference-result.json`
exit0. Head grants01,713 recorded updates, endpoint3744/1441; body grants04,
765 updates, endpoint1551/1183. Their exact endpoints/durations are now asserted
in the existing native test. Cooperative rosters/OSes are ready to test; SCN-012
and SCN-013 remain open until those actual checks pass. Death/fallen/interrupted
scripts, secret Shoryuken, weapon-get streams and broader story remain open.


## Native body capsule (2026-11-02, E18)

SCN-012 passes. Ledger:348 total,119 passed/229 open (27I,202U).
`capsule-body-reference-result.json`, `capsule-body-windows-result.json`,
`capsule-body-commands-windows-result.json` and `capsule-body-linux-result.json`
all exit0 with fresh/reset/plugin completion. Both compiled co-op rosters/OSes
keep Zero-only contact idle, grant bit04 to X and match the original765-update
recorded demo to1551/1183/action00 despite opposing input. Actual movie rollback
passes. Living Zero returns1519/1183, visible with HP5/energy7, and X owns the
world. Production remains936b45c/ABI11; no new gameplay fix was needed.

The original stage1 class4D is at1600/1154. This fixture reuses checkpoint0
record06:A4C5+$1AF with private player/camera positions and camera Y maximum1024
instead of760. Hold that private record through actual arrival, then restore
all31 bytes. Native arrival settles at1551/1247; co-op enrollment is positioned
at1551/1183 before Zero-only eligibility and actual X entry at the pod. These
position/camera-bound bypasses do not set the actor, dialogue, upgrade result,
demo state or terminator, and do not establish MAP traversal acceptance.

Final Windows body QA SHA256
`36b9af7af53813b0d083fc6aea39645cf30d5e44bb2d0913ae5fb71d33b10523`;
Linux `85ed84b0ffe417301e0ce214e210d7eb7241431f783e65d1bfd3f30d79135494`.
Both use TRACE ON/REVERSE OFF, labelx2-coop-936b45c. The Windows command observer
also records131 native command entries/hashfe6e323a5b120c3c for both rosters;
that extra observation is not claimed as a detached-body trace comparison.
Unchanged core/production gates reuse E16. No peer match, release or owner
playtest is implied. Head capsule SCN-013 remains open while original/co-op
native command sequences are compared; display totals alone vary by setup.


## Native head capsule and exact command comparison (2026-11-02, E19)

SCN-013 passes. Ledger: 348 total, 120 passed / 228 open (27 I, 201 U).
`capsule-head-final-reference-result.json`,
`capsule-head-final-windows-result.json` and
`capsule-head-final-linux-result.json` all exit 0 with fresh/reset/plugin
completion. Both compiled co-op rosters/OSes keep Zero-only contact waiting,
grant bit 01 to X, reach the actual recorded-input terminator and finish at
3744/1441/action00. Actual movie rollback passes. Living Zero returns visible
at 3776/1455 with HP 5 and energy 7; X owns the world. No runtime change was
needed; production remains 936b45c / ABI11.

The stage6 authored class4D capsule is at 3744/1426. Reuse original checkpoint2
record 06:A4C5+$497, with private player/camera positions only. Arrival and
co-op enrollment use 3842/1455; the original camera bounds remain intact.
Restore all 31 record bytes after native arrival. Then use actual Zero-only
contact, position X into the real pod and perform the native raised-base jump.
These position/route bypasses do not set contact, dialogue, grant, demonstration
state or terminator. This is capsule interaction acceptance, not MAP coverage.

Early original setups observed 713 then 604 displayed updates; adding the
same 120-update idle interval as the Zero-only prerequisite observed 602.
Co-op observed 611 (X first) and 612 (Zero first). Those varying totals do not
by themselves identify a changed script. The small observer at the existing
29:9660 entry checks the native command index, countdown and action bytes
(actor offsets 3B..3E), rather than adding another harness. It records exactly
54 entries and FNV-1a64 `75c4d49b3befd619` in the detached original and both
co-op rosters on both OSes. Observer counters are restored around the actual
rollback exercise so replayed observations cannot inflate or change the trace.
The final test asserts that exact original trace, grant and endpoint, together
with the real native terminator and counterpart checks. Leg/arm/body retain
their exact 652/814/765 display-count assertions.

The failed timing-only head runs are preserved as prerequisite/measurement
history, not claimed gameplay regressions. The bounded independent focus
check directed one frozen prerequisite and command comparison, then completion
of body/head consolidation without further wait/position tuning; applied.
Display totals remain explicitly recorded for REL-012. Different prepared
world histories and instrumented checks do not establish matched production
throughput or an attributed performance regression. Performance acceptance
stays open; command fidelity is not presented as performance proof.

Final head QA binaries, TRACE ON/REVERSE OFF, label x2-coop-936b45c:
Windows SHA256 `8f4d8780b5e4139522ed2381603dd5da4a57aaff617fd59815b5b6b4d7d8b82a`;
Linux `9ce5ae976c170be2c58de9426fb1177f0494193d4458d7d41481d3db74d5e31d`.
All four normal capsule rows SCN-010..013 now pass. Secret Shoryuken acquisition
and use, other recorded streams, unavailable/fallen/death cases outside the
bounded leg variant and broader story remain open. No current peer match,
release, owner QA or delivery mutation is implied. Existing standalone titles
remain the current accepted 936b45c production build; test-only changes do not
require another title build.


## Ordinary weapon-get demo applicability and password handoff (2026-11-02, E20)

Candidate decision: X1-style ordinary weapon-use recorded demonstrations are
source-backed non-applicable to X2's native stage-clear result flow. Do not
invent an X1 demonstration or transplant its addresses/pool rules. SCN-015
remains open for secret-capsule handling; no acceptance row is removed or
count inflated. Ledger remains 348 total, 120 passed / 228 open (27 I, 201 U).

The original ROM's D2 dispatch at 00:9785 uses table00:978A: normal gameplay4
is00:98D6, clear countdown8 is00:99E8, and password10 is00:9A0D. The complete
00:99E8 handler decrements native D6, continues world/map through00:CE73/D25A,
and on the normal NTSC countdown completion writes D2=10/D3=0. The other
hardware branch is the original PAL/reset handling, not a weapon demonstration.
00:9A0D dispatches the native password substates (9A36/9A47/9B56/9B9A/9BB4).
No weapon-specific result/demo branch is hidden in this common handoff.
Existing E08 first-victory checks cover all eight genuine weapon awards and
next-stage availability; this result-path qualification reuses the actual
stage2/class23 encounter to resolve the native demonstration question.

`weapon-password-matched-windows-result.json` and
`weapon-password-matched-linux-result.json` both exit0 with fresh/reset/plugin
completion. Reuse the live native boss, set only its one-HP kill prerequisite,
and let an actual native projectile earn the award and result. The focused
case skips already settled nonfatal boss-damage scenarios. Both rosters use
world anchor1 (Zero in X-first, X in Zero-first), and each has a detached native
reference restored from that same encounter. Every lane transitions at clear
update775 to4/8,842 to4/10/0,843 to4/10/2 and903 to4/10/4. At1199 it shows the
actual password, native player pools cleared,1F63 zero and co-op projection
suspended. Native1F45=7F during beam-out is not a recorded capsule/movie flag.

The entire342x224 password RGB frame matches its own original reference:
X-first FNV-1a64 `5647552b5d6e7809`; Zero-first `9b629b7232ce451e`, identical
on both OSes. Both native preparations have upgrades00/hearts00/weapon20/
special00, yet different valid native password pictures. The initial reused
X-first reference wrongly rejected Zero-first on both OSes. Restoring an
independent original reference for each encounter fixes that comparison;
no native/co-op gameplay change was made. Original PW variance is not a
co-op regression. Actual password-state rollback passes in detached and
co-op lanes. Actual Start finishes the native result continuation; the
existing next-stage loader checks genuinely earned weapon selection by both
players and original lives/roster behavior.

QA binaries, TRACE ON/REVERSE OFF, label x2-coop-936b45c:
Windows SHA256 `204538f049fce669c67498b10b51e6e71ff346813591b569816d10ec096a3b83`;
Linux `32b61025a3341bd820e2a3de71883731ebaaf5f584c4417334603d87d9d116ac`.
Production remains936b45c/ABI11; only existing native test observations/checks
were added. Password states/images remain in ignored build-coop-checks with
other ongoing evidence; wrapper profiles are automatically cleaned. No owner
saves, settings, source ROM, dependencies or delivery folders were changed.

Next concrete transport decision: inspect actual Zero-owned native stage-clear
beam-out after D2=8 suspends gameplay projection, compare the original imported
Zero animation/art and correct any demonstrated substitution. LIF-016 and
SCN-004 already track unfinished departure/arrival visuals; do not count password
success as their acceptance or expand the inventory. Secret Shoryuken,
fallen-X/native fatal scripts, full campaign/online/owner QA and packaging
remain open.


## Preserve Zero through native stage-clear beam-out (2026-11-02, E21)

Fixed a demonstrated wrong-character rendering path in
`d7e7f1029f1c2b10aca9ea594fb78ffd3607ce35` on feat/x2-coop. Native stage-clear
D2=8 suspends co-op controller/pool projection, but its action1A still visibly
moves the player through departure. The old code removed the imported Zero
plane for60 visible updates and fell back to the native X drawing path.

A small presentation-only condition retains the current living Zero owner's
plane in this exact suspended native beam state and reuses the existing
D49C->D4A6 skip for the unwanted native X sprite. Original X3 Zero assets render
the actual NMI-latched native poses/coordinates. X2's direct formation keys
3E,3F,40,41,42,3D and flight3C match the original Zero source keys also used by
X1's MmxZeroSwapPose at7592a20. Idle0 remains Zero during the native preparation.
Native action, motion, world cadence, result/controller ownership and pools
continue normally. No new transport phase/cache/state machinery, imported
asset, mapping alias or schema growth was introduced; ABI stays11.

`stage-departure-windows-result.json`, `stage-departure-linux-result.json`,
`stage-departure-p1-windows-result.json` and
`stage-departure-p1-linux-result.json` all exit0 with fresh/reset/plugin
completion. Default approach naturally gives the final doorway to P2; delaying
P2's right input for32 updates lets P1 enter it first. Both use the actual native
door and boss, with no ownership-result assignment. Thus Zero is tested as
both P1 and P2, with X as the corresponding two native control cases, on both
OSes. Each Zero case has60 visible suspended updates,60 exact original source
pixel/latched-placement matches, pose mask7F (all seven original beam poses),
and actual rollback during formation. Across both seats/OSes that is240 matched
Zero samples, with no coordinate tolerance. These are rightward boss-approach
cases; no broader facing/transport contract is inferred.

Native password pixels still match each detached reference, actual password
rollback/Start continuation passes, and genuine weapon/lives/next-stage checks
remain correct. P2-entry password hashes retain E20's5647552b5d6e7809 and
9b629b7232ce451e; P1-entry preparations givea0e165928d3ae852 and659bf25d394987c2,
again identical on both OSes against their own references. Controller/pool
projection stays suspended during the beam; other native X result paths retain
normal rendering. Unchanged capsule, vehicle and core contracts reuse accepted
evidence rather than repeating their checks.

Initial art/beam filters covered actions1E/18 and missed the actual action1A.
The complete67-update clear window (stage-exit-window-windows) established the
60 visible dropped-plane updates. The bounded focus audit directed resolving
that specific candidate and stopping narrower filters and broad transport-state
design; applied. Useful before/after states/images and raw logs remain in the
existing ignored scratch; no separate evidence pipeline was added.

QA binaries, TRACE ON/REVERSE OFF, older test labelx2-coop-936b45c with this
exact new source: Windows SHA256
`7c89b9c4a5a3d5dcf54e1ef638c63bb908290dfaa097108693d197737e44c429`;
Linux `ecdea50de1d47e7807ae2f4346d2c8f6f51798377530645c429005951c5c6201`.
Standalone titles are now rebuilt fromd7e7f10, labelx2-coop-d7e7f10,
TRACE ON/REVERSE OFF; both stage-departure-title result JSONs exit0:
Windows `b060909e99970a9770747c24951361d7f5ec97dbdbf0f47be3e946f23dac659e`;
Linux `b34ded9ffc6d95671943edb17cf4a50feaa9fa2a3321d9dbdad3045ffd919796`.
These are current workspace builds, not a release, actual peer match or owner
QA handoff. Source ROMs, native saves/settings, dependencies and delivery
folders remain untouched.

Ledger stays348 total,120 passed/228 open (27I,201U). This fixes native owner
beam rendering; LIF-016's voluntary departure/rejoin and SCN-004's counterpart
transport remain unfinished. It does not complete their broader art/timing,
fall/death, audio, campaign, online or release acceptance. Next concrete damage
decision: use the known authored arm-room pit to measure the native fatal
transition and survivor/life ownership, rather than assume all native deaths
clear HP in the same way as the already accepted enemy-hit case.


## Real pit fatality with a living survivor (2026-11-02, E22)

DMG-009 now passes on Windows/Linux for either victim in both rosters.
The existing stage8 arm-room fixture positions ordinary living actors above
an actual empty gap at1392/616, with the survivor on the floor at1439/687.
No death, status, award or retry result is written. Native camera Ymax is544;
the actual stock player reaches HP0 at1392/800 on update44, action08/02.
The earlier hypothesis that this pit sets action0C while retaining HP is
rejected by that original-game comparison.

Two actual co-op defects were reproduced before the fix. A partner fell to
Y959 after180 updates with HP5 and ALIVE status because its private body never
ran the camera's native fatal tail. The world owner instead reached native
HP0 but remained ALIVE while the global main loop entered4/6, stopping its
living teammate. The existing paired terrain/controller settlement happens
before this later native camera hit.

Production fix919bf8f preserves the source signed predicate y >= Ymax+256 and reuses the
actual00:E0EA..E0FA damage tail, including08:DBDF, for an eligible private
body. It restores the balanced caller atE0FB and settles fatal HP before the
original00:990E main health gate can stop the party. It does not replay the
shared camera/world update. Existing native contact continuation storage
retains this borrowed call; ABI12 permits its exact ownership/entry, with
unchanged state size. Old snapshots are intentionally rejected. Script/menu/
victory/demo guards retain native ownership.

Both authored-pit-qualified-windows-result.json and
authored-pit-qualified-linux-result.json exit0, including fresh-process,
reset and plugin gates. Each co-op victim matches the original fatal update44
and Y800 exactly. The other seat becomes world owner and moves1439->1432;
the game remains4/4 with lives2, even after120 further updates. Holding Select
for90 updates cannot revive the fallen seat or spend a survivor life. Actual
rollback across the fall/handoff and with the settled fallen victim produces
identical canonical state. The floor/gap collision observations are retained
in the same raw logs. Native saves/settings and the original ROM are untouched.

QA binaries, TRACE ON/REVERSE OFF, labelx2-coop-d7e7f10:
Windows SHA256 d54c9d26c664cb27513e0809ad131c41f7f316203e04de82c24f26b7b2dead6e;
Linux 1809e2cbd8678baccc07bc728e2b14aa4b158e29ff74551e36d8c6e7bd1b3898.
All four pit-regression-capsule-{core,absent}-{windows,linux} result JSONs
exit0 with fresh/reset/plugin completion. This covers the affected shared
continuation/ABI and active X-only capsule ownership/rollback paths. Unchanged
vehicle contracts reuse accepted evidence. Standalone titles still contain
the previously qualified E21 source pending this damage batch refresh.

The brief independent focus check confirmed this concrete candidate is aligned
and directed extending this same authored gap to sequential/overlapping
fatalities, observing actual per-victim sound/orbs, one native retry life and
rollback. Do not add fixture locations or redesign transport before measuring
that behavior. DMG-010/LIF-013/VIS-013 remain open; immediate FALLEN settlement
is not proof of native death presentation. NAT-013 suspended-call captures,
other hazards, safe lower-route recovery, full campaign and actual online peers
also remain open. Ledger348 total:121 passed/227 open (27I,200U).


## Preserve both native pit death countdowns (2026-11-02, E23)

DMG-010 now passes its native sound/orb/retry contract on Windows/Linux,
using the same authored arm-room gap as E22. The direct original action0C
observations are08:A691 for its sound0F command and08:A6E3 after a genuine
class0E orb allocation. No sound/orb/death/retry result is installed by the
fixture. Native A63F/A67D/A6F7 retain their actual30-update startup, countdown
and six eight-orb bursts. The original reference produces one sound and all48
orb allocations over211 updates after its real fatal fall.

The initial authored-pit-effects-windows run fails as intended: each X-first
single victim emits zero sounds/orbs, and all six paired cases retain only
the last victim's one sound/48 orbs, even though their one-life retry already
works. Immediate FALLEN settlement cancels the earlier victim's native
controller. This is a measured missing presentation, not an inferred defect.

The fix retains each extra fallen body's original action0C timer and runs
that native routine once per world update, under explicit borrowed ownership.
A narrow fallen-context projection does not enable ordinary controls/joins.
Native seven-byte freeze flags are restored after each extra death pass, and
its final global completion writes are bypassed. The canonical last victim
alone retains native global completion/retry authority. The earlier victim's
countdown survives a later fatality, including through the native4/6 mode.
The camera, world actors, native effect pool and team life still update once.
No replacement sound, orb art, timing schedule or new effect allocator is used.

ABI13 appends nine bytes for the active and per-update death masks and native freeze
shadow. The existing continuation stores guest registers and exact entry;
decode validates fallen ownership and rejects impossible anchor/phase masks.
Old snapshots remain intentionally rejected; native SRAM is unaffected.
Five existing action0C entries now use the established native routing path,
for58 routed entries total; generated sources remain ignored. The context
unit check preserves ordinary fallen/absent rejection and verifies the
restricted death projection cannot revive or select a living/absent seat.

pit-effects-final-windows-result.json and
pit-effects-final-linux-result.json both exit0, including fresh/reset/plugin
completion. Across both first victims, both rosters, and gaps0/10/100 between
fall starts, every paired case reports sounds1/1 and orbs48/48. Each spends
exactly one life (2->1), naturally restarts/enrolls both players, completes
the original arrival, and both actual Right inputs move their own body.
Actual rollback at two overlapping countdown/orb windows produces identical
canonical state. Each single victim also emits exactly its original one
sound/48 orbs while the survivor remains in4/4 without a life charge; Select
cannot revive it. E22's exact update44/Y800 fatal boundary remains satisfied.

Both platforms agree on paired retry timing:626 updates for simultaneous
falls,592 for10-update spacing, and596/597 for100 spacing (roster dependent).
These are functional original-controller observations, not a runtime frame-time
qualification or a proven attributed performance change. REL-012 stays open.
The test excludes discarded rollback timelines from observation counters.

Production commit b21b662990871b37451f48b421390f822c91e538 is frozen.
Both death-core-capsule-{windows,linux} result JSONs exit0, combining existing
core controller/menu/combat/native-fatal-retry checks with the actual X-only
capsule and active movie rollback. Fresh-process/reset/plugin gates complete.
Restricted-context/controller component tests also pass2/2. Both final
pit-effects-validated-{windows,linux} results exit0 against the stricter
malformed-phase guards, including every overlap rollback and exact burst count.
No unchanged vehicle or campaign suite was repeated.

Final qualified QA binaries, TRACE ON/REVERSE OFF, older labelx2-coop-d7e7f10:
Windows SHA256 4c81b1175dd4347bf428bfb33d724d63601a89d266937238029e4dba5f435097;
Linux 7f095cf0f4abfc074f8857bc37945252dffe853230ff6d596333f51b437393ac.
Both standalone titles are rebuilt fromb21b662, labelx2-coop-b21b662 with
unchanged TRACE ON/REVERSE OFF. Both pit-title configure/build result pairs
exit0. Windows SHA256 f1cba4e610ee19a5b9934ad0e32f2b2ab56e7b7d6b5987b7f4475edb17b05f3c;
Linux 2716fd6c4fa093ac3aaf28ba935eb65f8c2816e2f6ca7dd28e12e87a441d7ca3.
These are current workspace builds, with no visible owner launch, release,
actual new peer match or replacement in a delivery folder. The original ROMs,
owner saves/settings and dependencies remain unchanged. Raw logs and selected
ongoing states/images stay in the existing ignored build-coop-checks area;
automated wrapper profiles are cleaned automatically.

Ledger348 total:122 passed/226 open (27I,199U). LIF-013 remains open for
complete per-character death-body presentation and other fatal causes;
VIS-013 still needs original rendered orb pixels/emitter colors. This does
not claim those art checks, active current-build peers, suspended-pass coverage,
full campaign/performance, owner QA or release acceptance. The focus review directs the next rendering decision to the existing visible
enemy-hit floor fixture: compare composed character death-body/orb pixels and
emitter colors while the survivor moves, including actual rollback. The pit
body is below the viewport; more offscreen pictures or count-only pit cases
cannot qualify that visual contract. Reuse the existing setup, with no new
fixture-location search.


## Retain visible fallen Zero's original death body (2026-11-02, E24)

Fixed a separate demonstrated rendering gap after E23. Reuse the existing
stage1/class17 actual enemy-hit setup, supplying only the two-HP prerequisite.
Its genuine native hit leaves Zero fallen at373/872 while the surviving X
continues. The visible-death-windows baseline exits1: all16 on-screen native
death-body samples have no Zero plane. The first is screen233/112 under
camera140/760, native/original Zero pose51. The survivor moves293->304;
actual rollback already matches. This is visible gameplay evidence, not the
offscreen pit's body or a mere registration/actor-count check.

The renderer previously rejected every FALLEN actor. A narrow condition now
allows original Zero's existing body compositor for native action0C, phase0/2,
while its actual native body0E visibility flag remains set. Existing imported
X3 graph, pose, palette, facing, placement and animation state do the rendering.
No new animation/asset, death timer, controller behavior, state/cache or ABI
change was introduced. ABI stays13 and its control eligibility stays fallen.

visible-death-fixed-windows-result.json and
visible-death-fixed-linux-result.json both exit0 with fresh/reset/plugin
completion. Both Zero seats each produce16 exact original X3 pose-pixel and
latched-placement matches per OS (64 across the four cases), with no missing
plane or tolerance. Visible-state actual rollback matches. The live X moves
293->304/305, fallen Select still cannot revive, native team retry spends one
life and both safely return under their original controls. Original native X
uses the corresponding living control seat in these cases.

The composed342x224 before/after P2 frames differ in398 pixels, all inside
x254..286/y86..130 around the previously missing Zero body; every other pixel
is identical. The actual saved frames were visually inspected. This verifies
the body reaches the composed frame, beyond comparing its extra-object plane.
Windows/Linux fixed frames are also compared directly per seat. Useful first
frame states/PPMs and PNG encodings remain in existing build-coop-checks;
automated profiles are cleaned. No desktop game window or speaker audio was
used, and owner saves/settings/source ROMs remain untouched.

QA binaries, TRACE ON/REVERSE OFF, labelx2-coop-b21b662:
Windows SHA256 b817a0e5a59ebad1b6278979b2bb6905bef41386bc4397162e3c3323c16d0a3e;
Linux 337f68f0fca7543511741ee005b47966bf496197310aaec939ccc8fb31fb47dc.
Production fix f08d90cce19ecf6dde5a4494a507fb0841ec3ef4 is committed.
Both current standalone titles are rebuilt fromf08d90c with labelx2-coop-f08d90c,
TRACE ON/REVERSE OFF; both zero-death-title configure/build result pairs exit0.
Windows SHA256 8587f14890af1955abd7c97d3c0f0374ec5704e28cd814de4a70e32cddee7a4f;
Linux 236836997159f8e368b67d069e0b898633031a01f94bfaa944b3487562ab014d.
No visible owner launch, delivery replacement or release was made. The unchanged
E23 pit/core/capsule/state gates are reused; this change affects only the stated
fallen Zero presentation predicate, exercised by the new visible check.

Composed fixed frames match Windows/Linux byte-for-byte per seat. SHA256:
P1 a786b2321906b9f28b18eb67a5a4bf2a316f042e6a54d4a8591d1b074abf3129;
P2 b06187c0f31c55b80b43a001faecdbfade47c9b04ade99fa0f159d5337c3d48f.

Ledger stays348 total:122 passed/226 open (27I,199U). This fixes a measured
visible single-victim Zero body case. Full team-death owner/body presentation,
native X's fallen body, rendered orb source pixels/emitter colors and other
fatal causes remain LIF-013/VIS-013. Do not count this bounded visual fix as
their full acceptance. Next use the same visible contact setup to evaluate
those original body/orb contracts; no new fixture search or pit-count matrix.


E24 follow-up preparation: the same visible-hit helper now also targets full
team death in the working test-only change. The first team-death-windows run
has zero on-screen samples and is rejected as a visual prerequisite, not a
measured rendering defect. The updated prerequisite lets the native camera
settle for32 neutral updates with both actors safely alive before the same
actual fatal hit. E25 below records the framed result and qualified source fix. At that
preparation point the standalone titles contained qualifiedf08d90c. No new fixture location or count inventory.


## Preserve original Zero in full-team native death (2026-11-02, E25)

The framed full-team setup confirms another actual rendering defect. Both
actors first remain safely alive with HP16 through32 neutral updates; the
original camera reaches165/760. Their actual class17 enemy hit then kills
both at372/872, with no death/result flag writes. Native mode is4/6, ownerX,
Zero is FALLEN in action0C/0, body0E is1 and screen191/112 is visible. All31
eligible Zero samples lack a plane in team-death-framed-windows. The earlier
zero-sample setup remains rejected as a prerequisite, not a gameplay defect.

The source fix retains Zero's existing compositor in native4/6 while a team
wipe suspends live co-op. It also skips the canonical native X body when the
actual death owner is Zero, using the same established native draw exit as
E21. Retail still advances its body pose while private live animation stops:
the final Zero-owner case has native pose51 but stored live Zero pose0.
Rendering therefore uses the verified original6C native pose keys for that
death sequence, retaining the imported original X3 pixels/placement. No new
asset, animation graph, timer, control path, state/cache or ABI is added.
ABI stays13; native controls and retry authority remain suspended/original.

team-death-final-windows-result.json and
team-death-final-linux-result.json both exit0, with fresh/reset/plugin
completion. In each OS the original single-victim cases retain16 exact
samples per Zero seat. The full-team cases retain31 when Zero is the extra
fallen actor and30 when Zero owns the native death: no missing/wrong source
pixels or latched placement. Across both OSes,186 samples cover the two
single-victim and two team roles. Actual visible-state rollback and native
one-life retry/safe reenrollment pass in each role.

One interim30/31 result was a probe artifact at its rollback boundary: state
restore intentionally clears host overlays. Re-rendering the restored frame
before inspecting it resolves that sample. No native phase/visibility rule
was weakened to improve the count. The production predicate still requires
native action0C, phase0/2 and its real visibility flag.

The composed extra-Zero before/after frame changes388 pixels, confined to
x214..245/y84..127. Its overlap with the original X body is the actual shared
fatal contact. The final Zero-owner frame visibly retains original red Zero;
frames were inspected. Both team-role frames match Windows/Linux byte-for-byte:
P1 SHA256 aa905ee78b8b48d93fb7f7ae1a0e8d4518287191dba86822a3ead01643e7b377;
P2 6849e19c8eecb8367ca05664db8e2f40e23540621e10f55795324b58c7fa574d.

QA binaries, TRACE ON/REVERSE OFF, older labelx2-coop-f08d90c:
Windows SHA256 368f8832ef607bfd8f8a02bc3543e0d09e794fceeabc147c0721b939a06fbec8;
Linux 5a7e491ee2c3c853041488a3d1b28bc5bbd9c6d4efc2b9c4a3d6964112e536d1.
Current standalone titles remain qualifiedf08d90c pending a consolidated
rendering-batch refresh. No owner launch, actual peer match, delivery or release
was made. Owner saves/settings, source ROMs and dependencies are unchanged;
existing raw evidence is retained and disposable QA profiles auto-clean.

Ledger remains348 total:122 passed/226 open (27I,199U). Native X's extra/fallen
body, original rendered death-circle art/emitter colors and other fatal/lock
variants remain LIF-013/VIS-013/RES-016. E25 closes these measured Zero body
defects without claiming those broader acceptance items. The X1 G052 reference
uses per-orb emitter tagging and a tint in its custom renderer; X2 must reuse
its existing native renderer/extra-object facilities rather than port an
entire custom renderer merely to copy that detail.


E25 title refresh completed: both death-body-title configure/build pairs exit0,
from production9a656601fa535d27206d1e781b5770f47e577413, labelx2-coop-9a65660,
TRACE ON/REVERSE OFF. Windows SHA256
11300635a9438882ab4a6cfbad737eeadc293272472572650354c50faf235357;
Linux 6a716d1afa857c5bc5a16132e8342adcfa3e1e2a0a9912394eb65aa4a32051e7.
These standalone titles predate E26 below. No owner launch or delivery change.

## Keep native X death graphics through the full original controller (2026-11-02, E26)

The existing stage1/class17 actual enemy fatality confirms stale native X
CHR: native-x-death-windows-result.json exits1 with16/16 visible samples at
pose51 but uploaded-pose cacheA4 still25. The native draw predicate also
excluded every fallen X. Only HP2/position are prerequisites; original enemy
contact causes death. The initial fixed run reused the baseline screenshot
prefix, so the raw baseline log survives but no before-image is claimed.

Replace E23's late action0C-only trampoline with the existing full08:9430
player controller for an extra corpse, retaining its original CHR epilogue.
The new explicit DEATH partner mode never maps live input or changes its
previous input history. It supports a living survivor and a fallen final
native owner during team retry. Shadow/restore the same seven shared freeze
flags around the extra controller and bypass only its nativeA71C global
completion/music stop. Remove the late trampoline and four now-unneeded hooks.
The original final victim still owns the single retry/life cost. Draw visible
fallen X through its native sprite path; skip Zero's native X CHR upload even
while team-death suspends live co-op, preserving imported Zero presentation.

ABI14 rejects old snapshots intentionally, with unchanged payload size.
Decoder guards explicitly validate the suspended corpse controller/draw,
fallen statuses and death mask, and reject the retired contact pass6/7.
The controller component tests cover both rosters/owners, living/fallen primary,
recorded-input flag, unchanged corpse actions and balanced caller restoration.
Context/controller ctest passes2/2.

native-x-controller-windows-result.json and native-x-death-linux-abi14-result.json
both exit0 with fresh-process/reset/plugin completion. Each X seat has17
visible samples at original pose51/cache51, stale0 (68 across both OSes).
Zero retains17 exact imported-body samples per single-victim seat and31/30
for its extra/native-owner team-death roles. Actual rollback and native one-life
retry pass. Composed X frames were inspected and match byte-for-byte across OSes:
P1 SHA256492678c341aad52a94d1912e5d15b336fd60ddc974163c90a12fa7c2d3f09cc8;
P2 0e9cb0ee3563d2d8a3b02104212bcac24cd3753a2630349d256d2d43c5d839e2.
These establish the observed X body/upload case, not rendered orb colors.

Both authored-pit-effects-{windows,linux}-abi14 result JSONs exit0: all existing
both-roster/first-victim/delay0/10/100 cases retain sounds1/1, orbs48/48,
one team life, real return controls and overlapping-state rollback. Both
death-core-capsule-{windows,linux}-abi14 result JSONs exit0, including core
controls/menu/combat/current-build state and the original X-only capsule grant,
recorded demo, withdrawn-X wait/rejoin and active-demo rollback. Unchanged
vehicle/campaign matrices were not rerun. These are functional gates, not
built-runtime performance evidence.

Qualified QA binaries (TRACE ON/REVERSE OFF, labelx2-coop-9a65660):
Windows SHA2563617d8ee3fc7435a71056a28b75a93c6bf3f33b68306824d785641b3273d4476;
Linux fdff455223befd24222f5c7677d4654b6780582ecf83aaab6514de3b64eda9b6.
Standalone titles still contain the above qualified9a65660 pending the next
consolidated refresh. Source ROMs, owner saves/settings and dependencies are
unchanged. Muted/dummy automation preserves desktop focus; existing raw logs,
selected states and images remain in build-coop-checks, profiles auto-clean.
No release, owner-facing launch, actual new peer match or delivery replacement.

Ledger stays348 total:122 passed/226 open (27I,199U). LIF-013/VIS-013/RES-016
remain open for rendered circle/emitter colors and other fatal/lock variants.
The bounded focus review identifies a concrete full-controller risk: shared
locks may early-return before its corpse timer. Next use one real authored
Heart/Sub Tank acquisition overlapping active death, checking living-player
pause, continued corpse countdown, correct lives and actual rollback. Do not
add more body-cache probes, general instrumentation or broader flag shadowing
without demonstrating a failure. Native event tables and the existing
checkpoint/visible-enemy setups are sufficient prerequisites to reuse.


## Freeze both players during authored Heart/Sub Tank locks (2026-11-02, E27)

Apply the bounded focus review's concrete next action using existing native
checkpoint positioning and current-build rollback checks. Original stage1
29:D69A is item0B/sub1 at1008/597; stage2 29:DBEF is item05/sub40 at2168/575.
The original loader, event allocator, terrain, contact, awards and lock cleanup
run normally. Only private checkpoint player/camera fields/bounds bypass route
traversal, and the original ROM bytes are restored before qualification.
Fatal subcases position one victim below its actual native pit plane, bypassing
descent/terrain only; the original fatal hit creates HP0/FALLEN. These are lock
checks, not new pit-route acceptance. Source ROM files are unchanged.

A real Heart Tank lock initially leaves its living partner moving in88/89
locked observations (upgrade-lock-windows). Applying the native global1F2B
freeze to secondary controller/terrain/owned-actor eligibility fixes that case.
Expanding to the other collector reveals two further concrete defects:
upgrade-lock-seats-windows has no grant/lock when only P2 touches the heart;
Heart item0B was omitted from existing collector ownership. Include it in the
same native overlap/owner projection used by other pickups. That gives the
real16->18 grant, but upgrade-lock-collector-windows exposes88 moving updates
in the ordinary primary when P2 collects. A global freeze must pause that world
owner too, while retaining the collector's native forced hold/restore animation.

Add a primary-paused controller mode bit: retain caller/input history and use
its existing balanced native epilogue before handling the secondary. Skip
ordinary primary terrain during that same native lock; allow the actual forced
collector's native controller. Park other live actors and owned loops through
the existing freeze eligibility. The extra fallen controller keeps priority,
so its death timer still runs and its existing seven flag shadows restore the
ongoing acquisition lock. No synthetic return frame, timer, grant, life/status
write, new state field or generic scene classification is introduced. ABI14
and payload size stay unchanged. The component check covers unchanged primary
actions/history and a balanced paused return for both rosters/world owners.

upgrade-lock-both-windows-result.json and upgrade-lock-linux-result.json exit0,
including fresh-process/reset/plugin tails. Each OS runs16 cases: actual Heart
and Sub Tank, both rosters, either live collector with a living counterpart,
and either teammate fallen. Across32 cases, every living position stays fixed
through the lock despite held Right. Heart locks last89/90 observations and
raise shared maximum16->18 with original heart bit1; Sub Tank locks last81 and
unlock the real shared reserve80 while keeping maximum16. Each fallen timer
changes through the actual lock; lives stay2/2, fallen stays fallen and native
mode remains4/4. Actual rollback inside each real lock matches canonical state.
Both upgrade core/capsule result JSONs exit0: original menu/combat/refill/state,
X-only capsule grant/demo/withdrawn-X wait/rejoin and active-demo rollback retain
their prior acceptance. Context/controller ctest passes2/2.

Qualification setup corrections are retained honestly in raw logs. Restoring
checkpoint bytes before delayed player initialization first produced no heart;
keeping the private position prerequisite through arrival resolves that. The
upper heart room contains no loaded damaging enemy. An early purported Sub
Tank selection (item11) was rejected by source inspection: that item uses the
door controller, whereas actual Sub Tanks use item05/01:DA9E and01:DBF6's
reserve grant. An above-plane pit position can land on stage2's lower floor,
and that room's enemy contact did not kill both seat cases. The final native
pit-plane placement bypasses those prerequisites without writing any fatal
result. None of those rejected setups is credited as a gameplay defect/pass.

Qualified QA binaries, TRACE ON/REVERSE OFF, older labelx2-coop-9a65660:
Windows SHA256e91762f597649fbc4b2868a47d823620157f3bd2dc6e46dcddd60317c05e7a7f;
Linux 9dda55eac66fed47ac1d5fccbcfcdd6e2b06727a852073bfb81c94764379b95d.
The consolidated E26/E27 standalone refresh is complete from production
075b06c02e825d222230414bb6aeb547af6279f0, labelx2-coop-075b06c,
TRACE ON/REVERSE OFF. All four upgrade-title configure/build results exit0.
Windows SHA25636783d013290d790a054ff976acc6eae24ad13dddf6ee2d904102470eb879654;
Linux 362b822c23735fa7bbdc34c65a5ca901eba1016485c86ff11c72691979cb59a0.
These are workspace titles, with no owner launch or delivery/release change. Automation uses dummy video/audio and isolated
profiles; raw evidence stays in existing build-coop-checks, disposable profiles
auto-clean. Owner saves/settings, source ROMs and pinned dependencies are
unchanged. No owner launch, release, delivery replacement or new peer match.

RES-016 passes its authored special-lock contract. Ledger348:123 passed/225
open (27I,198U). RES-015 ordinary airborne refill/floor/landing remains open;
RES-008 still needs the full shared actor/HUD acquisition contract, and RES-009
still needs each Sub Tank's persistence/menu use. LIF-013/VIS-013 rendered
circle art/emitter colors and other fatalities remain open. Next resolve the
ordinary airborne refill contract with the existing native pickup check, then
return to original rendered orb/emitter colors. No extra inventory or harness.


## Qualify ordinary airborne refill freeze and native landing (2026-11-02, E28)

Extend the existing native pickup check only under
MMX2_REFILL_AIRBORNE_PROBE=1. Reuse the established stage1 visible enemy-floor
area (293/872 and261/872), let original terrain settle both actors into grounded
idle, then hold the noncollector's actual native Jump for four updates. Require
its real airborne flag, smaller worldY and upward velocity before initializing
the same original large-health descriptor already used by E02. Original item
initialization, contact, +8HP refill, lock, cleanup, gravity and landing run
natively. Positions, initial HP/inventory/protection and the item descriptor
are preparation; no lock, refill, landing or success result is written.

The first spawn-corridor setup ends its short jump before refill begins, so
its frozenY equals floorY despite zero locked movement. That is rejected as an
airborne prerequisite, not a runtime freeze failure. A subsequent check also
had the vertical-speed sign wrong. Original00:D9C8 subtracts speed fromY,
so upward speed is positive. The final check uses that source-backed predicate,
the original grounded-idle/held-jump setup already used by air combat and the
existing visible area, without weakening the actual freeze/landing criteria.
No further production change is needed beyond E27's qualified075b06c.

refill-final-{windows,linux} result JSONs both exit0 with fresh-process/reset/
plugin completion. Both collector seats and rosters pass on each OS (8 cases).
Each noncollector stays12 pixels above its original floor for all33 native
locked updates, with zero X/Y movement. Collector0's partner freezes899 above
floor911 and returns911; collector1's partner freezes867 above floor879 and
returns879. Both then resume native physics, land without any below-floor
sample and remain alive. Active native-refill rollback and release/resumed-
physics rollback match. The actual original pickup still heals only its
collector by8 HP, with the other HP/inventory and shared lives unchanged.
The noninstrumented core/capsule/upgrade gates from E27 are reused because
production and ordinary existing test paths are unchanged.

Qualified QA binaries, TRACE ON/REVERSE OFF, labelx2-coop-075b06c:
Windows SHA256189a6c723916b29e877c8dcd9198464ef8b070495204bc1d002deac1e8e4ed2e;
Linux e4d9eb36dbbb7783eac127c70a6e459c8e932698e0a2d64e9ba0460dd3bb2dd7.
Current standalone titles are the above E27 production075b06c pair; this
check-only extension does not justify another title rebuild. Muted automation
uses disposable isolated profiles, which auto-clean. Necessary raw logs and
selected existing states/images stay in build-coop-checks. Source ROMs, owner
saves/settings and dependencies remain unchanged. No owner launch, new active
peer match, release or delivery replacement.

RES-015 passes. Ledger348:124 passed/224 open (27I,197U). Keep RES-007/008/009,
LIF-013/VIS-013 circle art/emitter colors, campaign/online/owner/release gaps
open under their actual contracts. Next make the smallest rendered orb/emitter
comparison in the existing visible fatality helper, then implement/qualify its
concrete result using native/extra-object facilities. Do not add another
location inventory, count-only pit matrix or general renderer/harness.


## E29: Native death-orb art and emitter colors

Production/test commit03e5b4d4621623762fe65ca91623210ed04a77b6 fixes the
original blue Zero death circles using X2's original actors, OAM, VRAM art,
movement and retirement. Allocation08:A6E3 tags the emitting character in
unused effect byte02; original00:DB5C clears it on retirement. The native
class0E handler never consumes that byte. Original X1 commit9cf5f28 supplies
the exact blue-to-red ramp transform, preserving neutral highlights.

Native Cx4 enqueue00:D42A captures each original sprite body;00:D291 resets
the pending list and reads its native frozen camera6621/6623;00:D2AA commits
the completed list. Display metadata advances only at the actual native
OAM DMA7E:2073 (original08:8073 copied with08:8000 to7E:2000). Unconditional
NMI sampling is rejected: body physics can lead its queued sprite at update91,
an unfinished list can lead completed OAM during team death, and original
NMI deliberately skips OAM uploads on lag frames. Current matching reserves
X and Zero's native slots in original order and uses existing extra-object
RGB15 planes immediately before tagged Zero slots. It leaves native OAM,
actor allocation, timers, sounds and life accounting intact. Normal play uses
the original buster ramp independently of X's weapon; full-team death tints
live native CGRAM. A fixed ramp is rejected at update192, where the original
palette is entirely7FFF: its three remaining red pixels incorrectly outlive
the native white death flash.

The existing visible real-enemy fatality helper now observes256 frames in
each of six scenes per OS: single X/Zero in either seat and both full-team
rosters. It holds alternating actual directions for the survivor. An independent
existing native sprite decoder resolves original bounds/pixels. Every visible
queued Zero orb must retain its own matched surface, every changed composed
pixel must be the exact X1 tint within original orb art, single X stays
unchanged, and restored host-composed frames are exact after real rollback
at updates40/80. Tags are muted only in the saved host presentation cache for
the native blue reference; actual WRAM/CPU/results remain untouched. A bare
draw after rollback is rejected as a test prerequisite: the normal host
CaptureSimulationFrame reinstalls the existing widescreen provider and
restores the whole frame exactly, including gutters.

orb-fade-{windows,linux} build/result JSONs all exit0. Each OS records3275
red planes and107735/108211 exact tinted pixels for the two single-Zero seats,
with181 actual survivor-moving frames apiece; both single-X scenes remain
unchanged for all256 frames. Full-team Zero-native ownership records3297
planes/42362 exact tint pixels. Extra Zero's2620 planes produce zero changes
where original native X occludes them; this is preserved native ordering,
not evidence that an occluded Zero circle was visible. All six selected
character/seat/team PPMs are byte-identical across OSes. The selected single-
Zero frame was also inspected visually. Direct rendered sequential-death
body/orb overlap remains open in LIF-013; E23's allocation/sound/delayed life
results alone do not establish that broader visual contract.

orb-core-, orb-pit- and orb-lock-{windows,linux} result JSONs all exit0,
reusing existing core/capsule, overlapping/sequential actual pits and authored
Heart/Sub Tank lock gates with fresh-process/reset/plugin tails. No new test
locations, general renderer or dependency changes. Current-build ABI15 saves
pending/completed/displayed orb metadata and cameras (304571 runtime bytes);
old disposable states are intentionally rejected. The canonical simulation
prefix remains unchanged. This is not a new active online qualification.

Qualified QA SHA256: Windows384402567e48a0da4c3c87d448a9d7461d1a4f8ddada9f18e5f637cb4d4f219b;
Linux2867701af8e2587ba0135ee4145401c5167bcb5871163e2b7d94c9d5020314eb.
They used the preexisting x2-coop-075b06c label with the above actual candidate
source; label changes do not supply gameplay evidence. Both standalone titles
are refreshed to source03e5b4d, labelx2-coop-03e5b4d, TRACE ON/REVERSE OFF;
all orb-title-{windows,linux}-{configure,build} JSONs exit0. Windows executable
SHA256560a9c6f03a11e75a31a71951d639d20926163ef75eae6c1055958c7ab05674a;
Linux37d7334a1edaab15554ae75547ff1de6d5a00b84adb3e99ba2f4d778e8e46d71.
Automation remained muted with disposable profiles that auto-clean. Necessary
raw logs and selected current states/images remain in build-coop-checks.
Owner saves/settings, original ROMs and dependency pins remain unchanged.
No owner-facing launch, release, delivery replacement or new peer match.

VIS-013 passes. Ledger348:125 passed/223 open (27I,196U). LIF-013 and the
remaining campaign, original animations/combat, online and release contracts
stay open. Reuse these checks; do not grow another orb inventory or renderer.


## E30: Native bike sequence7B and original Zero introduction

Source462d5b5044a24b34ec6b7d27b4df264183cc2c6e identifies sequence7B at
original08:A8E1 in action5A's native stage0 bike choreography. Its original
X2 graph uses poses68/6A/69. These are vehicle presentation, not an invitation
to alias an unrelated X3 full-body animation. X3 has no authored Zero bike
graph: retain X2's original bike animation and use the existing X1-style
original imported Zero idle helmet/shoulder crop. The strict generic map
therefore remains121 resolved graphs; the explicit pilot presenter handles
this case. Do not count an invented graph alias or source-only resemblance
as a qualification of the eleven other sequence items.

The existing original intro/vehicle-art comparison supplies the decision.
intro-rider-baseline-windows records523 original X rider samples with stock
and co-op arrival both691 updates, but Zero submits no helmet. Local control
is intentionally suspended during the intro, which previously also suppressed
Zero's art. The first broader rider check incorrectly included the script's
jump-off-bike poses and is rejected as a prerequisite, not a vehicle failure.
The candidate keeps original imported Zero animation active during this
specific suspended script, uses the pilot crop for riding (including native
pose6C), and draws the original full body for its jump and native action0
release. Bike CHR remains native; full-body Zero cannot upload/draw a
substitute X. Gameplay geometry, camera, native input script and results
remain original.

Plane-only checks are insufficient: an actual composed capture still shows
X's native helmet over the added Zero helmet. The fix uniquely matches the
native head slot/coordinates and temporarily hides that one OAM word during
scanout, using the title's existing HUD save/restore pattern. It inserts the
imported helmet at that native position/order and restores original OAM
after drawing. No engine API, ROM arrangement rewrite, new renderer or state
ABI is needed. It also retains the approved four co-op HUD columns/badges
through the intro rather than showing an X badge on Zero's ride.

intro-final-{windows,linux} build/result JSONs all exit0. Each OS checks523
native X rider references and673 original Zero script samples (523 rider,
150 full-body jump), plus the normal-body control release. Original source
pixels/facing and native pilot alignment pass. Stock and co-op, both rosters,
finish at691 updates: player4016/655, camera3936/512, action0/0. Every checked
scanout restores all256 OAM words exactly. At update120 in both rosters,
actual eight-update rollback futures and the entire host-composed restored
frame match, including widescreen gutters. Both selected character PPMs are
byte-identical across OSes; the final Zero frame was inspected with its
visible red helmet/yellow hair, native bike and correct HUD badges. These
current images use the existing intro-native-baseline-windows.intro-c0/c1
capture prefix; Linux uses intro-native-linux.intro-c0/c1. The qualified
source/result identities above distinguish them from the earlier baseline.

intro-core- and intro-chaser-{windows,linux} result JSONs all exit0, reusing
the existing core/capsule, real vehicle controls/art and fresh/reset/plugin
paths. Both-seat/roster Chaser regression retains original rider pixels:
72 native/72 Zero samples per roster per OS, max alignment error0/0. Together
with E15 this qualifies both pilot roles. The new jobs omit obsolete netplay
exports and keep their images separate from old fixtures. Unchanged component,
pit/death-orb and native special-lock results are reused from E27/E29 under
their exact scope; no new peer session, campaign route or broader story/dialogue
acceptance is claimed.

Qualified QA SHA256: Windows1ab5d4a35364058ebe8daf6a4ff9096948ef131581cedcd3e6cc24fa8ae03c84;
Linux99dff4d5382757f9e0b90dceaa3b85c406e9181f749cc0f2c47eb94bd1e62ab7.
Those QA binaries have the prior x2-coop-03e5b4d label with the actual tested
source462d5b5. Both standalone titles are refreshed to source/label462d5b5,
TRACE ON/REVERSE OFF; all intro-title-{windows,linux}-{configure,build} JSONs
exit0. Windows executable SHA2566170c489d1f955e9d422771b38e387b742fb9415ca82dff0b5d49d27f78375e9;
Linuxf3a3c8c77629328769cc54946597697b98360557b258c37bd9012141a1839f04.
ABI15 stays304571 bytes. The helmet selection is rebuilt from current OAM
for each draw and is never serialized as a guest mutation. Muted disposable
profiles auto-clean; necessary raw logs/current images remain in
build-coop-checks. Original ROMs, owner saves/settings and dependency pins
are unchanged. No owner-facing launch, release or delivery replacement.

ZER-015 passes through the original vehicle-specific presenter, not through
a fictitious generic graph mapping. Ledger348:126 passed/222 open
(26I,196U). Remaining vehicle/crash/exit graphs and all other individual
sequence contracts stay open. Next resolve actual native Giga Crush and
Shoryuken ownership/use and their original Zero adaptations using X1's
existing source as reference; do not disable an ability merely to remove an
unmapped graph. X1's committed zero-port.md explicitly adapts Zero's native
Hadouken presentation from original forward-firing/recovery art.

## E31: Native Giga Crush charge belongs to its recipient

Source5fe1a3722ffbf58957ceea9c0a80e0916ef2a39e fixes the ninth native energy
word,1FCA/1FCB, which was outside the previous sixteen-byte private window.
All nine low14-bit charge values are now personal; the native highC000
availability/inventory bits remain shared. Native08:D981 requires body
armor and excludes ordinary enemy-body contact from charging. Its increment
table is06:B0E6 (CPU data bank06), with class0 projectile absorption worth
0400. The first enemy-body fixture reduced HP but did not charge; that
rejected prerequisite is not evidence of a charge leak.

The corrected baseline uses the existing authored contact scene and a free
original projectile slot at1318..1518. Only its active descriptor, class0 and
position are seeded. Native02:D643 initializes its collision, damage4,
animation and group;02:D671 performs the actual movement/contact/absorption.
Armor and initialC000 charge are assisted prerequisites. No HP, damage,
absorption or charge result is written by the test. Baseline recipient0
changes both players toC400/C400 after HP16->13, demonstrating the leak.

giga-private-{windows,linux}-{build-result,result}.json all exit0. Both
rosters and both recipients pass on each OS (eight native cases): only the
recipient becomesC400, its counterpart staysC000, and both retain shared
availability bits. Each charged case also passes the existing actual
save/load/rollback comparison. giga-core- and giga-orb-{windows,linux}
result JSONs exit0, retaining the existing core/capsule/menu/weapon/lifecycle,
original death-orb art and composed rollback checks with fresh/reset/plugin
tails. giga-components-build-result.json exits0 and existing context and
controller component tests pass2/2 (Testing/Temporary/LastTest.log).

Context codec advances7->8 and runtime codec15->16. Current-build runtime
state is304579 bytes, context2778, player1385 and canonical simulation
prefix3031; existing observation offsets are updated. Older disposable
states are intentionally rejected. Native persistent saves are unchanged.
Qualified QA SHA256: Windows1cc17d6bbba9665ce9a41a14ef4877e378ae511ac5a4ada18dbc1e8482992dd4;
Linuxa6424e2421208081cabdf5c8246e29b836c116f4b34d90db2d12173d834489d9.
Those binaries retain the previous462d5b5 label with the actual tested
source5fe1a37. Both standalone titles are refreshed to labelx2-coop-5fe1a37,
TRACE ON/REVERSE OFF; the Windows/Linux Giga title configure and build result
JSONs all exit0. Windows executable
SHA256ebf97ca5cd209ee35349f690e9c93c5d6933e6f1993a104a3005af08d2e16e54;
Linuxf371e4a5cf189551a0b5493e98a11d83d695cee65142bd8508ec489d96563183.
Automation remains muted, temporary profiles auto-clean, and necessary raw
evidence stays in build-coop-checks. No owner-facing launch, release, delivery
replacement or new online match. Original ROMs, owner settings/saves and
dependency pins are preserved.

WPN-029 passes. Ledger348:127 passed/221 open (26I,195U), sixteen items closed
since the goal's111-pass baseline. WPN-030..032 remain open for native casting,
consumption/input locks, shared-world/boss response and character-correct
presentation/audio. ZER-013/014 identify native Giga graphs79/7A but still
require their original Zero adaptations; no generic graph alias is fabricated.

## E32: Complete native Giga casts and serialize competing requests

Source7e82c5b833c205539ca28d472166fd33e48c6a0d fixes two actual defects.
The original Giga controller raises1F2B during its full-screen effect, but the
refill guard parked that same controller, leaving action58/state02 stuck after
319 active updates. Keep the native action58 controller running while ordinary
counterpart movement/owned objects remain held. The initial count-only return
check was insufficient; the final check requires actual action exit and both
native locks to clear. Pressing both weapon-cycle buttons was also a rejected
selection prerequisite: normal native R cycling selects Giga.

Simultaneous native Fire originally starts both controllers and raises1F4F to2.
An active-effect-only guard prevents the second controller but is rejected
because both meters have already been spent. Native08:B837/B8C6 spends charge,
B915 queues body87:20, and C520 consumes that request on the following update.
Reserve the existing queued request too, in original controller order. Filter
only the waiting Giga user's mapped Fire held/edge action and pending request;
retain its charge and other controls. A fresh Fire after release starts that
player's own cast. No new owner field, serialization format or engine hook.

giga-accepted-{stock,cast,dual}-{windows,linux}-result.json all exit0:4 original
single-player cost references and24 co-op casts cover both rosters/seats,
native04/05 cost branches and competing requests. Actual native06:AF3A costs
3800; the optional08:B89D half-cost path still costs1C00, so both empty a full
1C00 meter. The original controller confirms that result; an earlier inferred
0E00 remainder is a rejected expectation, not a co-op regression. Co-op casts
finish naturally after235..237 observed active updates. Only the caster's
meter empties; its counterpart retains1C00. The native hold blocks counterpart
movement and Fire with free original projectile slots, then independent movement
and buster Fire resume. Insufficient charge cannot borrow the counterpart's
meter. Active effect, returned control and waiting-player startup all pass the
existing actual eight-update rollback comparison. Armor/energy/positions are
assisted prerequisites; native selection, Fire, spend, locks and return are real.

giga-accepted-{core,lock}-{windows,linux}-result.json all exit0, retaining the
existing core/capsule/menu/weapon/lifecycle and actual Heart/Sub Tank lock cases,
with fresh-process/reset/plugin tails. Unchanged E31 context/controller tests
are reused. A brief existing-helper focus audit required the missing blocked-
Fire check and stopped unnecessary walking/per-update success logging; the
final native projectile-pool check and bounded control-return setup apply it.
QA SHA256: Windows3d6f6bd641d1cdb12b44e5e899686e8710d6c37d9b5e8671549a05a5df6441d1;
Linuxd0bb1b67cf9d4f1ae90789a85357034dba478c7f2520d7e56eb63fe578e347e1.
QA retains label5fe1a37 with the actual source above. Both standalone titles
are refreshed to labelx2-coop-7e82c5b, TRACE ON/REVERSE OFF; all
giga-cast-title configure/build JSONs exit0. Windows executable
SHA256c449266be732305e964423a2b82bc908226c6ea7dd6875db1d1de8ab912638f1;
Linux83e96f80b45eb2a975c8ef6a3f29bdc6d713f91334ed87191794364a09ffdb91.
ABI16/context8 and native persistent saves remain unchanged. Automation is
muted; disposable profiles auto-clean, necessary raw evidence remains in
build-coop-checks. No owner-facing launch, release or delivery replacement.

WPN-030 passes. Ledger348:128 passed/220 open (26I,194U), seventeen items closed
since the goal baseline. WPN-031 still needs actual world-damage/boss-response
comparison; WPN-032 and ZER-013/014 still need original Zero Giga presentation
and relevant audio/rendered replay. Single effect ownership alone does not
qualify native damage, and this functional gate does not qualify the art.

## E33: Native Giga world damage and counterpart height-map floor support

Sourcead183955e4b32104b9e827fff03792050f8c9187 qualifies WPN-031 against
actual native targets, not a damage simulator. The existing authored enemy
and eight normal boss setups compare detached original single-player with
each co-op caster and simultaneous requests, both rosters on Windows/Linux.
All144 casts (36 original references,108 co-op) retain the original terminal
HP, sampled HP decreases and retirement outcome. One native effect completes;
actual active-effect/result eight-update rollback matches. Target HP, damage,
immunity and victory flags are never supplied. Armor/charge and player
positions are assisted prerequisites. Sampled HP decreases are observations,
not an assertion that each sample names an individual native damage call.

| Native target | Original HP loss: X-first prerequisite | Zero-first prerequisite |
| --- | ---: | ---: |
| Authored enemy11 (decimal17),1 HP | Retired | Retired |
| Stage1 parent3B | 2 | 2 |
| Stage2 parent23 | 2 | 2 |
| Stage3 parent1E | 1 | 2 |
| Stage4 parent38 | 1 | 1 |
| Stage5 parent34 | 2 | 2 |
| Stage6 parent1D | 2 | 2 |
| Stage7 parent35 | 1 | 1 |
| Stage8 parent3C, captured early phase | 0 | 0 |

Both OSes match this table; every co-op case matches its own original
prerequisite. Native phase/immunity differences are preserved, not forced
to uniform damage. Unrun fortress/other-phase coverage remains explicit in
MAP/BOS/STY; this is not full campaign acceptance. The shared enemy AI,
timers, scheduler and allocations remain outside the repeated owned passes.
E32's competing-request reservation keeps one full-screen effect owner.

Stage8 initially blocks before Giga: the canonical door returns P1 alive at
frame756,3899/1471,HP5/energy7, then P1 dies in the pit at frame780,3899/1540.
Both OSes reproduce it. Static terrain is empty under the players; the owner
receives native support2C:04 while its counterpart does not. Changing the
return offset to the owner's position also fails and is reverted. The actual
floor comes from class45's height map:05:87AF/87CC reads6B00 plus1F57 and
applies player Y/support. Its actor builds/advances the shared floor once.
Repeat only that pure original player helper for the living counterpart,
preserving the original caller registers/return and native height response.
The existing serialized solid continuation now recognizes87AF; ABI16/context8
and state size stay unchanged. Regeneration routes the compiled05/85 helper
through the existing native interpreter boundary. Single-player stays original.

The fixed stage8 checkpoint retains both living players and resources, then
matches original Giga immunity in all cases. height-floor-final-{core,stage8}-
{windows,linux} result JSONs all exit0. Core/capsule/menu/weapon/lifecycle checks
pass; the existing full stage8 gate completes actual boss damage, defeat,
original award08/weapon10, zero life delta, result/next-stage selection and
rollback with fresh/reset/plugin tails. The final tagged QA SHA256 is
Windows804f69a64e86b88ebd4cb39248629ddb883a2e1b9c6aef058765a9dc891852d3;
Linuxf32dfbf0e2e549f5d8309478ad4b8c926f696a68251c8a87fd702313b1c2be02.

Exact matrix evidence: giga-target-{world,boss1..5}-{windows,linux} all exit0,
QA Windows4456950be2fafa669f5c2bc9ec4b72618cb5219d55fd0ab6b5a95aae2e2f28fe,
Linuxa0a62c05531d92cf98b9af57ec908570e3cf76ad2bb79dc4d36ccd9a01350889.
giga-ready-boss{6,7}-{windows,linux} all exit0, QA
Windows38044cdfc8482087addda05ee48c9ab07dfa01b968d8c037bb7052e8077fe1ec,
Linux2c37b6eb640739e11a9602b060a742ffa8c1b4143ea309ad9ca250e964fcee2c.
Those used product7e82c5b. The native damage paths are unchanged; the seven
boss prerequisites contain no class45 floor actor, so its new helper is inactive. Stage6's native intro needs24/25 fresh R cycles;
clearing its input locks is not used. giga-height-floor-{windows,linux} all
exit0 on the actual candidate product, QA
Windows4658a755b424d67d2fcdfd554d20911b759041dfca5d2ff7e9a4e5d05a48f69b,
Linuxaed36f9c69884f1ac38a98a0bba78962cb93274aee898064844da8b07bd8142a.
The only later test edit removes failure-only diagnostic dumps; successful
comparison paths are unchanged. Earlier failed setup/position experiments are
retained as rejected prerequisites/candidates, not passing gameplay evidence.

Both current standalone titles are refreshed to labelx2-coop-ad18395,
TRACE ON/REVERSE OFF; all height-floor-final configure/build JSONs exit0.
Windows executable SHA256f45c1664a7b9079ab3e4d4593599762109e005c34ab6f43398fe4065e8b59fd2;
Linux98f58e88908364765fd844ced3ccb06be468e275b3a92ce431b0d24e916bab91.
Muted disposable profiles auto-clean. Necessary raw evidence remains in
build-coop-checks; owner ROMs/settings/saves and dependency pins are unchanged.
No owner window, release, delivery or new peer session. A bounded focus audit
confirmed the finite damage comparison and directed disposition without an
expanded matrix; the stage8 failure was fixed rather than bypassed.

WPN-031 passes. Ledger348:129 passed/219 open (26I,193U), eighteen items closed
since the goal baseline. Next address the known unmapped original Zero Giga
presentation in ZER-013/014 and WPN-032, using the existing X1 adaptation
reference and imported original X3 assets; do not fabricate graph aliases or
count mapping alone as rendered acceptance.

## E34: Original Zero Giga burst and recovery presentation

SourceHEAD closes ZER-013/014. The native graph requests79 (08:9E6A) and7A
(08:A06C) have no exact X3-X graph equivalent. Follow frozen X1 7592a20's
Hadouken adaptation precedent, documented in zero-port.md: use original X3
Zero30 forward burst and34 recovery. These are explicit visual adaptations,
not exact aliases. Native X2 Giga events/timing and original MMXZERO7 imported
records remain untouched. The strict map now resolves123/133:100 exact,
20 X3-X keyed bridges,1 landing adaptation and2 Giga adaptations. The explicit
vehicle presenter for7B remains separate; other unmapped contracts stay open.

The existing native Giga gate now checks Zero in both seats and both native
facings through ordinary direction/fire inputs. Before the mapping fix,
giga-art-native-baseline-windows fails because the native cast has no valid
Zero animation and the body disappears. The earlier zero-sample probe used
body6F as a graph ID; that is the animation base, so it is a rejected test
prerequisite. The corrected probe reads the latched presentation context and
original Giga state, without overwriting native animation/facing fields.

Both OSes pass938 visible body samples each, including all original burst
poses82..85. Every128x128 RGB15 body plane matches the imported pose at the
latched position/facing. Each OS captures8 original composed frames: both
seats, facings and phases. All8 Windows/Linux PPM pairs are byte-identical.
Actual eight-update rollback at each capture retains the whole composed
buffer exactly (16 graph-capture replay comparisons across both OSes).
Visual review of giga-original-art-review.png confirms original Zero remains
visible in the native effect, with correct facing and no substituted X body.
This does not establish full native screen-effect/audio fidelity; WPN-032
remains open with that limitation.

All giga-original-art-{windows,linux}, giga-original-art-core-{windows,linux}
and giga-adapter-import-check result JSONs exit0. Six ROM-backed importer
checks retain independent frozen X1 byte parity, malformed/source/cache
protection and a direct original-X3-directory oracle for adaptations30/34.
Existing core/capsule/menu/weapon/lifecycle checks and fresh/reset/
plugin tails pass. Tagged QA retains the previous display labelad18395 but
executes source7f1f8f41390f5dfe4bbe87044035597b35dad7ff: Windows SHA256
25ea406b7906a326816c8e048e69a34de7535f285b26fde0d887b04dc333b866;
Linux03ccf76a52cd61886d947559dba248d912a6a1207f3712450a3101adffa093f4.
No runtime/context fields or ABI16/context8 sizes change.

Both standalone titles refresh to labelx2-coop-7f1f8f4, TRACE ON/REVERSE OFF;
giga-adapter-{configure,title}-{windows,linux} result JSONs all exit0.
Windows executable SHA256
5e88d55721b8db5ef8a1fd9eae065a8864b946cd1eeeb5ccf60ba53de03f7061;
Linuxf332a122fd131385e8dc106bd716861d21370a7f2b17b17a8f2695e7122a8d4c.
Necessary raw evidence remains in build-coop-checks; disposable profiles
clean automatically. No owner-facing launch, release, delivery or new peer
session. Owner ROMs, saves/settings and dependency pins remain untouched.

Ledger348:131 passed/217 open (24I,193U), twenty items closed since the goal
baseline. WPN-032 full native effect/audio and the remaining individual Zero
contracts require their own evidence; do not treat these two graph passes as
campaign, release or online acceptance.

## E35: Absent Start ownership and real-provider Unicode donor reload

Test sourced3c0b51 qualifies IMP-010 and LIF-009; product7f1f8f4 is unchanged.
The existing native withdrawal gate now tries32 held Start frames from each
absent seat in ordinary gameplay, then in its survivor's original pause menu.
Absent Start cannot enroll/open/take/close the menu. The survivor alone opens
and closes it; absent HP, weapon, energy and enrollment remain unchanged.
Both absent seats and both rosters pass on Windows/Linux (8 combinations).
The fixture restores its actual withdrawal snapshot before positive rejoin.

The real launcher resource gate copies the verified X3 source into its own
wrapper-owned disposable profile, under a UTF-8 filename containing U+96EA
and U+1F680. The Windows fixture creates the file through wide stdio; Linux
uses its native UTF-8 path. The real resource provider verifies its original
hash and retains the Unicode source path after commit. Repeated plugin reset/
activation imports it for both roster settings, boots and enters native
stages, auto-enrolls both actors and demonstrates isolated P2 movement.
This covers the actual provider/session path, not just extractor argv.
No owner source or settings file is renamed/modified; the copied ROM is removed
with its TemporaryDirectory profile after the fresh/resume wrapper finishes.

unicode-donor-{windows,linux} and menu-unicode-final-{windows,linux} result
JSONs all exit0. Final combined core/capsule/menu/weapon/lifecycle and
fresh/reset/plugin checks pass. QA retains display label7f1f8f4, executes
test sourced3c0b51 and unchanged product7f1f8f4. Windows executable SHA256
4ad7233b0a8029f6f627df965df96edaae44ccb48cbc5dcef381e7dd020a0d76;
Linuxa4fca1df420e5f62387b34dc5e13e42105f2e0d9b6f646c00053ba181b610bd6.
Standalone titles and ABI16/context8 remain those qualified by E34.

The bounded focus audit stopped generalized visual-mask/audio-harness design
and directed one frozen original/co-op native Giga comparison using existing
audio_trace. giga-native-pair-windows and giga-native-radius-windows exit0.
These preliminary captures use unchanged product7f1f8f4 plus the test-only
capture path subsequently committed in d3c0b51; their intermediate QA binaries
were not retained, so they are diagnostic evidence, not a qualification gate.
Each cast writes/applies/SPC-reads commands56/57 exactly once. Native PCM
captures contain127096 original /126561 co-op stereo pairs at32040Hz, with
nonzero output (peaks21721/24228). The co-op capture also contains a pre-effect
09 command; do not silently discard or assume its attribution. The later
phases occur one presented frame earlier. Radius/intensity observations retain
the same distinct native values126/8,110/10,94/12,78/14,62/16; the original
has one additional repeated observation. First-transition composed frames
also differ in raster timing. These facts do not establish full effect/audio
parity. WPN-032 stays open pending applicable roster/OS coverage and resolution
of those presentation/audio differences; no arbitrary masking or guessed fix.
Necessary WAVs, port CSVs, raw images/logs and review PNG stay in the existing
ignored build-coop-checks directory. No new general evidence pipeline.

Ledger348:133 passed/215 open (24I,191U), twenty-two closures since the goal
baseline. No release, owner window, delivery replacement or live peer session.
The full campaign, independent online views and all other open contracts remain.

## E36: All native rematch results and arena-floor enrollment

Product4731bda869493bd8ee0951db2af6d8031d669f33, test755af52f02f94f82f04ebb022f852b58263e1ef1 qualify BOS-017/019..024 on Windows/Linux.
Every case uses original stage12, fortress variant3 and its actual native
checkpoint. Both seats damage the live32-HP parent, P2 supplies the killing
shot, the native defeat routine sets its own bit and returns hub checkpoint1.
Both actors remain alive and team lives stay2/2. Original player HP/positions
and prior weapon completion are assisted prerequisites; damage, contact,
immunity, victory/return flags and native progression are never supplied.
The cocoon fight retains its real32-HP first form, native12-HP transformation
and class4B successor. Other kills use HP1 solely as the established killing-
shot prerequisite; their both-seat damage cases start at original full HP.
These are rematch encounter/result contracts, not every boss pattern/weakness
or normal authored route. Existing Wire Sponge rematch E10 remains qualified.

| Normal boss | Native room checkpoint | Parent / native successor | Defeat bit | Longest checked combat case per OS |
| --- | ---: | --- | --- | ---: |
| Stage1 | 2 | 3B /4B | 01 | 4191 frames, full two-form fight |
| Stage3 | 4 | 1E | 04 | 152 frames |
| Stage4 | 5 | 38 | 08 | 48 frames |
| Stage5 | 6 | 34 | 10 | 9 frames |
| Stage6 | 7 | 1D | 20 | 439 frames |
| Stage7 | 8 | 35 | 40 | 223 frames |
| Stage8 | 9 | 3C | 80 | 17 frames |

All14 rematch-native-r3-stage{1,3,4,5,6,7,8}-{windows,linux} result JSONs exit0.
They include actual active/result rollback, balanced source restoration,
exact30-frame source-stage future, fresh-process/reset and real-provider
startup tails. There are28 actual native defeat/hub returns across platforms,
not28 additional acceptance items. Short180-frame observations for some native
phases were insufficient; the final finite budget is900, with no vulnerability
or actor-state override. The full cocoon kill retains its7200-frame budget.

The room9 baseline cannot enroll P2 although the live class45 floor supports
P1 (support04). Static terrain is empty because collision comes from6B00 and
phase1F57, using original05:87CC. Add only a read-only enrollment query for
that initialized actor while a living native owner has actual support. Keep
full-body/viewport/static hazard/path/other-actor clearance and require a
crest/flat footprint. The floor actor itself is its support, not a hazard.
Do not turn generic transient tiles/moving platforms into enrollment ground;
no floor AI, shared allocation or timer is replayed. Derived native data is
already in guest RAM, so ABI16/context8 and state sizes do not change.

The exact pre-fix terrain with corrected fortress3 test755af52 reproduces
P2 ABSENT in height-enrollment-native-baseline-linux (exit1), QA SHA256
f6cd3cdee60b4e5ddf734681dafbd5f08a997eea7db01c7da2c4605b564888fb.
The current fix enrolls both rosters and passes both-seat damage, actual kill,
bit80, hub return and rollback on both OSes. Baseline source was restored
exactly before rebuilding the candidate; no separate baseline tree is retained.

A separate rejected fixture used the room checkpoint as fortress variant.
Checkpoint5 then incorrectly requested native player action44 at08:950E;
04:BEBB waited for ordinary player control, while that unrelated pan waited
for1F53. It stalled even with co-op detached. An idle-input experiment did
not fix it. The existing native write trace identifies08:9515/C664, and the
fixture now keeps original fortress variant3 for all rooms. Earlier final/
qualified/idle-arrival names with wrong variants are preliminary diagnostic
results, not acceptance evidence. All seven rooms were rerun correctly above.
No gameplay pan bypass or invented completion flag was added.

Final rematch-native-r3-final-{core,stage8}-{windows,linux} result JSONs all
exit0 on the frozen current binaries. Core/capsule/menu/weapon/lifecycle,
actual normal stage8 door/floor/fight/reward/transfer and fresh/reset/plugin
checks pass. Correction to E34/E35 labels: their combined job selected capsule
checks, which preempt Ride Armor checks despite its vehicle flag. Earlier
E12/E13 vehicle evidence remains separate; no new vehicle pass is claimed.

Current QA labelx2-coop-4731bda, product4731bda869493bd8ee0951db2af6d8031d669f33/test755af52f02f94f82f04ebb022f852b58263e1ef1:
Windows SHA256aa35a853130b6251185ffede3b63524f98cf75999fe48192da7c3ded293b7dec;
Linux1ac43abd671d384c4a63054c566a8fe66e850b646e1bbfbdd05919e7d18853d9.
Both standalone titles are refreshed to the same product label, TRACE ON/
REVERSE OFF; height-enrollment configure/tagged-build result JSONs all exit0.
Windows executable SHA2567a8e89c9b5549cd588d9ae26f2d2df787190e89baa328d5650c5737247c8bb9c;
Linux97cb7a691d30d795cabae2cedce9b33a31c18ca9ce79d1163cc06fd8d4f5f477.
Native saves/settings, required owner ROMs and dependency pins are unchanged.
Disposable profiles/Unicode donor copies auto-clean. Necessary native logs,
images, the bounded write trace, existing Giga audio evidence and current build
trees stay in ignored build directories for this ongoing goal. No release,
delivery replacement, owner-facing launch or new live peer session.

Ledger348:140 passed/208 open (24I,184U), twenty-nine closures since the goal
baseline. Normal boss all-pattern rows and all56 authored-route contracts stay
open. Independent online world/camera implementation and peer qualification
remain required. WPN-032 keeps its explicit partial audio/effect evidence.
Next Zero work can reuse the native vehicle presenter for7C..80 (their native
poses104..108 are already recognized for action2C/5A); observe those requests
before inventing map aliases. Original Shoryuken action42 enters08:B43A and
requests81/82/83/84 atB455/B48D/B4C2/B4D2. These are next implementation/
qualification targets, not newly accepted items from source inspection.

## E37: Native Chaser ground, jump and firing graphs

Test5d6342d, unchanged product4731bda qualifies ZER-018/019/020. Native
Chaser requests7E at02:A139,7F at02:A69A (Jump; also native tilt transitions),
and80 at02:A223 (Fire).02:A431 writes the pilot's7B selector and resets its
native phase;08:B3A8 starts that original graph. The existing Zero vehicle
presenter already recognizes native poses104..108 in action2C/5A and uses
original X3 idle helmet/shoulders as X1 does. These are explicit vehicle
adaptations, not exact Zero graph aliases. Generic map remains123/133.

The existing authored stage7 Chaser gate adds original Jump input and a full
80-frame firing/recovery lane. For each Zero seat, both OSes check69 ground,
46 jump and117 firing samples. Native graph pose masks are01,07,19 respectively:
104;104/105/106;104/107/108. All original imported helmet pixels/facing match
an independent actual X OAM head reference within2px. Both seats/rosters retain
native boarding, pilot-only brake/dash/fire, actual projectile pixels/motion,
composed bike visibility and active-fire/result rollback. No boarding, graph,
native pose/timer or completion field is supplied by these new lanes.

chaser-graphs-{windows,linux} build/result JSONs all exit0, including retained
fresh-process/reset/plugin tails. QA display label4731bda; exact test5d6342d.
Windows SHA256706b22fe434be726e77e8698971a01e59e6fd7fb2b2488f859246e8acef7daff;
Linuxafa67f76b1d23055c758d1ac70f2638cac1dd3fb71007079b2d19ba56aceab4a.
Native7C/7D never appeared; their identification/qualification remains open,
not waived from a missing caller. Chaser terrain/crush/fall/exit and other
vehicle contracts retain their individual gaps. Current snapshots/images/logs
stay in ignored build-coop-checks; disposable profiles auto-clean.

Ledger348:143 passed/205 open (21I,184U), thirty-two closures since the goal
baseline. These three suspected implementation gaps resolve through measured
existing vehicle presentation; no unnecessary map entries or new art are added.

## E38: Original Zero presentation through native Shoryuken

Product/test129c00da6795b53fb280b360f0432bf4689e1158 qualifies ZER-021..024.
Original action42 enters08:B43A and requests81/82/83/84 at B455/B48D/B4C2/B4D2.
The baseline naturally reaches action42 through directional/Fire inputs, then
loses Zero's unmapped animation (shoryuken-native-baseline-safe-windows exit1).
An initial mapping-only trial reaches all phases but holds rising/falling
poses: original X2 uses static single-pose graphs and does not call C673 there.

Use imported original X3 Zero brace5B, rise52, fall55 and landing5A as explicit
visual adaptations, following the X1 adapter precedent. Advance Zero's original
multi-record rise/fall only once per actual personal controller update. Native
X2 action, movement, phase timing, effects and imported records remain intact.
The existing serialized animation owns its time; no new state or ABI fields.
Map127/133 comprises100 exact,20 keyed bridges,1 landing and6 explicit visual
adaptations. Vehicle7B..80 retains its separate presenter;7C/7D stay open.

The native input fixture supplies learned status, full HP/protection and clear
positions only. It waits for natural landing before the motion; it never sets
action, facing, motion history, animation/timer, effect or recovery flags.
Both Zero seats and directions pass on Windows/Linux:78/82 visible samples
for P2 and74/85 for P1 (319/OS), all four phases and all eight source poses
24..29/100..101. Each phase captures the actual composed frame and checks its
exact restoration plus eight-update simulation replay after real rollback.
All16 captured Windows/Linux frame pairs are byte-identical. The review image
shoryuken-original-art-review.png shows original red helmet/hair/body in each
phase, with native motion and counterpart retained. Original native facing
bits are checked rather than inferred from input labels.

shoryuken-native-settled-{windows,linux}, shoryuken-import and affected
shoryuken-regression-{giga,core}-{windows,linux} result JSONs all exit0. The six
ROM-backed importer checks independently verify all new source graph records.
Giga retains its938 visible body samples/OS and all original burst poses;
core/capsule gates retain their actual mechanics and fresh/reset/plugin tails.
Those core flags preempt Ride Armor, so this is not an additional vehicle pass.
QA display label4731bda, exact source129c00d; tested Windows SHA256
c36b905a1f1b88ff9c0273f964e1bf6e7f502c4e4572e72827f565f1f8a8d20e;
Linux e3918930b5d7cba38f9650bf5239b09ad8a1fdc46b941e128e67aa24f2948099.

Both standalone titles are refreshed to product labelx2-coop-129c00d,
TRACE ON/REVERSE OFF; configure/title build JSONs exit0. Windows executable
SHA2561359ce15fb5d7b66191e90e074702b4a7c1c87a4131d2c5667e4d44cd5747c94;
Linux a9712a0b9255a84ac477b62ac658c8d4425e480f459f556ec6e08f2445a6055b.
No standalone owner-facing launch, release, delivery replacement or new peer
session. Required ROMs, native saves/settings, dependency pins and MMXZERO7
import format are unchanged. Necessary logs/captures/current build trees stay
in ignored build directories; disposable run profiles auto-clean.

Ledger348:147 passed/201 open (17I,184U), thirty-six closures since the goal
baseline. Acquisition is explicitly bypassed by the learned prerequisite:
SCN-014/015 secret capsule/demo remains open, as do weapon/effect/audio and
campaign contracts. A bounded focus check found actual implementation rather
than tooling drift; its corrective next action is the actual secret grant/demo
through the existing capsule probe, starting with a detached-stock reference.

## E39: Actual secret Shoryuken acquisition and recorded demonstration

Testb319bc3ce90dc6e93c3c9683d28803b767c32418, unchanged product129c00d,
qualifies SCN-014/015. Extend the existing capsule probe to original stage11,
fortress variant2/checkpoint1, record06:A4C5+$6C5. Native06:D6F1 places its
class4D pod at1664/2898. Original29:9317 requires completed upgrades and full
X HP; actual effect01:CE13 sets learned1FB1:80. Supply only prior upgrades,
full HP/protection and private checkpoint/player/camera position prerequisites.
Native stage/event records, capsule initialization/contact/grant/action and
recorded terminator remain original. Traversal is bypassed, not qualified.

Windows/Linux detached-stock references and both co-op roster assignments
all grant00->80, execute actual action42, and finish the native85-entry stream
with FNV hashb08208a7fe83003e. This oracle comes independently from original
06:D72D commands and native9660 countdown/index semantics; the same derivation
reproduces the accepted head54/hash75c4d49b3befd619 reference. The detached
observer reuses the existing pit-reference method: no co-op context, original
guest instructions through the same interpreter boundaries. The compiled
class4E callbacks remain unobserved (printed0); they are not used as evidence
of missing effects or as the grant oracle. The previously-clear learned bit,
original native writer and actual acquired action establish the real grant.

All lanes show608 movie updates and endpoint1574/2991, action00/02. Actual
Shoryuken occupies80 sampled stock versus79 co-op updates; retain that timing
observation rather than claiming full frame/performance parity (REL-012 open).
Both X seats own the actual script despite opposing local input. Movie-onset
actual rollback/replay passes; native1F45/1F4F release and the original six-byte
action mapping restore exactly. Living Zero returns1587/2991, HP5/energy7,
visible and alive under X ownership. These source paths preserve the four
normal capsule contracts, and E20's ordinary weapon-get non-applicability.
No new importer, art, runtime state or production machinery is needed.

The separate unavailable-X lanes actually withdraw X in90 updates, then run
120 Zero-only contact updates: the pod stays waiting, no learned bit/movie and
no forced X return. Sixteen Select requests at the narrow pod/stair fixture
also leave X absent with retained HP and Zero alive. Earlier attempts to demand
a successful rejoin there, including a fixed native-endpoint placement and one
native jump, are rejected test prerequisites: the measured adjacent footprints
intersect solid3B steps/walls; locks are0 and FindLanding reports no admissible
placement. Native view confirms the narrow ledge. No placement rule is relaxed,
no forced enrollment supplied and no successful secret-capsule rejoin claimed.
SCN-016 stays open for native fallen/death/interruption variants. No new counted
pass comes from those partial unavailable/rejoin observations.

secret-capsule-final-{stock,present}-{windows,linux} build/result JSONs all
exit0, including core mechanics and fresh-process/reset/plugin tails. The
unchanged unavailable path was qualified by secret-capsule-unavailable-
{windows,linux} exit0 before the final post-demo pool/mapping assertions were
added. Current QA label129c00d, production129c00d/testb319bc3:
Windows SHA256d9905d5baae8263489f765c38dfd9ea45093342f09390fe1c98c7feceaa3d21c;
Linux3acc46fd89d069511346f9f9a776bc35c63b6d4ce35aab023a5a8b78decbc986.
Standalone titles retain the matching129c00d product builds from E38; no
unnecessary refresh for this test-only change. Required ROMs, native saves,
settings, dependency pins and import format are unchanged. Necessary logs,
current-build snapshots/images and current build trees remain ignored; run
profiles auto-clean. No release/delivery, owner-facing launch or new peer test.

Ledger348:149 passed/199 open (17I,182U), thirty-eight closures since the goal
baseline. A bounded focus check kept main acquisition/demo qualification
separate from the rejected rejoin-location assumption. Next is actual vertical
catch-up and real-pit distinction (CAM-004/005), reusing X1's floor_below and
both-seat world-owner handoff at frozen7592a20; original corrective commits
includea07e0e3/64bd6cd. Keep scripted transport visuals SCN-004 separate and
retain the existing actual authored-pit negative checks.

## E40: Ordinary vertical catch-up versus actual pits

Product/test842b1d5d192221fab9fd46c54126f52f10b70396 qualifies CAM-004/005.
The pre-fix129c00d baseline leaves the low actor at943 for24 updates with no
handoff/transport despite a clear higher return position; vertical-baseline-
windows exit1, QA SHA256c9ca41d6b3dc685b6bc44ee122a57b58bbe808f47248645c6f6c2c1ec0326d36.
The case supplies body/camera positions and an upward minimum-camera bound,
bypassing the pan only. Actual level terrain and Ymax+256 death bound remain
native; no transport, support, death, ownership-result or completion flag is
supplied. It does not qualify an authored shaft or forced-scroll route.

Reuse X1's floor_below/world-owner handoff at frozen7592a20/a07e0e3. A low
living body needs original walkable floor below it before the native death
boundary. Unknown/out-of-map/hazard cells do not count. The same terrain module
retains its existing live class45 height-map lookup and native support witness;
only the queried player's projection changes, never shared floor AI or timers.
When one eligible ordinary actor is low, hand the world to the higher actor,
then reuse existing serialized living-partner transport and clear return-space
checks. Both-low, dead/absent, menu, script and vehicle eligibility guards stay
in place. No new state fields or ABI; X2RS16/context8 is unchanged. On-screen
frames avoid extra context projections. This is not a performance claim.

Windows/Linux each pass eight ordinary returns: both rosters, either low seat,
and both actual world owners, including naturally acquired P2 ownership reused
for the opposite case. Every return is immediate943->608, with HP5/9, distinct
private weapon energy7/10 and lives2/2 retained. Post-return actual rollback and
eight-update native falling physics match. After150 native updates both actors
are grounded on original terrain, y939/943 depending on X position/slope. The
initial exact-Y943 landing assertion is rejected: the transported actor's new
X167 has an actual4px higher slope. Do not force a flat floor or move it back.
All observed returns are immediate (hidden0); no new pending-rescue or beam
presentation qualification is claimed.

The existing authored arm-room pit is the negative gate: original stock dies
at update44/Y800; both seats/rosters match on each OS, with the surviving actor
moving1439->1432, no life charge and no Select revival. Actual fatal/returned
rollback passes. vertical-qualified-{windows,linux} and vertical-regression-
{pit,core,stage8}-{windows,linux} result JSONs all exit0. Core covers actual
native mechanics and leg-capsule withdrawal/rejoin/demo; its capsule flags
preempt Ride Armor. Stage8 covers real airborne door return, native height-map
floor, both-seat boss damage/actual kill/reward/next stage, private resources
and rollback. Fresh-process/reset/plugin tails pass. This height-map regression
does not establish a measured height-map catch-up case. Script/vehicle catch-up,
actual shafts/forced scrolls, other hazards/routes and peer sessions retain
separate gaps. SCN-004 still requires original departure/arrival beam visuals.

Tested QA label129c00d, exact source842b1d5. Windows SHA256
422f6d775cc39c3bbbd968f3abab648d7e9e69c8d71a45b0cce5744613e06af8;
Linux93d171f0de515bfc3d384eac36cf2407b7c4491a241253db259e243306b826e8.
Both standalone titles refresh to x2-coop-842b1d5, TRACE ON/REVERSE OFF;
vertical-configure/title result JSONs exit0. Windows executable SHA256
9b53312cffde2c255f72d7310b0c137bedaf006414b7adf32833290a106dd05b;
Linux012d932c4d83858d2a345350d00c1526e3dc39d65f7d4ef0987ab8eddd8bc8ee.
Required ROMs, native saves/settings, dependencies and original import format
remain unchanged. Necessary logs/current builds remain ignored; disposable
profiles auto-clean. No owner-facing launch, release/delivery or new peer test.

Ledger348:151 passed/197 open (16I,181U), forty closures since the goal baseline.
A bounded independent focus check confirmed direct evidence for these ordinary
contracts and the scope caveats; its concrete next action (finish the existing
affected regression batch before disposition, without a new fixture matrix) is
complete. Next implement original counterpart departure/arrival beams using
X1's existing teleport presentation precedent, preserving current transport,
clearance, resources and pit guards; retain the full remaining checklist.


## E41: Original scripted counterpart departure/arrival beams

Production5de7949fa22c9c2a9ff808005a52ae4780d634f6 and test-only follow-up
431dc7c378acf7418400a778aa95370ed6e572ce qualify SCN-004. Reuse the frozen
X1 transport precedent7592a20: seven formation updates, original$0AA6 fixed
rise until above camera-40, hidden wait, eight-pixel descent and seven arrival
formation updates. Original X2 graphs71/70 and column6F encode poses3C..42;
08:B210/B224 and08:A5E7 establish flight speeds, commands11/10 and formation
ordering. Native door/capsule/story release and existing safe-space search
remain authoritative. Transported bodies run no controller, collisions, owned
shots or shared AI. The owner continues its original gameplay/script.

X uses original native descriptor9609/group0/blue palette100 and original
ROM CHR/arrangements through the existing qualified DMA reader. Its cleared
first private shot cache already has current-build serialization; no new art
pipeline or shared VRAM upload is added. Zero renders original imported X3
poses3C..42. A visual Y offset keeps parked physics separate. Sound uses the
original SPC ring and departure/arrival commands11/10. X2CC9/X2RS17 retain
phase, formation tick, signed Y offset and fractional rise. Invalid ranges,
nonliving transport and mismatched scene ownership reject transactionally.
Current-build component save/load/controller checks pass. Old snapshots are
intentionally unsupported; native saves and import format remain unchanged.

beam-art-{windows,linux} result JSONs both exit0: actual stage2 door with
both rosters/either entering seat, plus genuinely withdrawn/fallen variants.
Each living case submits59 sampled beam updates:7 departure formation,
18 rise,27 descent and7 arrival formation updates. All seven source poses
and four visible animation phases are present. Original source CHR is rebuilt
without the private cache for comparison through the already qualified ROM
reader; this is not a new independent Cx4 body-art oracle. Zero compares exact
imported source poses. Pixels, dimensions, latched camera/body position and
flight offset match. Every visible phase survives real eight-update rollback,
including exact whole composed frame restoration. Actual arrival captures
were inspected. Private HP5/energy7 survive all animation and return stages;
status, lives, owner and real boss streaming remain correct. Only facing64 was
observed, so no broader mirror qualification is added.

The first720-update door oracle ended before the animation: native release
allows arrival at701, and original timing completes at735 (other entrant679
and713). Extend the existing co-op observation to840 rather than shorten the
animation or modify the native release. The original single-player reference
retains720. Initial art QA SHA256 Windows754191362f8ef3638a41951c93881861b7050439aa9b378a7d1f7ea561f2a2a7,
Linux44e2d14f0ecdc0f78a426530b2646025a9c527dc2c9036e6887069d33b9be1bf.
These art runs precede only the final fatal-state ordering cleanup: clear
transport metadata at the transition to FALLEN before selecting a survivor.
The living transport/art path is unchanged. Specific interrupted-scene death
variants remain open, rather than inferred from ordinary death coverage.

Refreshed current-head beam-431-{native,regression-core,regression-pit,
regression-stage8}-{windows,linux} result JSONs all exit0. Ordinary vertical
cases retain the actual floor/pit distinction and higher world ownership:
eight rescues/OS, animation completes at update68,943->763, private HP5/9,
energy7/10 and lives retained, exact returned rollback and eventual original
slope landing. The owner keeps falling during the beam. Check the safe return
position at arrival onset, then native eventual landing; requiring the parked
body to follow every subsequent falling-owner position was an incorrect oracle.
Hidden0 remains an observation, not a new pending-rescue qualification.
The authored arm-room pit still kills at original update44/Y800, with survivor
control, no life charge/Select revival and actual rollback. Core includes actual
leg capsule withdrawal/safe rejoin/demo and native mechanics; its capsule flags
preempt Ride Armor. Stage8 retains actual airborne return, class45 height-map
support, both-seat boss damage/kill, reward/next stage and private inventory.
Fresh-process/reset/plugin tails pass on both OSes. No repeated new route,
vehicle, height-map catch-up or peer qualification is claimed.

Current QA source431dc7c, production labelx2-coop-5de7949, SHA256:
Windows791c0c13ec6a9808db84fc37e3ed2b3a3c788911dbb421ea70748eaa07462d15;
Linuxe3612c3763f5f296cfcc5382690b1052602a11710b12ad1ea6659cda4048b2de.
Both standalone titles refresh to x2-coop-5de7949, TRACE ON/REVERSE OFF.
Configure/state/title result JSONs exit0. Standalone Windows SHA256
e7bd84b4f47f150e9b7808c34548295dc0f3a613d40056b6f38ff055875ce363;
Linux44e719ac8d932e52eca8c33d432cbbad74028ec3f0edc4f7a96302c730dce21b.
Required ROMs, dependency pins and owner saves/settings are preserved. Existing
ignored build/log/image evidence is retained for ongoing work; disposable
profiles auto-clean. No owner-facing launch, release/delivery or new peer test.

The bounded independent focus check supported the visual contract and directed
finishing the existing affected gates without new readers/caches or a transport
matrix; that next action is complete. Ledger348:152 passed/196 open
(15 implementation gaps,181 partial/unverified),41 closures from the goal
baseline. Full campaign/online acceptance remains outstanding. Next implement
voluntary departure/rejoin beams (LIF-016), retaining the existing89/90-frame
Select behavior, safe enrollment, resources and no fallen-player revival.


## E42: Original voluntary departure and safe rejoin

Productac1afcdbb577312d288d249611ef9faa3d3d751a qualifies LIF-016. Reuse E41's
original X2/X3 source art, formation/flight timing, SPC11/10 commands and
serialized private cache. No new art pipeline or context fields. At89 eligible
Select updates the actor remains enrolled;90 transfers the world and marks the
actor ABSENT while its original departure remains visible. That body cannot
move, fire, contact the world or open a menu. Its original beam finishes before
another eligible rejoin request can begin. Rejoin still needs the existing
native floor/terrain/actor/viewport clearance. The returning actor becomes
ALIVE with input/contact parked through its full arrival. After formation P1
regains the ordinary world anchor; a mounted P2 retains actual pilot ownership.
Initial automatic stage enrollment is unchanged.

Scene bit16 distinguishes voluntary transport. X2CC10/X2RS18 allow only an
ABSENT departing actor (phases1/2) or ALIVE returning actor (4/5), with the
corresponding owner/scene relation. Payload sizes remain unchanged from E41.
Fallen bodies cannot join. Current-build absent-departure component round trips
and invalid phase/status rejection pass. Clear transport metadata before
falling/wipe transitions; broader active interruption/death variants still need
their separate acceptance and are not inferred from ordinary death tests.

A native door/story may take over an ongoing voluntary arrival. Reverse the
current original column/morph into departure, retaining pose/cache continuity,
then reuse normal scripted return/clearance. Do not retry a door query using a
noncontrollable returning actor. Native capsule eligibility excludes X while
X is still forming. The observed gate uses actual input: withdraw the partner,
walk the owner to24..48px before the original type7/sub83 doorway, safely
request rejoin, then continue walking into the original door. No success,
anchor, animation or release result is supplied. Both rosters/either entrant
on Windows/Linux actually preempt the arrival and return both players inside,
with the real boss present, HP5/private energy7/lives/status retained and actual
door-walk rollback. This functional preemption case does not add a separate
claim of pixel coverage for every interrupted animation or all story/death
variants. Full seven-pose scripted art remains qualified by the normal cases.

voluntary-qualified-{windows,linux} exit0 at ac1afcd: four ordinary cases/OS,
both seats/rosters. Protection and private injured HP5 versus9/energy7 versus10
are explicit prerequisites; no transport result or healing is seeded. Logical
withdrawal stays at90, observed departure finishes in28 updates, safe arrival
in35. Each case has61 sampled submitted beam planes covering all seven original
poses and four visible phases. Exact X2 ROM/X3 imported source pixels, latched
placement and whole composed frame restoration through actual rollback pass.
Departure/arrival captures were inspected. Transported Right/Fire/Start cannot
move, allocate shots or open menus, while survivor input still drives the
world.100 held Select updates after rejoin cannot withdraw again without a
release. Actual completed ownership/physics rollback matches. Observed facing64
only; broad mirrored gameplay qualification is not added here.

voluntary-{door,core,armor,pit,stage8}-{windows,linux} result JSONs all exit0
at ac1afcd. Door includes four added actual preemption cases/OS alongside the
existing living/withdrawn/fallen contracts. Core retains native mechanics,
withdrawal/menus/resources and real leg capsule withdrawal/safe rejoin/demo;
its capsule flags preempt Ride Armor. The separate armor lane really executes
Rabbit boarding/driving/jump/dash/punch, protected-pilot Select rejection,
P1 rejoin while P2 pilots, input isolation/camera and exact original head art.
Wait for full rejoin formation before that existing vehicle return assertion.
The authored arm-room pit retains original update44/Y800 death, survivor
control, no life charge/revival and real rollback. Stage8 retains actual
airborne door return, native height-map floor, both-seat real boss
damage/kill/reward/next stage and resources. All lanes finish fresh-process,
reset and plugin checks. No new peer or whole-route acceptance is claimed.

Test-only camera follow-up8e0a0dbc10587ce482fca92a40fe89609b2e21c9 does not
change production or those gate paths. The voluntary contract is reconfirmed
on its exact current QA binaries: voluntary-8e-{windows,linux} both exit0.
Current QA labelx2-coop-ac1afcd, SHA256 Windows
41d4863c629b6469aeabbeacebe84b1abf227aabb7b3e5daede293759fd1e884,
Linuxe42fb41a9049b1c46012c13c6f4ef139b75dedcf21f662f6917be7d50815b51c.
Earlier ac1afcd Windows QA SHA256
2c463257dae24daba3d5a6ade619ab721303188c40ecb01bce7d472088b143b7.
The earlier Linux QA hash was not retained before that test-only refresh;
its source/job/log identities remain, and the current directly qualified
voluntary binary above supplies exact attribution without another regression
matrix. Both standalone titles refresh to x2-coop-ac1afcd, TRACE ON/REVERSE OFF;
configure/state/title result JSONs exit0. Standalone SHA256 Windows
1f946b5b15b207a8595d8613f4404d1fd7d20f2581c67d856111e45ca7d33f59,
Linux a18ee172dd514e3bb4f840b55258325f6f25de8ba8a3e16712993a94a55bb3f0.

Required ROMs, original import format, pins and owner saves/settings are
preserved. Regression jobs use scoped captures and do not overwrite old
exported network fixtures. Disposable profiles auto-clean; necessary ignored
build/log/image evidence remains for ongoing work. No owner launch, release,
delivery replacement or new peer session. LIF-016 closes; all broader
interruptions/vehicles/routes/online requirements retain their own gaps.

## E43: Explicit odd native camera targets under either world owner

Test-only8e0a0db qualifies CAM-002; productionac1afcd is unchanged. Reuse the
existing real-ROM host, native camera and ordinary rescue. Observe A/N/Z at
00:DEA2/DEAD/DEC1/DECC, after production's midpoint hook and the original SEC,
before native subtraction/pan. Supplied positions and protection are
prerequisites only. No camera target, bound, scroll, ownership or output result
is written. Both axes get plus/minus1/3 coordinate gaps through eight ordinary
native physics/camera updates. Expected output independently chooses the
integer midpoint nearest the world actor. For a one-pixel gap it must equal
the actual world actor every sample, avoiding the floor-rounding jitter while
native falling advances. This is a target contract; no broader compositor,
forced pan, shaft, world-wrap or independent-camera claim is added.

midpoint-{windows,linux} result JSONs both exit0 with common fresh/reset/plugin
tails. Both rosters and both actual world owners report identical coverage:
odd X16/16 samples on either side, odd Y24/24, and one-pixel X16/Y24. Every
actual target and N/Z matches, simulation ownership stays unchanged and actual
rollback is exact. Ordinary native rescue supplies P2 ownership for this lane;
only its first needed rescue case is reused, rather than repeating the full
previous vertical matrix or assigning the anchor flag. The current QA binary
hashes are above. Existing original camera bounds/physics remain active.

Combined ledger348:154 passed/194 open (14 implementation gaps,180 partial/
unverified),43 closures from the237-open goal baseline. The goal and central
issue remain active for every remaining item. Next evaluate authored vehicle
admission/hazards/exits using the existing native host. Native7C/7D remain
unidentified; no guessed original Zero poses or generic aliases are added.


## E44: Authored Ride Chaser exit compared with detached stock

A bounded focus review supported E42/E43's two closures and directed one
concrete next action: reuse the accepted authored Chaser prerequisite for
native exit versus detached stock, then check either pilot's resources,
other-seat controls and actual rollback. That action is complete. No new art
reader/cache, transport matrix or speculative7C/7D alias was added.

Test-onlye1129dac357dbaa403f212fa085f496ba855e774, unchanged productac1afcd,
reuses stage7/checkpoint1's actual type1/id35/sub40 event and original boarding.
Only relative player placement/protection and injured HP5/private energy7
prepare the case; the bike, occupied bit, player action and exit result are
never supplied. Detached stock reads pad0 as original X; co-op uses the actual
pilot seat with either configured character. Four comparisons/OS cover both
rosters/seats. Up+Jump on the first update genuinely changes native action2C
to06/02 and releases the saddle in both reference and candidate at update1.
HP5, private energy7, both living statuses and lives2 remain. Eight actual
Right updates move the other seat, and native post-exit/ownership rollback is
exact. chaser-exit-final-{windows,linux} result JSONs both exit0 with common
fresh-process/reset/plugin tails. Current QA SHA256 Windows
2a449d19d2fb94e2d513d11262c7581869bd2764536aa1199a92ee27fd11de47,
Linux1b2fcdd7aa310f100760cf2433c43ffbeb02cccd1d588ace0a6bf041c03efadc.
The test-only addition does not change the previously qualified beam/camera
paths or standalone product identities above.

The first probe at e106eda confirmed both X exits, then stopped at the old
72-sample steering-art requirement: its focused branch deliberately skips the
steering/fire lanes, so the inherited job flag was an invalid prerequisite.
Remove VEHICLE_ART_CHECK from this exit-only job; preserve its existing gate
in the separate art lane. The final case adds meaningful injured resources
and other-seat control assertions. No production defect or art pass is
inferred from that setup correction. Observed cached vehicle graph7E is not
an identification of7C/7D. Exit is accepted as a subcase only: OBJ-020 remains
open for terrain/crush/fall and broader route coverage; Rabbit admission,
vehicle destruction/pilot death and unknown original Zero graphs remain open.
Ledger stays154 passed/194 open (14I/180U). Existing logs/current builds remain
ignored, disposable profiles auto-clean and no owner files/settings/ROMs,
network fixtures or delivery directories are changed. No owner launch or new
peer session. Next use the existing authored vehicle host for the remaining
terrain/crush/fall decisions rather than repeating settled beam/camera work.

## E45: Mounted shared view and native chassis tether

Product/test62ed231afb591b66dfe8a275d003efb58ba24c54 fixes a demonstrated
shared-view defect: mounted actors were excluded by the ordinary vehicle-field
guards, allowing more than224px separation and an offscreen partner. Permit
only an actual vehicle pilot through those exclusions, retaining the original
script/death/status guards. Apply the same horizontal tether delta to chassis
and rider, preserving their native offset. A mounted actor is not an ordinary
vertical-rescue target; its original chassis owns falling and retirement.
This follows the frozen X1 shared-view policy without adding passenger,
parked-partner or new scene behavior. X2CC10/X2RS18 and payload size are unchanged.

bound-chaser-tether-{windows,linux} result JSONs exit0. Both rosters/either pilot
complete600 native updates with refreshed damage protection for both actors:
maximum gap224, outside samples0 after32 settling updates, rider offset0,
both alive and lives retained. Neutral, follower Right+Dash and pilot Right+Dash
lanes prove that follower input releases the tether and pilot input cannot
drag an idle partner offscreen. Actual rollback is exact. The earlier idle
counterpart eventually became fallen, but its fatal cause was not observed;
the initial protection may have expired. Do not call that a proven camera/pit
death. The measured defect is offscreen separation, independently fixed here.

Existing bound-armor, bound-graphs and bound-exit Windows/Linux jobs all exit0,
retaining Rabbit pilot controls/ownership, native Chaser rider graphs and
injured Up+Jump exit. The graph lane again observes no7C/7D samples. Native
fresh-process/reset/plugin tails pass. Ordinary nonvehicle paths are unchanged;
reuse their accepted evidence. This extends CAM-001 rather than closing an
additional item; broader shaft/forced-scroll/vehicle requirements remain open.

## E46: Bounded original Chaser terrain comparisons

Reuse the authored bike and real boarding. Actual Select withdrawal completes
the counterpart's departure before saving a solo fixture; no vehicle state,
occupied flag or exit result is injected. Compare detached stock/original X
against co-op's actual pilot with neutral or Right+Dash input. Refresh original
damage protection during driving: this isolates native terrain/kinematics and
cannot qualify lethal damage, falls or crushes. Compare nine sampled native
chassis/player fields at matching world updates; host ticks may differ due to
native lag. Existing bounded in-process observations suffice.

bound-chaser-solo-{neutral,dash}-{windows,linux} result JSONs all exit0 for both
rosters/either pilot, including absent-partner retention and actual rollback.
Native results match stock: neutral pilot0 blocks at world83, player1267/5529
and chassis1264/5529; pilot1 retires at433 and ends523 at2531/5263. Dash pilot0
blocks67, player1270/5528 and chassis1264/5528; pilot1 retires654 and ends744
at5055/5009. All report no death, HP16/lives2. Retirement cause is unclassified.
Once the two-player tether intervenes, unconstrained stock travel is not the
expected trajectory; the solo comparison avoids that invalid oracle. The first
neutral probe also disproved its prerequisite that passive driving must reach
a lethal hazard. Neither rejected assumption establishes a product defect.

Current QA SHA256 Windows
29ec2a285fe504eb3c9f678154dba32dff465464fd578ccfbd57775878b105e6,
Linux4e7087d089cf1ce65674fb947edd69ba6dd5645dee77aaab0e51c7f12c8c9741.
State and standalone build result JSONs exit0. Standalones are x2-coop-62ed231,
TRACE ON/REVERSE OFF; SHA256 Windows
988faf1dbf4f65094d3f4272e39f47f3be75fe45718e84e1cfc73a78eb5616c9,
Linuxf864f54db2f6947d7e9d077680b5161e1e38dca783bd0cb95d77d0e969f875b1.
ROMs/import/pins and owner saves/settings remain unchanged; unattended jobs
use dummy audio/video and scoped disposable profiles. Retain necessary ignored
build/log evidence for the active campaign. No owner launch, delivery or new
peer session. A bounded focus review directed the tether fix and was applied.

Ledger remains348 items:154 passed/194 open (14 implementation gaps,
180 partial/unverified),43 closures from the237-open goal baseline. OBJ-017/020
still need actual destruction/pilot death and lethal terrain/crush/fall cases;
CAM-006 remains broader than this fix. Next evaluate OBJ-013 authored Rabbit
admission through the original native content loader; constructor03:97DE and
bank29 class2F/subtype1 records are source leads, not gameplay acceptance.

## E47: Original authored Rabbit admission and seat ownership

Test-onlyb362ba8475b73e18e8a9d83ce170b1d5df951e29, unchanged product62ed231,
qualifies OBJ-013. Original stage6/checkpoint0 initialization supplies native
column index7E:F800; its class2F/subtype1 event29:E975 is at1088/872. Position
and camera prerequisites bypass approach. Native streaming and constructor
03:97DE create the unseeded kind0 Rabbit at1120/856 in2 updates; original
gravity settles it at1120/868. Allocation/construction rollback is exact.
No event allocation flag, vehicle descriptor, player action or occupied result
is supplied, and original camera bounds remain active.

authored-armor-qualified-{windows,linux} build/result JSONs exit0. Eight cases
per OS cover both seats/rosters, simultaneous native P1 priority and P2 boarding
after P1's actual Select departure completes. Every case boards through native
falling at update24 and retains actual pilot ownership. Other-seat input leaves
the chassis fixed;12 pilot Right updates move it1120..1136. Occupied movement
rollback and common fresh-process/reset/plugin tails pass. Reuse unchanged
E12/E13/E45 control/art evidence; no new vehicle graph or7C/7D pass is claimed.
QA SHA256 Windows
0e9e0aad9dc6674c459622c273cb933f484ff5ecbb63c329d31bd1f5b7081701,
Linux0037ac57d4209914634de94c510d9336cdb3eb172fc678ae31343446915786be.
Standalone product62ed231 identities, ROMs/import and pins remain unchanged.

Rejected prerequisites: the first probe's mid-generated observation hook did
not fire despite genuine construction, so remove that unnecessary observer.
Free-falling setup actors also boarded during the settling wait, and an early
P2-only lane had already boarded before P1 finished withdrawing. Hold only
prerequisite living-body positions/previous positions, velocities/protection
outside the cockpit during those waits, require the native empty-cockpit guard,
then release positioning assists before actual boarding. Never clear occupied
or action fields. A bounded focus check directed this correction; applied.
These setup failures do not establish product defects or alternative passes.

Ledger155 passed/193 open (14 implementation gaps,179 partial/unverified),
44 closures from the237-open goal baseline. Authored routes, vehicle
destruction/pilot death, lethal Chaser terrain/crush/fall and broader camera
contracts remain open. Next evaluate OBJ-017/020 in the existing native host.
Scoped disposable profiles auto-clean; retain ignored jobs/logs/current builds
for the active campaign. No owner launch, delivery or new peer session.

## E48: Vehicle destruction/death evidence and retry inventory fix pending

Windows4a5a79f compares the native Rabbit component with detached stock against
an actual class11 hostile at0D18. Injury HP1 and positions prepare contact;
no hit/death/eject results are supplied. All16 sampled vehicle/pilot fields
match at native world indices for either seat/roster: damage2, eject496,
retire527, pilot HP5/private energy7/lives2. Countdown/result rollback passes.
armor-destruction-inventory-windows result JSON exits0; QA SHA256
61f9f0099e57f2be9ab3c6ad8ed6c95563b24942314905fd00c242d454f2864a.

Windows569f608/e629e72 reuse E40's actual stage8 arm-room gap1392/616 and safe
ledge1439/687, with original native loader and the existing assisted viewport.
An owned-arm upgrade suppresses unrelated capsule acquisition; the later
all-meter fixture also supplies owned body armor for Giga. Initialize the
Rabbit component on the verified ledge, then actually board through native
falling. Native stock and co-op fatalities both occur at45/Y800. A living
partner keeps HP9/private energy10, the fallen pilot's energy7 is retained,
Select cannot revive it, input and rollback work and no life is charged.
Actual withdrawn and actually pit-killed counterparts also allow the last
pilot to die and complete one native checkpoint retry, spending exactly one
life. However original retains energy7 while co-op replaces both7/10 meters
with7/7: this is an implementation defect, not an accepted inventory contract.
armor-pit-ledge-windows and armor-life-windows result JSONs exit0 under their
then-current assertions; do not treat those passes as qualification of this
newly observed defect. QA569f608 SHA256
45daf9bebc2bfddb4b1ef05b0a64c2e83cafdb5fb97f7d4c27d186a852c2f6d7;
QAe629e72 SHA256
8c15100d115a030bcd3a7c55c4350c9bf85221b314cf76dcd431ae943b8bd996.

Productd831c64 preserves both personal energy arrays on same-stage team retry,
projects P1's own amounts into native WRAM, and retains P2's inventory during
automatic enrollment using enrolled value2. Fresh/different-stage enrollment
and voluntary return keep their existing rules. X2CC10 is unchanged; X2RS19
recognizes the new pending-enrollment meaning without changing payload size.
Strengthened checks cover all nine distinct meters/fractions and actual
rollback while enrollment is pending. Qualification and standalone refresh
remain pending, with configure reservations retained under measured local
CPU/RAM pressure. SERVER compatibility is being checked through the existing
host pool. No fixed result or additional item closure is claimed yet.

Rejected prerequisites are consolidated here: no hostile actor at the authored
Rabbit setup; use the existing component contact fixture. The component room
has no valid mounted pit; stop terrain searches and reuse E40. Its first Rabbit
placement sat below an upper platform, so board on the independently verified
ledge instead. The private-energy setup initially included shared unlock bits;
correct the fixture and retain the validator. The short120-update damage probe
ended before the original decreasing blink countdown; it did not prove a bug.
A bounded focus review directed the existing-fixture correction; applied.

QA08865af prepares existing-host unprotected Chaser neutral/dash comparisons
for both OSes (chaser-damage-{neutral,dash}-{windows,linux}-job.json). They are
ready to test after the retry fix; no execution or hazard acceptance is claimed.
Ledger155 passed/193 open (14I/179U),44 closures from237-open goal baseline.
Keep scoped ignored evidence/current builds for continuing work; disposable
profiles auto-clean. No owner launch, delivery, peer session or pin change.

## E49: Qualified independent charge retention on native team retry

Productd831c64 plus9929f22 qualifies the E48 fix on Windows and Linux. The
former reserved lifecycle byte records the pre-wipe life count. Retention
requires both the same stage and exactly one native life decrement, rather
than treating every later entry into the same stage as a checkpoint retry.
Enrollment value2 keeps automatic enrollment with existing personal charge;
ordinary voluntary return remains value1. X2CC10 is unchanged; X2RS19 changes
those meanings without adding fields or payload bytes. Older execution states
are intentionally rejected; native progress/settings are unaffected.

retry-inventory-{life,destruction,core}-{windows,linux} result JSONs all exit0.
Life covers both rosters, either pilot, and a living, actually withdrawn or
actually pit-killed counterpart. Mounted fatality45/Y800 matches stock; a
survivor keeps HP9 and energy10 while the fallen pilot keeps energy7, retains
input and cannot Select-revive or charge a life. Last-pilot death spends one
life, completes actual native checkpoint arrival and automatically forms both
actors. Original X2 retains all nine distinct amounts/fractions; the co-op
result now retains each actor's independent18-byte inventory. Actual rollback
while automatic enrollment is pending passes. This replaces the demonstrated
7/10 to7/7 coupling with retained personal amounts in both seat assignments.

Native hostile Rabbit destruction also matches all16 sampled stock fields:
damage2, eject496, retire527. Both seats/rosters, both actors or an actually
withdrawn counterpart, private HP5/9 and energy7/10, actual post-destruction
input and countdown/result rollback pass. Broad native core/capsule and common
fresh-process/reset/plugin regressions pass on both OSes. Reuse unchanged E14
exit evidence. QA source9929f22, SHA256 Windows
5a7296868aa6982f0a4211b40c8fe3cf47e969181922de291cad6286e2a06dc5,
Linux100e59c19b9208170216b0d6ca28e31bbab451007963dece9cc22558f6fa30cf.
State/title builds pass. Standalone source9929f22, labelx2-coop-d831c64,
TRACE ON/REVERSE OFF; SHA256 Windows
824a738d5ce6c477643cc324873aa584e903d97ce81fb16a3258116b22ee05b3,
Linux44657c69ddad4049c2c34e37335cb8134a9b4f5ce1d879166a0bb76b2891532e.
No standalone campaign or release qualification is implied by rebuilding.

A bounded independent focus check accepted the measured retry progress and
kept OBJ-017 open: its generic vehicle contract also requires unprotected
Chaser fatal/resource/life behavior, which remains in OBJ-020 too. Do not
narrow that wording to improve counts. The corrective next action is the four
prepared unprotected Chaser comparisons. Test-onlyc498ab7 adds existing crash
log fields for native contact/prior flags, vehicle HP and blink timers; this
distinguishes02:A6A5 side-contact retirement from02:A810 damage countdown.
No additional inventory instrumentation or guessed7C/7D mapping is added.
Ledger remains155 passed/193 open (14I/179U),44 closures from goal baseline.
Necessary ignored jobs/logs/current builds remain; disposable profiles clean
themselves. No owner launch, release, peer session or dependency pin change.

## E50: Unprotected Chaser terrain and side-contact crashes

The four prepared chaser-damage-{neutral,dash}-{windows,linux} result JSONs
all exit0. Test sourcec498ab7, product9929f22, labelx2-coop-d831c64.
QA SHA256 Windows86547f49c33cd4f25d0c0a54213645d2989bba49ca752acacd1c6584de5e0ad9,
Linux3dbd4c3b32aeb6c9fd200274d0795797d494abad72e934598ddf44fb273cc824.
Their corresponding logs retain common fresh/reset/plugin completions. SDL
dummy video/audio, isolated disposable profiles; no owner window or save use.

Actual Select withdrawal and completed departure supply the sole-pilot
prerequisite. Preparation protection is cleared before each measured lane,
then never refreshed. Both rosters/either pilot compare detached original X2
against co-op at corresponding native world updates. All nine sampled
chassis/action fields match, along with actual rollback and absent-seat
retention. This does not assert byte-identical full player trajectories.

P1 blocks at world83 neutral and67 Dash, chassis1264/5529 or1264/5528.
P2 neutral enters crash phase4 at432, ejects433 and ends523 at2531/5263;
Dash enters phase4 at653, ejects654 and ends744 at5055/5009, chassis4931/4947.
Both OSes retain pilot HP16 and lives2. Native prior-contact05/07, bike HP6/2,
and blink0/0 identify02:A6A5 side-contact retirement;02:A810's depleted-HP
countdown is not the observed cause. These are surviving terrain collisions
and ejections, not actual fatal falls or a qualified dynamic crush trap.

OBJ-017/020 remain open for Chaser fatal/resource/life behavior, including a
living survivor and last-pilot retry. No whole acceptance item closes from
these bounded outcomes:155 passed/193 open (14I/179U),44 closures from the
237-open goal baseline. Next reuse the current native host and existing
mounted-fatality checks to exercise an actual Chaser fatal event; do not add
more inventory instrumentation or guessed7C/7D aliases. Necessary ignored
jobs/logs/current builds remain, temporary profiles auto-clean. No dependency,
delivery, release, owner playtest or peer-session change.

Central issue notes remain local and durable; the latest push terminated
with a Dolt upload failure after its own transfer deadline. No healthy sync
was killed and no shared server/lock was forced.

## E51: Contact-death boss survivor evaluation queued

The first Chaser fall prerequisite failed before any death or product result.
Its13 current-viewport columns691..883 contain no full-width air gap from
drop5491 to native bottom5660. chaser-fall-windows-result.json exit1 and its
log retain that rejected setup. The unsuccessful fixture and mounted-helper
extraction were restored out of the source; stop column sweeps and further
vehicle-fixture extraction for this batch. OBJ-017/020 remain open.

The bounded focus review directed DMG-008 next. Testfb94930 adds one check to
the existing qualified native boss host. Injured1HP and relative positions
prepare actual original boss-contact death; no HP0, death, boss immunity or
success flag is supplied. Either victim,0/10/100-update shooting delays,
actual survivor projectiles, private inventory, unchanged lives/ownership and
actual death/result rollback are the intended checks. Survivor protection and
relative aiming isolate the boss-dead-immunity contract, not ordinary hurt
or authored route acceptance. No result is claimed before execution.

boss-survivor-build-{windows,linux}-result.json are pending. Their original
capacity requests remain live and queued under measured100% local CPU load;
no healthy job is restarted or displaced. The eight prepared encounter jobs
per OS are boss-survivor{1..8}-{windows,linux}-job.json. Run stage2 first; if
its native-contact prerequisite succeeds, evaluate the other existing setups
serially and disposition each. Preserve pending/build/tested states separately.
The read-only Deck check found headroom but no cmake/ninja/cc in PATH; no
remote installation/workspace or source/ROM copy was created. Home free space
was about1.42GiB. Existing SERVER compatibility findings remain unchanged.

Prepared interaction source8710a60 is not included in the queued boss source.
The small build-coop-checks/overlap-wire.patch passes git apply --check and
wires it into the existing host after the current boss binaries are frozen.
player-overlap-{windows,linux}-job.json supply exact subsequent focused jobs.
This is prepared DMG-004 work, not a built/tested/accepted result. Necessary
ignored jobs/logs/current binaries remain for continuing work; disposable
profiles auto-clean. No owner launch, release, save/profile or dependency
change. Ledger155 passed/193 open (14I/179U),44 closures from goal baseline.

## E52: Qualified native player overlap and simultaneous movement

DMG-004 passes at test4a0eb75, unchanged product9929f22/X2RS19. Both
player-overlap-input-{windows,linux} result JSONs exit0, with common
fresh-process/reset/plugin completion. Per roster/OS, twelve individual
separated-versus-overlapping comparisons and nine simultaneous input cases
exercise native walk, jump and dash in both directions. The simultaneous
cases include both Right, opposed Left/Right and both Left. Each lane advances
24 observed original world updates. Each actor's X/Y, horizontal/vertical
velocities and native action match its own independent solo trajectory;
actual displacement, vertical jump rise and ground-dash velocity are required.
Actual overlap-result rollback also passes. This does not compare Zero's
geometry/trajectory to X's or claim authored campaign route clearance.

The initial fixture omitted the existing world observer's enable. After
correction, the next run required horizontal travel during vertical jumping,
which is not the jump acceptance condition. Use measured vertical rise for
that witness; exact X/Y/velocity/action comparisons remain unchanged. Those
failed test runs are retained in player-overlap and player-overlap-native
logs/results and are not qualified results. No product fix was needed here.

Accepted QA source4a0eb75, labelx2-coop-d831c64, TRACE ON/REVERSE OFF.
Windows SHA256ff81ad17c99898a925ed39312f5a42570628d72d6f2d0a87a58e4cf02b72967a;
Linux518fe222ba7df8a72efd55afdf6894543d1bf21a5194bf9455fa25f5fc7e43da.
Ledger156 passed/192 open (14I/178U),45 closures from237-open goal baseline.
Necessary ignored jobs/logs/current binaries remain; temporary profiles clean.

## E53: Seven normal-boss survivor contracts qualified; class34 contact open

Testfb94930 passes boss-survivor{1,2,3,4,6,7,8}-{server,deck} result JSONs.
Each setup runs both rosters/either victim and0/10/100-frame shooting delays.
Actual native boss contact kills the injured1HP teammate; no death/result or
boss-immunity flag is supplied. The living survivor then damages the current
native boss through its real projectile. Ownership, lives2/2, both private
nine-meter/fraction inventories and death/result rollback pass. Raw logs show
hits during visible native death phase2 and after hidden phases4/6; original
boss invulnerability/motion can defer some hits. This qualifies the seven
bounded encounter subcases, not ordinary survivor hurt behavior or routes.

Windows sourcefb94930 QA SHA256dcc16efef776e4541c72c875fa83e19accbe1aec785806a30368cbb727cdfacf;
Linux18da8f856b3b62fa5778a8212a51556b1f1e40281447639a7564083185701135.
Stage2 also passes on the local Windows host; that already-queued run finished
normally. To use available measured capacity, copied these built binaries,
required SDL runtime/ROMs, the existing wrapper and agent-owned catalogs to
SERVER G:/Temp/Codex/mmx2-survivor-20261103 and Deck
/home/deck/Codex/mmx2-survivor-20261103. Ownership markers guard those temporary
roots. Deck glibc2.41 and its runtime dependencies were checked; SDL3 is private
to that task via LD_LIBRARY_PATH. No toolchain or machine-wide changes.
Each host executes serially, with isolated auto-cleaned profiles and SDL dummy
video/audio. The local shared-library copy remains under build-coop-checks;
retain these small task copies until the remaining contact decision is done,
then clean them after preserving useful logs/results/identities locally.

Stage5/class34 X-first contact/death and survivor attacks pass all six cases,
but the Zero-first prerequisite retains HP1 after240 frames, before any death.
The a33f9f1 unclamped victim-position retry at4a0eb75 reproduces that on Deck:
boss7616/1467, player Y1471, lives2/2. The initial clamp hypothesis is rejected;
inspect actual08:D752/D865/D963 contact/overlap/damage guards before treating
this as a fixture issue or a product defect. Existing failures and corrected
position run remain in boss-survivor5-{server,deck} and
boss-survivor5-touch-deck logs/results. DMG-008 remains open. No no-death
substitute, whole boss/campaign acceptance or performance win is inferred.
Product/state/dependency pins are unchanged; no owner launch or release.

## E54: Qualified boss survivor damage after actual teammate deaths

DMG-008 passes using the seven E53 encounter results and completed stage5
qualification on Windows SERVER and Linux Steam Deck. Both
boss-survivor5-phase-{server,deck} result JSONs exit0, each with12 actual
survivor-damage outcomes and common fresh/reset/plugin completion. Each native
boss setup covers either victim/both rosters and shooting delays0/10/100
frames. Lives, actor ownership, both private nine-meter/fraction inventories
and actual death/result rollback pass. No product change was needed here.

The class34 non-contact prerequisite is resolved honestly. At13f3e9d,
boss-parent-victim-server restores the same ready boss phase and projects the
actual failed victim into detached stock X2's one body. That victim was not the
co-op world owner; the prior reference's owner assertion was rejected before
stock ran. Co-op and corrected stock both execute zero08:D752 parent contacts
and retain HP1 after240 frames. Stock ends in phase2/16/10 at7616/1467,
player7616/1471. The result JSON remains exit1 because the parent-death
prerequisite is intentionally unmet. No co-op discrepancy or broad parent
non-applicability is inferred. Reference QA SHA256
9042c0b6fb765fec32ea1619b1381c1d762ec346d1add7ad2413e574fb3eda44.

A bounded focus review directed this stock comparison before substituting the
death source; applied. Reuse E31's original class0 hostile spawn descriptor
only in class34's demonstrated Zero-first non-contact setup. Original
initialization supplies damage4 and its real contact/death result; source1318
executes two observed contact calls for each seat. Both victims die through
that initialized native contact. Survivor attacks hit at frames8/18/205,
reducing boss32 to31; visible death phase2 and hidden phase4 are exercised,
lives remain2/2 and all private charge/fraction values survive. Class34
X-first retains actual native parent-contact death. The first grenade run
incorrectly required that grenade to be the source even when X-first parent
contact had already killed the victim on frame1; preserve that failed fixture
in boss-survivor5-hostile logs and restrict the source setup accordingly.

Accepted stage5 QA sourcecbf18a1, unchanged product9929f22/X2RS19;
labelx2-coop-d831c64, TRACE ON/REVERSE OFF. Windows SHA256
ba561410d3ea761938913d44aecf91724fd725cd0b32c321b655debdb75e4153;
Linux5c305ae583adb1bc25bb801a9f6d755da40621abd132e122985801800d5f1c6c.
Other seven encounter binaries/source remain the exact E53 identities.
This qualifies survivor boss damage across teammate death. Class34 parent
contact in the non-contact phase, ordinary native hurt immunity/flicker,
complete boss patterns and authored routes retain their separate open scope.
Next evaluate visible native death body/colors and hurt behavior with existing
actual-pit/hostile fixtures; stop further parent placement/guard experiments.
Ledger157 passed/191 open (14I/177U),46 closures from237-open goal baseline.
Local raw jobs/results/logs and current builds remain reproducible. Audited
cleanup result JSONs both exit0: removed the task-owned SERVER root78849509
bytes and Deck root70411373 bytes after exact containment/owner checks and
link/nested-repository checks. Windows used native non-forced Remove-Item;
Linux used scoped Python removal. Verified both roots absent; also removed
the unneeded local SDL3 transfer copy. No release, owner playtest, peer
session, dependency or native-save/settings change.


## E55: Visible sequential deaths and native shared-effect pressure (open)

LIF-013 remains open; totals remain157 passed/191 open (14I/177U).
Test-onlyc62682e adds direct composed-frame checks to the existing actual
class17 hostile-contact fixture. Both first victims and0/10/100-frame delays
run in both rosters. HP2 is a prerequisite; the original hostile contact,
death actions, presentation and retry results are never supplied. The
Windows run `death-overlap-windows-result.json` exits0 with all12 cases and
common fresh-process/reset/plugin tails. Each body contributes30/31 composed
frames; delay0 has30 simultaneous body frames, delay10 has19-20. Delay100
correctly has separate body windows. Exact original Zero pixels/placement,
native X upload/pieces, composed rollback and one-life retry all pass.
This Windows-only subset does not close the general row.

`bcfdea0` prepares actual held-Fire charge and native survivor Giga holds;
`b8dd2ea` reuses E23's sound/allocation observer, disabled during rollback.
The newly added requirement of48 successful allocations per visible actor
fails on both OSes: plain/charge47/35, Giga39/48 in the first case. That
assertion incorrectly assumed the offscreen pit's lack of pool pressure.
Do not treat it as a demonstrated product defect or discard native limits.
Original08:A6CD calls00:DA97, which scans native sixteen-bit slot state from
1818 through1CF8 in32-byte steps (40 shared slots).08:A6D1 stops the rest of
the current eight-orb burst on failure. Frozen X1 `7592a20` also retains its
shared native death-effect pool; its death policy does not add private or
unlimited orb storage.

`f6d4ff2` observes the actual first-free slot before every allocation and
checks the original allocator result against that slot/free-space predicate.
The plain Windows run `death-pool-attribution-result.json` records six
bursts/seat,47/35 actual allocations,1/2 full-pool exits omitting1/13 remaining
candidates: all48 candidates/seat are accounted for. SERVER's native Giga
run `death-giga-attribution-server-result.json` similarly records six bursts
per seat,39/48 allocations,2/0 full-pool exits omitting9/0 candidates, again
all48 candidates/seat. Both sound counts are1/1; no incorrect allocation,
unexplained skipped burst or observer loss is found. Both diagnostic runs
exit1 at the deliberately retained all48-success assertion. They are
attribution evidence, not passing qualification. Their Windows QA SHA256 is
`de8f0886a06513aca24a737046758e981fdedbc35f01374f273bbf138caa064a`.

`c0d74c7` corrects that new test prerequisite: require both sounds, all six
original burst calls, actual visible native effects, exact candidate accounting
for full-pool exits, both bodies' actual composed contribution, lock release,
rollback and exactly one native life/retry. No runtime behavior, item contract,
ROM, state ABI or dependency pin changes. Windows/Linux builds remain queued
in the existing measured-capacity pool at this writing:
`death-pool-build-{windows,linux}-result.json` (results pending), using the
existing state-target jobs. Reuse the existing plain/charge/Giga QA jobs once
built; then disposition LIF-013 on both OSes. These are28 actual scenarios
per OS, not additional counted acceptance items. The unused draft
`tests/mmx_coop_hurt_test.inc` prepares DMG-005's detached-stock comparison,
opposite contact sides, either injured seat, actual teammate death and
re-contact after immunity; it is not wired, built, tested or accepted yet.

Temporary portable QA roots owned by this issue are
SERVER `G:/Temp/Codex/mmx2-death-20261103` and Deck
`/home/deck/Codex/mmx2-death-20261103`; both have source/purpose ownership
markers, copied ROMs/private catalogs and muted dummy SDL drivers. Existing
owned cleanup jobs are `death-{server,deck}-cleanup-job.json`; remove these
roots after retaining the needed evidence. Local transfer-only
`build-coop-checks/death-libSDL3.so.0` also needs cleanup. Native saves,
owner settings/focus, delivery directories and owner F: checkouts are untouched.
No complete gameplay area, public package, owner playtest or peer-session
qualification is claimed. The bounded focus audit selected allocator
attribution as the corrective next action; that measurement is now complete.


## E56: Qualified visible sequential/contact deaths with charge and Giga

LIF-013 passes:158 accepted/190 open (14I/176U),47 closures from the
237-open goal baseline. This is one acceptance decision, not56 new items.
The runtime remains9929f22 (X2RS19/X2CC10); all changes in this batch are
checks and evidence. Original E23-E29 pit/body/orb evidence stays accepted.

Actual native hostile contact, both rosters/first victims and both OSes:

| Lane | Actual cases per OS | Tested source | Passing result JSONs |
| --- | ---: | --- | --- |
| Plain0/10/100-frame sequential/simultaneous contact | 12 | c0d74c7 | death-plain-{server,deck}-result.json |
| Actual held-Fire pending charge, same delays | 12 | c62a385 | native-qa-charge-{server,deck}-result.json |
| Original survivor Giga cast/hold/release, then actual hostile death | 4 | c62a385 | native-qa-giga-{server,deck}-result.json |

All six results exit0, including the common fresh-process/reset/plugin tails.
Each actual corpse contributes original body pixels to the composed frame,
with native X upload and exact imported Zero body/placement. Plain/charge
simultaneous body windows are19-30 frames;100-frame deaths have separate
native body windows. Both deaths emit one original sound and all six burst
calls. Every candidate orb is accounted for by actual native allocation or
the original full40-slot pool exit; runtime allocation/presentation and OAM
limits are preserved, without extra storage or fabricated orbs. Both actual
deaths finish exactly one shared native life/retry, and composed death/hold
states pass real rollback.

The corrected Giga cases measure first-body end32/33 and original global-hold
start36/37, with137-139 hold frames retaining native death-orb OAM pieces.
The first body cannot be required to reappear after its original end. Giga
casts and releases naturally; its original damage can remove the initial
enemy, so E31's initialized class0 hostile supplies the second actual death.
That is an explicit hostile prerequisite, not a supplied death/result flag.
No authored campaign route or all possible scene interruption is accepted.

Two rejected oracle assumptions were resolved against original data.
A living charged X's CGRAM pulse is not Zero's own orb palette: independent
native buster ramp index148 is0x7B6F, yielding the observed red247/123/123;
neutral buster highlights remain247 rather than the charge ramp's255.
In the other Giga case16 actor-visible orbs yield12 native OAM entries with
the sprite table full through slot127. The final test requires the actual
original native sprite geometry/opacity, unique OAM slots and first-slot
exclusion, plus exact source tint/highlights and composed restoration.
The failedc0d74c7/82c2f32 charge/Giga runs are rejected oracle prerequisites,
not accepted gameplay runs or demonstrated production defects.

Current accepted QA identities:
- Plain Windows23d4c3f485bf1391c0a9b39fbf9d251dff7a5cf32c29d5e9a9a0fe8b48e0f73e;
  Linux5b5ce8640e30b8ea456d3f7f3974872c5974657ce7daae38877cb2c5f869c636.
- Charge/Giga Windowscc21ac9042058711186eda8cfa0bdaa741cdf57684c652fe33e11ff37df51077;
  Linux813c019c250a5175a778bb115948bac7a32f8411785893e178f0a9ec0e8fd279.

DMG-005 stays open. Actual X seat0 hurt, both directions and both living/
actually-fallen counterpart cases, matches144 original completed controller
updates on both OSes, including two real hits, expired/rearmed immunity,
97 visible/36 hidden protected samples,62 moving samples, resources/lives
and rollback. After teammate death those144 native updates take162 display
frames versus stock144; the earlier frame91 mismatch is exactly91 versus92
completed updates (hurt timer2 versus1). This guest lag is recorded, not
hidden as a performance win; broader runtime/guest pacing remains open.
Original08:95DF..95F7 derives visibility from6B parity and decrements that
native timer. Zero seat1 enters hurt at completed update2 while the detached
X reference is still in native action08; onset-aligned2732e5f comparison is
being built before deciding its response. No hurt defect or pass is claimed
from the different contact onset. Bounded focus audits selected completed
native-response comparison and no speculative presentation changes; applied.

Central issue notes through these findings pushed successfully using the
required process-local30835 port: `e55-beads-push-port30835.log` completes
in142.0s, exit0. An earlier command omitted that override and failed promptly
on unused3307; no database server was restarted. Portable owned SERVER/Deck
QA roots remain for current hurt work with the prepared ownership-checked
cleanup jobs. The local SDL3 transfer-only copy was removed. No release,
owner-facing launch, peer session, save/profile or dependency-pin change.


## E57: final Zero permutations and remaining hurt continuity (2026-11-05)

STY-006 (rescued parts, X-first, P2 enters) passes on SERVER Windows and
WSL Linux. Both `sty006-{server,linux}-current19-beams-result.json` exit0;
the actual game reports pass original entry,31-frame future replay of all
128KiB WRAM plus private context/native ownership and rendered pixels,
original rescue branch, completed return beams and Sigma67 handoff. Both
return unparked at X3665/447,Zero3633/447,HP16; after the original floor fall
both remain alive at X3762/3503,Zero3632/3503,camera3584/3328. Earlier parts
eligibility and approach/health assists remain explicit; acquisition, Sigma
combat and endings are not inferred. Linux images were inspected; the two
Sigma intro images are also present in the retained original-game reference,
not evidence of a co-op artifact or whole-frame equivalence.

Product remains9929f22, X2RS19/X2CC10. Standalone SHA256:
Windows824a738d5ce6c477643cc324873aa584e903d97ce81fb16a3258116b22ee05b3;
Linux44657c69ddad4049c2c34e37335cb8134a9b4f5ce1d879166a0bb76b2891532e.
Existing encounter tool SHA256 remains
2bfe2a9eee7df5aa17942e3c6582598201382450dc189a6f9e7b387841a2a4ac;
current helper at0bb8470 is
8c094158572de2062e94429ec7bb6420ab99fd7b4a8a550cbbf6430aa3a1f9de.
The helper now decodes current19/10 state and waits for actual native beam
completion. Earlier attempts to rejoin during unfinished departure, or require
unparked return during an active beam, are rejected setup assumptions. No
migration or simulation behavior changed. STY001 Windows and003/004 SERVER
Windows also pass; their matching Linux cases remain queued, so those rows
stay open. Closed002/007 are reused without reruns.

The existing hurt comparison at2170168 passes16 cases/OS (both rosters,
either victim, both contact sides, teammate living/already actually dead).
SHA256 Windows1a15a189af39b543d0d4f616b102683b941876687a28f2a53061ea72aa1807f9;
Linux2258833e73450deb925aad62440a5f01f4aa3a80c65fd32d476e8a7e85fee95c.
Each matches144 completed native hurt-response updates, low7-bit actual HP,
immunity/protection/flicker, horizontal recoil and first12 full velocities,
two real hits/re-contact, private inventory/lives, rollback and common tails.
Detached stock keeps the same verified imported X3 collision geometry.
Different contact onset (one update/5px) and later terrain/locomotion are not
qualified by response alignment. Additional guest lag after a death remains
an open runtime/pacing concern, not a claimed performance win.

DMG-005 stays open: a bounded independent focus review identified the missing
hurt-first then teammate-death ordering. Current test0bb8470 prepares actual
hostile teammate deaths after8 recoil or40 protection updates, compares the
whole original first hurt/protection interval through natural expiry, checks
real subsequent re-contact and replay after the actual death.32 cases/OS;
build requests are queued under measured local pressure, not completed tests.
No further timing/receipt framework or disk-cache tooling is added. IMP-012
startup imports directly into private memory without requiring a writable
cache directory; fresh portable story deployments provide relevant evidence,
but its both-roster/platform disposition remains pending.

Ledger159 passed/189 open (14I/175U),48 closures from237-open baseline.
Full scope remains active after the owner's Continue. Final completion now
includes automatically cutting/delivering the next release through X2's
established destination after all remaining acceptance and normal gates.


## E58: single-OS qualification and completed final Zero permutations (2026-11-05)

The owner explicitly clarified that this work needs one OS, validating actual
in-game behavior; a duplicate Windows/Linux pass is unnecessary. Windows is
now the gameplay qualification OS. Cancelled the queued Linux story loop and
continuity build before execution. Existing Linux evidence is retained.
Seats, rosters, actual mechanic/result and meaningful replay gates remain.

STY001/003/004/005/008 now pass on the completed Windows evidence:
`sty001-windows-native-return-result.json` and
`sty{003,004,005,008}-server-native-result.json`, all exit0 with actual game
entry/story results true. Profiles: local
`sty001-win-current19-beams-return` and SERVER
`sty{003,004,005,008}-server-native-20261105`. Every case passes31 future
frames of all128KiB WRAM, private native ownership/context and rendered
pixels; original fight/rescue completes, return beams end, both unparked
living players reach native Sigma67. Missing-parts001/004 retain injured
partner HP6,003 HP10; rescued005/008 retain HP16. Prerequisite parts flags,
approach/health assists remain explicit. All eight final Zero permutations
are qualified using these and existing002/006/007 evidence. Actual parts
acquisition, Sigma fights and endings remain six open STY contracts.

IMP-012 passes from fresh portable Windows deployments in both rosters.
Staging contains the standalone/DLLs, UI assets (fonts/img), mod packages,
required raw ROMs and fresh private profile; no Zero pack or development
checkout/toolchain is needed. Startup `X2CoopSessionEnable` calls the actual
`X2ZeroAssetsFromRom` importer, which verifies and regenerates assets into
private memory on each activation. Its documented contract requires no
writable disk cache. Both roster native story runs exercise this path in
actual gameplay. Reuse unchanged accepted byte/import/source/Unicode checks
E01/E02/E35; this is neither a fabricated disk-cache test nor acceptance of
final packaged launcher, physical controls or release defaults.

Product/binary/tool identities remain E57. Ledger165 passed/183 open
(14I/169U),54 closures from237-open baseline. DMG-005 continuity during
actual teammate death remains the next evaluation on Windows.


### Current ready-to-test queue after E58

- DMG-005: current0bb8470 continuity source is frozen for the one pending
  Windows `state-job.json` build; execution session18689, output
  `hurt-continuity-build-windows-result.json`. Once built, freeze its SHA256
  and run the existing `hurt-windows-job.json` or its guarded SERVER copy.
  Actual32-case qualification and disposition remain undone. Do not rerun
  Linux or accepted death-art/boss cases for this decision.
- ZER-010: prepared50-line native charge/jump/landing check committed d3099d4,
  `tests/mmx_coop_charge_landing_test.inc`. Not yet integrated, built or run.
  Checked `build-coop-checks/charge-landing-integration.patch` adds the existing
  native-host dispatch; apply only after the frozen continuity build finishes.
  `charge-landing-windows-job.json` reuses the existing private QA wrapper.
  Four original charge thresholds per roster, actual jump/landing, continuous
  charge retention, rollback and original8/18 first-beam release are required.

Latest local measured headroom: CPU100%, zero free cores, ~20GiB RAM free,
G: storage idle; queue position5 remains CPU constrained. SERVER has no
compiler/CMake/Ninja in the established Windows toolchain path. Do not
install another toolchain or disturb unrelated work to bypass the queue.
The cancelled Linux requests are retired, not pending validations. No child
Linux request remained in the targeted benchmark-process inspection.

Retained Windows story raw reports/images/current-build states locally under
`build-coop-checks/story-windows-native19-evidence/sty{003,004,005,008}`;
source standalone/helper identities are E57. Existing owner-marked remote QA
roots remain necessary for the pending Windows run; cleanup is outstanding
under their existing ownership-checked jobs after useful evidence is retained.
Central E57/E58 issue notes synced successfully:
`e58-beads-push-port30835.log`,300.1s,exit0. Ledger remains165/183.


## E59: native hurt/death continuity accepted (2026-11-05)

DMG-005 passes on Windows under the owner's single-OS rule. The queued
combined native QA build completed: `hurt-continuity-build-windows-result.json`
child exit0. Before compilation began, test-only74b847b integrated the prepared
held-charge landing check into that same build to avoid a second build queue.
Both decisions use the same frozen QA binarySHA256:
429f9afea18215546b03268d59c456caca1f245fc03ebc7fac369790fae47d23.
Product9929f22 and stateX2RS19/X2CC10 are unchanged. Portable task binary
`mmx_continuity_74b847b.exe` is in the existing owned SERVER QA root; jobs
verify the exact hash before execution. No Linux validation was added.

`hurt-continuity-server-result.json` child exit0 and its raw log establish32
actual native cases:16 per roster, either victim/side, eight each with peer
living, already dead, dying during recoil, or dying during protection blink.
Actual hostile contact kills the peer at victim completed hurt updates9/10
(action0E) or41/42 (action00, immunity6B49/50). No HP0, fallen, immunity,
visibility or recoil result is supplied. The first complete original native
hurt/protection interval is91 completed updates; all new continuity cases
match through its actual expiry. Static living/already-dead cases compare144.
Both paths also observe real second damaging contact after expiry, matching
recipient inventory, unchanged other inventory/lives, actual rollback after
peer death, and common fresh-process/reset/plugin tails.32 comparison rows,
32 continuity rows, and both wrapper completion markers are present.

The earlier5px/one-update contact-onset difference, terrain-dependent later
idle/air state and extra guest/display pacing after corpse/FX are retained
as caveats. Acceptance compares completed hurt responses with the same
verified imported Zero collision geometry; it does not assert contact,
terrain or performance equivalence. Broader MAP/runtime work remains open.

The bounded independent focus check rejected more preparation/extra Linux
work and selected completing the corrected SERVER Sigma run; applied. First
attempt failed before combat because the helper used unsupported save12.
Corrected9061aea uses private native slots7/8. `sigma-slots-server-result.json`
child exit0: original class67 initializes32HP, an actual projectile depletes
the prepared1HP boss to0 in native death routine4, and original continuation
allocates class5E64HP. Raw `sigma-story.json` and state8 retain the actual
next phase; this first form alone does not close STY013/014.

Current next runs: `charge-landing-server-job.json` uses the same verified QA
binary and existing private wrapper; `sigma-final-server-job.json` resumes
actual first-form state8 and tests final-form damage/ending progression with
the unchanged standalone. They are queued/running, not accepted. No more
harness, duplicate build or profile preparation is needed for these decisions.
Ledger166 passed/182 open (14I/168U),55 closures from237-open baseline.


## E60: held Zero charge through native jumping/landing (2026-11-05)

ZER-010 passes on Windows using the existing native host. Build/testca1330e
has QA SHA256b487700f9e427f948aeb51c67a780d17d4c8cb421bc20ccb086837af51cbe357.
`charge-landing-fulljump-build-result.json` and guarded
`charge-landing-fulljump-server-result.json` child exits0. Eight actual cases:
original held thresholds21/81/141/201, Zero in either seat/roster. Every case
observes35 airborne native updates,50px rise and natural idle landing at40;
charge never decreases or starts a burst/slash prematurely. Retained charge
then genuinely reaches201 and releases the original first beam at8/recovery18.
HP16,lives2,both living players and actual ascent/landing rollback all pass,
as do fresh-process/reset/plugin tails and both wrapper completion markers.

The first run was rejected before charging: the shared setup finishes its
native movement check, with Zero seat1 in action04/02.1968a1d lets original
neutral input/physics settle before saving the start; it supplies no result.
That run retains charge through an actual short jump/landing but fails the
fixture's full-height prerequisite. ca1330e holds jump16 updates, retaining
the same32px minimum-rise, live charge, resources and release assertions.
No production charge fix, extra OS pass, death-art rerun or new harness is
needed. Production9929f22 and X2RS19/X2CC10 stay unchanged.

The rescued/X-first Sigma final-form run also completes, but STY-014 stays
open pending stock presentation comparison and remaining roster/seat cases.
`sigma-final-server-result.json` child0 resumes actual first-form state8.
Original class5E initializes64HP, actual projectile damage depletes the
prepared1HP boss to0 in native routine4. X remains HP16 and Zero HP10,
both alive/unparked after that hit.36,000 natural post-defeat updates reach
original escape, cliff dialogue, scrolling character/boss credits and the
stable native `[2,6,4,4]` Capcom Thanks-for-playing screen. Raw reports and21
images are retained in `sigma-final-rescued-x-evidence`; the contact sheet
was inspected. Earlier parts eligibility/health/position assists are explicit.
An apparent persistent Zero on the final screen needs the existing queued
stock reference before deciding whether it is original or a co-op artifact.
No final ending contract is closed from one permutation.

Ledger167 passed/181 open (14I/167U),56 closures from237-open baseline.


## E61: restored-parts native Sigma/ending accepted (2026-11-05)

STY-014 passes on Windows. E60 supplies rescued/X-first/P1, first and final
native forms and the full36,000 post-defeat update timeline. Current helper
1792071 reuses actual current-build Sigma arena inputs; no old-state migration.
`sigma-sty006-server-result.json`, `sigma-sty008-server-result.json` and
`sigma-sty007-server-result.json` all child exit0 complete the remaining
roster/entrant cases.007 obtains a fresh prerequisite through the original
Zero rescue because its historical state predates current19/10. Every case
observes native initialized class6732HP and class5E64HP, reduces them to1 as
an explicit prerequisite, then actual input/projectiles cause native HP0/
death routine4. No death, victory, ending, actor allocation or branch-result
flag is supplied. Original escape, cliff narrative, scrolling credits and
final Capcom screen all complete. Both players remain alive after the final
hit: X/Zero HP16/10 (005),10/14 (006),16/10 (008),8/16 (007).

The four-case contact sheet was inspected: the original blue X and native
story Zero appear in their intended ending roles in every configured roster.
The native Capcom Zero is not a stale imported co-op actor. Stock complete
reference `sigma-stock-server-result.json` exits0. Both stable co-op final
screen hashes are present in the original stock ending:
e0b0625be0f59a27816a094dbc86b4a8875b82c8392a4c0736a353f833f3833a and
01b6e0b923883d9dbe006f02c5131336007e9eb78e4c844351a024640dcc3b6c.
The phase6 green saber/yellow bullet logo animation is also original: stock
at19,260 post-defeat updates has the same native actor0/phase6 plus native
projectile actors at3544/3608;006 captures it60 updates earlier. Terminal
mode `[2,6,4,4]` is the original Thanks-for-playing screen, including that
introductory animation; stable phase8 follows in the retained full timeline.
Stop subsequent runs after reaching that verified screen and drawing wait,
rather than repeating minutes of its idle display.

New necessary raw reports, cliff/final images and current-state5/6 are retained
under `build-coop-checks/sigma-rescued-permutations/sty{006,008,007}`;005 remains
in `sigma-final-rescued-x-evidence` with the full timeline and stock image.
Native full-pattern/force behavior, actual X-Hunter part acquisition,
traversal and real peer rollback are not established by these assisted native
completion runs. Their existing NAT/DMG/MAP/NET contracts remain open. The
missing-parts original reference also completes; its four co-op cases are
now running serially. No source/runtime/state/dependency change or release.

The limited existing Sigma observations see projected sequences00/49; a
bounded query of six existing Windows vehicle logs finds no7C/7D request.
Neither observation identifies those remaining authored triggers or closes
an animation item; stop that query without expanding an inventory.

Owner single-OS clarification also supersedes NET-017's former mixed-OS
validation gate: qualify actual current gameplay between Windows machines.
The durable goal uses chosen-OS peers; NET-017 remains open with no count
credit from this scope clarification. Full protocol/feature requirements
remain. Ledger168 passed/180 open (14I/166U),57 closures from237-open baseline.


## E62: missing-parts Sigma/ending and fallen-player distinction (2026-11-05)

STY-013 passes. `sigma-sty{001,003,004,002}-server-result.json` all child exit0,
covering both rosters and entrants with the native earlier-parts bytes zero.
Each original class67/5E initializes32/64HP, takes actual fatal projectile
contact after the documented1HP prerequisite, enters native death routine4,
then completes original escape, cliff narrative, scrolling credits and
Capcom Thanks-for-playing. Earlier parts eligibility, health/protection and
shooter positioning remain explicit assists. No success/ending flag is set.

All four missing-parts cliff/final image groups were inspected. The stock
missing-parts run also exits0, using no co-op. Its cliff presentation matches
the co-op reference, and its final native Black Zero screen exactly matches
001 SHA25623405a708d125c1d9ce821226349b0523115164df22db2f3616d24a8dc07007f.
The changed native final-screen color relative to the restored-parts branch
is retained, not normalized away. Complete raw reports, key images and
current-state5/6 are retained in `sigma-missing-permutations/sty{001,003,004,002}`
with the matching stock report/image and the four-case contact sheet.

Actual final-hit contexts:
-001: X16 alive; co-op P2 Zero fallen,HP0.
-003: co-op P1 Zero16 and X4 alive.
-004: co-op P1 Zero fallen,HP0; P2 X16 alive.
-002: X4 and co-op P2 Zero16 alive.

Ending state5 independently retains the fallen Zero status2 in001/004.
The original narrative Zero still appears in its native role, including the
credits/logo sequence. This is not revival of the co-op player. It adds the
bounded Sigma/fallen-Zero subcase to SCN-016 without closing its unavailable-X,
capsule or other interruption variants. Full attack/force patterns, traversal,
actual part acquisition/persistence and real peer rollback remain under their
existing open contracts; health/position assists do not establish them.

The entire eight-case native Sigma/ending roster/entrant/parts set now passes
on Windows. Only STY009..012 remain: original Violen/Serges/Agile room fights
and actual Zero part acquisition/persistence. Ledger169 passed/179 open
(14I/165U),58 closures from237-open baseline. Product9929f22 and state19/10
remain unchanged; no release, owner launch or dependency change.

Next concrete decision is ZER-027. The frozen X1 original contract at7592a20
explicitly preserves an existing charge during ordinary0E hurt (no growth or
release during recoil), then resumes hold/release when playable. Other
non-playable transitions cancel burst/saber state. Test-only3cdebf7/8cd1fe7
reuses the already qualified native class17 hostile and completed-controller
observation: four thresholds held/released, ground/air burst windup, saber,
and already-fired beam for both Zero seats (24 cases). Charge/attacks are
prepared by real input; protection/position prepare contact but no damage,
hurt, immunity or cancellation result is supplied. It also checks actual
rollback, inventories/lives and proper survival of a fired native beam.
Current Windows QA SHA2567557cbf18f6948a3d017ad3835544801bf2c81018a9145b1f99c9e671bc4f1e8
builds successfully; `hurt-charge-server-job.json` is queued/running, not
accepted. No extra OS pass, general harness or old-state conversion is added.


## E63: original Zero hurt/charge and cancellation accepted (2026-11-05)

ZER-027 passes on Windows. Final test-only5446b17 QA:
a62b8f9aa452273be725a1d5e4773a3d0568268ddc30a82bac11fe67fd94bef9.
`hurt-charge-final-build-result.json` and guarded
`hurt-charge-final-server-result.json` child exit0.24 actual cases,12 per
roster: thresholds21/81/141/201 held and released during recoil (16 cases),
genuine grounded/airborne burst windup, grounded saber and a live fired beam
(two cases each). Both original Zero seats take actual class17 contact damage;
29 completed controllers begin and finish in native0E hurt per case. Every
pending charge stays frozen without burst/slash, then all16 actual releases
create a new native projectile. Ground/air windup and saber clear, the tagged
blade retires, and both already-fired beams remain alive at cancellation.
HP14,lives2,both living actors/private inventories, actual hurt rollback and
common fresh-process/reset/plugin tails all pass. Both wrapper completion
markers are present. No result charge, hurt, damage or cancellation state is
supplied; positions/protection prepare the genuine attacks/contact only.

Oracle source is the frozen original X1 contract7592a20 lines775..779:
ordinary hurt retains charge with no growth/firing, then resumes hold/release.
Other non-playable attack state cancels. The first failed check incorrectly
latched at HP loss: original hurt begins inside a subsequent controller
update. Record actual entry9430 and completion94C1; a transition from entry00
or08 into0E legitimately advances the charge first. Thresholds settle at23/
83/143 (P2 Zero) or24/84/144 (P1 Zero), with full201 capped, then remain exact
through all29 steady hurt updates. Release input is sent once actual recoil
starts, not merely after HP loss.

The second failed witness used an arbitrary distance from shooter to infer
emission. Same-world ordinary-release controls and actual slot masks show
both seats create native partial shots, including P1 after hurt. Use a newly
active owned native slot (or actual emitted full beam/native enemy damage),
not proximity. Diagnostic buildd783374 passes; final5446b17 removes those
control snapshot/release traces and still passes all24 cases, proving the
controls are not a required preparation. Raw rejected and passing logs and
exact source/binary identities remain in the existing checks directory.
No gameplay defect or production change is established from either rejected
oracle. Stop further attribution/tooling for this resolved decision.

These ordinary0E results do not qualify captures, ground-shock stun, script,
menu, death or stage-clear fire-lock variants; their existing DMG/ZER/SCN
contracts remain open. Product9929f22 and X2RS19/X2CC10 remain unchanged.
Ledger170 passed/178 open (14I/164U),59 closures from237-open baseline.


Completed-profile scratch cleanup (2026-11-05): the owner-checked SERVER job
`sigma-profile-copy-cleanup-file-result.json` exits0 and removes51 disposable
EXE/DLL copies (629,209,032 bytes) from17 completed private story profiles.
Reports, original images, current snapshots and canonical runtime remain.
The earlier zero disk estimate, long command transport and UTF8-BOM job-file
attempts did not run the deletion; the short script-file job completed it.
The bounded focus check selected one real optional-room attempt next;
`a86e8dd` first attempted the original lower doors29:DA8A/DABD with a
rejected stage2 setup: native camera limits clipped the owner, followed by
a real fall before room entry/rejoin. No gameplay defect or part acceptance
is inferred. The29:D3D1 event directory places these ordinary door records in
stage1 (D626..DACD); that alone does not identify a Hunter room. `a466412` corrects the native loader/eligibility and
bypasses prior traversal bounds only to the pre-room viewport, retaining
original door/arena/encounter results. That second attempt also rejects
the prerequisite: P2 rejoins in the earlier viewport and the native party
tether pulls the manually moved owner away. The retained61 samples contain
no live Hunter or awarded part. After these two setup failures, switch to
the accepted upgrade-test architecture instead of further teleport tuning:
`fc44c1a` uses the native checkpoint loader to acquire the full actual room
with both players together, then restores its private31-byte position-table
edit before crossing the original door. No actor/door/arena/part/victory
result is supplied. The original door moves the camera4608->4864, but
continuing Right beyond its animation (`60ac5fd`, QA SHA256
`e5f2070047cd568517fc90f96d3095255d080699c2cea7265ab36ceecc9ba90d`)
reveals the ordinary stage1 class3B boss, already identified in BOS-001.
The entry-only heuristic accepted any32HP actor and was insufficient.
Reject the supposed Hunter identification even though the narrow native
QA run/common tails exit0; no STY count credit is taken. Remove that
prototype and both failed TCP helper branches, keeping the accepted
Sigma/hurt/charge helpers unchanged. The raw two TCP reports and native
logs remain for this rejected setup; it is not a production defect.
STY009..012 all remain open. The next Hunter attempt must first identify
the actual conditional Hunter doorway/stream and its specific actor,
using original data rather than ordinary boss-door resemblance.

E61-E63 central issue updates synced successfully with `e63-beads-push-retry-
port30835.log` (105.8s, exit0). Production remains9929f22; automatic release retains its existing gate:
all178 remaining required contracts must be resolved and validated first.

Rejected-prototype cleanup: `hunter-rejected-cleanup-result.json` exits0.
Remove the two failed private TCP profiles' six EXE/DLL copies
(74,024,592 bytes), both rejected SERVER native QA binaries
(32,169,011 bytes each), and the SHA-checked local rejected
QA executable (32,169,011 bytes). Preserve raw reports, original images,
current snapshots, canonical Game and accepted hurt/charge QA binaries.
Restore the staged Sigma helpers to their accepted source. A tracked diff
against df5bf90 confirms tests/tools/runtime/mod/build/pin sources exactly
match the last accepted E63 state; only findings/documentation remain.
Do not reuse the removed prototype's generic32HP-actor check as Hunter
identity. No additional acceptance credit is taken.


## Evaluate unverified checks before deferred fixes (2026-11-05, E64)

Owner defers the14 known implementation gaps until the partial/unverified
checks are evaluated. Add confirmed defects to the existing I list, retaining
IDs/contracts; U-to-I is an evaluated finding, not a pass. Failed setup is U.

RES-008 passes in actual Windows native gameplay. Reuse original29:D69A
Heart Tank allocation, contact, upgrade/refill lock and retirement. Existing
checkpoint/position/protection assists bypass approach only. Test5bb0550
observes the real shared maximum16->18 with either collector in both rosters;
collector HP18 and partner HP16 stay distinct. Capture both actual HUD
columns after the grant, then use the detached original Cx4/OAM output with
the earned maximum and each observed HP as the independent reference. All
eight1280-pixel columns match exactly (554 opaque pixels each). Actual
post-award save/replay preserves inventory, both bodies and composed HUD.
`heart-earned-hud-server-result.json` child0 includes both common completion
markers; QA SHA2560bde45a6848d96180c0fa54253dce37c23859c901c4254210bd45ea183e587ea.
Existing E27 fallen/lock cases are reused rather than repeated. Production
9929f22 and all dependency/ROM identities remain unchanged.171PASS/14I/163U.

RES-007 is still U. First size setup confused subtype bit7 (persistence)
with size: both00 and80 produce a large8-unit drop. Original01:D2B9..C2
chooses8 when subtype&7F is zero, otherwise2; use actual81 for small.
That rejected oracle is not a product defect. Corrected8609315/SHA
79c002f4458040345dc59d7d461884b6f618059aa43d1f4cb55ac605933c2b23
compares native/co-op small ammo4->6 for P1; P2 native4->6/co-op4->4 needs
actual contact/other-inventory attribution. The minimal a65b494 diagnostic
is running. No mismatch is yet credited as an implementation gap.
The bounded focus check selects the existing actual stage2 SubTank fixture
and detached original grant/shared-inventory/menu/rollback comparison next;
stop further event-directory exploration or all-four fixture design until
that concrete site is evaluated.


E65 resolves RES-007 through actual native measurements: source244303f,
`pickup-sizes-clear-reference-server-result.json` child0, SHA256
1b4718cb7375cc15b4680e4f7db6af72e91cfd4bc5f66295ef81c9e6a7fafc61.
All80 co-op cases match80 original references for both ordinary drop sizes,
collectors/rosters, caps, automatic refill and overflow/full tanks. All9
noncollector meters/fractions and HP stay unchanged; lives/locks/retirement,
actual rollback and common tails pass. The observed P2 discrepancy was an
overlapping-contact prerequisite: P1 legitimately got2 units, not P2.
The existing safe-landing helper yields a native-clear32px separation when
called from the real body reference. Do not invent an embedded96px reference
for that helper. No production defect or fix is demonstrated.
172PASS/14I/162U;61 closures from the237-open baseline.

E66 is partial RES-009 evidence, with no count credit. Native e0fb70c/SHA
8c371c8cbc73c4ea3a44834e89b0a0104ad656876a248bb3b0dcf385b527a2bb
passes `subtank-earned-server-result.json` on Windows. The actual stage2
SubTank matches detached original84-update grant00->40,80/00/00/00. Both
collectors/rosters retain all9 private meters/fractions. Native HP drops
fill80->8A, both personal menus consume only their own healing, and actual
consumed fill80/earned40 persist into stage1 original initialization. Actual
refill/menu/stage-state rollback and common tails pass. No grant/fill/result
flag supplied. Approach/loader/HP/protection/earlier normal-weapon availability
are explicit prerequisites. Evaluate the remaining three original SubTanks
and appropriate multiple-slot/menu cases before closing the whole contract.


E65 correction: original00:C5DA compacts the total charge across unlocked
SubTanks with maximum0E per slot;00:C2B5 treats0E as full. The9F(31-unit)
full-tank prerequisite was invalid. Reopen RES-007 and repeat only its16
affected health-overflow pairs with8E(14); the other64 matched native pairs
remain valid. This is not an implementation-gap finding. Current171/177
(14I/163U). Similarly replace invalid31-unit earlier-tank prerequisites in
RES-009 before attributing its slot/menu failure. Native charge redistribution
can move tank bytes; preserve original semantics instead of inventing immutable
per-slot contents. Other new-site prerequisites still need correction: stage3
left approach falls below the tank/culls it; stage5 partner has no safe ground
return in the chosen placement. Stage4 actual grant succeeded; filling moved
to a known safe original stage. The corrected native bounds/filling tests are
retained, without acceptance credit for the still-unverified three sites.

E65 corrected acceptance: `pickup-valid-full-server-result.json` exits0
(source4d3545e, SHA256a351cd88ff49cfdbbe88020c4c64fedc50aa520135879665886af7252d95f61e).
The16 affected matched co-op/native full/overflow pairs now use valid8E
capacity14; two completion markers and all inventory/HP/life/lock/retirement/
rollback checks pass. Retain the64 unaffected original pairs without repeating
them. RES-007 returns to PASS,172/176 (14I/162U). Invalid31-unit fixtures
are superseded; no product bug or fix is inferred.


E67 partial DMG-003: Windows `friendly-native-server-result.json` child0,
source3283918, QA SHA256
9de5e1f4855d6b0c585533e72aaa1e0be557ab28efb0cbe0366b78167611cda8.
Nine actual-input normal weapons x2 shooters x2 rosters=36 cases cross a
living unprotected teammate with initialized original offensive boxes. HP,
immunity, native hurt action and alive status stay unchanged. Original Zero
beam sequences and tagged saber also cross the teammate; the identical saved
saber then really hits/kills the original hostile. Actual rollback and both
common completion markers pass. Charged/special cases remain; no count credit.

E68 partial RES-009: Windows `tank-cursor-site2-server-result.json` child0,
source90ea7c6, QA SHA256
9f4409692a8583180362e78eb7a473ec867258739b0592e8b05a06632d3f796e.
Original stage4 event29:E28F/sub20 at56,2098 matches detached original
C0->E0/8E,8E,80,00. Four genuine acquisitions cover both collectors/rosters,
all9 private meters/fractions and original award/lock/retirement/rollback.
Five real health drops fill newly earned slot2 to8A. All eight actual menu
uses select native cursor26 before Y, consume slot2, heal only their owner
and preserve prior full8E slots. Native stage entry/exit, earned flag and
consumed fill persist through eight actual stage loads/rollback, both alive.
Internal opcode/state samplers observed no samples and were removed: their
failed instrumentation does not invalidate directly observed native cursor/
distinct-buffer/HP results. Now2/4 locations qualified; stage3 andstage5
prerequisites remain unverified. Ledger172PASS/14I/162U is unchanged.

Rejected oracles retained only for attribution: the first cocoon saber did
real native damage16->14, not16->0; it did not cross the native12HP threshold,
so its later retry is not a scripted-defeat finding. Use legal12HP and retain
native damage limits before evaluating recovery/successor behavior. Charged
Crystal activates a non-offensive native time effect; zero offensive boxes
is not itself a failure. The open-room slide-turn probe is inapplicable to
frozen X1 b7e3178/f77a4bd: MmxZeroSlideHold requires standing_blocked, i.e.
a real low ceiling. Native open-room dash-to-walk turnaround is not that
contract. Remove that probe rather than recording a false implementation gap.
Only a genuine constrained passage can qualify ZER011/025/026.


E69 closes DMG-003 and DMG-018 without a product fix. Windows0507867,
SHA256f0d421c2889ad7095e9b06c4fc5c3fc5ec87345944a40a23a79d0a40dccb3de5.
`friendly-native-special-server-result.json` child0,34 charged native weapon
cases across both seats/rosters; native charge readiness before actual release
(C8 for most weapons,8C/08 for Silk in the retained raw logs), live
offensive geometry, unchanged unprotected teammate HP/hurt/immunity/status
and actual rollback. Crystal's charged time effect correctly has no attack
box: native reserve1C00->1900 and original shared flags/time register changes
establish activation. Both original Zero beam phases explicitly intersect
the teammate; both sabers also retain positive native enemy-hit/death lanes.
Two common completion markers. Combine with E67's36 normal cases, retained
without rerun. This qualifies friendly-fire behavior, not all weapon fidelity.

`zero-native-threshold-server-result.json` child0/two markers uses the real
original stage1 boss/checkpoint4. Both genuine full charge/beam sequences
retire before a real tagged saber; actual original parent damage is limited
to2, taking legal12->10. Native recovery restores12 (394/380 observations),
then original code spawns live4B/HP12 after397/383 frames in the two rosters.
Lives2/2, stage1 and actual successor rollback pass. Legal parent12HP, aim,
protection and moving the party back to original safe floor after contact
bypass setup/traversal only. Never supply native recovery, successor or death
results. Existing E06 Zero native final kills/real returns cover remaining
defeat paths; no repeat of those accepted fights. The earlier16->14 hit did
not reach the threshold, so its failed oracle is superseded, not an I finding.
Current174PASS/14I/160U=174open;63 closures from237-open baseline.


E70 partial RES-009: actual stage5 native29:E6DE/sub10 now passes, making
3/4 authored SubTanks qualified. Windows `tank-native-site3-windows-result.json`
child0/two common markers, sourcee04e455, SHA256
862644051c908f1f99a377982aa93aaec730a626d8db379f08eab9062b84b4a4.
Detached original grant E0->F0/8E,8E,8E,80 matches all four genuine co-op
acquisitions (both collectors/rosters), all9 private inventories unchanged.
Five real HP drops fill new slot3 to8A; all eight actual menus select cursor28
before Y, heal only their owner, consume slot3 and retain three prior full14
tanks. Original right-column navigation needs an extra Left before exiting.
Actual grant/refill/menu/stage rollback and eight original stage-persistence
cases pass. Arrival uses measured clear space to the right, rather than the
old solid left wall.

Stage3 remains U. Its narrow alcove cannot supply the initial32px enrollment
spacing. Original entrance/forward-edge approache04e455 placed actors beyond
the physical controller viewport and lost both before event acquisition.
Native checkpoint table06:A4C5 gives stage3 CP1 record269, native prefix
02000900, position368,992, camera272,992 and vertical range256..1824; CP0
prefix00000000/upper entrance was the wrong region.837f35d uses originalCP1
and a visible streaming approach: both actors now stay alive, but target
class5/sub80 is still missing (1579,1359/camera1331,1263).
`tank-water-checkpoint-windows-result.json` child1, SHA256
56d3b4c4faadb4d6396fa06c6609aa8c86c0ca4cedcb3593eedcab3275686263.
No award/refill/menu result or product defect is established. Stop further
blind coordinate/activation-edge variations; obtain the correct original
stage3 route/event context during systematic authored-route qualification.
Current174PASS/14I/160U=174open; deferred implementation phase remains later.

Storage: owner-guarded `e69-rejected-qa-cleanup-result.json` child0 removes
10 exact inactive failed-prerequisite QA executables from the owned SERVER
root,321791767bytes. Accepted binaries, original ROMs, profiles, reports and
raw evidence remain. Existing local target is reused in place; no release
folder or owner saves/settings touched. E69 central Beads push completed0
after115.8s; other-helper contention was waited out without forcing locks.


E71 owner scope correction: SubTank qualification is about shared ownership,
fill, collector/menu isolation, persistence and rollback. E66/E68/E70 already
establish that contract, so RES-009 passes; the failed stage3 location setup
is no longer work or a release blocker. The extra location checks were scope
creep, not necessary co-op qualification. Retire56 generic MAP audits and8
exhaustive native boss-pattern audits as OUT, with stable historical IDs and
no pass credit. Keep mechanism-specific co-op targeting, captures, forces,
collisions, scripts, shared progression, view/resources and netplay checks.
Representative native evidence covers common affected handlers; expand for a
distinct co-op code path or demonstrated regression. Remaining part/support/
door/camera/runtime wording follows this rule. Active284=175PASS+14I+95U;
109open. This reconciles E70 via one existing-evidence co-op closure and64
scope removals, not65 measured passes. Deferred implementation sequence stays.
No further game builds or location tests are needed for this documentation
and scope correction.


E72: charged Crystal time-effect owner deadlock is confirmed (WPN-007 I).
Sourceb9ca90a, Windows QA
3dc00f7640e19c74e2490b540bf1099a089e6e9015af97f5ef1ca6053dcc3348;
`crystal-orders-roster0-windows-result.json` and roster1 both intentionally1.
Each roster runs original, P1-only, P2-only and two genuine stagger orders.
Native weapon-cycle selects2/command01; full charge and personal energy
debits are real. Original/P1-only expire181 updates with179 held. P2-only
and P2-first remain held1200 updates at1F2B/1F4F=1/2; the other request
stays native-blocked. P1-first debits both and releases183; no claim of full
recast fidelity. Active-effect rollback passes. Diagnostic world counts are
restored around replay and do not include its discarded work. Source freeze
policy parks the partner controller/owned passes; investigate that owner
path in the deferred implementation phase. No product fix applied.

E73: WPN-004 passes native pool-pressure isolation on Windows219722f,
SHA256937aae19a1c2f7198541a4e4690697e063fe06751d1434eceb629f251ab1fa20,
`pool-pressure-windows-result.json` child0/two completion markers. Actual
repeated firing reaches the original3-shot ceiling for both owners/rosters,
mask007/counter3. Counterpart firing remains available. Real offscreen
retirement and native reallocation preserve counterpart mask001; final
retirement plus32 neutral frames leaves both pools and counters0. Actual
rollback and common fresh/reset/plugin gates pass. Only positions preserve
pressure; never seed live flags, counters or allocator results.

E74: DMG-017 passes representative shared-hit histories on Windows7b94289,
SHA2561eff60d5612bdfb77be0a14639d060b7b0b1363bbad9ef704560281580405f23.
Both `shared-boss-native-state-windows-result.json` and
`shared-fatal-native-state-windows-result.json` exit0 with two markers each.
Two actual stock bullets from one owner versus one per co-op owner, both
orders/rosters: all96 actual world samples match HP, damage-table byte28,
native hurt/flash timer35 and lifecycle. The initialized32HP boss takes1
damage and has60 live immunity samples; the actual1HP hostile's native
death history matches too. Actual impact rollback and common gates pass.
Native03:B62B sets35=3C;03:B505 advances it. The internal damage-opcode
sampler was unreached and removed; it established no defect. Repurposed
death-state bytes are not additional damage events. No outcome fields set.

Current284 active=177PASS+15I+92U,107open;64 OUT retained without new scope
changes. Runtime9929f22 and X2RS19/X2CC10 unchanged. No new game-content
audit or second-OS pass; the newly confirmed time-effect defect joins the
deferred implementation list. All new tests use existing headless/muted
Windows native host and disposable profiles.


## E75: simultaneous Bubble held-charge divergence is deferred

WPN-010 is now I, without pass credit. Runtime9929f22 and X2RS19/X2CC10
remain unchanged. All new code is in the existing native QA host.

The decisive Windows run is source11a716a, QA SHA256
`e41bb4bb902b40c0d5bb2045d4dbbbf1a882a21b9938c44d8608ead86c352ebb`.
`build-coop-checks/bubble-precharge-{build-result,windows-job,windows-result}.json`
and `bubble-precharge-windows.log` retain the exact command, binary guard,
host telemetry and native results. Build child0; reproduction intentionally
child1 after both rosters, failure mask0F. No duplicate Linux pass.

Actual shoulder input selects native Bubble Splash. Each isolated caster
starts with a0400 reserve, holds native Y for201 input frames, reaches clockC8
and action4000, and retains0240 with one genuine warmup shot (mask040 in the
X-first source;008 in Zero-first). X's original detached control is prepared
from that same X seat, position and state. Zero's comparison uses its own
quiet counterpart control, preserving original imported muzzle differences.
Other-player weapon changes leave these matched single-caster controls equal.

Two simultaneous native Y inputs0002/0002 also produce4000/4000 andC8/C8 in
201 frames, but each reserve is00E0 and both pools are empty. Both seats in
both roster assignments reproduce the extra0160 expenditure and different
pre-release shot history. This is established before any measured release;
no particular root cause, permanent firing failure or eventual dual lifetime
is inferred. Held-state actual rollback passes. Energy, shot allocation,
charge and expenditure outcomes are never supplied by the test.

Supporting testd7434eb, QA SHA256
`2fe0d9bc82c9c7e9d79be61ea193fd51a56d5955818ead5b0d6221a00f1c2060`,
passes `bubble-paired-{quiet,contact}-windows-result.json`, each child0 and
two common completion markers. Quiet creator-relative geometry, native phase,
mask, reserve and selected weapon match all960 samples for every caster/control;
each has282 active samples. The other player moves and changes its own weapon.
Contact reuses the previously qualified initialized class3B boss, never moving
or assigning the boss result: genuine shield contact supplies one damage point
in all eight cases, each actual reserve/pool depletes and retires, counterpart
reserve remains0400 and its pool stays unused. Active state rollback passes.

These supporting contact observations do not establish exact hostile effect
update duration. The existing00CE73 observer counts world starts; a subsequent
video-frame sample can observe suspended work. Hostile phase equality and
world-start active counts are not accepted as full charged fidelity. WPN-009
remains U. Initial mismatches comparing X's launch geometry to imported Zero,
an unready class17 target, the wrong world-owner projection in the boss setup,
and fixed display-count charging are rejected prerequisites. Only the matched
held-charge divergence above is a new confirmed product defect.

The final unverified default dual trace atb490d9c (QA
`f217b634a9e51b312fe6e2d021cab0db7d2f274cff08c0777eec957224aa01f5`)
and attributionaffcffe (QA
`cf5eb7e3e6e607ed9c9a329ead4757bb7ff761563e02759c4079486ccf86eb5b`)
intentionally stop at the divergent first dual sample. Reuse the decisive
pre-release job when implementing; do not repeat these failures as acceptance.
The normal Bubble probe retains the later dual motion/depletion/rollback
comparison for qualification after repair.

Current ledger284 active:177PASS,16I,91U=107open;64 historical OUT unchanged.
Defer this defect with the original14 gaps and the E72 Crystal defect, continue
other unverified co-op checks, then fix/validate the accumulated list. Native
saves/settings remain untouched. Guarded runs use isolated auto-cleaned
profiles and dummy SDL video/audio; retain the small QA logs/jobs in the existing
build-coop-checks evidence directory until final qualification/cleanup.


## E76: existing common-profile negotiation gate is qualified

NET-023 passes from retained real X2 tests and the unchanged negotiation path;
no new build or gameplay run is needed. `src/x2_netplay.c` is unchanged since
8703c04; the profile logic in engine05786e50 and net01b83e11 is clean at the
pinned revisions. Actual SDL SSE2/AVX2/NEON availability, available generated/
portable backends and architecture enter the per-seat transcript. X2C1 offers
only portable-C profile0. The shared host waits for agreement before rollback
boot/frame0. Selection is fixed; repeated/late setup and changed offers/ACKs
refuse rather than renegotiate. Existing build/content checks stay mandatory.

`lan-qualified.json` retains source8703c04 and exact binaries Windows
3bad22f289c81905aa79f7ae24a45481ffcbce20ff5e4199359670980c1a296e / Deck
f1ded5a3968ddd4f4aaa835e63b8fe8616e13309599368b7ca5c7012aca1d057.
Both real machines agreed transcript844aadcf before rollback boot and retained
it through38 correction episodes and native state-menu operations. This is
startup/session evidence, not active campaign coverage.

`netplay-viewport-windows-active-result.json` is0. Each retained peer log under
`netplay-viewport-windows-active/peer{0,1}/pair.log` contains one profile0 /
qualification58324331 / transcript844aadcf settlement before rollback boot,
then520 actual gameplay ticks,25/27 correction episodes, charge/beams/saber
and native pause, with matching167/192 positions and16/16 HP. Peer-log SHA256s:
e7cc21f0158ac32650ff9ecccea924aa421706d56aa7ccf223b438e8c726b1ec and
d8d9d8c36ed22c2b38057c9e16597178227c39b5841b750fe396bbf04b0618fe.
The unchanged protocol folds every occupied seat's CPU/backend/profile offer
into identity and rejects changed offers. Its existing startup_profiles_test
covers mixed offers, common portable fallback, withheld/legacy peers and invalid
ACKs; that source review supports the actual title runs rather than replacing
them. No arbitrary cross-build compatibility or accelerated profile is claimed.
NET-017/018/020 and remaining gameplay/disconnect gates remain independently U.

Current284 active=178PASS+16I+90U=106open;64 OUT unchanged. No runtime change,
new Linux validation, new temporary payload or release. Continue other U items
before fixing the deferred gaps.


## E77: no interrupted continuation was reached; stop the rejected setup

NAT-013/NET-009 remain U. The ordinary encounter (source949e7a8,
QA f34e8b144218d5b58a03846bd732e89521303d0233e85b2a63075ebba436255a)
and existing native stage8/checkpoint3/class3C height-map encounter
(source5c8333b, QA d02ab9224b995a25e60d04f8536dea0e32bd8091c66f6233d8e7507a166094dd)
each run900 actual charge/fire/jump frames. At every frame-end snapshot all
serialized native pass flags are zero; neither setup supplies a suspended
continuation. `continuation-{windows,boss-windows}-result.json` intentionally
exit1 at that missing prerequisite, before the second roster. No tested
result, pass flag, CPU clock, return address or completion is manufactured.
No gameplay failure, non-applicability or acceptance follows from this result.
The unused probe is removed from the current host; its committed source and
small logs remain for provenance. Stop longer waits/additional encounters.
An actual interrupted point is still needed for the remaining contract.

## E78: actual co-op rewind exposes a short-history renderer defect

NET-008 moves U->I with no pass credit or product implementation. Shared engine
issuebeads-8wg.2.200 belongs beneath the SNES framework epic. This is a shared
pre-existing renderer defect, not an X2 simulation regression. X2's required
co-op rewind presentation still needs the correction; repair remains deferred
until the other unverified co-op checks have been evaluated.

Windows QA source37dec36, SHA256
49e1b233f5aacde81435efb236ba019971654bce9a8cd81ce25a871e03c5bf22.
`rewind-consecutive-{build-result,windows-job,windows-result}.json` and
`rewind-consecutive-windows.log` retain the command/identity/telemetry. Build
child0; native run intentionally1 at final visibility mask05, after both
rosters and the normal fresh/reset/plugin cases. No duplicate Linux pass.
The initial global depth6 override invalidated the unrelated shared18-entry
baseline. Remove that override; only the bounded co-op case configures depth6.

Two consecutive actual full-charge Zero frames create two valid snapshots.
The real filmstrip renders0 thumbnails at the oldest selection in both rosters.
Six consecutive native co-op menu frames create6 entries and render6, with
actual menu owner1/2 for the two assignments. No thumbnail, history, native
charge/menu, loaded-state or selection result is supplied. The existing SDL
event pump consumes Left/Right and ignored F1, cancels through Escape and
confirms through Enter. Both histories/rosters retain the exact latest state
on cancel, restore both owners at the oldest state on confirm, reproduce its
8-frame canonical future, and trim the abandoned newer history. Guest master
clock remains unchanged during UI navigation.

Actual renderer images: `rewind-ui.r{0,1}-n{2,6}.ppm` (512x176). The two
roster0 PNG copies preserve the same RGB data for visual inspection: n2 has
no image cells, n6 has six. The renderer computes reverse indices using all
six available cells but limits iteration to the smaller retained entry count;
the2-entry case requests nonexistent indices5/4. No correction is implemented.
The test uses the shared pixel renderer and native event pump. It does not
claim the final desktop compositor, physical-pad release flow, complete scene
art ordering or final owner handoff; those requirements remain after repair.

Current284 active=178PASS+17I+89U=106open;64 historical OUT unchanged. Runtime
9929f22 and X2RS19/X2CC10 remain unchanged. Retain the small raw logs/captures
in build-coop-checks for the eventual repair; disposable native profiles are
auto-cleaned. Continue other U checks before implementing all17 deferred gaps.


## E79: simultaneous and negative native Select guards accepted

LIF-005 passes at sourcef076c69, QA SHA256
6d48296286c22c24a279e997e93ac7f941330362861f551802e950c2c2469a44.
`lifecycle-native-death-{build-result,windows-job,windows-result}.json` and
`lifecycle-native-death-windows.log` retain the exact command/identity/telemetry.
Build and native children0; native/fresh/reset/plugin checks complete with both
common completion markers. Windows is the only new gameplay qualification OS.

Both roster assignments each run three240-frame simultaneous Select lanes:
ordinary standing and either body displaced once offscreen on the known native
floor. Actual adaptive viewport observations record11/1 offscreen samples in
the two negative lanes. Every observation retains at least one living visible
initialized body outside transport. All three resolve once to P1 absent/P2
alive,151 absent samples, native owner1 and unchanged team lives2/2. Held
requests cannot remove the remaining seat. Actual request/return rollback
passes; no roster, eligibility, beam, ownership or outcome flag is assigned.

Either victim in either roster then takes actual lethal original enemy contact
from a1HP prerequisite, producing FALLEN within3 frames. For180 subsequent
frames both seats request Select: the victim stays fallen, the actual survivor
stays alive and owns the world, an available native body remains, and lives
stay2/2. Each case includes31 visible native death-body and149 hidden fallen
samples. Actual rollback at the active death and later waiting points passes.
The victim receives no death/result flag and the survivor receives damage
protection only. E16's unchanged movie-locked Select evidence remains reusable
for script gating rather than expanding this into every scene/location.

The initial test's presumed submode6 completion marker was wrong: native body
visibility ends in submode4. The accepted test observes the actual visibility
flag, consistent with E56's existing presentation evidence. This is a corrected
prerequisite/observation, not a gameplay defect or a weakened availability guard.

Current284 active=179PASS+17I+88U=105open;64 OUT unchanged. Runtime9929f22,
X2RS19/X2CC10 and all dependencies/donors remain unchanged. Retain small logs/jobs
under build-coop-checks until the final qualification/cleanup phase; native QA
profiles are auto-cleaned. Continue remaining U checks before implementing the
17 deferred gaps and completing release validation.


## E80: P1 vehicle return defect confirmed; active script gate passes

LIF-008 moves U to I. No runtime fix is included. Genuine P2 Chaser pilot
state is reused from the accepted native boarding fixture, in both rosters.
Source1f909a4, QA SHA256
5c0f61dffce53e94954c9938fee1777c1bfb7f3ae83d89fa97dfdeb681cd0945;
`chaser-return-ground-{build-result,windows-job,windows-result}.json` and
`chaser-return-ground-windows.log` preserve identity/settings/telemetry.
The native repro intentionally exits1 after both rosters, mask03. Common
stock/fresh/reset/plugin observations precede the final intentional failure;
this failure does not claim the complete success/resume tail passed.

The test holds only vehicle XY at its known grounded source, leaving native
pilot/physics/input/terrain active. A read-only unshifted ground query returns
823,5520; living P1 actually stands at823,5519 with native ground04 for20
updates, beside P2 pilot793,5523. P1 then genuinely withdraws. Mounted-return
lookup from vehicleY+32 finds no landing, while the unshifted query finds clear
819,5520. Across120 actual P1 Select requests per roster, P1 stays absent in
all120 observations; pilot/world owner stays1 and lives2/2. Actual blocked-state
rollback passes. No pilot, roster, eligibility, ownership or return-result flag
is assigned. This isolates a real safe-return failure; XY assistance does not
qualify an unassisted vehicle route or exact vehicle dynamics.

`src/x2_coop_runtime.c` uses the same +32 mounted origin for Rabbit and Chaser.
That offset accommodates Rabbit's raised pilot but starts the Chaser search
below its actual standing floor. Existing Rabbit return/retained inventory/P2
pilot checks E12/E13/E15/E47 are reused. Future positive Chaser arrival,
non-pilot input isolation and pilot drive lanes remain required after repair;
the new test contains those lanes but the current repro cannot reach them.
The earlier180-update unsuccessful route search is a rejected prerequisite,
not separate gameplay evidence. Do not repeat blind route scans.

The distinct active native doorway path passes at source9e21a49, QA
12fe78d08dbb208fafee18896ef488a6eeea8395c7a5e3dbd63ec4fd97e30e4a:
`rejoin-script-windows-result.json` child0/two common completion markers.
Both rosters retain P1 absent/P2 owner1 for251 updates of actual native1F28
script lock while P1 requests Select. The original script naturally releases;
a fresh request completes arrival in34 frames without stealing the active
script. Ordinary P1 ownership resumes only after formation completion, lives
stay2/2 and actual rollback passes. The fixture is the existing stage2/
checkpoint2/class23 door, not a new fortress or full-route claim. E16's movie
Select gating remains reusable. These are partial passes within LIF-008;
the failed Chaser availability keeps the whole contract open.

Current284 active=179PASS+18I+87U=105open;64 historical OUT unchanged. Add this
confirmed defect to the deferred end-of-evaluation implementation list.


## E81: native stage and retry attack reset accepted

LIF-017 passes at source4229fd0, QA SHA256
56d4fb96b28a58ef8607db121fdff067a272937145d713780c2597de9b1d1738.
`stage-reset-{build-result,windows-job,windows-result}.json` and
`stage-reset-windows.log` retain runnable commands/identity/telemetry. Child
build and native results0; both common completion markers and fresh/reset/
plugin tails pass. Windows is the only new gameplay qualification OS.

Both rosters genuinely select Sonic Slicer through native shoulder input,
charge/release X and Zero, and save with native charged X projectiles plus
pending original Zero burst. The same busy source then precedes two distinct
initializers: original different-stage entry and original one-life checkpoint
retry. Detached original X runs first for each initializer to establish the
native initial weapon and legitimate auxiliary mask. No tested attack pool,
pose/combat cache, selection or reset result is cleared by the fixture.

All six lanes settle to grounded initialized actors. Stage2 entry takes373
frames in original and either roster, lives2/2. Same-stage native retries take
636 original and670/671 co-op frames, consuming exactly one team life2 to1.
Both owners' shot pools/counts clear; selected weapon0 matches original.
Native X auxiliary mask0001 (armor) remains; imported Zero correctly excludes
X's three armor slots. Private shot commands/weapon locks/Zero combat phases
clear, Zero selects valid original idle49, actual canonical rollback passes,
and both fresh post-reset busters render exactly36 opaque pixels without
stale charged growth. Retain earlier native transition/retry coverage.

HP0 is an explicit retry prerequisite, not evidence for fatal-hit cause;
the original death controller supplies life decrement/loader/re-enrollment.
The stage-entry fixture uses the existing original loader/checkpoint hook;
it never assigns the reset results. Native saves/settings and runtime9929f22,
X2RS19/X2CC10, dependency pins and source ROMs remain unchanged. Isolated native
profiles auto-clean; small evidence logs/jobs remain under build-coop-checks
until final qualification/cleanup. No release while acceptance remains open.

Current284 active=180PASS+18I+86U=104open;64 historical OUT unchanged. Continue
other unverified co-op checks before fixing the18 deferred gaps.


## E82: native P2 dash flame retires before becoming visible

VIS-010 moves U to I; no runtime fix. Actual original and co-op native controls
perform21 grounded dash observations in each80-frame lane. Source0e48a7a,
QA SHA25649ab0270a2fc0ec3d6081afd89012898a3cb4743655fedb2184c1a957d35c2d7;
`dash-flame-build-fixed-result.json` child0 and
`dash-flame-windows-{job,result}.json`/`dash-flame-windows.log` retain the
exact Windows commands/identity/host telemetry. The native repro intentionally
exits1 after both rosters, failure mask0A (P2 in each assignment). Common
stock/fresh/reset/plugin observations run before the final intentional failure;
only one common marker is present, so no complete success/resume-tail claim.

The actual native flame is shared small-actor class0B in1818..1D18, not a
private auxiliary. Detached original X supplies9 live samples,8 visible and9
within32 horizontal/24 vertical pixels of its creator. Both roster P1 dashes
supply the same9/8/9 observations and8 actual native00:D42A flame draw calls.
P2 produces only one uninitialized actor sample,0 visible and0 draw calls in
either roster, then retires. It never reaches the visible group60 native flame
witness, whereas P1/original do. Both P1 characters work and both P2 characters
fail, including native X, so imported Zero body pixels do not explain the loss.
Native class31 dash dust continues to draw for either seat. The precise shared
world-effect creator/lifetime repair remains for the deferred implementation
phase; the trace does not assign an unverified root cause.

`dash-flame.r{0,1}-l{0,1,2}.ppm` retain actual342x224 frames at tick9 (l0
original, l1 P1, l2 P2). Their PNG copies preserve identical RGB data. Visual
inspection confirms the original/P1 flame and missing P2 X flame. Actual
active-dash and later retirement canonical rollback pass in all four co-op
lanes. Damage protection is the only native-state assistance during input;
no flame, activation, visibility, retirement or outcome flag is supplied.
The narrow native draw observer is read-only. Original compiled drawing does
not traverse that interpreter hook, so its draw-call count0 is not treated as
absence; native original actor visibility and actual image are the reference.

The first auxiliary-only probe (ae7e0ad, QA
c15c40b1abd8262e6d4d58e875a04bbdc196b1971de4c98bc91e446aa69be9b2,
`dash-art-windows-result.json`0/two markers) observes no dash auxiliary in
original or either co-op seat and earns no pass. The bounded source trace
(b3659a6, QA ec11d1eecea5a16cbfd6cf762a602972f1f70623a2ae830b7607d8b40a8652df,
`dash-source-windows-result.json`0/two markers) identifies shared class0B/31.
Those assumptions/discovery are not product findings by themselves; the final
matched original/visible-lifetime repro above is decisive. Broad trace storage
was removed from the test once the source was identified. A Windows near macro
compiler collision was corrected in the QA identifier, not runtime behavior.
An initial auto-rotated SERVER build lacked this local workspace/tool path;
subsequent build/run are explicitly local Windows, with measured admission.

Full native pixel/facing, other-owner weapon-upload interference and both-seat
retirement/lifecycle fidelity remain required after repair. Do not credit these
untested lanes from the positive P1 reference or from diagnostic exit codes.
A bounded focus check redirected inconclusive projectile/renderer design to
this actual native dash evaluation; stop that broader exploration for now.

Current284 active=180PASS+19I+85U=104open;64 historical OUT unchanged. Runtime
9929f22/X2RS19/X2CC10 and dependencies/ROMs/settings remain unchanged. Continue
remaining U checks before fixing all19 deferred gaps. Isolated native profiles
auto-cleaned; retain the small logs/jobs/six image pairs under build-coop-checks
until final qualification/cleanup. E80/E81 central push completed150.1s/exit0.


## E83: earned P2 X armor stops drawing under Zero world ownership

VIS-009 moves U to I. The existing native class4D leg-capsule fixture actually
grants shared armor00 to08, completes its652-update original recorded movie
and returns both players. No armor/grant/demo result is supplied. This reuses
the accepted native stage7/checkpoint2 setup; traversal/checkpoint positioning
is assisted, source ROM and capsule results are untouched. Source d801bf0,
QA SHA256781339f0ae9643334c9f8510fbff4ab666b145bebbe2ee66339c6d2ba4c411d6;
`earned-armor-{build-result,windows-job,windows-result}.json` and
`earned-armor-windows.log` retain exact commands/identity/telemetry. The repro
intentionally exits1 after both rosters, maskE0. One common completion marker
and common stock/fresh/reset/plugin observations precede the intentional
failure; no complete success/resume-tail claim is made.

After genuine acquisition, a detached original X reference and either roster
under X world ownership have initialized/visible armor mask4 and12 original
00:D42A draw requests for the leg part during12 neutral frames. Actual native
90-frame X Select withdrawal gives the living Zero world ownership. Fresh
Select completes safe X return in36 frames. P1 X resumes world ownership and
retains mask4/12 draws. P2 X returns with Zero owner0: its private leg part
remains initialized and visible (mask4), but draws0 times in all12 observations.
The same loss remains after either player's actual native pause open/close.
P1 X retains the part after those menus; its12-frame observation includes4
native draw requests while the closing fade continues. This does not claim
full brightness/fade timing or all-part/pixel fidelity.

`earned-armor.r{0,1}-p{0..4}.ppm` are actual342x224 frames (p0 original,
p1 acquired/X owner, p2 returned owner, p3/p4 either personal menu). PNG copies
preserve identical RGB. Visual inspection confirms native armored boots before
return and P1 X after return, but bare/missing armor for returned P2 X. Actual
post-return and both menu-result canonical rollback pass in both rosters.
The read-only draw observer measures native DP+X addresses in the three armor
slots0AE8/0B08/0B28. Detached original routing is explicitly enabled so its real
draw requests reach that same observer; no co-op actor behavior is activated.

The original armor presenter00:D3F9 reads those shared auxiliary addresses;
co-op currently projects X around the native body draw00:D49C..D4A6, then
restores the world owner. The witnessed missing armor occurs when the latter
is Zero despite living initialized X armor. Defer the owner-aware armor draw
repair and complete source pixels, all relevant part layouts/facings, arrival
and fade/occlusion fidelity during its qualification. Do not treat the existing
capsule grant pass or initialized flags as proof of visible armor.

Current284 active=180PASS+20I+84U=104open;64 historical OUT unchanged. Runtime
9929f22/X2RS19/X2CC10 and all dependency/source ROM identities remain unchanged.
Windows is the sole new gameplay qualification OS. Disposable profiles clean
up automatically; retain small evidence logs/jobs and ten image pairs in
build-coop-checks until final qualification/cleanup. Continue other U checks
before implementing the20 deferred gaps. E82 central sync completed141.4s/0.


## E84: clean Unicode install startup and settings accepted on Windows SERVER

REL-008 passes. Reuse the identified desktop host in retained native QA
`mmx_valid_tank_party_4d3545e.exe`, SHA256
 a351cd88ff49cfdbbe88020c4c64fedc50aa520135879665886af7252d95f61e.
The production src/ implementation remains9929f22; the relevant native host,
resource/path/settings code and framework pins are unchanged. This executable's
`--desktop` dispatch uses the actual compiled game/desktop host. The test uses
`--no-launcher --config config.ini --rom mmx2.sfc` from its clean install, not
the QA mechanic entry. Final public catalog/package isolation, physical
controls and owner launcher workflow remain separate acceptance gates.

Measured SERVER headroom admits the bounded Windows run while this PC's
CPU is occupied. `server-unicode-install-file-{job,result}.json`,
`server-unicode-install-file.log` and `server-unicode-install.py` preserve the
recipe and exact source/executable identity. Job child0. The new install is
`G:/Temp/Codex/mmx2-unicode-20261106-` plus U+96EA/U+1F680 (CJK and non-BMP).
All EXE, SDL3/libiconv DLLs, game/source ROMs and preloaded catalog live inside
that directory. The X2 argument is install-relative; the actual X3 resource
path includes the Unicode directory and filename. Both source hashes are
verified before launch. No existing user install, saves or settings is used.

The first normal desktop launch parses scale4/fullscreen0/audio1, initializes
SDL-Software and logs original X3 Zero ready, P1 Zero/P2 X. Existing TCP
DebugClient/FrameDriver perform bounded native Start/input and observe actual
mode4/4, initialized body2 and Right movement4000 to4024. The actual capture
shows original Zero and X with separate HUD columns. No gameplay result,
player position or native grant flag is supplied. The host exits normally at
its6000-frame budget. The second cold launch reads the same scale4/fullscreen0,
activates the same source/roster, then exits normally at180 frames. Both exits
rewrite config while retaining scale4, window mode and zero QA output volume;
preloaded state retains co-op enabled, P1 Zero and the full UTF-8 donor path.
Widescreen stays enabled in the copied profile; this does not qualify final
fresh-package Fit defaults (REL-013). Debug stepping/wall time are not runtime
performance evidence (REL-012).

Local retained evidence is `build-coop-checks/server-unicode-evidence/`:
result.json, both native logs, written config/state files, command journal and
unicode-gameplay.bmp. BMP SHA256
963ab04c29c4d35d6d4970cc52e084139430c948626b048079c25ec34f585b0a;
visual inspection confirms both characters in actual gameplay. The two earlier
inline transport attempts hit Windows command-length limits before launching
anything; SCP of the prepared script resolves that prerequisite. Those failures
are not game findings or qualification runs.

After evidence retrieval and both clean child exits, audited native PowerShell
cleanup verifies ownership/containment, no reparse points/nested repositories
or live private game. It removes the Unicode install (22 files/41336928 bytes),
remote export (10 files/206412 bytes) and temporary remote helper scripts without
Force. The original SERVER staging/ROMs/accepted binaries remain untouched.
`server-unicode-cleanup.log` retains the completed cleanup. Local evidence is
small and remains for final qualification/cleanup.

Current284 active=181PASS+20I+83U=103open;64 historical OUT unchanged. No Linux
pass, runtime implementation or release. Continue U evaluation before the20
accumulated fixes. The native overlap visual check is prepared; its original
queued build completed and sourcecf49d48 corrects both pixel copies to use the
actual PPU row pitch. The corrected build remains queued under measured local
CPU pressure. No VIS-015 pass or defect is credited before actual evaluation.


## E85: native X/Zero overlap, transparency and world occlusion accepted

VIS-015 passes on Windows SERVER at QA source017aa4a, executable SHA256
4a7ee79af6cdf750869d8fcf3a5d9da8fd6b778f1fb38dd4c8907d19df82b41c.
`overlap-priority-build-result.json` and `overlap-priority-server-result.json`
report child0. The SERVER log has two common completion markers and eight
actual overlap rollback checks; common fresh/reset/plugin/resume tails pass.
Product9929f22/X2RS19/X2CC10 and all dependency/ROM identities are unchanged.

`tests/mmx_coop_overlap_visual_test.inc` uses the initialized native stage1
floor, actual directional input for both facings and relative overlap placement
with damage protection. Eight scenes cover both rosters, both facings and two
controlled OBJ priorities. The priority input is applied at native00:D42A after
animation, before the real draw; two frames synchronize native Cx4/OAM and the
latched imported Zero plane. This controls a display input, not the tested
visibility, pixels, eligibility or native result. It does not qualify authored
priority-event propagation (VIS-016).

Five presentations of one identical frozen native frame use the actual native
palette/HUD/pilot/HDMA/line recipe. Unmodified both-body redraw must match the
actual gameplay render buffer; original_diff=0 in every scene. Existing OBJ
capture removes native X, and the existing extra-object API independently
removes the imported Zero plane. Controls are both, X+world, Zero+world and
world; a no-BG OBJ-only source presentation establishes original Zero pixels.
The generic OBJ capture does not itself isolate host extra planes.

In every normal scene, actual=expected at every pixel in the96x80 comparison
region:417 mutually opaque differing-color intersections use X,108 X outline
pixels and472 Zero outline pixels remain, and6683 pixels retain the world.
Source sprites contain889/525 opaque pixels. In every low-priority scene those
source sprites remain, but all889/525 are covered by the real native background;
the composed region equals the world-only control. Priorities are2/2 normally
and0/0 obscured, with the actual imported Zero plane matching2 or0.

Captures/bindings are cleared and the actual frozen native frame is restored
before each eight-frame canonical future replay. All eight rollback comparisons
pass. `build-coop-checks/overlap-priority-evidence/` retains eight accepted PPM/PNG
pairs; visual review of normal/occluded scenes in both rosters confirms the
actual output. Jobs, result JSON and logs remain in build-coop-checks.

Rejected prerequisites are preserved separately, without gameplay verdict:
cf49d48/SHA25696914a18613e3417ec1c59a146737a42a0974d5ed623a68e453cb40875b1d251
failed because generic OBJ capture could not isolate Zero's host plane.
21e6e6f/SHA25688880e39c0136b7d9d620b7886d8285aacff9d84d5435e09af3caef2d3c49ae3
corrected isolation but native animation overwrote a prematurely seeded priority.
Both builds passed; their focused QA runs exited1 at their unmet prerequisite.
The latter normal scene already matched, but its intended low-priority scene
still had2/2 and no occlusion.017aa4a corrects the input timing, not runtime
behavior. VIS-016 authored propagation and VIS-017 other raster/fallback remain U.

Current284 active=182PASS+20I+82U=102open;64 historical OUT unchanged. Continue U
evaluation before the20 deferred fixes. No Linux repetition or release readiness.

E85 cleanup: after local image retrieval/inspection, exact native PowerShell
cleanup removed both rejected SERVER QA executables and all eleven redundant
remote PPMs, with no live owned overlap process and no Force.
`overlap-cleanup.log` retains the result. The accepted017aa4a QA remains in
the known SERVER staging directory, hash reverified; local evidence remains.
The temporary remote cleanup script was removed.


E85 follow-up prerequisite rejection: ed434c9 prepares the existing native
stage2 upper-room checkpoint for a constrained Zero slide check.
`slide-room-build-result.json` and `slide-room-server-result.json` child0; QA
SHA256f11ab04a50f9c76a4ba5234e199f637cfccffcddde00855cb7595ce15ce90bb8,
two common completion markers. This is not a slide acceptance run. Both rosters
observe status1/0, body128/943 and no enrolled partner; the bounded local
x1968..2304/y496..672 terrain sample has no qualified constrained passage.
No resume/turnaround claim or product defect follows. Stop expanding this
fixture search. The diagnostic-only test is reverted after retaining its
source identity/recipe/logs; ZER-011/025/026 remain U and counts unchanged.
E85 central sync completed121.9s/0.

The rejected slide-room QA executable and its two remote PPMs were removed
after its clean exit (`slide-room-cleanup.log`); only the small local recipe/
results/logs remain. A bounded independent focus review selected CAM-007 via
E81 native retry and stopped further corridor preparation/charged-renderer
design. The next check observes actual native record allocation before/after
retry in native/16:9 views, against detached original simulation.

CAM-007 ready-to-test: QA sourceeb94526, executable SHA256
70721b0054615d2ffc9c1b0f48d08e51f52668edb880aa4c61ed85ed9eb28646,
`retry-scan-build-result.json` child0. Read-only native00:DC50/00:DD97 hooks
observe stream entry and actual record allocation, retaining ROM29 record,
WRAM consumed-flag address, class/subtype and original spawn coordinates.
The focused test compares detached original simulation with both world owners
and both rosters at native/16:9 widths, before/after actual one-life retry,
without supplying scan/record/allocation results. Actual replay remains required.
The identified executable is staged on SERVER as mmx_retry_eb94526.exe.
`retry-scan-server-job.json` is queued for measured CPU capacity (session10914);
it is prepared/built, not tested/accepted. Windows-only qualification.

CAM-007 first run is a rejected prerequisite: sourceeb94526/QA70721b0054615d2
ffc9c1b0f48d08e51f52668edb880aa4c61ed85ed9eb28646,
`retry-scan-server-result.json` child1. The detached original approach stops
at217/927, camera89/760, without reaching the chosen X>=512 record; opcode
observers report0 stream entries. One common marker precedes the stopped
mechanic lane. This establishes no co-op retry pass or defect.

Test-onlyee1a57b corrects the prerequisite by reusing an already resident native
enemy's original +0C link into DC50/DCE9's five-byte WRAM consumed-record entry
(flag,Y,ROM29 pointer). Original ROM data identifies the same class/subtype and
spawn coordinates before/after retry. This removes opcode observers that did
not capture the compiled stream and the unnecessary distant approach. It also
requires the actual selected framebuffer width. No record, cursor, life,
allocation or replay result is supplied. `retry-link-build-result.json` is
queued under measured local CPU pressure (build session88702); no new tested
binary or acceptance is claimed before that build and actual Windows QA.
The remaining count is still182PASS+20I+82U=102open. E85 follow-up central push
completed266.8s/0; post-push automatic backup/export warned that the local
Dolt endpoint was unavailable, without changing the completed remote push.


## E86: retry and personal-force checks prepared; no new acceptance yet

The previous corrected retry sourceee1a57b builds child0, QA SHA256
2bc0bffd34055d8bcf9dd8e7b5ba9fae1921e344732611d7a7d1f57a98e62ec7.
`retry-link-server-result.json` child1 rejects another prerequisite: it reads
the actual native29:D637 record at WRAMFA0C (class11/sub00, original373/872),
but selecting it before the native-width view settles lets normal culling
remove it during four neutral frames. Its flag is00 before retry begins.
This is not a retry/co-op defect or pass. The exact rejected SERVER executable
was removed (`retry-link-cleanup.log`), and disposable profiles auto-clean.

Test-onlyef71947 first settles the selected view, then uses normal Right/Jump
input to bring the same native actor into the visible original screen. It
requires a native visible body, in-range screen coordinates and the actual
consumed-record link before supplying the existing zero-HP retry prerequisite.
No scanner, record, allocation, decrement or replay result is supplied.
`retry-visible-build-result.json` child0; QA SHA256
2677d05d2d142ffbdb9b2e9875587b7fddb07a426468565394c281e764f897b1.
The identified SERVER executable mmx_retry_ef71947.exe and
`retry-visible-server-job.json` are queued for measured CPU capacity
(session16456). CAM-007 remains U until actual original/co-op comparison,
both owner/roster/view cases and current-state replay succeed.

While that request waits, test-only0525208 prepares the existing actual
cocoon-boss setup for a bounded personal-force prerequisite observation. It
compares neutral original X with overlapping protected co-op bodies under
either owner, for600 updates per lane. It supplies only relative placement,
starting velocity and protection, never boss/force/phase/result flags. This
is not a wind pass: first identify a genuine original personal-force phase
and separate gravity, hurt, scripts or ordinary locomotion from the force.
No broader boss-pattern/location audit is added. NAT-014/DMG-013 remain U.

`wind-phase-build-result.json` child0, QA SHA256
d08cc0f9f3846ca405dc8604205acaaa3f7e09976160902d6dfa5fea9db1b7d3.
`wind-phase-windows-job.json` can use either Windows target when headroom fits;
its original/reference/co-op lanes stay on the same selected host. It is
queued as session62339. Frozen mmx_wind_0525208.exe copies are retained in
local build-coop-title and the known SERVER staging directory until evaluation.
The duplicate prepared include was removed after matching its retained test
source. Both queued jobs preserve desktop focus and mute output. No Linux pass.

One bounded source check resolves the shared-handler question for STY009..011:
the native flag writes are distinct:04:BAA6 stores current-stage|C0 to1FD6;
29:9D9A does the same to1FD7;29:A7A2 does the same to1FD8. The first two then
call08:DC64; the third continues through29:AC40. Generated native bodies
retain these writes. Earlier all-parts80 prerequisites used for branch/ending
qualification do not demonstrate these actual awards. Preserve the individual
acquisition contracts; no fight, award, persistence or pass is credited by
this source identification, and no inventory rows are added.

Current284 active=182PASS+20I+82U=102open,64 historical OUT. Runtime9929f22,
X2RS19/X2CC10, dependencies and source ROM identities are unchanged. The
central Dolt endpoint was unavailable after the previous completed push; the
normal central `bd dolt start` restored port30835 without killing shared work.
The main issue remains in progress under its existing owner. Continue U
evaluation; the20 implementation gaps remain deferred.

E86 scheduling update: the SERVER retry request ended with wrapper exit2 and
`launched_jobs:0`; its final capacity sample has100% CPU/zero free cores,
then an eight-second capacity-probe timeout. It did not run the game. The
request is terminal, not an expired observation of running QA. The corrected
retry now uses `retry-visible-local-job.json`/session82083 on local Windows,
reusing the frozen0525208 QA above; the ef71947 retry implementation is
unchanged in that build. No extra executable copy or duplicate qualification
is needed. The native cocoon request62339 remains live/queued; actual local
and SERVER CPU pressure continue to gate starts. Both use the existing queue
without terminating unrelated work or forcing reservations. E86 central sync
completed181.2s/0. No new criterion passes, implementation gaps or runtime fixes.


## E87: actual native/wide checkpoint record rearming accepted

CAM-007 passes on the local Windows PC. QA source3199f32, executable SHA256
59b220f96ae229fbcd0b82a3d6146ffc0bc17c9bf4776d7b68f2bb068a7dee6c;
`retry-owner-build-result.json` and `retry-qualified-local-result.json` child0.
The qualified log has two common completion markers, ten native decisions,
eight pre-retry and eight post-retry canonical future replays, and no failure.
Fresh-process active-state replay, repeated hardware resets, native boot,
mod enable/disable/resource/roster policies and resume tails all pass.

Ten cases are two detached original controls (native256 and16:9 width342),
plus eight co-op cases (both views, both rosters and both reachable ordinary
world owners). The real native record is29:D637, its five-byte WRAM entry
FA0C, class11/sub00 with original373/872 coordinates. The test reads the
original enemy's +0C link and source ROM data; no record/scan/allocation flag
or decrement is supplied. The actor is actually native-visible/in range
before retry. Only HP0 prepares the existing native team-wipe prerequisite.
The loader clears the consumed flag for284 observed frames at native width
and248 at16:9, then actual native logic reallocates the same source record.
All spawn identities match and lives2->1 in every case. Original and sole-P2
retry take636 calls; both-player/P1-owner co-op retry takes670. These counts
are behavior observations, not runtime performance measurements.

P1-owner cases retain both living players. Ordinary P2 ownership is reached
through real P1 Select:90 eligible calls withdraw and28 finish the departure,
without a life charge. P2 is the sole active player during that approach;
only living bodies receive the zero-HP wipe prerequisite. Native retry genuinely
returns both actors; another real withdrawal prepares P2 ownership for the
post-retry approach. The same source record and life rule survive both.
All sixteen actual eight-frame canonical pre/post replays pass.

The earlier0525208 local run completed original and P1-owner native-width
retry, then stopped at the QA geometry guard after manually switching to
a two-living-body P2 world owner. That preparation bypassed the production
projection/lifecycle policy. Ordinary P1 ground rejoin restores P1 ownership;
3199f32 instead uses the real reachable Select withdrawal path, retains the
geometry guard and supplies no owner/result flags. This is a fixture correction,
not a gameplay geometry finding or a narrowed retry contract.

The first3199f32 run (`retry-owner-local-result.json` child1) already passed
all ten cases, failure mask00, all sixteen replays and fresh/reset tails. Its
late mod assertion used `mods/preloaded`, which intentionally exposes only
widescreen at this development stage. The local qualified co-op fixture is
`build-coop-checks/session-profile/mods/preloaded`, as used by earlier accepted
Windows jobs. Correcting that environment path, with the identical frozen
executable, yields the fully passing qualified run. No public catalog/release
acceptance is claimed; REL-004/009 and other final-package gates remain U.

The queued force probe also ended child1 before any force observation: without
MMX2_STAGE_BOSS it selected native2/2/class23, so its explicit cocoon1/4/class3B
guard rejected the setup. No wind, facing/height, timer or co-op result follows.
Its manual secondary-owner setup was also unsuitable. The unqualified prototype
is reverted after retaining source0525208 and the small recipe/result/log;
no additional wind instrumentation or location matrix is retained. NAT-014/
DMG-013 remain U until an actual original personal-force handler/phase is
identified. Source-only Hunter award findings remain preparation, not passes.

Current284 active=183PASS+20I+81U=101open,64 historical OUT. Production src/,
CMake and pins are unchanged from9929f22 (X2RS19/X2CC10). This is one accepted
co-op criterion, not ten counted items. Continue U evaluation before the20
accumulated implementation fixes. No Linux repetition or release readiness.

E87 cleanup: after both processes/requests became terminal, exact native
PowerShell removal (no Force, no live owned process/reparse target) removed
the obsolete local0525208 QA and remoteef71947/0525208 copies.
`e87-qa-cleanup.log` retains remote results. The accepted frozen local3199f32
QA remains; small raw jobs/results/logs and the established development catalog
remain for ongoing qualification. Disposable local mmx-state profiles are gone.

## E88: repeated rendering changes the shared netplay checksum prefix

VIS-017 moves U->I, with no pass credit or runtime fix. Windows local QA
sourcecb83b9a, executable SHA256
57cd7d34cea2f92bc869bfb8b2bcf0fd29b33632a04dd57542466c565260a1f3;
`render-stock-control-build-result.json` child0 and
`render-stock-control-local-result.json` intentionally child1. From the same
actual initialized stage start, two branches run sixteen identical native input
steps: ordinary drawing versus1..3 additional X2DrawPpuFrame calls per step.
The detached original X control and co-op both fail canonical equality at
native256/reference raster. Both retain byte-identical128KiB WRAM, identical
sampled CPU registers/flags/master clock/resume PC, and identical final native
pictures (original1224a6a26048cba5; co-opb98c373daecfce42). This establishes a
checksum contract failure, not a measured native gameplay or visible divergence.

Each actual snapshot is643555 bytes; actual hashed prefix624987. Co-op differs
at320236 (03->00) and643415. Original differs at320232/320237 and643411/643416.
X2RS19 begins320384, before X2CC10 at320392 in co-op. The differing bytes are
PpuRollbackResidue.wsOamMotionGrace: slot20 in co-op,16/21 original, duplicated
in the final residue. Shared ppu.c:PpuUpdateWidescreenOamHistory counts a new
scanout at line wrap and decrements grace on repeated identical OAM. ppu.h
explicitly describes this history as presentation-only and not digested.
However, X2StateSaveExtra embeds RtlSaveExecutionState's complete residue
inside the guest blob; RtlNetplaySnapshotHashedBytes excludes only the final
residue. snes_netplay.c uses that prefix in actual rnet_checksum. This shared
baseline issue is tracked asbeads-8wg.2.201 under the SNES framework epic.
Do not discard guest-visible OAM/MMIO state or weaken the equality check when
fixing it. Repair is deferred with the other implementation gaps.

Four X-first reference-raster composition cases (both facings, normal/foreground
priority) independently match actual native pictures: different0/original_diff0,
Zero/X opaque sources889/525; normal mutual417,X edges108,Zero edges472,
world6683; foreground occlusion889/525,world7680. Their actual rollback checks
pass. The reference renderer does not export the optional native OBJ RGBA
capture used by the span-renderer oracle. The corrected test independently
reads actual native OAM/VRAM4bpp opacity with original OBJ-only scanout colors,
asserting native8/16-piece mode; it does not fabricate a visibility result.
Reverse roster composition and span/native/wide future profiles are not
completed because the first canonical assertion stops the run. No broad
both-raster acceptance follows, and prior E85 span/wide evidence remains valid.

Rejected prerequisites remain distinct: c7b8ddf/QAd817362f stopped at the empty
optional reference RGBA export. 9e608c0/QA7c90e738 repeated full
CaptureSimulationFrame preparation, which is outside the renderer-only contract.
537258e/QA6ea6051f correctly called X2DrawPpuFrame alone and exposed the same
canonical mismatch. The finalcb83b9a adds the original control and bounded raw
snapshot diagnostics, identifying the carrier. Small job/result/log evidence
and four raw snapshots (about2.5MiB total) remain underbuild-coop-checks.
No per-frame evidence pipeline or renderer replacement was added.

X1 G077's MmxRendererCaptureLine incremental prefix recovery is source-backed
non-applicable: X2 has no mmx_renderer.c or raster capture-line journal;
X2DrawPpuFrame scans the live PPU using SimpleHdma. Native/reference256 and
span/native256/wide342 remain the actual supported profiles; host policy forces
span for widened views. Keep profile widths fixed during future comparisons,
since X2 deliberately uses simulation margins for spawning. Do not introduce
an X1 capture mechanism solely to reproduce its old failure.

Current284 active=183PASS+21I+80U=101open,64 historical OUT. Production src/,
CMake and dependency pins remain unchanged from9929f22 (X2RS19/X2CC10).
Continue other U checks before implementing the21 deferred gaps; Windows only.

## E89: actual unified launch-plan agreement and refusal qualified

NET-020 remains partial U, without pass credit, because required experimental
independent-camera options/agreement still depend on the existing deferred
camera implementation gaps. Its supported unified launch subset now passes on
Windows. QA source83284d5, frozen executable SHA256
7af708b27caa6f0fd1bf86c5ebb47d885055a0abe8ceaf2191dfbe78636ed4e7;
plan-gate-build-result.json and all four plan-{agree,refuse}-{x,zero}-result.json
jobs exit0. Eight actual native peers complete, two per case. Each common
original state suite passes before the real lobby test. There is no gameplay
fixture or simulated gameplay in the plan-only branch.

For both host rosters, the guest genuinely starts with the opposite original
character preference and native aspect, while the host chooses21:9. The real
waiting room, fill_launch, commit_netplay, plugin activation and actual rollback
transport adopt and validate the host plan. Both peers admit the first tick at
sim_tick0/frames_finished0, after exactly one portable-c profile agreement
(qualification58324331, transcript844aadcf). No RtlRunFrame/finish_frame is
called for this case; no active gameplay or boot-digest equality is claimed.
This uses two isolated native Windows processes on the local PC, not two
machines and not LAN/WAN gameplay qualification.

In each refusal case, after genuine waiting-room agreement, the guest changes
its supported online view back to native through the actual provider and
commits that stale local plan. This supplies an incompatible plan input, never
a refusal/result flag. Both actual transports report mod_set_not_agreed,
admitted0/sim_tick0/frames_finished0. No gameplay tick runs. The matching control
is necessary to distinguish successful safe refusal from an unrelated inability
to connect. All four jobs preserve each installation's independently copied,
verified original X3 path and restore its exact own offline effective plan.
Existing source-negative/import tests remain accepted; they are not repeated.

The current catalog exposes only player1 and online-view; its camera policy
is unified. These runs do not qualify absent independent-camera negotiation,
future options, physical devices, current separate-machine play, session
teardown gameplay or native-save durability. NET-017/018/019/024 and the final
package/owner gates retain their existing scope. Do not add another counted
criterion or declare NET-020 complete based on its unified subset. When the
independent implementation changes this negotiation path, validate the new
mode and retain the existing matching/refusal expectations.

A bounded read-only focus check selected this existing peer helper and stopped
renderer instrumentation and rejected corridor/Hunter setup searches. The only
addition is its plan-only branch and conflicting-preference/refusal inputs;
no transport framework, general harness or inventory was added. Production
src/, CMake and pins remain unchanged from9929f22. Current284 active remain
183PASS+21I+80U=101open, with64 historical OUT. Continue U evaluation before
implementing the deferred gaps; no Linux repetition.

E88/E89 cleanup: the three superseded renderer QA copies c7b8ddf/9e608c0/
537258e were removed after their jobs became terminal, retaining cb83b9a and
the accepted3199f32 retry executable. The final83284d5 plan QA is retained for
the future affected negotiation checks. The eight completed plan profiles keep
small logs/config/catalog evidence; copied EXE/DLL/ROM and common expected.bin
files are removed by the exact owned-file cleanup:40 files/321558968 bytes,
recorded in e89-peer-cleanup.log. Four renderer
base/extra snapshots (about2.5MiB) and their small raw job/result/log evidence
remain necessary for the deferred shared checksum fix. No owner files or
original ROMs are removed. E88 central push completed168.4s/0.


## E90: Crystal support applicability established; rider control remains unverified

WPN-033 remains U, with no pass credit or demonstrated gameplay defect.
Windows source977e76a/QA SHA256
9b4a26a612ce0315733af213b2d5292fd5cd6e2c12b01cc41d9efd3d441dc261
passes both friendly-support-{normal,charged} jobs (child0/two common markers
each). The existing real-input workload observes36 normal and34 charged cases,
both seats/rosters. No native support/carry call occurs during those flight
workloads. This is neither non-applicability nor rider qualification. Original
class07 Crystal dispatch reaches01:8F77 in its frozen-target phases, which calls
08:CC7F and conditional08:CD2E. Owned-shot support therefore remains a concrete
applicable candidate; no X1 ice sled is fabricated.

The required detached original rider control is still not ready. Its initial
class11 target natively reflects Crystal (HP1/reaction row2), so that target is
rejected. Original event29:D911 provides class10/sub00, natively HP4/reaction
row1, a nonlethal Crystal freeze candidate. Checkpoint/selection variants do
not produce the required original shot. The final simplified active-scene
control uses the accepted ordinary world-descriptor initialization method,
with native HP/reaction/graphics, native inventory/weapon prerequisites and
original ISA observers. Source875cf8d/QA SHA256
9ad00a0c9b11a306e829d0fba6a4dabf34c237e19d73825ab1cf7c70d9d536a7
builds (crystal-native-observer-build-result.json child0) but
crystal-active-native-local-result.json exits1: class07 emissions0, reserve
1C00 unchanged, enemyHP4 unchanged after120 actual Fire frames. The observed
held word4000 does not establish a native emission. No frozen support,
landing, carry, standing pose or teammate result follows. Do not classify the
production shared-slot filter as a proven rider defect without that control.

Stop additional room/input/fixture variants for this attempt and advance to
another U decision using the working active scene. Retain the final source,
small raw jobs/results/logs and frozen875cf8d reproducer for later prerequisite
resolution; superseded copies are disposable. No runtime/pin change.
Current284 active remain183PASS+21I+80U=101open;64 historical OUT.


## E91: simultaneous charged native busters preserve each owner's art and lifecycle

WPN-002 passes, Windows local sourcefda4dd5, frozen executable SHA256
299650ef7ca11a7a94749770e7b9b68b0f7463f32f1eae5624ae1526fcd1feb2.
charged-pair-build-result.json and charged-pair-local-result.json both child0,
with both common completion markers and unchanged fresh/reset/plugin tails.
The existing active native scene provides60 lanes: one shooter per seat, then
both together, for five charge/armor prerequisites, both facings and both
rosters. Real Y holds22/82/142/201/201 frames; only the final tier supplies arm
armor. No charge, shot, upload, pose, movement or retirement result is assigned.
The actual release runs96 updates. At update29, a genuine additional Zero Fire
requests the second original charged beam after the201-frame charge tiers.

All40 owner comparisons match their own same-seat, same-character solo lane
on every release update: native lifecycle, position/velocity, bounds, pose,
tile/directory, actual private RGB15 pixels/geometry/priority and live count.
Failure mask00; no mismatches. Actual classes00/01/03 occur; the charged class03
has5..6 sampled poses, with1 pending-upload sample in the native X release
lanes and Zero82-frame lanes. The22-frame cases have8 poses and13..15 pending
samples. Visible samples31..64 per release; every lane reaches genuine native
retirement (23..35 empty samples after update60). Both Zero full-charge beam
emissions are visible. Sixty actual rollback comparisons at release updates
1/10/40 pass; these replay actual canonical simulation and art state rather
than relying on object presence or assertions alone.

This decides simultaneous interference using each owner's own solo control.
It does not replace the independent original Cx4/OAM art oracle required by
VIS-011, or qualify all charged special weapons. Those U criteria remain.
Production src/, CMake and pins remain9929f22/X2RS19/X2CC10. Keep the final
frozen QA and small jobs/results/logs for ongoing affected checks; no owner
saves/settings are used. Current284 active=184PASS+21I+79U=100open;64 OUT.
Continue U evaluation before the accumulated21-gap implementation phase.


## E92: native charged-buster follow-up art and P2 charge-effect defects

VIS-011 and VIS-014 move U->I; neither earns pass credit. The existing native
charge fixture now uses an independent original Cx4/OAM/live-VRAM reader.
Its normal buster control reproduces the accepted36 opaque pixels. Actual
private pictures are composed through the engine's PpuComposeExtraObjects,
including real OBJ ordering/rotation. The original reader decodes real8/16 OBJ
pieces,4bpp tiles and current CGRAM. It uses the observed shot palettes2/3;
native body palette1 is excluded. Native charge particles sharing the beam
palette remain in both comparison inputs. No private arrangement/upload decoder
constructs expected pictures. The original ROM/charge/projectile state supplies
every expected outcome.

Final Windows source7b50b0d, frozen executable SHA256
9b4cbe4cec02ad4e4ac4aa9f5c2d5dd62b72b88110419d8bdb086f7e213f3bcb.
charged-native-compose-build-result.json child0; both
charged-native-compose-{left,right}-result.json intentionally child1 after both
rosters. Each original native X holds real Y201 updates, then receives a real
follow-up Y at release update29. Its matching co-op X uses the same native
inventory/arm prerequisites,128/943 position and actual input. The idle
counterpart is positioned64 pixels left, retaining the same native256 camera
window and clear charge-effect visibility. No shot, charge, DMA, pose, damage,
retirement or success result is supplied. The source is the already-working
stage1 scene; no room/route search is added.

VIS-014: at release picture0, before any charged projectile is emitted, P2 X
under Zero world ownership omits84 native charge-effect pixels. Both original
and P1 X retain them, both facings. Pre-release body charge200/10/0/1/1,
action0/2,effect04/00 and actual owned auxiliary slot3 (kind01/sub00, visible81,
group06,pose66,128/943) match. The d10a81c native-view controls, SHA256
e6c0d35fe28f57dda8c5ada0b4a3872aa2e81944daa92664eadc44abb67a4bcc,
all four charged-native-view-{armed,unarmed}-{left,right} jobs intentionally1,
also establish the unarmored50-pixel counterpart loss. Their ordinary class03
beam pixels otherwise match the original in both seats/facings, through flight
and retirement. At42/62 real held inputs, sourcea167b89/QA
b8c58383c74f5cd449437a34f0ee36925a41317b6ef5254c86eab2b01a4a1fbe,
class01 reaches404 native opaque pixels and all96 original/co-op pictures match
in both seats (jobs charged-native-{42,62}-left-local-result.json are1 only for
then-strict hidden descriptor comparisons). These partial controls are not
extra accepted criteria or a full auxiliary-art pass.

VIS-011: the real follow-up exercises native class1D, including its parent and
two children, rather than another class03-only sample. P1's96 lifecycle/pose/
tile/directory samples match the original exactly, both facings. Its first
picture mismatch at update39 is206 pixels:79 original-only,45 private-only,
82 different colors. Actual original/private attributes are26/66 by facing,
and actual compositor first_slot0. Across96 release pictures,17 left-facing
and27 right-facing pictures differ. P2 has those differences plus the separate
picture0 charge loss, yielding18/28. Original visible-frame totals32/50,
peak opacity1120/1269 and29/30 pending samples demonstrate genuine native
follow-up formation/flight. Actual class mask20000008 contains03/1D.

Original class1D dispatch00:F9DB calls2A:C1E2; initializer2A:C1FA uses the body's
attributes AND70 OR06, supplying actual palette3, and creates two linked
same-class children. Group54/pose02 uses original table0D:9BED and arrangement
10:872D with four16px pieces and no additional palette bits. Thus the measured
follow-up is included in the original readback; palette filtering or a guessed
private composition order does not explain its mismatch. Per-seat native shared
CHR inheritance versus per-slot shot_art caches is a concrete repair lead,
not an established root cause or an implemented fix. Retain the full native
follow-up outcome when repairing it; do not replace it with an X1 weapon.

Rejected oracle assumptions receive no product verdict: the first charged
reader assumed the normal palette2 instead of observed palette3; the initial
private-only comparison omitted native particles; placing only X while leaving
the counterpart at its old position changed right-edge clipping. Corrected
native palette/compositor inputs and matched camera placement resolve those
setup differences. P2's first pending-pose byte8C/84 and occasional hidden
retirement differences remain observations, not additional proven gameplay
or timing defects. The art gate measures every compared picture and preserves
these descriptor observations separately. No complete original/canonical
simulation equality or independent Zero-art acceptance follows from that gate.

Production src/, CMake and dependency pins remain9929f22/X2RS19/X2CC10.
No runtime repair is made; defer both defects with the existing21 gaps.
Current284 active=184PASS+23I+77U=100open;64 OUT. Continue remaining U checks
before the final23-gap repair/validation phase. This remains Windows-only.


## E93: simultaneous native follow-up ownership and natural retirement qualified

WPN-002 retains PASS after extending its interference check to actual X
follow-up class1D and the actual Zero second beam. Windows sourceb275973,
frozen executable SHA256
aecfacf4de6501698dbbefe5265e3a511abd1e3336b48fa527229e67cd2b4926.
charged-pair-lifetime-build-result.json and charged-pair-lifetime-local-result.json
child0; two common completion markers and actual fresh/reset/plugin tails pass.
Only the new arm/full-charge follow-up profile runs; unchanged E91 charge tiers
are reused rather than repeated. Both facings/rosters supply eight additional
owner comparisons,240 release updates each. Genuine additional Fire at29
requests X's native follow-up and Zero's imported second charged beam.

Every actual private picture and sampled native lifecycle/geometry/pose/tile/
directory matches that same owner's single-shooter lane. Failure mask00,
all mismatches0. X genuinely emits classes03/1D and67..69 pending samples;
Zero emits class03. Visible samples63..66; all owners have35 empty samples
in the final35-update window, proving natural full-family retirement. Twelve
actual rollback checks at1/10/40 pass, including the new active parent/children.
This verifies simultaneous ownership/interference. It does not overrule the
independent original-game art failures in VIS-011/VIS-014.

The first eafeb42 follow-up run used the old96-update horizon: no interference
mismatches, but its real parent/children were still alive. That retirement
prerequisite is rejected, not a product defect. The240-update observation
supplies no position/retirement flags and lets native code finish normally.
No broad infrastructure, new content inventory or runtime repair is added.
Production/pins remain9929f22/X2RS19/X2CC10. Current284 active remain
184PASS+23I+77U=100open;64 historical OUT. Continue other U checks before
implementing the23 accumulated gaps; Windows only.

E90 central push completed116.1s/0 with E91. E92/E93 retain the final7b50b0d
native-art and b275973 paired QA copies, plus the accepted fda4dd5 tier run.
Eight superseded exact-hash/terminal native/pair copies were removed without
force; e92-qa-cleanup.log records identities/bytes. Small raw jobs/results/logs
remain for the deferred fixes. Disposable mmx-state profiles are cleaned by
the existing driver; no owner saves/settings or original ROMs are removed.


## E94: actual online teardown and fresh native offline return qualified

NET-024 passes. Windows-only eight actual waiting-room cancel/active disconnect
cases cover either initiating peer and both rosters. All16 real peer processes
complete their shared checks and actual title/lobby/transport teardown; all16
subsequent fresh desktop processes resume native offline gameplay. This is
same-host session isolation, not NET-017/018 separate-machine qualification.
Physical devices and the final installed launcher workflow stay REL-005/006/016.
No literal automatic OS relaunch or UI click is claimed by this helper.

`tests/mmx_netplay_teardown_test.inc` reuses the actual launcher callbacks,
current-build snapshots and host barrier. A valid pre-room native stage1 save
has HP7 at128/943; the offline co-op choice is disabled, and each peer keeps its
own roster/native-view selection and separately verified installation-local X3
path. The host's temporary room instead selects co-op/21:9 and its roster.
X2's original header declares no battery SRAM; its password/native autosave
contract is not represented by a fake SRAM sentinel. The protected file is a
real624983-byte current-build snapshot, subsequently loaded by the real host.

The waiting-room pair first observes the real ready guest, then actual leave
or a now-vacant guest row. Active cases run the real rollback barrier, native
Right on both living actors and a private current-state save after32 executed
updates. Actual title hooks select saves/netplay-x2-host or guest; the protected
offline save stays byte-identical. Escape at tick64 travels through the real
host-barrier input hook; the other peer observes the actual disconnect. Across
accepted active cases peers finish61..67 updates before transport closes and
the real return-to-lobby request appears. Both native actors have moved and
still hold Right, so the following offline idle test meaningfully checks stale
input cleanup. No exit, movement, enrollment or save-isolation result is supplied.

Actual title/transport/lobby shutdown restores each original save root and exact
own offline effective plan. Persisted state.toml independently retains disabled
co-op, its own roster/native view and its own verified shared X3 resource path.
Shared mod_runtime save_state writes original offline selections while the
room is temporary; end_temporary restores memory and does not repair that file.

The driver launches the actual fresh --desktop host, isolated and muted, with
its saved personal.ini and ordinary native autoload. Its script has no result
pokes: dump, neutral24, P2 Right24, P1 Right16 and Fire. Every launch restores
stage1/living HP7; native X stays128 during idle and P2-only input, reaches146
under P1 Right and emits a real native projectile. Final personal.ini exactly
matches the captured pre-room bytes, including controls, autosave, software
renderer, volume and saved aspect preference. The explicit owner choices are
preserved; this does not qualify release widescreen/audio defaults.

Accepted jobs are build-coop-checks/{name}-result.json, all child0:
- teardown-final-disconnect-guest-x
- teardown-final-cancel-host-x
- teardown-final-cancel-host-zero
- teardown-vacancy-cancel-guest-x
- teardown-vacancy-cancel-guest-zero
- teardown-vacancy-disconnect-host-x
- teardown-vacancy-disconnect-host-zero
- teardown-vacancy-disconnect-guest-zero

The first three use sourcebd7cc64, frozen QA SHA256
5c8bb8862a2a037e5535b7efc01fa17598580fc090733b72aabbdc0b79fc22a1.
The other five use source0c47496, QA SHA256
aebf90c4cc5f0725f7271e9e55963720f0311b9040ec1742c301e71afbaeda0f.
The later persisted-path assertion is also checked against the first three
accepted profiles. Exact jobs, pair/offline logs, original/final configurations,
mod selections, current saves and five native WRAM observations remain locally.

Rejected test assumptions receive no product verdict: the common state suite
rewrites config.ini, so this check parses separate personal.ini after that
suite; Renderer=software supplies the authoritative supported renderer choice;
configuration compares actual pre-room bytes to final offline bytes instead
of temporary online values. LAN member_count reports two seat rows even after
a guest leaves; the corrected observer uses the actual ready row becoming
vacant. These corrections do not weaken the save/settings/control assertions.

Production src/, CMake and pins remain9929f22/X2RS19/X2CC10. No new product gap
or repair is claimed. Current284 active=185PASS+23I+76U=99open;64 OUT. Continue
unverified co-op checks before the final23-gap implementation phase. The bounded
focus check selects NET-017: reuse real active-peer movement/combat/menus and
rollback on this PC and SERVER, both Windows. Endpoint-only test source9d50f1c
builds successfully; frozen QA55150feadeb46b25003b3d79160dbfadaced1004a4147a427cf054064d6e2766.
SERVER's measured CPU100% initially prevents a new live run; prepare the bounded
jobs and current fixture while waiting, without counting preparation as a pass.


E94 cleanup removes118 exact-hash, terminal, inactive copied QA/DLL/donor files
and superseded QA executables,1244415916bytes, without force. e94-qa-cleanup.log
retains identities; raw configurations/logs/WRAM/current snapshots and final
bd7cc64/0c47496 executables remain. Owner files/original ROMs are untouched.

NET-017 preparation: lan-current-fixture-{x,zero}-result.json child0 qualifies
the current fixtures with the frozen9d50f1c binary on Windows loopback. Both
peers in each720-tick run retain HP16/16 at167/217, actual charge201/beams/saber,
both fully active native menu owners and closure, confirmed716..719 and37
rollback episodes with37..56 resimulated ticks. This is a prerequisite check,
not another accepted criterion or separate-machine evidence. Inputs ZIP17136171
bytes is verified against its nine-file manifest on PC and SERVER. SERVER
staging G:/Temp/Codex/mmx2-coop-lan-20261107 holds isolated inputs/peer-x/peer-zero;
local build-coop-checks/lan-current-inputs and lan-current-pc-{x,zero} are prepared.
Keep these bounded temporary inputs until the real LAN decision, then clean them.
The existing capacity runner owns the queued lan-current-server-x-job.json;
measured CPU remains100%, so no remote simulation has started. Its inline job
writes peer-x/capacity.ready only after admission, waits at most300s for owned
peer-x/start.utc, then starts at that epoch. Coordinate the PC job at the same
future epoch after actual admission; keep both job receipts/logs and do not
claim a pass from staging or a queue declaration. Local and remote remaining
job files are lan-current-{pc,server}-{x,zero}-job.json. Recheck authoritative
process/result/readiness before resuming, never restart a healthy pending run.


## E95: generic native rider carry precedes actual camera consumption

OBJ-007 passes. Reuse the existing real type2C horizontal-platform fixture;
seed only its ordinary descriptor, let its original07:DC5A initializer run and
start the test actors airborne above it. No support, carry or camera result is
injected. Both rosters run five cases: both riders, either rider with a nearby
non-rider, and either sole survivor after real Select withdrawal. Native airborne
landing/80 world updates preserve the established support/carry/non-rider checks.

The observer reads actual body X and the consumed CPU A at native horizontal
camera checkpoints00:DEA1/DEAC, then compares them with the same frame's final
living actors.32 steady frames per case supply320 samples. Every actor position
already includes that frame's carry when the camera reads it; late counts0/0.
Every native camera target equals the actual living party's original odd-midpoint
rule or sole actor, target mismatches0. Riders move8px with the platform;
nearby non-riders stay still. The sole P2 case naturally retains world owner1.
All10 actual active-platform rollback checks pass, plus two common completion
markers and the existing fresh/reset/plugin tail. This qualifies the affected
generic carry path, not distinct claws/elevators/vehicles or their placements.

Windows source002889f, frozen QA SHA256
2b4769b5d9a30439868b3e14f545692a39307d9c7102449d197b08af16665f48.
platform-camera-coop-build-result.json and platform-camera-coop-local-result.json
child0. Actual decisions remain in platform-camera-coop-local.log. First draft
d792d53 already passed all five X-first co-op cases, but an optional detached
reference did not reach its camera checkpoint. That rejected reference supplies
no original-parity or product-failure verdict. The final direct co-op gate keeps
all actual rider/camera assertions and covers both rosters; it does not claim
an original single-player timing comparison.

Production src/, CMake and dependency pins remain9929f22/X2RS19/X2CC10; no
implementation gap added or repaired. Current284 active=186PASS+23I+75U=98open;
64 historical OUT. E94 central push completed127.2s/0. NET-017 remains queued
through measured SERVER CPU/RAM pressure with the exact prepared Windows jobs;
no separate-machine gameplay has run or gained acceptance credit. Keep working
through U checks before the final23-gap implementation/validation phase.


## E96: representative native solid collision qualified

OBJ-009 passes. The bounded focus check identifies the already measured affected
routes, rather than a new list of placements: generic08:CC7F/CD2E support/carry
uses E02 and current E95 native airborne landing and rider/non-rider cases;
late class45 height-map05:87AF uses E33/E36. The current height_floor function
is identical to qualified productad18395 (function-text SHA256
2e5e7e208b7e45553c47fdd27e111c12c8458633a42eb86e0b953c9e9a580c5f).
The item-solid01:D822 response and register handling retain9fcda70, with a later
partner_enabled scene/freeze eligibility guard. Recheck that changed guard on
the current build using the existing authored moving-claw setup.

Windows source9160087, frozen QA SHA256
f5cdec2bcc8cecdc6e36c1ba3a1519deaf53f5a0feb8d415bd15970901a2815f.
solid-current-build-result.json and solid-current-local-result.json child0;
two common completion markers and actual fresh/reset/plugin tails pass.
All six both-roster/both-living/either-sole-survivor cases use original authored
allocation, construction and motion. Positions/protection and held height only
isolate horizontal collision over the gap; they supply no actor/contact/carry
or horizontal-boundary result. Actual Right input and original body collision
leave every living seat16/17px left of the moving claw, with42..48 original
contacts. Withdrawn seats have0 contacts. Object dispatch equals actual native
world updates56..60 over64 host frames; the shared object is not replayed.
All six actual native collision rollback checks pass. Raw native item-side
records remain in solid-current-local.log.

This resolves the representative generic solid-boundary contract. Claw top/carry,
custom elevator boarding/latches, vehicle hazards and friendly-projectile riders
retain their separate open IDs. No per-placement audit, new general fixture,
renderer reader or duplicate OS pass is added. Production src/, CMake and pins
remain9929f22/X2RS19/X2CC10. Current284=187PASS+23I+74U=97open;64OUT.

E95 central push completed121.5s/0. The exact NET-017 Windows LAN job remains
healthy and queued under measured SERVER pressure; keep the existing job rather
than replacing it. While waiting, the next local decision is REL-012 native game
cadence: compare matched original/co-op/original world progress over fixed
hardware-frame windows using the existing native host, before attributing old
display-count differences to game speed or host performance. Preparation alone
is not a measured result or acceptance.


## E97: added native game slowdown confirmed in the heavy claw scene

REL-012 moves U to I. This is a newly measured deferred implementation gap,
not a passed performance criterion. Use the current native host and existing
stage1/actual authored-claw setups. Clone the same current snapshot into an
original/co-op/original comparison, keeping original ISA routing and observers
on both sides. Every requested frame uses the actual fixed hardware/vblank
budget in X2RunLleFrame; count real world-dispatch entries at00:CE73. No world,
frame-completion, timing, actor or success result is supplied. Select original
X for the detached control; co-op keeps both actual native player controllers.

The neutral stage1 control, both rosters, gives600/600/600 native world updates
over600 hardware frames, following60 warm-up frames. Source216d896, QA SHA256
053d7b4674f8aeb120ce40969e58801ac7112b000eb13d0a5b8a078539c5d903;
cadence-build-result.json and cadence-local-result.json child0/two common markers.
Original wall times2077..2121ms, co-op2106..2131ms are diagnostics on this host;
these small mixed differences do not establish a host performance win/loss.
The control disproves a blanket ordinary-stage native slowdown.

The real initialized claw scene has a reproducible added cadence loss. Use the
existing original allocation/constructor and assisted approach. Held height
isolates horizontal collision above the gap; actual Right is supplied to the
original player or both co-op actors. Protection keeps the workload living.
After32 warm-up frames, measure64 further hardware frames, both rosters:

| Roster | Original before | Co-op | Original after |
| --- | ---: | ---: | ---: |
| X first |57|54|57|
| Zero first |57|54|57|

Both original repetitions match exactly. Co-op advances three fewer native
world updates, about5.3% fewer within this bounded hardware-frame window.
All lanes remain stage0, native mode4/4 and living, with end freeze flags0/0;
both co-op actors remain alive. The printed HP is the projected actor's: all
X-first lanes report16; Zero-first detached X reports12 and the co-op world
owner Zero reports16. This is not a cross-character HP-parity assertion.
No result HP is written by the cadence probe. The already accepted side
collision cases separately verify their specified resource/protection setup.

Windows source6d82701, QA SHA256
ece75fa616adfdef7054fc2761ab71f8386ac388d19165bfa59f1fdcf9493971.
cadence-primed-build-result.json child0; cadence-primed-local-result.json
intentionally child1 at the explicit cadence guard after collecting both
rosters. The32-frame primer excludes a solely initial loading explanation.
An earlier unprimed X-first comparison, sourceeeedf8c/QA
c1022f03ef9d08cef07ad6dbdc956be2e40673259f7fc25244b1968a6bf8cc72,
gives59/56/59 over64 frames; cadence-claw-build0/local1. Its first failure
stopped before the second roster, so the final guard was moved after both
rosters. The final primed comparison retains the actual cadence assertion.
Exact jobs/results/native observations remain in the existing ignored records.

This establishes native gameplay slowdown in this affected scene; it does not
attribute a host-throughput problem or qualify final host/display frame pacing.
The adapter executes additional secondary controller/contact passes without
rewinding guest clocks; that is a concrete repair lead, not an isolated root
cause or an adopted timing change. Defer repair and full validation with the
other23 implementation gaps, as requested. Do not mask the result with a faster
host, a different frame counter or an optional correctness setting.

Production src/, CMake and pins remain9929f22/X2RS19/X2CC10. Current284 active=
187PASS+24I+73U=97open;64OUT. This continuation closes OBJ-009 and confirms one
new deferred gap. The healthy two-Windows-machine NET-017 capacity job remains
queued under measured SERVER pressure; it has not run gameplay or earned credit.


E97 cleanup removes the exact-hash, terminal, inactive superseded one-roster
eeedf8c QA executable without force; e97-qa-cleanup.log records identity/bytes.
Keep the final6d82701, accepted ground216d896/current-solid9160087 and raw logs.
The bounded follow-up focus check selects WPN-003 as the next local decision
while the healthy LAN request waits: use the existing original hit/immunity
lanes and class11 Crystal reflector, observe real native first-contact exits
and retries plus projectile response/rollback. No new rooms, Crystal-freeze
fixtures or cadence tooling. This is the next action, not an evaluated result.


## E98 partial: real Windows PC/SERVER X-first active match passes

The previously queued SERVER job was admitted with real capacity. Verify its
live gated process, admit the prepared PC peer, then release both at the same
future UTC epoch. The two distinct Windows machines use independently verified
local inputs/catalogs and the same frozen9d50f1c QA SHA256
55150feadeb46b25003b3d79160dbfadaced1004a4147a427cf054064d6e2766.
Actual LAN lobby/transport reaches agreed portable-c-v1/profile0,
transcript844aadcf/qualification58324331 and boot digest e34f522f before gameplay.

| Peer | Ticks | Confirmed | Rollback episodes | Resimulated ticks | Final X positions | HP |
| --- | ---: | ---: | ---: | ---: | --- | --- |
| PC host |720|709|34|44|167/217|16/16|
| SERVER guest |720|719|34|50|167/217|16/16|

Both complete actual native movement, full original charge201, charged beams,
saber, both menu owners fully active (mask3), menu closure/original ownership
and own offline-plan restoration. No digest fork; forced corrupt-row corrections
and the existing guest delay execute. lan-current-{pc,server}-x-result.json
child0. Raw PC pair.log and copied lan-current-server-x-pair.log retain the real
peer completion markers/profile/boot/gameplay observations. Source/runtime/pins
are unchanged9929f22/X2RS19/X2CC10. No separate-machine claim comes merely from
the loaded fixture; the real gameplay/rollback above is the measured evidence.

NET-017 remains U until the other roster assignment completes. The X jobs are
terminal and accepted subcases; reuse them. New lan-current-server-zero-job.json
is healthy/queued under measured SERVER CPU/RAM pressure; PC Zero is prepared
but not launched. Both inline commands now have the existing ready/start gate.
Inspect actual process/result first; remote peer-zero/capacity.ready alone is
not proof of a live waiting process. After SERVER admission, start the PC Zero
capacity job, verify both live gates, and release their start.utc files at a
shared future UTC epoch. Each waits at most300s for release. Retain their exact
receipts/native logs and compare actual required gameplay/results after both
finish. Do not rewrap the already gated job scripts or restart a healthy queue.

Remote staging remains G:/Temp/Codex/mmx2-coop-lan-20261107; local staging/inputs
and immutable X logs remain in the established build-coop-checks paths. Clean
owned copied binaries/DLLs/ROMs after final LAN disposition, preserving manifests,
small raw logs/results and the frozen canonical QA. No WAN, independent-view,
physical-controller or final installed-UI acceptance is inferred. Current ledger
remains187PASS+24I+73U=97open;64OUT. E96/E97 central push completed126.4s/0.


## E99: both current Windows PC/SERVER active matches qualified

NET-017 passes. Reuse the E98 X-first result and finish the actual Zero-first
assignment using the same frozen current binary/profile and independent local
inputs. Both physical Windows peers complete720 ticks with original charge201,
charged beams/saber, both fully active native menu owners/closure and original
world ownership. Final positions167/217, HP16/16 match. Zero-first PC host is
confirmed717,36 rollback episodes/149 resimulated ticks; SERVER guest is
confirmed718,34 episodes/247 resimulated ticks. No digest fork despite forced
late-row errors and the existing110ms guest delay. Both restore their own
offline plans. Actual profile0/transcript844aadcf/qualification58324331 and
Zero-first boot digest134a1f42 agree before gameplay; X-first e34f522f is reused.

lan-current-{pc,server}-{x,zero}-result.json all child0, with real native peer
completion markers. Exact input manifests, coordination timestamps, native
pair logs and persisted profile configs are retained directly in
build-coop-checks/lan-current-{pc,server}-{x,zero}-{pair.log,config.ini,state.toml}.
The E98 frozen9d50f1c QA identity/pins remain authoritative; production is still
9929f22/X2RS19/X2CC10. These jobs are terminal; no more capacity request is
needed for NET-017. Revalidate relevant gates after later runtime/profile changes.

This qualifies current same-build/unified real two-machine Windows gameplay.
It does not qualify WAN/longer transport loss, independent simulation/views,
physical controllers or the final installed UI; their existing rows remain.
NET-018 retains the accepted bounded LAN subset without a full pass. Current
284 active=188PASS+24I+72U=96open;64OUT. Continue WPN-003 locally; confirmed
implementation defects still wait for the final24-gap repair phase. E98 partial
central push completed128.7s/0. Consolidate owned LAN staging cleanup now that
both required matches are decided, preserving raw records/canonical fixtures.


## E100: partner deflection loses the original native caller result

WPN-003 moves U to I; no pass credit. Native first-contact consumption and
projectile reaction alone would have missed this result-restoration defect.
The existing actual hit/immunity host supplies real initialized ordinary
class11 and class3B boss targets. Observe original08:D79A entries/terminal
exits before ownership projection, then observe true terminal returns again
AFTER the real co-op adapter. Stack/D checks exclude nested overlap helpers.
Only a real08:D7D4 native miss may admit the counterpart's scan.

Damage and original post-hit immunity controls pass, both attack orders/rosters.
Sourcee14da66/QA4ca0cfa69c6f3dc9e2c9c1575bceb6209dadafa441ab5c6ebc85ee4b3b363b20,
first-contact-responses-build0, first-contact-response-{enemy,boss}-result.json0.
Every96-world enemy HP/immunity/lifecycle and live projectile mode/class/
hitbox/velocity/block model matches the original native control. Native damage
00 immunity is witnessed at a consumed non-miss exit after the genuine first
hit creates the boss's normal hurt state; HP alone is not the oracle. There
are0 forbidden counterpart retries. Actual rollback/common fresh/reset/plugin
tails pass. The final-source boss caller-result controls also pass.

For blocking/deflection, use the real class11/row2 Crystal reaction80. Its
original routine08:DB7D changes the actual projectile to native phase4 and
increments shot30, preventing further ordinary contact. It leaves enemy HP
unchanged; this is a real consumed hit, not a native miss. The original test
schedule produces one live Crystal projectile, so use its genuine one-shot
control against each co-op shooter separately. Paired buster damage/immunity
already supplies live-two-pool and both launch-order coverage. An initial
chronological model instead of native world-owner-pool order, and the rejected
two-original-Crystal prerequisite, are test-oracle corrections, not product bugs.
No new room, frozen-target/support fixture or forced result is introduced.

The final case retains real80 responses, native phase4/shot30 and exact96-world
projectile models plus actual rollback in all original/P1/P2 lanes, both rosters.
Original and primary-owner deflections preserve A00/V1. A partner's otherwise
identical true deflection returns A00/V0 after the adapter restores the primary
owner. Four events per roster reproduce the loss at08:DB78, returning through
native wrapper01:C2A9. All scan-retry counters remain correct (bad_retry0).
The zero-damage result is being misclassified as a miss by contact_boundary's
second_missed=!(A&255), causing restoration of the original miss flags. This is
a caller-result defect, not extra hit scans or an observed projectile-art bug.

The native01:C2A9 wrapper preserves V through SEP30/RTS. Original callers at
05:89BC,07:B602 and29:BD15 immediately branch on V after08:D79A; the flag is part
of the actual native return contract. Those source references explain impact;
their separate block animations/scenes have not been gameplay-qualified here.
Do not claim a new visible animation result from these CPU observations.

Final Windows sourcefb75b50, QA SHA256
606c9b498a6f5a13ba1fd9a6fc195760a76fb5c4b95b2a4d9d1e4632eebe6aa0.
first-contact-caller-build-result.json0, caller-boss-result.json0/two common
markers, caller-reflect-result.json intentionally1 at the explicit caller A/V
guard after collecting both rosters. Native scan exits, actual reaction-table
responses, projectile models and before/after caller results remain in the
existing logs. The final failure preserves partial successes without waiving
the lost result or disguising it behind HP equality.

Defer the production repair with the existing24 gaps. Stop contact tooling,
forced two-shot Crystal attempts and further scenario matrices now this
candidate is decided. Production src/, CMake and pins remain9929f22/X2RS19/X2CC10.
Current284 active=188PASS+25I+71U=96open;64OUT. This continuation qualifies the
full current two-Windows-machine NET-017 gate and identifies one new deferred
native-result defect; it does not complete the co-op burndown or release gates.

E99 cleanup audits terminal matches, preserved native peer logs/configs and
exact input identities, then removes35 local staging files/137177444bytes and
35 SERVER staging files/137186500bytes without force. e99-local-cleanup.log and
e99-server-cleanup.json verify the owned roots/absence. Canonical9d50f1c QA,
actual current X/Zero fixtures and small manifests/jobs/results/native logs are
retained; original ROMs and owner saves/settings are untouched. No old LAN queue
or staged runtime is left running. Retire superseded first-contact QA copies
once final identities/receipts are retained; keep final controls for the fix phase.


## E101: native Magnet Mine creator control and interaction qualify

WPN-028 passes on Windows, both seats/rosters. Reuse the existing initialized
stage1 hostile and original Fire/ownership/rollback helpers. The verified
native identity is weapon14/class0D, dispatched to02:AC08;08:E6C4 reads the
projected owner input and changes native vertical velocity. No projectile
position, contact, velocity or response is supplied during the steering lanes.
Both bodies start at the existing verified primary clear-ground position;
the contact helper's secondary body begins on the hostile and is unsuitable
as an unassisted flight prerequisite.

The final model observes each actual live slot's24 native fields, reserve and
pool mask for128 real world updates. X uses detached original controls; Zero
uses its same-owner quiet control. Up/Down positively changes the original
Mine velocity versus neutral input. Either creator retains exact models when
the counterpart supplies opposing directions. The simultaneous two-owner lane
also matches both quiet controls without a model mismatch. Native terrain
transitions are observed in original/co-op controls (original X56 samples;
co-op examples56/72/57). Some armed Mines remain live at128; no automatic
retirement claim is substituted for detonation. Active steering, simultaneous
ownership and later response all retain actual current-build rollback.

Separately align genuinely emitted Mine geometry with the existing hostile,
using only position assists after the unassisted steering comparison. The
original and either co-op creator each show actual HP1->0,23 native explosion
samples and32 late retired samples. All96-world enemy HP/lifecycle samples
match the original. The native slot returns to1HP after its original death/
reuse, so minimum HP rather than final net subtraction establishes the real
one-HP damage. No enemy HP, damage, response phase or retirement flag is set.

Final source9f0c630, frozen build-coop-title/mmx_mine_9f0c630.exe SHA256
9abffcafc9f1d24081f5a0499b436cb36320b1a89910aa659888ca5dea8777b9.
mine-final-build-result.json0; mine-final-result.json0 with two common
completion markers and the fresh-process/reset/plugin tail. Earlier complete
steering controls c2133ad/63747eba44b0dcb918e615b77b85c1d77e3e5aa985c8707293195f0e77be7bcc
and combined2587083/082c127d6520b3561d37d70939de75dae35a306bf62df52cb70ba54508df19ef
also exit0. Final9f requires full original models and explicit minimum HP.
The initial weapon16/class0E probes were Speed Burner, not Mine, and earn no
acceptance; an early valid-Mine secondary overlap was another rejected setup.
Raw logs/jobs/results remain; superseded prerequisite executables are cleaned
with exact identity/containment/no-live-process checks, without force.

Stop further Mine tooling/room variants. Charged Mine fidelity stays WPN-027;
this representative interaction decision does not close art/audio or other
weapons. Production src/, CMake and dependency pins remain9929f22/X2RS19/X2CC10.
Current284 active=189PASS+25I+70U=95open;64OUT. Continue independent U criteria,
then implement/validate the25 deferred gaps before the final release gates.


## E102: charged Speed Burner stays with its creator

WPN-025 passes, Windows both rosters/facings. Reuse the native grounded host,
real weapon16 selection/full reserve/arm-armor prerequisites and actual held
Fire201/release. Observe28 native body fields plus20 fields per live owned
shot and private reserve. Native class17 dispatches02:B04C; its02:B10C copies
only the currently projected creator position. Ground dash08:AC7E accepts
opposite-direction cancellation at08:ACE1/ACE7. No movement, collision, dash,
trail or termination result is supplied.

The initial c63f3ec/QA2244008b0f2185609b82b7d6cb3abe872b3dc798dce2d54105f41d6cae6e72f9
raw329-world comparison exits1. It includes unrelated initial class0E fire
while charging (different camera retirement/brief contact flags), and native
left X8 fractional-X/VX versus the accepted shared-screen constraint's reset.
These observations are retained, not charged-phase failures or new pass credit.
constrain_player intentionally clears fraction/VX after a camera/tether clamp.
Native original parity ends at that known policy boundary; strict same-owner
quiet models continue through it. Charged readiness/reserve and every actual
charged phase remain mandatory. Do not revive ordinary-fire/camera comparison
as a substitute for charged-owner qualification.

Final sourceb6dcda6, frozen build-coop-title/mmx_burner_b6dcda6.exe SHA256
b767876bfb3496ee3aa742f527275d7a059109e10a4b16726e198495273df55e.
burner-cancel-build-result.json0 and burner-cancel-result.json0, two common
completion markers/fresh-reset-plugin tail.64 per-owner decisions cover original
or same-owner quiet controls and all four dual cancellation masks. Every
charged comparison matches. Native peak speed0475; real rightward wall flags
have2 positive samples, ending at222/224 (19/21 dash and21/23 trail samples).
The free left native dash runs48 updates/50 trail samples, ending251. Actual
reverse input at209 ends only its creator at210,7 dash/9 trail samples and
31/32px movement. With one cancelling owner, the counterpart follows its full
uncancelled quiet control; a quiet counterpart never enters dash or owns a
class17 trail. Actual readiness/dash/cancel rollback all pass.

This closes representative charged movement/collision/trail/cancellation
ownership. Independent charged timing/damage/art/palette fidelity WPN-024
stays U. No new room or general framework; stop further WPN-025 tooling.
Production src/, CMake/pins remain9929f22/X2RS19/X2CC10. Current284 active=
190PASS+25I+69U=94open;64OUT. The heavier already-running charge workload is a
concrete candidate for NAT-013/NET-009 interrupted-state sampling; no suspended
point or acceptance is claimed until its real serialized pass flags prove it.


## E103 partial: real interrupted terrain and owned-object futures match

NAT-013/NET-009 stay U; this adds positive interrupted-state evidence rather
than another rejected scene search. Reuse E102's actual heavy normal Burner
fire during native charging. The E77 serialized X2RS19 pass decoder observes
real frame boundaries without changing clocks, return frames, pass flags,
contacts or completion results. No additional encounter/room is introduced.

Source98902b3, frozen build-coop-title/mmx_burner_98902b3.exe SHA256
e45adba90f7627bfa210e19c1a91ce5e6c38da5e2ce4b80f5b8b3384b14acaa7.
burner-continuation-build-result.json0; burner-continuation-result.json0,
two common completion markers/fresh-reset-plugin tail. Both rosters reach
five distinct native continuation identities: terrain C31D/pass1 and2,
owned D107/pass1 and2, and D0A0/pass2. X-first sees20 terrain/100 owned live
observations; Zero-first sees24/100. Actual partner current1/world anchor0
and CPU PC/stack at interrupted native D9B0/CB91/CEA5/FA22/D15D/CB6F/D254/D1A4
are recorded in the existing log. These are native continuations, not a
snapshot of a zero-pass completed update.

Every newly observed identity passes current-state validation, actual native
snapshot save/load, exact eight-frame canonical future equality, and actual
rollback replay. The source is restored before the existing owner comparison
continues. All E102 charged owner/cancel models still match; no product code
or state format changes. The only new code reuses the existing decoder/replay
inside an opt-in QA check, allocating no persistent profile or new framework.

Controller/contact/draw/solid/item flags remain zero at sampled boundaries.
Do not count those unobserved contracts as passes or infer non-applicability.
The proven terrain/owned paths should be reused rather than sampled again.
Stop further sampling/matrices/longer waits and do not revive E77's rejected
ordinary/height-map encounter searches. Remaining kinds need a concrete actual
interrupted point or an independently justified shared-handler disposition.
Current284=190PASS+25I+69U=94open,64OUT unchanged. Defer25 known repairs as before.


## E104: actual Zero saber has no attack sound

ZER-012 moves U to I; no pass credit. Native charge/beam requests positively
reach the original X2 SPC, while a genuine saber swing adds no sound in either
roster. Use the existing native grounded charge/beam preparation: real Fire201,
first burst emission8, second emission10 and actual beam retirement before the
original combo accepts the saber. Move real harmful actors away as in the
qualified friendly-saber isolation; no attack, sound, damage or audio sample
is supplied. Match idle and actual Fire/saber from the same current snapshot.

The actual tagged saber stays active44 frames, with19 offensive hitbox frames,
then retires naturally. Both idle and saber lanes run56 frames and generate
29904 native stereo PCM frames at32040Hz. Both have0 guest sound-ring commands,
0 CPU port requests/applies and0 logged SPC read events; port histories are empty rather
than dropped/overwritten. The two PCM payloads are byte-identical per roster,
including real non-silent background music (ranges -9018..9428 / -8952..8782).
PCM SHA256 X-first fad2d2ee5e002f374de15ac5fa25b15ec91a56e51027f8e6bcaebfc20ed0a0ae;
Zero-first91d0f555c3d49e48dab9e4b5e486cd202b02926841e1b911ea537493740f7798.

Positive controls preserve actual queue2 charging, queue3 charge stop and
queue1 beam requests. Each command is written to port0, applied and read by
the real SPC; command arguments travel on port1. Both beam request1 events
align with genuine first/second8/10 emission. Native DSP sample production
continues with dummy speaker output; absence is not an audio-disable result.
This proves a missing saber SFX, not complete original-X3 waveform/panning
or movement-audio fidelity. Those requirements remain part of ZER-012.

Source start_slash/active-saber code issues no sound request, and the tagged
projectile skips the ordinary native projectile updater. The frozen X1
start_slash also has no explicit SFX request; do not mislabel this as a newly
introduced X2-only regression. It is an implementation omission against the
existing Zero attack-audio contract, which still requires repair.

Windows sourcee3760ab, build-coop-title/mmx_zero_audio_e3760ab.exe SHA256
811d3266eca8ae1812bd78ea600bd7bed0ec79feb60cff143446d7233c224484.
zero-audio-build-result.json0; zero-audio-result.json intentionally1 at the
explicit saber-sound guard AFTER both rosters and positive controls. One common
completion marker precedes the focused checks; no fresh/resume/plugin tail is
claimed for this intentionally failing check. Existing E103 production/pin
qualification remains unchanged. Retain four small WAVs and ten port CSVs at
build-coop-checks/zero-audio.roster{0,1}-*, plus the raw log/job/results and frozen
QA. Disposable wrapper profiles are gone; original ROMs/saves/settings untouched.

Defer the actual sound implementation and original phase/ownership/spatial
qualification with the other25 known gaps. Stop audio matrices now the defect
is demonstrated. Production src/, CMake/pins remain9929f22/X2RS19/X2CC10.
Current284=190PASS+26I+68U=94open;64OUT. Continue remaining independent U decisions
before the final26-gap fix/validation phase and required release gates.


## E105 partial: actual departure blocks Zero Fire and finishes the result

ZER-028 stays U for capture/other script/death/menu locks. The actual native
stage-clear subset now passes both Windows rosters. Reuse the established
Flame Stag stage4/checkpoint2/class38 parent, original full native charge/
beam/retirement preparation and the boss host's position/protection recipe.
A real unlocked Fire produces six positive offensive-saber geometry samples.
Restore the genuinely prepared source;1HP is only the kill prerequisite. The
original native X projectile produces the actual parent1->0 killing blow in
66/19 updates with both players alive; no victory, lock or departure is supplied.

Within the established1200-frame result budget, original scene4/8 departure
arrives825/794 updates after the hit. This semantic mode is the actual tested
boundary. The initial boundary remains runtime-active until its next update;
Zero-first still has combo2/ready1. Snapshot that real point and compare neutral
against20 held Fire/20 released frames. All four lanes have40 actual departure
frames and0 new saber/buster/offensive geometry. Actual rollback futures match,
and each lane continues to the original4/10/4 password result within the same
budget. No complete boss-pattern/content or remaining fire-lock pass follows.

Source937068e, frozen build-coop-title/mmx_zero_firelock_937068e.exe SHA256
d8498b10c9e8fb7e1fc20bb8d74f5b6a6fe9be118022bcbfb6c0b9f440e0f41c.
zero-firelock-result-build-result.json0, zero-firelock-departure-result.json0,
two common completion markers and fresh-process/reset/plugin tail. Production
src/, CMake/pins remain9929f22/X2RS19/X2CC10; E104 saber-audio omission remains
deferred and no audio repair is included.

Rejected setup/oracle records are retained without gameplay verdicts:
a158079/f9ff8fb5764537b2a375277c74b0b7b504245f38c80b14623751e0911e0ebb0d
kept an old Y during the vertical fight and lost players; HP0 after that was
not a qualified killing blow. b12fd73/7b442ac94595d6c94b4e3edcde91d3f685bd2ca6915c56be7d518fe8c901d209
corrected the kill but assumed1F36 would identify stage clear. That flag remains0.
b58a095/9eedf4405827273dd71e5390c9780eb4cfb2715e88f1423b3207bea3aae61ec6
used generic frozen-idle1E, seen briefly in one roster and absent at240 in the
other. Neither assumption identifies the native departure; neither proves a
fire-lock defect or acceptance. The final check reuses the existing qualified
result loop/mode rather than inventing another marker or room.

Stop further1F36/1E retries and stage-clear matrices. Keep the accepted current
source/QA/raw results for reuse; audited superseded prototype executables may
be removed. Broader ZER-028 requirements remain open. Current284=
190PASS+26I+68U=94open,64OUT. Continue independent U checks before final26-gap
implementation/validation and release gates.


## E106: capsule and one-shot story ownership reuse closes two stale rows

NAT-015 and SCN-005 pass from accepted Windows native evidence on unchanged
production handlers. Capsule class4D initializer29:930B/contact08:D752 selects
eligible living, non-transporting X before the generic contact retry, and
refuses contact without X. Source936b45cd/ac1afcdb is unchanged. E16-E19/E39
qualify the four armor capsules and Shoryuken contact/grant, recorded commands,
native terminators and counterpart restoration in both rosters. Reuse
capsule-final-reference-windows, capsule-final-windows, capsule-arms-windows,
capsule-body-commands-windows, capsule-head-final-windows,
capsule-absent-release and secret-capsule-final-{stock,present}-windows
result receipts (all child0). The earlier capsule-absent-windows/guard failures
are rejected setup/oracle attempts, not the accepted absent-X release check.

Final-Zero29:BA71/BA79 uses its separate original coordinate/scene path
(01264b6e/ac1afcdb), rather than a generic contact retry. Either living entrant
is valid; X-only capsule rules do not make final-Zero entry X-only. E08 and
E57/E58 qualify both rosters/either entrant, both parts branches and original
scene/return/Sigma flow. Verified current Windows receipts: sty001-windows-
native-return, sty003/004/005/008-server-native, sty006-server-current19-beams
(all result.json child0). Earlier sty001-current19-beams is not acceptance.
E61/E62 original story-role/ending evidence remains accepted; verified
sigma-sty001/002/003/004/006/007/008-server-result.json0. Native story Zero and
canonical blue X stay distinct from playable Zero. Current native report
story-windows-native19-evidence/sty003 records actual coordinate entry,
parked counterpart, original live32HP fight, native continuation and31-frame
WRAM/private-state/pixel replay. Earlier progression/health/position assists
remain explicit; these checks do not claim actual Hunter part acquisition.

The current production src/, CMake and pins remain9929f22/X2RS19/X2CC10;
no new build, gameplay rerun, runtime repair or content inventory is needed.
Remove NAT-015's unrelated G015 moving-platform mapping; retain G058/G059.
SCN-016 unavailable-X deaths/interruption, STY-009..012 actual Hunter awards
and VIS-009 earned armor art keep their existing open acceptance criteria.
Current284=192PASS+26I+66U=92open;64OUT. Continue independent U decisions before
the final implementation/validation phase and required release gates.


## E107: actual conditional Violen award passes for either co-op shooter

STY-009 passes on Windows. Source-identify the original class table00:FB8E:
class36 ->00:FD68 ->04:B793. Its04:BE69 availability lookup matches low nibbles
of1FD6..8 to the current stage; the stage1 authored type3/class36/sub0 record
29:D989 places it at3968,560. Its actual allocated actor0D18 retains consumed
flagFC46 and that exact ROM-record link. This is the genuine conditional
Hunter, unlike the rejected ordinary class3B room. The native part writers are
distinct: Violen04:BAA6/1FD6, Serges29:9D9A/1FD7 and Agile29:A7A2/1FD8.
Only Violen's gameplay award is accepted in this entry.

Supply earlier availability01/02/03 and position the private checkpoint table
in this authored viewport. Restore the table after original loading. Native
B dialogue reaches actual full32HP Violen/control release in553 updates,
setting original intro bit20 (part21, still unacquired). The intro leaves the
owner on an offscreen upper ledge. For co-op, reuse X2CoopFindLandingNear at the
live Hunter4048,673: it resolves clear full-height floor4016,688. Position only
the leader there; actual native co-op enrollment brings P2 in. No actor,
encounter/door/defeat result, acquired bit or joined status is supplied.

One HP and the existing boss protection/relative aiming prepare the final hit.
An actual native projectile kills1->0 in11 updates in the original control
and all four co-op roster/shooter cases. Each native award changes21->C1 once;
other parts02/03 and lives2 stay unchanged. Both role assignments therefore
cover X/Zero world owners, and either seat supplies the real killing blow.
Actual acquired-point rollback retains shared progress and private owners.
Broader native stage/death/save persistence remains STY-012; the two other
Hunter awards still require their distinct native paths.

Accepted source70fabf5, frozen build-coop-title/mmx_hunter_70fabf5.exe SHA256
e2461e741d6d494c529e0a3753c3ebc65964244bb95c8b83960ab613889bef9f.
hunter-final-build-result.json0 and hunter-final-result.json0, both native
completion markers, fresh-process replay/reset and plugin tail. Production
src/, CMake and pins remain9929f22/X2RS19/X2CC10. No runtime repair or Linux
repeat. Preserve raw jobs/logs/results and this accepted QA for reuse.

Rejected fixture variants:6d75195/39a27c7ad26c42f8fa3cbe5021b3efdc25691dfce9c55aae301f5923c0c78f92
waits without B dialogue and incorrectly requires availability01 after native
intro bit20.7013077/5b0eb969b234d6d6fea9142223b67c1df7e70834fa08b8fe1343d8b268e95121
passes the actual original award but rejects P2 enrollment on that upper ledge.
865e180/fa1de849e3ea7f0dc1adcacd4091677c540934258f629db22844e479f7a8496e
passes all five awards/active replays, then fails fresh-process comparison
because the test leaves its temporary native fixed view active.70fabf5 restores
the configured adaptive view before the original source state, and the complete
tail passes. Those terminal child1 variants add no product defect. Stop more
Violen rooms/intro/enrollment matrices; audited superseded QA may be removed.
Current284=193PASS+26I+65U=91open;64OUT. Continue U before deferred repairs.


## E108: actual Agile award passes on the same conditional native stream

STY-011 passes on Windows without replaying Violen or another room search.
Supply only distinct earlier availability03/02/01. Original class36 parent
from29:D989/flagFC46 selects04:B80B, genuinely allocating class5A child0D58;
parent+38 retains that child. Native class table maps5A ->00:FE1C ->29:A295.
The actual731-update intro reaches32HP/control release and unacquired1FD8:21.
Co-op enrollment reuses clear floor4016,688 at live Hunter4048,677.

Original and both co-op rosters/either shooter receive an actual1->0 native
projectile kill and29:A7A2 native award within70 updates. Only1FD8 changes21->C1,
once; other parts03/02 and lives2 remain. No actor, award, joined status or
defeat field is supplied. Acquired-point canonical rollback and full fresh-
process/reset/plugin tails pass. Broader persistence remains STY-012.

Sourcee162a0c, frozen build-coop-title/mmx_hunter_e162a0c.exe SHA256
a83eb627eb443b3c6f82ddda0a0008f5d3651d8ff5a3f2826668bb791a093176.
hunter-distinct-build-result.json0/hunter-agile-result.json0, two common native
completion markers. Production src/, CMake and pins remain9929f22/X2RS19/X2CC10.
The same executable's Serges case (hunter-serges-result.json1) fails original
full-health/playable readiness within900, before any co-op award attempt.
It supplies no Serges award, defect or pass; STY-010 remains U. The actual
native intro bits02/21/03 are observed, without treating them as acquisition.
Current284=194PASS+26I+64U=90open;64OUT. Stop further Agile/Violen matrices.


## E109: actual Serges award passes after native readiness and floor setup

STY-010 passes on Windows. Earlier availability02/01/03 makes the same actual
conditional class36 parent29:D989/flagFC46 select04:B804 and allocate class56
child0D58, retained by parent+38. Native class table maps56 ->00:FE08 ->29:9ADB.
No class/actor/encounter state is supplied. Original intro/control release and
full32HP take1028 updates, beyond the initial900 readiness budget. Native
unacquired1FD7 is21 after the original dialogue's intro bit20.

Serges floats at4048,655, so a floor query directly near his body is unsuitable.
Reuse the already qualified same-arena floor reference3984,688 and require
X2CoopFindLandingNear's actual full-height terrain/clearance result4016,688.
Position only the leader and let normal enrollment supply living P2. This is
an existing floor assist, with no forced joined status or new room search.

Original and four co-op roster/shooter cases each receive an actual native
projectile1->0 kill and29:9D9A award within10 updates. Only1FD7 changes21->C1,
once; other parts02/03 and lives2 stay unchanged. Acquired-point canonical
rollback passes, as do fresh-process active replay/reset/plugin checks.
Sourceb6fa54e, frozen build-coop-title/mmx_hunter_b6fa54e.exe SHA256
db7422c0f33450f0fdc84f56f81ce3525f3b937e1911a77f07e6777bd38f6db8.
hunter-serges-floor-build-result.json0/hunter-serges-floor-result.json0,
two common native completion markers. Production src/, CMake and pins remain
9929f22/X2RS19/X2CC10. No runtime repair, duplicate OS or full-fight audit.

Rejected setup0456e34/c0cbb695535241e30c804e7935cbca9ddcc176a7f608267e320613246d793425
already reaches the genuine original32HP/award, but its airborne-body terrain
query fails before a co-op award. That child1 and the earlier900 readiness
failure establish no product defect. Do not extend those setups or repeat
settled Hunter awards. E107-E109 now qualify all three distinct acquisitions;
STY-012 broader death/stage/native-save persistence remains U. Current284=
195PASS+26I+63U=89open;64OUT. Continue U before the26 deferred repairs.


## E110: native partial/all-part retry, stage and password persistence passes

STY-012 passes on Windows. Reuse the authored Violen encounter/actual award.
Partial inventory starts availability01/02/03; all-parts inventory supplies
prior Serges/Agile80 and still earns Violen's C1 through the genuine projectile
kill. Those earlier parts are persistence prerequisites, not claimed new
acquisitions. Either-shooter awards already pass; this run uses original X
and P2 as shooter in both co-op rosters, covering both world-owner roles.

Native Hunter dialogue/escape removes the actor and releases original locks
in740 original/741 X-first/762 Zero-first updates. Snapshot this earned point.
An HP0 prerequisite lets the original team-death controller/retry run:637
original/666 co-op updates, lives2->1 and both actors genuinely re-enrolled.
The accepted original checkpoint-loader prerequisite changes to stage2:
373 updates, lives2 retained and both actors controlled/grounded. Part bytes
remain C1/02/03 or C1/80/80, exactly masks1/7. Native death, decrement, loaded
bodies and post-load progress are not supplied. Actual canonical rollback
passes after each co-op path. No complete route/hazard/fatal-contact pass follows.

The ROM declares no SRAM; its native progress storage is the password system.
At the original result caller9BE1 ->EF41, native F013 generates a real16-cell
code from earned inventory. Original control and both rosters reach display
modal1/4 in126 updates. Start fully returns from its caller. Discard all three
part bytes and the native FFcb password cache, then enter the native EDCB
input modal (199 updates). The transcript remains only in test-local memory;
Y/direction buttons enter all16 original keypad cells, with cursor/cell checks.
Entering digits alone leaves the parts absent. Native Start ->F163/F3A4
validation produces success modal1/6/message8 and restores81/02/03 (mask1) or
81/81/81 (mask7). No generated/entered code, decoder success or restored part result is
supplied by the test; the initial progress/cache clear is a prerequisite. Salt-dependent original/co-op codes may differ; each
native code validates/restores the same required progress. Active native
password acceptance/shared progress rollback passes in both rosters.

Navigation/result-effect assists are explicit: set the result phase4/10/8,
prepare its earlier completed-effect bit once at9BC8 after the original world
pass, and redirect the next EF41 entry to same-bank EDCB for input. The original
callee stack contract and all generation/keypad/validation/decoding remain.
This bypasses earlier victory/menu navigation; it does not claim those results.
The source predicate29:BBBB..BBC4 ANDs1FD6/7/8 and branches on the high bit.
Restored masks1/7 therefore reuse the unchanged E08/E57-E62 native missing/
rescued Zero and ending branch evidence; no closed story scene is rerun.

Accepted source37108da, frozen build-coop-title/mmx_hunter_password_37108da.exe
SHA256 f97ebf0726aef18ca6cb2887d851d02062ee9f663a2a1f19f83c51b959cf1686.
hunter-password-wait-build-result.json0 and hunter-password-wait-{partial,all}-
result.json0, two native completion markers plus fresh-process/reset/plugin
tail in each. Production src/, CMake and pins remain9929f22/X2RS19/X2CC10.
Native ROMs, owner saves/settings and desktop focus remain preserved.

Earlier fbd769a/7c44c1c98bd16cbc2339d1b989a209a485a64b7c8363f53aeb19f58d23c31958
already passes both retry/stage subsets, hunter-persist-{partial,all}-result0.
365aeb8 only has a corrected test allocation-guard compile error, not gameplay.
Rejected12951f9/6d3dc6b1a31131429978194261ec8cd8bd7c10ec91e6bfb5f1b0f039e8b1c940
uses4/10/4, which is the result prelude and waits at mode8 for the skipped
completion. Earlier E105/E08 names for that result point do not prove native
password encoding; this entry observes the actual EF41/F013 keypad path.
Rejected d5991d7/8bf1376ab0a3cdd0655e8dfa1788512b53d890e7b2eb3dec38f447172e484727
generates a code but requests input before the previous caller has returned.
2ace9e7/8a329a0643df98727e8e6b7a2fad218cbdd9ce5c56ec2925e631d6cd67497ecf
finishes that return but its pre-world completion marker is cleared. The final
actual9BC8 observations show00 before both one-shot navigation assists, then
native entry/validation succeeds. These original-control setup failures are
not product defects. Stop further marker/modal routes/password tooling.

Audited cleanup e110-cleanup.json matches exact hashes and removes four superseded QA EXEs,
129,551,981 bytes, after terminal jobs; accepted final QA/source/raw evidence
remain. The14-item story/parts area now passes. Current284=
196PASS+26I+62U=88open;64OUT. Continue independent U before deferred repairs.


## E111: representative door/script ownership reuses accepted native evidence

SCN-006 passes without a runtime change, new run or placement inventory.
Verified Windows beam-art-windows-result.json0 and its12 native cases,
voluntary-door-windows-result.json0 and all16 cases (12 living/withdrawn/fallen
plus4 genuine arrival preemptions), and voluntary-stage8-windows-result.json0.
All three raw logs have two native completion markers and no FAIL. Either
entrant in both rosters reaches the actual boss, retains the world owner,
clears native locks and spends no team life. Living partners return safely
with HP5/private energy7; withdrawn/fallen partners keep their status. HP0 is
only the fallen-entry prerequisite, without a claim about its death cause.
Active walk/camera, ownership/boss arrival and relevant transport rollback pass.
Stage8 retains its separate actual airborne return at3899,1470 with HP5/energy7.

The class7 DFC8/DFED/DFEE/E176 adapter remains7635a7d7/ac1afcdb; shared scene
eligibility, transport and release remain qualified ac1afcdb/5de7949/8f0e7e50.
These ownership paths have no later production change. Native capsule and
final-Zero roles retain their separate accepted contracts. This reuses common
co-op handlers under representative scope, without demanding every door
placement or duplicating closed scenes. SCN-007 distinct miniboss paths,
SCN-009 intro completion and SCN-016 death/interruption remain U. Stop ordinary
door reruns. Current284=197PASS+26I+61U=87open;64OUT.


## E112: original intro completion and actual native next-stage entry

SCN-009 passes on Windows, without a production change. Original checkpoint2
loads its authored final shaft. Native29:D616 allocates class0E parent0D18
and its real linked sub0A head0D98, initialized to32HP by07:9F73. The detached
original control reaches playable readiness after785 updates, genuine native
projectile defeat in29, completion/menu in1066 and actual stage7 entry in962.
No completion/next-stage result is supplied after the killing blow.

Reuse that original live, full-HP pre-kill arena for existing co-op context
activation and natural partner enrollment. Both roster assignments qualify
both players, real Select withdrawal to sole P1 and real Select withdrawal to
sole P2. The required roster remains intact through the killing blow and native
completion; withdrawn actors are not revived at the result. Genuine shots kill
in6..29 updates. Native events reach the menu in1078, with one observed1FD2
zero-to-one transition and lives2 unchanged. This transition count does not
claim a literal native-store count. Neutral input, Up and Start then enter
actual stage7 in962..963 updates; normal next-stage initialization safely
enrolls both players, retains completion and spends no extra life. Actual
pre-kill, completion/menu and next-stage canonical rollback checks pass.

Assists bypass traversal/avoidance: original checkpoint selection, reusing the
live original arena, relative body positioning/protection during sole-roster
setup/aiming and head1HP before a genuine projectile hit. They do not create
boss actors, a defeat, an award or a stage-selection result. Earlier neutral
co-op approach waits on an upper enrollment ledge; directional approach reaches
the boss after one actor falls. Neither rejected prerequisite proves an
unavoidable defect. Keep shaft/platform hazards under their separate U checks.
The first arena attempts also reject one hardware frame as a Select-release
prerequisite: enrollment clears arming, and that frame can be native lag. The
existing world observer measures two actual neutral gameplay updates over3
hardware frames for X-first and4 for Zero-first; real Select then withdraws in97
hardware frames and departure completes in21..22. Position protection alone
did not fix the unobserved-release prerequisite. No product gap is inferred.

Accepted sourcef9dc918, frozen build-coop-title/mmx_intro_finish_f9dc918.exe,
SHA256 e5da479caafd20749e16c1e21d0b84228a9bba1d1103e1932d8967d8ebbf7e33.
intro-finish-final-build-result.json0 and intro-finish-final-result.json0;
raw log has two common completion markers, all12 roster guards, no FAIL and
fresh-process/reset/plugin tails. Production src/, CMake and pins remain
9929f22/X2RS19/X2CC10. Original ROMs, owner saves/settings and desktop focus are
preserved. Stop further intro-completion fixture variants. SCN-007 distinct
miniboss paths and SCN-016 actual script interruption remain U. Current284=
198PASS+26I+60U=86open;64OUT. Continue independent U before deferred repairs.

Audited e112-cleanup.json removes six superseded/rejected QA executables,
194,411,190 bytes, after terminal jobs and exact hash/containment/process checks.
Accepted final QA, source and raw evidence remain; existing wrappers remove
their disposable runtime profiles. No owner files or saves are cleanup targets.


## E113: charged native pictures reveal three deferred rendering gaps

No production change or new PASS. WPN-009, WPN-015 and WPN-018 move U->I.
The existing independent original Cx4/OAM/live-VRAM oracle now reuses the
identical prepared co-op world/RNG prerequisite for a detached original X
control. Native shoulder input selects each weapon/palette; original held Fire
reaches C8, then genuine release allocates the charged family. Sample96 real
world updates, not an assumed NMI cadence. All9 slots match24 occupancy,
lifecycle, position/fraction, velocity, pose/tile/directory and collision-
descriptor fields in both X seats. Total hold/release reserve debit matches each
paired original; it includes the initial ordinary shot, not only the charged
release. Other native co-op characters are present and idle. This does not
qualify their charged weapons or the remaining damage/cancellation contracts.

| Candidate | Original charged class | Total debit, paired control | Native/private picture decision |
| --- | --- | --- | --- |
| WPN-009 Bubble |11|02E0 X-first;0340 Zero-first|12 different frames per roster. P1 first65: one overlap pixel RGB206/115/239 becomes49/156/140. |
| WPN-015 Spin Wheel |13|0400|P1 first16:353 native pixels missing from the outer wheel;75 different pictures. P2 has76 differences. |
| WPN-018 Sonic Slicer |14|0280|P1 first13:153 native pixels missing from the arc;27 different pictures. P2 has28 differences. |
| WPN-027 Magnet Mine |16|0400|P1 matches96/96 pictures. P2 differs only at0:84 native charge-particle pixels, the existing VIS-014 gap; remaining95 frames match. |

Zero-first first0 differences are the known P2 pre-emission charge effect;
they are not new weapon defects. The three new failures also have distinct
P1 post-emission evidence. Native/private PNG pairs under charged-{bubble,
wheel,slicer}-matched-right.w{4,8,10}.r0 show the actual color/shape losses.
Missing growth/arc detail and overlap ordering may share work with VIS-011;
these are acceptance-gap counts, not a claim of three unrelated root causes.
Defer implementation and the remaining contracts to the final repair phase.
Stop repeating these measured charged-art cases on unchanged code.

Accepted defect source24eb8c8, mmx_charged_special_24eb8c8.exe,
SHA2568fe618e683e9eb85d157f554d279bab6ef30aa7d135918069f571d707cb49ccb.
charged-special-evidence-build-result.json0. The four charged-{bubble,wheel,
slicer,mine}-matched-right-result.json files exit1 solely at the final native
picture assertion; their earlier original/selection/charge/geometry/reserve
checks pass. No full passing process, reset/plugin tail or new rollback gate
is inferred from these expected failures. Necessary raw logs and actual
pixel pairs remain in the existing evidence directory.

WPN-027 stays U. A real R request during the active native Mine is refused
(14->14), rather than cancelling it. Both co-op X seats preserve that native
refusal, all96 models and paired debit in charged-mine-refusal-result.json1;
its only final picture failure is existing VIS-014. Sourcee8af50f, frozen
mmx_charged_special_e8af50f.exe, SHA256
c204a540ddf41487440222cfc6d3999ef9df85752ef544af9bd337b4e3779ced;
charged-special-refusal-build-result.json0. The earlier6a1ce5e assumption that
R must change the native active weapon is a rejected prerequisite, not a defect.
Charged Mine damage, retirement and other applicable cancellation remain open.

Silk WPN-012 stays U. Original charge140/state08 after201 hardware frames and
still after600 observed native updates disproves a generic C8-at-boundary
prerequisite; retained E69 raw logs independently show8C/08 for all Silk cases.
Its release in this standalone setup produces transient class12/state10 and
only one visible frame, so the existing positive original-emission gate rejects
it before co-op. Earlier fixed-duration and C8 waits do not establish an
implementation gap. Stop further standalone Silk clock/room/input variants;
resolve its actual native collector/attack prerequisite when returning to it.
Spin Wheel facing1 likewise rejects its original visibility prerequisite
(6 visible frames) before co-op; no left-facing acceptance/failure is claimed.
The older unmatched-world Spin run is superseded by the matched evidence above.

Production src/, CMake, pins and X2RS19/X2CC10 remain9929f22. Automated Windows
QA stays muted/focus-preserving; no original ROM, owner save or setting changes.
Audited e113-cleanup.json removes five exact inactive superseded QA EXEs,
162,037,953 bytes; current defect/refusal binaries, source, raw logs and small
image evidence remain. Existing wrappers clean disposable runtime profiles.
Current284=198PASS+29I+57U=86open;64OUT. Continue independent U before repairs.


## E114: charged Chain hook detail is a deferred rendering gap

WPN-021 moves U->I; no new PASS or production repair. Windows sourcea6f6e01,
frozen mmx_charged_special_a6f6e01.exe SHA256
bf35db02e0e345419d58c95c07a48524842b842bbee284597eb5980a73c3b9d5.
charged-chain-family-build-result.json0; charged-chain-family-result.json1
solely at the final native-picture gate. Matched prepared world/RNG, actual
shoulder input/C8 release and real charged class15 emission retain all9 slots'
24 lifecycle/position/velocity/pose/tile/geometry fields for96 world updates
in both X seats. Total hold/release debit is0100 in each original/co-op pair.
This includes the initial ordinary shot; a greater-than-one-unit assumption
was invalid and rejected before co-op in the earlier charged-chain-matched run.
The corrected prerequisite requires its distinct charged family and native
debit, rather than supplying a charge/shot or guessing the ammo cost.

P1 first differs at12:42 native pixels are absent, with matching descriptors,
group47/pose8F. Its hook detail is missing in the inspected original/private
charged-chain-family.w12.r0.png pair, away from clipping edges. P1 differs in36
pictures; P2 in37 including the existing84-pixel VIS-014 charge-particle loss
at0. Defer this charged-art repair with the existing VIS-011/native-special
work. Actual latched creator motion/hurt/withdrawal WPN-022 and the remaining
WPN-021 damage/cancellation criteria are not accepted by this picture check.
No full fresh-process/reset/plugin or new rollback pass is inferred from the
expected final assertion failure. Stop unchanged Chain art reruns.

WPN-024 remains U. The same frozen binary in charged-burner-native-result.json1
reaches genuine C8/class17 and paired total debit0400 in both X seats. Models
match73/96 native updates. First difference28 is one trail X coordinate,
original7 versus co-op8, at the accepted E102 world-bound policy. Ten/eleven
pictures differ; P2 first0 is already VIS-014. These differing positions do
not isolate an additional intrinsic-art defect. Reuse accepted E102 creator
movement/cancellation and retain the separate full-fidelity requirement.

VIS-016 remains U after two rejected event approaches; no priority defect is
attributed. Source leads are class3E via00:FD90 ->01:CA9A, actual stage7
record29:F083 (7424,5040), and class59 via00:FE17 ->15:F000, stage11 record
29:FD28 (3200,3200). Native08:957D initializes priority from06:AF78; stage11
starts20. Class59's15:F029..F02B writes30 to the projected body immediately
before08:DCDD applies its script locks. That is a scene-specific body context,
not proof that every active or visible player should share a global change.
Role/visibility eligibility must be established before a propagation decision.

The existing secret-room fixture genuinely enrolls both players, but its
location/camera assist never activates the pending class59 record. In the
second attempt entryFC0A stays0 after360 actual OAM observations, actors end
2346,3071 /2358,3071, camera2098,2975, both priorities20. The first attempt also
used an opcode hook inside a compiled initializer, which cannot observe that
instruction. Neither supplies the tested priority change. Stop these
teleport/hook substitutions, remove the unused probe (81597d5), and retain
84de7ab/a02452f exact history and raw stage-priority{,-oam} logs. There is no
new scene inventory or priority propagation implementation from this attempt.
Tests return exactly to a6f6e01 after removal; no rerun of closed checks is
needed for deleting this unqualified setup. Production src/, CMake, pins,
X2RS19/X2CC10 remain9929f22. QA stays Windows-only, muted/focus-preserving.
Audited e114-cleanup.json removes both inactive rejected priority executables,
64,835,368 bytes; current charged-art QA, source and needed raw/image evidence
remain. Original ROMs, owner saves/settings are preserved.
Current284=198PASS+30I+56U=86open;64OUT. Continue U before deferred repairs.


## E115: native capture setups reject the original prerequisite

DMG-015/016 remain U. The ordinary stage5/checkpoint3 loader reaches the
actual class34 parent at32HP, with both players enrolled. Native04:B5F4 calls
08:DBAC, then pins the projected player; this is distinct from the generic
08:DC64 scene hold and body6E script lock. The capture helper uses forced
action96/16. No grab bit, capture action, release or result was supplied.

Two detached original controls each run3600 frame calls without acquiring a
grab. The first places the disposable victim at the moving parentX/Y+14 and
observes ordinary hurt. Source04:B26D calls04:B5B9, whose Cx4 distance check
requires less than8; the second uses the parent center but still never reaches
the grab prerequisite. Neither reaches a co-op ownership decision. These are
rejected setups, not capture defects, gameplay passes or evidence that capture
is absent from X2. Do not repeat these class34 placement/clock variants.

Exact QA sources da461a5/29345cd; capture-build-result.json0 and
capture-radius-build-result.json0; capture-result.json1 and
capture-radius-result.json1 terminate at the original acquisition prerequisite.
Frozen hashes were ac72902f66dfcbe9aa6d63c23979b70c7f46e724de7e6e4fbd86c5bfab7ab4b6
and08c9dfdbb56624d1cebd925bb2b287dca090381248b6a336e553540ff570a32c.
The unused probe is removed in82b0a99; exact source history and job identities
remain. Audited e115-cleanup.json removes the two inactive rejected executables.
No production change or new capture/content inventory is made.


## E116: charged Mine functional qualification completes

WPN-027 moves U->I, with no new PASS or independent defect. Its remaining
full-fidelity blocker is the already-demonstrated VIS-014 P2 pre-emission
charge-particle loss. The remaining charged-Mine mechanics now qualify on
Windows, both X seats. Reuse E113 matched post-emission art, debit0400 and
actual active-effect R refusal; do not rerun those pictures or build a new
weapon inventory. Preserve the complete criterion until that charge effect
is repaired. The I count names acceptance items, not distinct root causes.

Reuse E101's owner models/contact positioning and E113's real charge helper
with the existing stage1/checkpoint4 live class3B boss. Its original32HP
avoids damage clipping. No enemy HP, charge clock, projectile descriptor,
hit response, hurt result or retirement flag is supplied. Inventory/armor,
player placement and protection are prerequisites; actual held Fire reaches
C8 after201 world updates and native class16 follows release. The contact
lane aligns only genuinely emitted geometry once at16. Each original/co-op
pair starts from the same native world/RNG prerequisite.

Six paired lanes (free flight, actual contact, actual hurt; both rosters)
each compare512 actual world updates. All nine projectile slots'24 fields,
reserve, enemy HP/lifecycle and native owner counters35/7D match. Free-flight
Mines have303 live samples, then retire naturally with128 late empty samples.
Contact-positioned Mines stay live throughout512 in both original/co-op;
08:E5E6 retires on visibility loss, so demanding that every contact Mine
automatically retire inside512 was an invalid prerequisite. Original and
co-op contact HP32->26 in X-first and32->30 in the distinct Zero-first
prepared world. These are paired total HP responses, not one universal
single-hit damage value. Both bosses remain alive.

Real native hurt reduces X HP16->12 with30 recoil samples in X-first and
16->8 with76 in Zero-first; each co-op lane matches its original. The Mine
keeps its original303-live-sample future. Retirement clears both native
owner counters, and actual R then switches14->0 in original/co-op controls.
Separately,90 actual Select updates while the contact Mine is still live
withdraw its creator, clear its pool, leave the counterpart alive and select
the surviving owner. Both reserves and lives2 remain unchanged. Counterpart
pools stay empty throughout. Twelve active/late and two withdrawal actual
rollback checks pass. No generic menu or complete boss-pattern claim follows.

Final test source2fd82e4; frozen build-coop-title/mmx_charged_mine_2fd82e4.exe
SHA2567bda9f7f6cda60e15ca0511e41071c462fb9264beb03d41f9e6dd26436269acc.
charged-mine-projected-build-result.json0; charged-mine-projected-result.json0,
two MMX STATE CHECKS PASSED markers and the common fresh-process/reset/plugin
tail. Exact runnable job and raw log use the same charged-mine-projected
prefix. Earlier9da0619/e796c65 functional controls also pass. The c122313
strict-counter run found one stale P2 body read at world371: the test had
kept a private-body pointer across a native projection/suspension. Refresh
the body after every frame and rollback ownership boundary; all full counter
comparisons now pass without weakening the assertion or changing production.
The unused low-HP contact dispatch is removed; only the bounded live-boss
probe remains. Stop unchanged charged-Mine mechanics/art reruns.

Audited e115/e116 cleanup removes six inactive superseded/rejected QA
executables,194,499,446 bytes. Retain the final binary, exact source/job
identities and needed passing/diagnostic logs; existing wrappers clean their
disposable runtime profiles. Original ROMs, owner saves/settings and delivery
folders remain untouched. Production src/, CMake/pins and X2RS19/X2CC10 remain
9929f22. Current284=198PASS+31I+55U=86open;64OUT. Continue independent U checks
before the deferred repair phase.


## E117: original Chain latch prerequisites reject the wall setup

WPN-022 remains U. Native normal class0C dispatches to01:9816 and its phase6
pull01:9990 writes the player directly; charged class15/01:A6A4 uses01:A7FD.
The native terrain latch must actually occur before creator ownership, force
or release can qualify. Existing flight/picture evidence does not supply it.

Two assists reuse the earlier stage1 wall area. In222161e the original X at
176 has only3 live normal-chain updates, no phase6 latch/pull and unchanged
X176. Early retirement does not establish its cause or a co-op failure. The
9d0aa04 X144 correction fails the original solid-floor prerequisite before
Fire. Neither reaches a charged/co-op latch case. Stop these placement/clock
variants; source identification is not a gameplay result. Remove the unused
probe49be080 and reuse a positively qualified setup for the next decision.

chain-native-build-result.json0 /chain-native-result.json1, QA SHA256
dfb6f501903a3f290e76d3b9b0d049e15d845eb47e9ea3f85a6298767b8bb0e4;
chain-clear-build-result.json0 /chain-clear-result.json1, QA
962ffae23864c275a06b1d077c25094dfdaf8de00d57f2163641930a034c0d73.
Exact source/job identities and raw logs remain. Audited e117-cleanup.json
removes both inactive rejected executables,64,861,828bytes. No production
change or broader Chain/terrain inventory follows.

## E118: generic and late player-landing adapters qualify

OBJ-005 passes. Reuse E95's actual airborne landing/carry on the generic
08:CC7F/CD2E path. E33/E36 establish real class45 support/enrollment but had
not explicitly witnessed either seat jumping and naturally landing through
its distinct late helper. Reuse their already-qualified authored stage8/
checkpoint3 live class3C arena and actual class45 floor0D58 for that decision.
No new room, content sweep or support harness is introduced.

Two original X controls and four co-op seat/roster cases start from actual
height-map support04, press native Jump for20 world updates, then descend
and land under original physics. No in-flight placement, standing/support
result, velocity, height map or actor result is supplied. Disposable player
protection only keeps the independent boss from interrupting this support
check. No damage, victory, kill or complete boss-pattern claim follows.

Every jump has54px rise,18 rising samples and actual landing after38 native
world updates. The floor phase progresses on all38 samples, lives stay2/2
and original/co-op finish with support04. Observe native05:87C8 after its
Y write and before STA support04; every case has one actual post-airborne
landing response and0 bad Y results. That point precedes87CB's adapter owner/
return swap. Original controls use E100's existing interpreter-routing switch
with co-op detached, so the interior observer runs without replacing physics.
Both co-op seats use the existing late projection adapter. Four actual
landing/shared-floor eight-frame rollback checks match.

| Roster / control | Seat | Native Y start/min/landing | World updates |
| --- | ---: | --- | ---: |
| X-first original X | 0 |1477/1423/1465|38|
| X-first co-op X | 0 |1477/1423/1465|38|
| X-first co-op Zero | 1 |1475/1421/1464|38|
| Zero-first original X | 1 |1475/1421/1464|38|
| Zero-first co-op Zero | 0 |1477/1423/1464|38|
| Zero-first co-op X | 1 |1475/1421/1464|38|

Windows sourcef84efe3, frozen build-coop-title/mmx_height_f84efe3.exe SHA256
14c89867f14d50b7e36c59d6a19e7ca2fa8528d07e505b3d7b55e1ea3034d721.
height-native-build-result.json0 and height-native-result.json0, two common
completion markers/full fresh-process/reset/plugin tail; exact job/raw log
use the same height-native prefix. Source worlds restore before the common
gates. No duplicate Linux pass. Stop unchanged generic/late landing reruns.

This qualifies the general player-landing adapter and the distinct late
height-map adapter. Claw-top OBJ-003, collapsing/drop OBJ-004, custom elevators
OBJ-006, standable boss bodies OBJ-008 and friendly-projectile support WPN-033
retain their separate contracts. No broad mechanism or full-game coverage
claim replaces those checks. Production src/, CMake/pins and X2RS19/X2CC10
remain9929f22. Current284=199PASS+31I+54U=85open;64OUT. Continue independent U
before the deferred repair phase.


## E119: real fallen roles retain native capsule eligibility

SCN-016's unavailable-role subset qualifies on Windows, both rosters. Reuse
the existing stage8 arm-room capsule and E22's actual gap at1392/616, with
the survivor on native floor1439/687. Only position, positive starting HP
and private reserve prerequisites are prepared. No HP0, fallen status, grant,
script result or retry flag is supplied. Each real native pit fatality reaches
Y800/HP0 after45 frame calls (including the fatal call), with the survivor
owning the world and lives2 unchanged. No new location/content sweep.

With X fallen, Zero makes actual capsule contact while X holds Select for320
updates. The original pod stays waiting2, grant00 and movie flag0; X cannot
rejoin, take the role or charge a life. Observations include30 active native
death-body flag samples and290 hidden-body samples; this is state/eligibility
evidence, not a new death-art/audio claim. Zero then walks1449->1442 through
real input, and X's private reserves remain unchanged.

With Zero fallen, living X acquires the original arm grant02, follows291
native recorded-command entries/hash2646c86bcbe5e9e3, completes814 movie
updates and returns to1439/687/action0. Every one of3000 actual dialogue/
movie/release frame observations preserves Zero FALLEN/HP0, living X ownership
and team lives. Zero's private reserves remain unchanged at completion. No
fallen actor is healed by the fixture. Prior death alone does not establish
fatal onset during an already-active script; E120 evaluates that separately.

Source3258abc, frozen build-coop-title/mmx_capsule_roles_3258abc.exe SHA256
6cb0a4179b338e0f7a5757a97703b5719aff667e157123ff1b5f915d121d1346.
capsule-role-build-result.json0; capsule-role-{x,zero}-result.json0, each with
two completion markers/full fresh-process/reset/plugin tails. Exact jobs/raw
logs use the same role prefixes. Fourteen actual fatal/refusal/movie/release
rollback checks pass across both role jobs. Production remains unchanged.

## E120: active capsule fatality incorrectly retries the whole party

SCN-016 moves U->I, no PASS credit or production fix. Start the actual arm
capsule's native dialogue under X ownership, before its grant. Serialized
current X2RS19 scene flags are21/22 (capsule kind32 plus the owning seat),
X is in native action1E, and a real pre-hazard dialogue rollback passes. Place
only X at1392 and the current native camera fatal boundaryYmax+256=796;
preserve its action, locks, positive HP and all script/result flags. This is
an explicit hazard-position assist during a real script, not a normal-route
or natural-fall claim. The existing native camera damage path kills X in
one update. It does not require supplying a death or damage result.

Both rosters produce XHP0 while Zero retainsHP5. Both context statuses stay
ALIVE and original mode enters4/6 with the dead X still owning the world.
Native1F24/1F36/1F63 are00 at that point; capsule ownership remains the
separate active scene. Give the existing3000-frame capsule completion budget
and normal Fire confirmations, then test late survivor movement. The game
instead performs a whole-party retry, spends a life2->1 and heals/restarts
both actors; Zero goes5->16, failing personal-HP retention. The combined
HP/reserve gate is false; separate ammunition loss is not established. The
capsule grant remains00, so no wrong-grant defect is attributed. Eventual
post-retry movement is not correct survivor recovery.

Source corroboration: pit_boundary is registered before the native00:990E
health gate, but returns on life.scene before calling late settle_deaths.
Controller/terrain settlement already preceded this camera damage. The
measured HP0 owner therefore reaches canonical death/retry without the
required living-party handoff. Repair must settle the fatal role, preserve
healthy Zero/private resources/lives and release or cancel native capsule
ownership safely. No repair is attempted before the agreed I phase.

Final source6b3de77, frozen
build-coop-title/mmx_capsule_interrupt_6b3de77.exe SHA256
d9024ff8b6cf8b928f6ec976fad5c30d30028dd88a1e728be665a1de7e4a1e6d.
capsule-fatal-witness-build-result.json0; capsule-fatal-witness-result.json1
only at the intended final recovery assertion, after both rosters. Four
actual pre-fatal/bad-outcome rollback checks pass. Only one base completion
marker is present; this expected failing job does not establish the common
fresh-process/reset/plugin tail. E119's independent passing role jobs retain
that evidence. The earlier9a4a1a3/capsule-interrupt-result.json1 reproduces
the same retry/life loss without the explicit healthy-survivor/resource print.

Audited e120-cleanup.json removes that inactive superseded executable,
32,432,017bytes. Retain both final role/fatal binaries, exact source/jobs and
needed raw logs for the repair phase; existing wrappers clean disposable
profiles. Stop unchanged capsule role/fatal reruns until repair. Original
ROMs, owner saves/settings, source src/, CMake/pins and X2RS19/X2CC10 remain
unchanged9929f22. Current284=199PASS+32I+53U=85open;64OUT. Continue the
remaining independent U checks before the deferred repair phase.


## E121: Giga native timing/audio resolved; P2 X radial streaks deferred

WPN-032 moves U->I. Active284=199PASS+33I+52U=85open;64 historical OUT
remain scope removals, not passes. The additional I is one acceptance
criterion; no independent root cause is established. Production remains9929f22,
X2RS19/X2CC10. No repair, release or duplicate Linux gate this batch.

The bounded focus audit stopped the unnamed-miniboss lookup and selected the
existing qualified Giga cast, addressing E35's repeated-radius observation and
pre-effect09 without another encounter/fixture search. SCN-007 remains U.

Final test source78301c9, Windows frozen QA
`build-coop-title/mmx_giga_burst_78301c9.exe`, SHA256
`125bcfb685ce5a8b5f403a82a2947ff29915e8ac9c40e80b973c41b546c87271`.
`giga-burst-build-result.json` and `giga-burst-result.json` exit0; the latter
has both completion markers and the common fresh-process/reset/plugin tail.
These successful machine assertions cover timing/audio/outcome/replay, not a
full visual acceptance. Actual retained PPU pictures fail that separate gate.
Original X2/X3 ROM identities and runtime/dependency pins are unchanged.

`MMX2_GIGA_PAIRED=1` reuses `MMX2_GIGA_WORLD_PROBE=1` and the existing trace
prefix/wrapper. Actual shoulder input selects Giga, then one post-selection,
pre-Fire snapshot is shared by each original/co-op pair. Detaching the original
control projects that caster's native X2 body; the original X3 Zero pose
qualification remains E34, rather than treating detached X art as a Zero oracle.
A separate snapshot retains the projected control across its neutral replay.
Both casters in both roster orders execute a real Fire cast without supplying
phase, radius, effect, damage, death or return results. Reserve, armor, position
and protection are setup prerequisites, reusing the established living target.

All four pairs match every recorded sample over230 actual native world updates
(236-237 hardware frames,228 active-action samples). Compared fields are native
58 action/phase,4E radius,8B intensity,87:20 pending request, shared1F4F effect,
1F2B freeze/1F4E scratch and native target HP/lifecycle. Native target outcome
also agrees. The old repeated-radius/presented-frame observation does not
establish a new Giga controller defect when aligned to the same native source
and clock. A hardware-frame cadence difference remains explicit and does not
close the already deferred REL-012 native slowdown criterion.
Four actual rollback checks now start during visible phase04, replaying the
same eight-frame canonical future and restoring their source checkpoint.

Both pairs of sound histories retain the actual CPU write, application and
SPC read of56/57 exactly once each. All non09 command sequences agree, and
every nonzero command has matching write/apply/read counts. The complete actual
PCM intervals are retained and nonzero; exact counts/peaks are in
`e121-audio-summary.json`. PCM bit identity between one and two living bodies
is not claimed. Crucially, a matched four-frame neutral control produces09
once original/twice co-op, with no56/57 and no action58; the cast retains exactly
those respective09 counts. Thus09 is independently present without Giga,
rather than silently ignored or attributed to a new Giga sound defect.

Full rendered presentation does fail. In Zero-first/P2-X, the independently
executed original shows alternating blue radial streaks at native updates
37/39/41 (phase04 burst0/2/4). The actual co-op PPU composition omits those
streaks on all three frames. The circle, caster301/864 position, visibility
and recorded effect state remain equal. The adjacent native updates38/40/42
and both complete cast histories are retained, ruling out an isolated
first-transition capture. `giga-burst-p2-x-review.png` displays the six pairs;
raw `giga-burst-r1-p1-stock{0,1}-burst{0..5}.ppm` are authoritative. The
co-op HUD, second body and shared-camera framing are expected differences;
whole-scene pixel identity is not the acceptance claim. No speculative renderer
repair or alias to an existing art root cause is included. Defer WPN-032 with
the accumulated repairs, reuse the accepted timing/audio/replay evidence and
stop unchanged Giga/audio reruns until the rendering path changes.

Intermediate traces eef7072/a20b97d/2f129e1 retain the diagnostic history. The
interior sound hooks were unobserved and supply no source-attribution evidence;
unused hooks are removed. Existing controller-queue observation was insufficient
to attribute both nested passes, so it too was replaced by the bounded matched
neutral control. The unexecuted1e01540 projected-reset issue was caught before
running and corrected55d38f1; it supplies no product defect. That55d38f1
model/audio job passes, but its visual review prompted the final six-frame
capture and visible-sphere replay. Final source adds no gameplay instrumentation
or production changes. Intermediate EXEs/captures are disposable; final evidence,
exact jobs, CSVs and logs stay in the existing ignored QA directory.


## E122: Actual moving-floor withdrawal/return qualified

OBJ-012 passes. Active284=200PASS+33I+51U=84open;64 historical OUT unchanged.
No I criterion is repaired or removed. Production remains9929f22, X2RS19/
X2CC10; no implementation, duplicate Linux gate, package or release claim.

Final test source5ed77a8, frozen Windows QA
`build-coop-title/mmx_height_return_isolated_5ed77a8.exe`, SHA256
`f232f44c44161b88b5a53499e49d02d695336a19a217ca7b9fefbbfcf1de82bd`.
`height-return-isolated-build-result.json` and
`height-return-isolated-result.json` exit0. The latter has both completion
markers, the common fresh-process/reset/plugin tail and eight actual rollback
checks. Exact jobs/logs remain beside them in the existing ignored QA directory.
The original ROM/dependency identities remain unchanged.

This reuses E118's established stage8/checkpoint3/class3C live arena and native
class45 at0D58. Actual held Select withdraws the selected seat in90 hardware
calls; its departure completes in30. A new real Select request finds a genuine
live height-map landing and starts phase4 after one request in all four cases.
No player position, arrival/support, phase, floor map/phase, death or success
result is supplied. Each arrival beam completes in36 hardware calls. Native
05:87C8 subsequently supplies16/15/16/16 actual returned-body Y responses,
zero incorrect lower-byte Y writes, support2C:04 and a still-live advancing
floor. The earlier E33 door-return and E118 Jump/original-floor comparisons
remain accepted and are reused rather than repeated as new acceptance items.

After returning,16 actual native updates of Right input move the selected body
exactly18 pixels in all four cases. A detached original control starts from
that same returned position and advances the same native clock:3915->3933 for
X-first/P1 X and3931->3949 for the other three cases. Co-op matches each
original delta, exits with native action04/02, and has no hurt knockback or
native1F24/1F2B/1F63 lock. Both characters in both physical seats are covered.
The test never writes that movement or clears a controller action to obtain it.
Injured HP5/9 and all18 private reserve bytes per player stay exact; both remain
ALIVE and native team lives stay2/2. Actual arrival-beam and post-return-control
rollback each replay eight identical canonical future frames and restore the
source, twice per case. The complete original arena is restored afterward.

Hostile large actors with native contact damage, excluding class45, and the
native enemy-projectile pool are position-assisted outside the room during
the focused check. Their controllers/timers remain native; the floor actor,
height map, support/camera/roster/lifecycle and result flags stay untouched.
This is an explicit combat/traversal bypass, not another boss-fight or route
qualification. It prevents incidental contact from replacing the moving-floor
return question with a hurt-recovery test. No in-case HP healing or resource
rewrite is used; the injured HP values are initial prerequisites only.

The initial conveyor setup was rejected before any co-op motion result:
fd84dbd, QA50c56fc065f94fc987aaccc89afe739bd3ee615da0d81176a7ab447374ec879c,
conveyor-return build0/result1, no qualifying stage1 floor span. Source then
resolves the applicability: native00:B83A/B840 uses stage*3 and06:8A44 to
initialize collision09C2/09C4. All gameplay-stage0..13 pointers are in
16:E000..16:FFFF (13 aliases stage3). Conservatively scanning that entire
bank remainder, including padding, finds zero class37/38 bytes under the
native low-six-bit mask. Native floor table08:D1AA points those absent classes
to D565/D557, which would add signed half-pixel motion at D573. Exact ROM hash,
pointers, byte range/counts and handler identities are retained in
`e122-conveyor-applicability.json`. This is a bounded original-game source
non-applicability finding, not a fabricated conveyor or per-location audit.
The applicable moving-floor return is independently qualified by the actual
class45 cases above. Generic moving/transient actors do not gain enrollment
eligibility; LIF-002 remains open for its distinct negative hazard contracts.

Two intermediate height runs are not product-failure evidence. faa06d6,
QAac3db372366cf9f8f69e7ca647090ae8fb9ecd94352ebd426e95addae20aeb5d,
height-return build0/result1, reaches an actual P1 return and proper support
but its fixed greater-than-eight-pixel Right travel assumption fails.
840a88c, QA1339d639a7c59cdd0722102d844fa633108d05e7021a3ae0cca1513a96611a15,
height-return-native build0/result1, shows original/co-op3915->3920 and native
hurt0E/02. Its extra Left probe is followed by a failed health/reserve gate;
those combined checks do not separately identify which resource changed.
They do not establish a co-op return defect. Final5ed77a8 isolates incidental
combat and explicitly retains original-matched control, HP, reserves and lives.
The unused absent-conveyor probe is removed. Stop unchanged conveyor-location,
moving-floor return and native late-floor landing reruns; continue other U
criteria before the33-criterion deferred repair phase.

## E123: Actual final-Zero peer rollback qualified

NET-019 passes. Active284=201PASS+33I+50U=83open;64 historical OUT unchanged.
No deferred repair is removed. Production remains9929f22, X2RS19/X2CC10;
only the existing real-peer test is extended. Windows is the qualification OS.

Final test source e52560c, frozen Windows QA
`build-coop-title/mmx_peer_zero_restored_e52560c.exe`, SHA256
`c18189a9cfd48c305b09d07d0bb453b3ebf53dc5743fe346ba51fc97e56b5838`.
`peer-zero-restored-build-result.json` and all four
`peer-zero-restored-{x,zero}-p{1,2}-result.json` exit0. Exact JSON jobs, measured
host telemetry and both native peer logs remain in the existing ignored QA
directory. All eight peers print the completion marker, reach8400 ticks,
confirm beyond scene completion and converge without a digest fork or lost
input correction. Earlier E99 actual two-machine LAN qualification is reused;
these local two-process scene cases do not establish WAN or independent views.

Both peers load the original pre-allocation stage5/variant4 native fixture.
X-first `story-windows-native19-evidence/sty005/saves/save0.sav` SHA256
`4468d154ba8047b9a78758891642706b9847b97307bea7939f5d317e50dd5264`;
Zero-first `sty008/saves/save0.sav` SHA256
`b39a40fd463d7c2f1d1dbafa50276909754ed7bbeae8915f06db3e18761568d1`.
Actual Select joins P2, actual Right enters the original encounter, and6-on/
54-off B advances native dialogue. The earlier all-parts collection prerequisite
selects the rescued branch before connection; no scene, NPC allocation,
ownership, release, transport or completion result is supplied. Existing offline
native rescued/fight/ending evidence remains accepted rather than repeating a
full story matrix over the transport.

The guest pauses actual input sampling110ms at three broad phases and sends
three-frame Select pulses, below withdrawal duration. Those rows go through the
real transport. Each host initiates three actual one-tick rewind episodes;
the guest follows from its next tick. The observer reads state before the
first real replay callback in each episode, after the backend loads its actual
snapshot. A follower advancing beyond its previous high tick earns no rewind
coverage. The host's restored-state masks are1 (owned),6 (released plus partner
arrival),8 (post-return), combined15 in all four cases:

| P1 roster / entrant | Actual host load ticks | Restored scenes | Native return completes | Confirmed host/guest |
| --- | --- | --- | ---: | --- |
| X / P1 | 506,5506,6008 | 41,C1,00 | 5523 | 8392/8399 |
| X / P2 | 506,5436,6004 | 42,C2,00 | 5459 | 8398/8396 |
| Zero / P1 | 506,5501,6003 | 41,C1,00 | 5518 | 8399/8396 |
| Zero / P2 | 506,5436,6004 | 42,C2,00 | 5459 | 8399/8395 |

The owned partner is parked in transport3; released C1/C2 restores its actual
arrival4, and post-return00 restores both transport0. All native entry/release/
arrival/completion transitions are observed, but none occurs inside the final
one-tick replays: transition replay mask0 is reported separately from actual
restored-state coverage15. Exact-edge replay is not claimed or required for
the scene-state rollback contract. Continued native execution completes the
return, retains the correct world anchor, removes NPC68 and releases1F24/
1F2B/1F63. Both actors remain ALIVE/visible inside the original room at Y447,
X3633/3665 for P1 ownership and reversed for P2. HP16/16, all18 private reserve
bytes per player and lives2/2 remain exact. No scene/arrival/resource result is
rewritten during the run.

Earlier setups supply no additional acceptance or product defect. c8e8bfa
used only2400 ticks although the native rescued dialogue needs roughly85
cycles. Its dense forced-row corruption and the8057ee9 full-budget dense run
saturated correction history. 7081e0c real500ms delays completed the X-first/P1
scene with transition replay15 and no lost correction; its P2 host-delay case
completed without the required replay coverage. 29cc334 switched delays to the
guest and completed P2, but three corrections were lost. Its tick-maximum
heuristic also misclassified real resimulation extending beyond the prior high
tick. These are rejected qualification setups, not established co-op defects.
The final observer uses the registered driver callback for replay identity,
records only actual rewound loaded states and explicitly rejects lost rows.
Stop dense forced-misprediction/500ms saturation, exact-edge tick chasing and
unchanged final-Zero scene reruns. Continue the remaining50 U criteria before
the33-criterion repair phase; no package/release readiness is claimed.

## E124: Charged Burner fidelity joins the existing effect repair

WPN-024 moves U->I. Active284=201PASS+34I+49U=83open;64 historical OUT unchanged.
This is a demonstrated failed acceptance criterion for existing VIS-014, not
an additional independent defect, a pass or a reduction in outstanding work.
Production remains9929f22, X2RS19/X2CC10. Windows only.

The existing real-ROM charged-art gate runs without new instrumentation in
e52560c, frozen `mmx_peer_zero_restored_e52560c.exe` SHA256
`c18189a9cfd48c305b09d07d0bb453b3ebf53dc5743fe346ba51fc97e56b5838`.
`charged-burner-right-job.json` sets existing right-facing reference options;
`charged-burner-right-result.json` exits1 at the intended final native pixel
assertion after both rosters. This expected failure supplies no full fresh-
process/reset/plugin completion claim. Raw log and original/private
`charged-burner-right.w16.r1.ppm` plus lossless PNG remain in ignored QA.

Both X seats and detached original controls reach clockC8 through201 actual
held-Fire native updates/hardware calls, emit real class17 and consume0400
reserve (1C00->1800, including the ordinary initial shot). All nine slots and
24 native lifecycle/position/velocity/descriptor/geometry fields match for
96 sampled updates. P1 X has47 visible samples and zero differing pictures.
P2 X has46 visible samples; only frame0 differs, with84 original pixels missing
and no extra/wrong-color pixels. The independent OAM/VRAM and actual private PPU
pair visibly shows the original charge particles and their absence at P2
pre-emission. All95 subsequent pictures match. This isolates the already
documented VIS-014 auxiliary effect from E114's leftward originalX7/co-opX8
world-bound difference. No further intrinsic-art mismatch is observed here.

Reuse E102 charged movement/wall/trail/cancellation ownership. Remaining native
damage and full-fidelity acceptance stays required with the deferred repair;
the new rendering finding does not silently close it. Stop unchanged charged
Burner art reruns and qualify the missing effect with the VIS-014 repair.

## E125: Slicer original terrain prerequisite remains unqualified

WPN-019 remains U; counts stay201PASS/34I/49U=83open. Three bounded original
controls do not reach a positively established terrain-collision witness, so
none advances to the proposed co-op model comparison. No co-op defect or pass
is inferred. The ordinary Fire workload does allocate two native class0B blades,
167 live/127 multiple-blade samples over256 native world updates, with four
velocity reversals. Those observations alone do not prove wall contact.

Initial2b29d70, `mmx_slicer_terrain_2b29d70.exe`, SHA256
`40a41132efcd65a6f3b74c19e5971725869d20c9ec06aef25711cfa42254172a`,
slicer-terrain build0/result1: the observer incorrectly filters class09/0A;
actual family is0B. Corrected405d9de,
`mmx_slicer_native_405d9de.exe`, SHA256
`fd71b18b6eab56301eefde416861b3b5e3c0773b2171a1919493ccbc6b4f0eef`,
slicer-native build0/result1: actual shot queries at08:CB5F remain unobserved.
No inference about a missing native query/response follows from an unobserved
compiled interior. Stop hook variants.

The bounded corrective check c2bd9d2,
`mmx_slicer_boundary_c2bd9d2.exe`, SHA256
`b74be4873e8f851842d4048c6fe0e292ee1cd0bb4564e5fa0dfa9325c4d28eca`,
slicer-boundary build0/result1, instead reads the original loaded collision
map at actual reversals. Y reversals occur at world samples34/35 near174..175,
945 and X reversals38/39 near178..179,944. No class13 solid witness is found
within the bounded16px incoming-side search. That deliberately conservative
search does not prove there is no other collision class or obstacle, or that
the native collision extent equals the search radius. It fails the prerequisite
and earns no wall-contact or co-op acceptance. No projectile, wall, velocity,
allocation or success result is supplied.

Retire the unused probe c349243; final tests/src are identical to8ba0574.
Keep the exact jobs/logs and source identities, remove rejected executables and
stop this default-ground placement and CB5F instrumentation. WPN-019 requires
a positively established original authored solid contact before a new matched
comparison. Existing E113 charged Slicer models and its separate WPN-018 art
repair remain accepted/open respectively; unchanged art is not rerun.

## E126: Native Silk ownership passes; charged rendering remains a repair

WPN-013 U->PASS; WPN-012 U->I. Active284=202PASS+35I+47U=82open;
64 historical OUT unchanged. One completed criterion and one deferred rendering
criterion; I counts contracts rather than independent root causes. Windows
only. Production9929f22/X2RS19/X2CC10/pins remain unchanged.

Mechanics source1a98f6f, frozen `mmx_silk_complete_1a98f6f.exe`, SHA256
`ff69729cee0905c7fcdc5b29d772349fe946672c52e95c6b0b75734f97079386`.
Ignored QA silk-complete build/result both exit0, two common completion markers,
fresh-process canonical replay/reset/plugin tails. All lanes run512 native
world updates, both casters/rosters. Single-owner shot/item/private-resource
histories match exactly; inactive slots are canonical zero. Canonical reserve
amounts exclude native HUD dirty80/shared unlockC0, with unlock40 checked
separately. Native00:D624/00:D67B and context capture/select establish that
interface; no unexplained actor-field difference is masked. Lives stay2 and
a quiet partner retains HP5/all reserves. Existing canonical8-frame replay
loads actual eight-piece state and a later256-update state in every co-op
lane; observer world counts exclude discarded replay.

Ordinary material0 creates8 pieces,170 flight samples and64 late retired
samples. Paired two-caster references preserve the shared native initial-shot
PRNG history. Releasing the other caster at200 versus protected240 retains
the protected owner's raw shots/resources/body through240 (184 active samples),
with both peak8. The native controller blocks attempted Jump; airborne behavior
is not claimed. Distinct health5/energy6 casts stop actual Fire after each
owner's8 pieces appear (142 held updates). Both waves finish naturally, no
pieces/pending1F2B. Health8->16 and weapon reserve0400->1400 match each owner's
own single reference, including all9 meters/fractions for concurrent casts.

Initial valid HP/resources/positions and material1F1B select prerequisites;
both seats use actual shoulder selection. Authored room entrance is bypassed.
No allocation/refill/grant/charge/lifecycle result or success flag is supplied.
Materials0..4 share01:A122 through native aliases12/1F/20/21/22 in06:B990;
5/6 take distinct refill branches. Representative handler coverage suffices,
without a location audit. Damage/art/cancellation stays separate in WPN-012.

Charged art sourcef50e008, frozen `mmx_silk_paired_f50e008.exe`, SHA256
`b57f066b72b7c4fd2defd034bc81eaef6daf733e5af7e6a4c32f2d24e9cd6356`.
silk-paired-art-result exits1 at the intended final picture assertion after
both rosters; no full fresh/reset/plugin tail is inferred for that run.
Original material2/class20 reaches8C/08 at141 native updates, holds Fire64
sampled updates then releases. All9 slots/24 fields match96/96, total debit
0300 (1C00->1900) matches both X seats. Original visible96/peak2379 pixels.
P1 first differs at17:18 missing pixels, no extra/wrong-color pixels;79 pictures
differ. First difference is a narrow edge strip (comparison-grid189..191,
60..74), so intrinsic texture corruption is not established. P2 first loses92
pre-emission pixels consistent with VIS-014; later differences have not been
independently assigned a cause. Native/private PPMs and inspected lossless
PNGs remain in ignored QA. Full damage/cancellation/facing/rendering acceptance
stays with repair. Stop unchanged Silk art/interaction reruns.

Rejected dropped-item, immediate-release, raw HUD-flag, airborne/held-phase,
unpaired initial-shot RNG and ongoing512-update refill comparisons establish
no product defect. Exact source/job/result/log identities remain in ignored QA.
Earlier4f08e31 continuous single-caster5/6 passes are retained as partial evidence;
its16/64 replay checkpoints predate collectors and earn no active-piece credit.
The final completed-wave result supplies actual8-piece replay and disposition.
Continue47 independent U checks before35 deferred repair criteria and release
gates. No source ROM, owner save/setting or delivered package was changed.

## E127: Crystal art and Chaser contact prerequisites are rejected

WPN-006 and OBJ-017/020 stay U. Counts remain202PASS/35I/47U=82open.
Neither setup reaches a matched co-op comparison or establishes a new defect.
Windows only; production9929f22/X2RS19/X2CC10/pins are unchanged.

Existing charged-art source1a98f6f/frozen mmx_silk_complete_1a98f6f.exe,
SHA256 ff69729cee0905c7fcdc5b29d772349fe946672c52e95c6b0b75734f97079386,
crystal-charged-native-result1: original weapon2 allocates class10 but has only
one visible picture in96 (peak84). The generic charged growth/flight picture
prerequisite fails before co-op. This does not establish missing native art
or support reducing the visibility assertion to obtain a pass. Existing E69
non-offensive time-effect behavior and E72 ownership deadlock remain separate.
Stop the generic Crystal flight oracle; qualify its actual effect contract.

Chaser sourceccb6d8b/frozen mmx_chaser_depleted_ccb6d8b.exe, SHA256
bb5f18c5b73443eb1ac114811e2566e689fd58d39953a9284f7231d6e456ee31,
chaser-depleted-build-result0/chaser-depleted-result1. The existing authored
bike boards and reaches native drive mode4 at843/5523 after17 updates; actual
composed bike contributes399 pixels. The reused hostile-contact helper finds
no active damaging NPC in180 approach updates, so it cannot demonstrate
positive-HP depletion or02:A810 countdown. No damage/death result is supplied.
E50 surviving side-contact retirement02:A6A5 does not qualify this distinct
path or fatality. Stop this section's hostile-contact/vehicle-placement
variants and old gap sweeps. Prototype wiring/countdown observer removed in
ecf4a12; accepted Rabbit probes retain their original implementation. Existing
E49 Rabbit destruction/fatality/retry and E50 Chaser surviving crashes remain
valid; Chaser fatal/resource/life behavior remains required. Exact jobs/logs
and source identities are retained in ignored QA.

## E128: Actual Zero personal-menu and dying/fallen fire locks qualify

ZER-028 remains U only for capture and other script locks; no whole criterion
closure or implementation finding. Source5e5be5c, frozen
mmx_zero_native_locks_5e5be5c.exe, SHA256
8201313ef5a722aed2d9b7a8e8b5591686fddaa5678a0ed5372680b4485a2ed6.
zero-native-lock build/result0, two common completion markers and fresh-process
canonical replay/reset/plugin tails pass. No production behavior changes.

Inputs alone prepare ordinary buster and actual201-charge/two-beam saber
readiness. No pre-existing owned shots remain at each saved source. The same
unlocked Fire creates16 ordinary native class00 samples or10 tagged class03
saber/offensive geometry samples in the16-update positive control. These
controls prove real attacks are available before entering the tested locks.
Initial sourceecf4a12/frozen mmx_zero_state_locks_ecf4a12.exe, SHA256
222cd195ff02d5bce48926c3eca782a5ab9cc07bc69b62bb9e59b4fb140497e1,
zero-state-lock build0/result1 wrongly required class03 for ordinary pellets.
That assertion is a rejected test filter, not an inability to fire or a product
defect. Final5e5be5c requires native buster selection/no prior slots and records
the actual new family, without an assumed charged-family alias.

Actual Start reaches each owner's native personal menu/1ED9=2. Both neutral
and24-held/24-released Fire lanes stay in that actual menu for48 updates with
zero shots/slashes:16 lanes across both readiness kinds/owners/rosters. Each
actual menu snapshot replays canonically and closes through real Start/fade.
No menu, attack, charge or inventory outcome is assigned.

Actual damaging-enemy overlap at positive1HP produces fallen Zero in1/2
updates for X-first/Zero-first. Its actual death snapshot then runs neutral
or90-held/90-released Fire:8 lanes across readiness/rosters. Each observes30
dying and150 completed-fallen samples, zero shots/slashes, no resurrection,
survivorALIVE/owner, survivorHP9 and lives2/2. Actual dying8/fallen120 snapshots
replay canonically. Position/initial health/protection prepare contact only;
HP0/status/death/orb/lock results are never supplied. These cases establish
retained survivor eligibility/ownership/resources; new movement trajectories
are not measured and existing lifecycle/control evidence remains separate.

Stop unchanged personal-menu/death lock reruns. Existing active-saber Start
evidence remains separate; these cases do not substitute for capture or other
script states. The stable ZER-028 capture/other-script requirement stays open.

## E129: Stage-clear fire lock rejects every actual native buster family

E128's actual class00 positive control exposes the earlier E105 class03-only
buster observer as incomplete for ordinary pellets. Correct only that test
filter: count every live untagged owned shot. Do not change gameplay or infer
a product defect. Source d36acdf, frozen
mmx_zero_all_buster_locks_d36acdf.exe, SHA256
06fc4c43f40c64d41987807332f4e0f92ccacaf8aa8682cbb349b68d0caaadd0.
zero-all-buster-lock build/result0, two common markers and full fresh-process/
reset/plugin tails pass. Existing E105 native Flame Stag killing-blow setup
remains unchanged: actual kills66/19 updates, native4/8 departure825/794 later,
positive saber geometry6. Zero-first still has combo2/ready1 at the boundary.

Both rosters' neutral and20-held/20-released Fire lanes each remain40 updates
in actual departure with0 untagged shots, slash bypasses and offensive geometry.
Rollback matches and all four lanes reach original4/10/4 password result.
This strengthens the stage-clear subset; capture/other script locks remain U.
Stop unchanged departure reruns and1F36/1E marker variants. Current ledger
stays284=202PASS+35I+47U=82open,64 historical OUT. No new full closure, runtime
repair, source-ROM/save/settings change or release-readiness claim.

## E130: Actual capture exposes a victim escape-input ownership gap

DMG-015 U->I, not PASS. Active284=202PASS+36I+46U=82open;64 historical
OUT unchanged. No runtime repair or independent-root-cause count is claimed.
Windows only; production9929f22/X2RS19/X2CC10/pins remain unchanged. DMG-016
multiple captors is a separate U. Defer capture binding repair and stop
unchanged capture/handler-search variants until that phase.

The native class34/subtype2 child, rather than parent-center overlap, supplies
the positive grab prerequisite. Actual04:B317 allocation records its parent;
B22F initializes a120-update drag, B735 copies the projected victim, B538
carries that body, B547 waits for the destination, and parentB5F4/08:DBAC
sets the actual forced96 capture. Ordinary damage protection prevents hurt
from interfering; the grab predicate checks positiveHP/no hurt-lock and does
not test that protection timer. No child/target/grab/forced-action/escape/
release result is supplied. Existing native door inputs select real owners;
no anchor assignment is used to manufacture the initial victim.

Source4352683, frozen mmx_capture_native_victim_4352683.exe, SHA256
7a154413cc77f30b33538fd41fc813acd549cb9e9be683d2ce3cdf347bb595e5.
capture-native-victim and capture-native-owner0 results both0, with two common
completion markers and fresh/reset/plugin tails each. Default entry actually
selects owner1; existing P1-entry option selects owner0. Original/co-op traces
from the same actual child source match the remaining drag/acquisition:

| Roster | Native owner | Dragged samples | Capture acquisition |
| --- | ---: | ---: | ---: |
| X-first | P2 | 30 | 31 |
| Zero-first | P2 | 24 | 25 |
| X-first | P1 | 46 | 47 |
| Zero-first | P1 | 30 | 31 |

All four fixed-owner controls pin16 updates while the partner approaches to8px,
then actual directional struggle releases at18, clears grab bit0 (81->80)
and restores the victim. HP5/9, lives2 and active/released canonical rollback
pass. These are bounded fixed-owner results; G009 also requires the original
victim to survive a changed world projection, as in the frozen X1 reference.
They do not establish the whole acceptance criterion or multiple captures.

Final sourcef7e728f, frozen mmx_capture_valid_projection_f7e728f.exe, SHA256
287eb370ef73cb00a40562dd159b3f86a860d3a1b64df024688ad67aab48b459.
capture-valid-projection build0/result1 at the intended final capture assertion
AFTER both rosters. No full fresh/reset/plugin tail is inferred from this
expected-failing run. Original/fixed-owner lanes still release18. The third
lane changes world projection1->0 after8 actual pinned updates, at the original
completed-frame wait008100/008103 with controller pass0 (wait0 both cases).
Context projection plus the existing RuntimeStateLoaded collision-profile
hook preserves the complete64-byte native parent and victim action/forced
fields. This is an assisted projection prerequisite, not evidence of an
authored mid-capture scene transfer. Current-state validation/canonical replay
across that valid projection passes; it does not make the wrong future correct.

Both roster cases then retain the actual victim pinned8 and partner free8
through the post-switch neutral interval, but real victim struggle never
releases it in160 updates: pinned160, stolen0, release0, parentgrab81, HP5/9,
lives2. Native04:B668 reads projected0A12/0A13 instead of the stored victim's
input. Repair must retain the actual victim through drag, pin, struggle and
release regardless of world projection; then qualify both directions/rosters,
resources/lives and active/switch/released rollback. Do not weaken G009 to
fixed-owner pinning or treat this as an authored-transfer qualification.

Rejected source6425bc4/QA9e011ff016add2e136886e66cc2738780da069c8393632638c121f99d137d0bc
observed only16 updates of a120-update drag and attempted to retarget an
already selected child. Its original capture prerequisite fails before co-op.
Sourceffb8f51/QAa583c14035cadccb8cc5c846c6b8fe67109f92699a713edb2a1a9dfdda6ee689
omits the selected collision-profile restore; the second roster reaches the
existing geometry guard. Reject that extension as an incomplete test setup,
not independent product evidence. Finalf7e728f fixes the setup and establishes
the failure with valid profiles, unchanged capture fields and post-switch
retention checks. Exact ignored jobs/results/logs and source commits remain.
E115 parent placement/clock attempts remain rejected and are not rerun.
No source ROM, owner save/setting, delivered package or release gate changes.


## E131: Original Wheel terrain stencil is an invalid destruction prerequisite

WPN-016 stays U. Sources ca0d80b/8f442c7 fire a real class0A Wheel
(36 active samples,64 late retired samples, reserve1C00->1B00, lives2),
but neither the original quiet nor firing control changes the sampled
1536..1648/1024..1200 cells. Grounded X is991/foot1008/class3B.
No co-op destruction comparison runs; no product defect follows. The actual
class64/sub1E actors are instead at1384/1400,984, outside that stencil.
Unused stencil wiring was removed in e618e95. Frozen QA identities:
ca0d80b/e695d7e9f4006c1b9b4086b596c06198027e395f3ab68a5c86184d8015955d7e;
8f442c7/375099daf2cc9c60d9b69497b5476134215913cebaa8c54780dc6af63e4000d8.
Each matching wheel-*-floor build result exits0, native result1 before co-op.
Exact jobs/logs remain in ignored build-coop-checks; no terrain result is seeded.

## E132: Zero obeys the actual recorded capsule-script fire lock

ZER-028 remains U for capture and Zero-owned script roles. Source0d0ad09,
frozen mmx_zero_script_refusal_0d0ad09.exe, SHA256
130d182bbfeeaf3baf633faf92c36151632c553d3f30057ca6f40f57ed8949b3.
zero-script-refusal-build and zero-script-{plain,saber} results all0, both
common completion markers and fresh-process/reset/plugin tails. Windows only.

Actual native inputs prepare ordinary buster or201-charge/two-beam saber
readiness, without assigning combat results. Identical unlocked Fire positively
produces16 ordinary or10 tagged/offensive saber samples; the genuine source
is restored before X enters. During actual1F63 recorded input, each roster/mode
runs653 locked displayed-frame samples,336 requesting Fire, with0 untagged,
tagged, offensive or slash samples. Native grant00->04, script terminator,
1551/1183 endpoint and visible partner return1527/1183 HP5/energy7/lives2 pass.
Active recorded-input and release rollback retain canonical state. Script
entry may cancel readiness normally. Reuse menu/death/departure subsets;
stop unchanged capsule Fire-lock reruns after this bounded qualification.

The movie presents654 frame calls versus detached original765. This also
occurs with new Zero Fire input disabled. Matching original controller routing
(source a9bb71e, frozen mmx_capsule_routed_reference_a9bb71e.exe, SHA256
6c0f04b7b810520683dc4071b5c970b6028f661f1ab66d74eac1ee33d0b16706)
confirms identical131 native command entries/hashfe6e323a5b120c3c, grant,
terminator and endpoint, but does not equalize display cadence. Original
reference result1 is its unobserved interior NPC effect/grant callback guard;
actual RAM grant succeeds. No full reference-tail pass or root cause follows.
Keep this unresolved cadence observation with REL-012; no performance win or
full-capsule timing pass is claimed. The focused fire-lock gate uses command,
grant/terminator/endpoint identity; the ordinary full-capsule765 timing gate
remains unchanged. No runtime/pin/source-ROM/save/settings change.

## E133: Source-bound Wheel actors still lack an original contact prerequisite

Native class64 dispatch00:FB8E ->00:FE45 ->02:D218 has2HP, projectile contact
08:D79A and fatal terrain/event consumption08:CBE5/00:B69A. This justified
one actor-bound reassessment, not broader content discovery. Source51149cd,
frozen mmx_wheel_block_contact_51149cd.exe, SHA256
01529aaccff95a305ee4bbd9c4d0d4ec04125fd524690d8e465390b6f6eb7fee,
lands original X at895/foot912/class34 rather than target top976.
Sourcea3815c9, frozen mmx_wheel_block_approach_a3815c9.exe, SHA256
3bf3d31c2d184dba9024a26124d12b1e6bf4a08ac64165c89f3b81cff40dfd21,
starts below that upper ledge, then genuinely lands943/foot960/class34 and
never reaches976 in120 updates. Both builds0, native results1 at the ground
prerequisite before Fire. No block-contact/destruction/co-op verdict follows.
Stop height/placement variants. The unused actor probe is removed in dafab08;
exact source/jobs/logs retain rejection evidence. Focus review redirects the
next evaluation to actual fixed-owner Zero capture Fire, reusing E130's grab.
Counts remain284=202PASS+36I+46U=82open, plus64 historical OUT.


## E134: Actual Zero capture entry and established-pin Fire locks qualify

ZER-028 stays U only for the Zero-owned native-script role. Windows source
3a8bee5, frozen mmx_zero_capture_ready_3a8bee5.exe, SHA256
5816196dca11fb246c614f572e677fbaa57a84516c0b430d20d3d8c43fc4b66b.
zero-capture-ready-build and zero-capture-ready-{plain,saber} results0, two
common markers and fresh-process/reset/plugin tails each. No runtime repair.

Real door inputs select Zero as native world owner in each roster. Existing
class34/sub2 initialization/drag selects the actual victim without writing
capture or attack outcomes. Zero-first's real pre-existing hurt0E finishes
naturally after26 samples before preparation; X-first waits0. Actual input
prepares ordinary buster or201-charge/two-beam saber. Unlocked positive controls
produce16 ordinary or10 tagged/offensive saber samples, then restore the same
ready source. Actual native updates retain each preparation input edge.
The native grab may cancel saber readiness: both actual capture boundaries
have combo0/ready0. No artificial readiness is restored inside a lock.

Save the first actual parentgrab81/bodyforced96 boundary (action08/02), then
compare detached original Fire and co-op neutral/Fire at entry and after8
pinned samples. Observe the parent's grip AND the victim's native forced/action
fields until complete release. Fire is legitimate struggle input: ordinary
original/co-op release2 immediately or10 with the8-sample delay, both rosters.
Prepared-saber X-first instead remains pinned through48 samples/24 held Fire
requests and releases54 during subsequent real directional struggle, matching
its actual original controls; Zero-first releases2/10. Every lane has0 shots,
tagged geometry, offensive samples, slashes and stolen partner captures.
Neutral controls pin48 and release through actual directional struggle.
HP5/9, all personal weapon reserves and lives2 remain; pending/active/released
canonical rollback passes. These fixed-owner Fire tests do not repair or
requalify DMG-015's deferred changed-projection escape-input failure.

Initial dafab08 wrongly required the grip to remain set after requested Fire;
064c8c3 stopped at the second roster's invalid unlocked positive control.
61ae743's actual-world clock does not fix that prerequisite. 2c9ccc5's discarded
in-view control still finds action0E/02 and no Fire: this is native hurt refusal,
not projectile culling or a co-op defect. Final3a8bee5 removes that unnecessary
placement, waits for natural hurt recovery and qualifies both genuine controls.
Exact jobs/results/logs and source IDs remain; rejected/partial frozen binaries
are cleaned with identity receipts. Stop unchanged capture Fire reruns and
continue the actual Zero-owned door-script role using the existing doorway.


## E135: Zero-owned native door exposes a saber fire-lock startup gap

ZER-028 U->I; active284=202PASS+37I+45U=82open,64 historical OUT.
No pass credit or distinct-root-cause count. Source91397ba, frozen
mmx_zero_door_lock_91397ba.exe, SHA256
7e5125e670e033405e189eca52fd39b1427d657b5ec3c1cdbb97d32429c929b3.
zero-door-lock-build0; zero-door-plain0 with two common markers and full
fresh/reset/plugin tails. zero-door-saber1 at the intended final combined
Fire-lock assertion AFTER both rosters; no full tail is inferred from that run.
Windows only, production9929f22/X2RS19/X2CC10/pins unchanged.

Reuse actual stage2/checkpoint2 doorway, only both-living/Zero-entrant role in
each roster. Real inputs prepare ordinary buster or201-charge/two-beam saber;
unlocked controls give16 ordinary or10 tagged/offensive samples, then restore
ready state. Real Right opens the original item07/sub83 door. Each native
1F28 interval supplies251 displayed locked samples,131 held-Fire requests,
including released intervals. Ordinary mode has0 shots/slashes in both rosters.
Saber mode instead produces1 actual tagged object and1 slash sample per roster
while1F28 remains active before and after the native frame. Offensive geometry
is0; no inflicted damage or damaging hitbox bypass is claimed. Both doors
still finish naturally, stream real class23 boss0D18, retain selected owners1/0,
lives2, transported partnerHP5/energy7 and both visible bodies inside the room.
Entry/release canonical rollback passes; reproducibility is not correctness.

Defer repair with the other known gaps. Preserve genuine readiness/cancellation,
ordinary Fire and all accepted lock subsets; fix the native script-entry attack
gate, then requalify the failing role and affected ordinary control. Stop
unchanged Fire-lock/capture/door variants until repair. Remaining45 U checks
still precede37 repair criteria and dependent release gates. No ROM/save/
settings/delivery change or release readiness. Detailed boundary replay is
retained by the observer-only follow-up below.


Observer-only sourcefad3576, frozen mmx_zero_door_boundary_fad3576.exe,
SHA256 b0c63b18588ba70f44b5ba8f799a8f43396ee7e3996dd4e5650afa8b04f864ac,
zero-door-boundary-build0/result1 at the same final guard after both rosters.
First forbidden sample is the first active movie sample, approach frame51/73.
Before Fire: action04, pending native forced98, genuine combo2/ready1,
1F28=01 and1F24=00. After native processing: action18, forced00, slash1,
tagged1, offensive0. Exact forbidden-state canonical replay also passes in
both rosters. X2ZeroCombatBegin accepts action04 and checks1F24 but lacks the
native pending forced/script gate before constructing the saber. This is a
source-bound script-entry startup gap; do not infer damage, timing or rendering
failure from it. Ordinary source91397ba remains qualified unchanged control.

Task cleanup receipts remove9 rejected/partial frozen executables while keeping
raw jobs/results/logs and source identities; final script/capture/door evidence
and normal build outputs remain for the ongoing burndown. Wrapper profiles
self-clean; no owner saves/settings, source ROMs or delivery folders touched.


## E136: Actual Select refuses the authored pit without losing resources

LIF-002 remains U for its other distinct hazards. Windows source7bd73d9,
frozen mmx_join_clearance_7bd73d9.exe, SHA256
524e7e999fa0fecb7eb453a3cf6f944e5fdf3cc247677a0d871a84d0d3186ea4,
join-clearance-build/pit results0, two common markers and full fresh/reset/plugin
tails. Reuse E23's authored arm-room pit; no new traversal/death qualification.
Each seat genuinely withdraws, finishes its departure and releases Select.
From the saved absent state, real Select positively starts a safe native-ground
arrival, with canonical rollback; restore that same state for the negative.

Sole owner is position-assisted at1392,616 above the original gap; native
camera reaches1255/1303,536, foot/head class00 and no candidate in any native
landing offset. Owner position/velocity/protection are held during the64
requests to isolate eligibility, not to qualify falling/standing. Both seats/
rosters stay absent64/64 with no transport, no candidate before/after each
native sample, original survivor/anchor, injured HP5/9, all personal reserves
and lives2. Actual blocked-state rollback passes. No terrain, roster, action,
transport or landing result is assigned; stop unchanged pit admission reruns.

## E137: Actual low-ceiling Select refusal qualifies both seats and rosters

Sourcea83c8e8, frozen mmx_join_passage_a83c8e8.exe, SHA256
5896da7c69be140277708623947b5778e37afaac8b82a564dacbeee58d1dcf15,
join-passage-build/result0, two common markers and full fresh/reset/plugin
tails. Original stage1 body-room point1384,943 has floor960/class34 and
blocking head923/class34. Native camera follows to1256/1287,888 after16
samples, so refusal is not an offscreen proxy. Every real seat/roster Select
request stays absent64/64, no before/after candidate, no new transport, same
injured HP/reserves/lives and actual rollback. Only sole-owner position/velocity/
protection are held; actual native controllers and shared world continue.

The initial7bd73d9 ceiling run rejects its own unnecessary positive-control
guard: the natural P2 owner is already in obstructed geometry at1503,1135
and has no safe return candidate. No gameplay defect follows. Finala83c8e8
reuses E136's unchanged actual both-seat/roster safe Select controls and tests
the intended low roof. It does not make that authored source a safe location.
LIF-002 still requires spikes/other hazards and generic transient/moving-support
negatives. This geometry alone is not proof of dash traversal ZER-011.

## E138: Damage-floor setup stops before a native positive contact

Sourcebf74177, frozen mmx_join_hazard_bf74177.exe, SHA256
2ca23874dd19bf302e597b6862984f11f597f7701204578d2f71fe2b80bda23f,
join-hazard-arrival-build0, join-hazard-{3f,3e} results1 before original contact
or co-op joins. A bounded read of the already loaded arm checkpoint finds no
requested damage-floor tile with its required clear40px approach within
native camera bounds0..1792/512..544. This does not establish absence from X2,
a hazard-contact pass or a co-op defect. Stop that checkpoint's damage-floor
search; unused branch/target finder is removed in a31053e. Exact ignored jobs/
results/logs and source identity retain rejection evidence. The bounded focus
review directs one original-positive dash traversal check at the actual E137
roof, with entrance bypass explicit and no more coordinate searches if it fails.
Counts remain284=202PASS+37I+45U=82open,64 historical OUT. No runtime/pin,
owner-save/settings/source-ROM/delivery change or release readiness.


## E139: Grounded original dash prerequisite is not established in this source

ZER-011 remains U, with no co-op verdict and no actual stopped slide to qualify
ZER-025/026. Sourcea31053e, frozen mmx_low_passage_a31053e.exe, SHA256
5333c91670541fe46bd37fe3a8b6fdb90e1d11e417a63283ea7411fbf48a8b6d,
low-passage-build0/result1 before the single entrance position bypass. The
prepared original P2-body reference responds to24 Left+A samples with ordinary
run04/02, position1470/1135, velocityFE88 and normal boxA153 rather than a dash.

Source593176c, frozen mmx_low_passage_grounded_593176c.exe, SHA256
00553252b8e5a10c7551f0f6d80386fd784e0c91bd987dc723b5f676baae7e6b,
low-passage-grounded-build0/result1 at the same prerequisite. Neutral input
first genuinely settles original1503/1135 to idle00/02, ground04, forced00,
1F24/1F2B/1F63 all00 in1 sample. The subsequent24 Left+A samples still end
run04/02, ground04, FE88, A153. Thus the missing positive is not resolved by
waiting for grounded idle; its cause remains unassigned. Neither run reaches
the entrance bypass, roof traversal or any Zero comparison. This does not
prove the original cannot traverse that roof, a co-op dash defect, or that
configuring/teleporting a body into a dash would be valid evidence.

Stop this input/source candidate without coordinate searches or forced dash
fields. Unused traversal probe removed in703823b; final runtime test and join
helper source exactly match the qualified a83c8e8 source. E136/E137 actual
negative join results remain accepted unchanged. Required future dash evidence
must start from a genuine positive native dash, then actual low-roof movement;
new preparation alone does not qualify it. Three failed/partial binaries are
cleaned across E138/E139, with exact source/jobs/logs retained. Qualified pit/
ceiling binaries and ordinary build output remain for this ongoing task.
No screenshots, videos, owner profile/save changes or delivery outputs.


## E140: Reused positive Right dash rejects this roof traversal candidate

A bounded reassessment reuses E82's already qualified Right+A input rather
than another coordinate/height search. Sourceed53ace, frozen
mmx_low_passage_right_ed53ace.exe, SHA256
c6c874ae41f1423cf9c01e375d5d831d447a98af8728da15beec11bc0999aaf5,
low-passage-right-build0/result1 at the original traversal guard, before Zero.
This time the original genuinely starts a grounded dash after1 sample:
1509/1135, action14/01, ground04, velocity0375, native dash boxB045.

One position/previous-position bypass moves that existing dash to1384/943,
without changing its action, shape, velocity or clocks. All subsequent target
motion is native. It reaches only1385/943: tick0 dash14/01/B045, tick1
20/00/B045, tick2 run04/00/A153, then idle00/02/zero velocity by tick5.
All80 samples remain under the sampled roof, no exit; HP5/lives2 unchanged.
The raw standing count probes imported Zero's taller upper edge, not original
X's shorter shape, so original standing is not itself a defect. No Zero
comparison, ZER-011 pass or co-op failure follows. A short original dash
stop/standing transition is not proof of ZER-025/026 retained-slide behavior.

Stop this roof traversal candidate now that the original positive dash cannot
traverse it in the tested approach; no more input/coordinate variants. Probe
removed in a3caf75, with runtime test/helper source again exactly a83c8e8.
Keep E136/E137 negative admission evidence accepted and other LIF-002/Zero
movement subcontracts open. Clean the fourth rejected/partial frozen binary;
retain raw jobs/logs/results and the two qualified admission binaries. Counts
remain202PASS/37I/45U=82open,64 historical OUT; no release readiness.


## E141: Clear-weather prerequisite rejected before composition qualification

Sourceacbed55, SHA256
9627f17ef69a82f2aecb5e44eed36b0b0adefb5abc734725811306b2033c82a8,
weather-adaptive-build0/result1. The real stage2/checkpoint0 loader reaches
128/943 but1200 stationary displayed calls yield0 overlay samples and0 BG3
scroll changes: main13/sub00/math00, scroll0/0. No native weather, pixel, HUD,
owner-transfer or rollback comparison is reached. This is a rejected setup,
not a rendering defect or CAM-011 pass. Counts remain202PASS/37I/45U=82open.

Stop passive clear-weather waits and historical-save searches. The bounded
focus review selects existing final-Zero native/wide entry checks next, with
fortress paths kept distinct. Remove the unused weather probe and its exact
inactive frozen binary; retain source, job, build/result and raw log. The
runtime test source returns to qualifieda83c8e8/E140; production9929f22 and
framework pins remain unchanged. No owner save/profile or source ROM is
modified. CAM-011 still requires genuine active native weather before testing
co-op owner/view changes.


## E142: Native-width P2 final-Zero entry fails both rosters

CAM-010 moves U->I. Reuse frozen native host sourcee52560c, SHA256
c18189a9cfd48c305b09d07d0bb453b3ebf53dc5743fe346ba51fc97e56b5838;
production remains9929f22. The existing desktop scene replay uses the original
stage5/variant4/checkpoint0 loader, clear pre-door positioning, actual Select
withdrawal/rejoin and normal input. Earlier collected-parts flags prepare the
rescued branch; health refills protect the disposable entrant. No encounter
record, actor, arena limit, script or story result is supplied. Muted Windows
profiles preserve original ROMs, owner saves/settings and desktop focus.

Actual native256 framebuffer checks fail P2 entry in both rosters:
view-zero-native-zero-p2-final-result.json1 and view-zero-native-x-p2-result.json1.
After the qualified24-frame follower approach, P1 is3438/447 and P2 starts
3440/447. P2-only Right reaches3662/447 (past original trigger0E40=3648),
then the224px tether holds it there. At360 requested input frames camera remains3422/280,
canonical control00, no story-Zero68 actor, both ALIVE/HP16 and neither parked.
The raw native screenshots and RAM/object observations agree. This is a
missed co-op P2 native-width entry, not merely a failed parking observer. It
does not establish a permanent softlock: advancing the trailing body is a
separate action. Exact allocation/root cause remains for the repair phase.

Same-binary positive controls all exit0 and enter by240 requested approach frames:
view-zero-native-original-result.json (detached single-player256),
view-zero-native-x-p1-result.json (co-op P1/256), and
view-zero-wide-zero-p2-result.json (co-op P2/448). Actual screenshots confirm
the two framebuffer widths. Each completes original rescue dialogue and
floor opening, then reaches Sigma67 at camera3584/3328. Both co-op controls
park the trailing actor, return both ALIVE/HP16, and match all128KiB RAM,
private ownership and rendered pixels after31 current-build replay frames.
This is scene save/load replay, not a new peer-rollback qualification.

Two earlier wrapper attempts stop before scene evaluation (missing desktop
entry argument, then missing sibling Python import path); they earn no game
verdict. The existing harness now accepts an explicit desktop entry, and failed
entry samples are written before its unchanged assertions. No new framework,
content sweep or runtime patch. Stop unchanged native P2 entry reruns until
repair. Preserve prior qualified wide entry/role contracts; distinct fortress
paths and full supported-width acceptance remain in CAM-010's repair gate.

Counts202PASS/38I/44U=82open; this confirmed gap earns no PASS credit. Retain
raw jobs/logs/results, screenshots and current-build input/scene states. Remove
redundant profile executable/DLL copies after their private hosts exit; the
shared frozen QA binary remains. Continue independent U before deferred fixes
and final controller/owner/package/release gates. No release readiness.


## E143: Actual head-only enemy contact uses each character's geometry

DMG-011 head-only subset passes on Windows, both seats/rosters. Reuse the
original loaded enemy0D18/class11 (hex), box06:C2FE, incoming damage2. Player
position/previous position, velocity, health and protection prerequisites
isolate geometry; no enemy, collision, damage or hurt result is assigned.
Detached native X and imported-shape native Zero use the already-qualified
original X3 collision bounds. The actual08:D865 call observes each tested
body, with every accepted opportunity inside the interval between native
X topY-15 and Zero topY-23.

Sourceeff2d70, frozen mmx_head_band_eff2d70.exe, SHA256
7721cee06ffbe5d4e9613bf384057c848c53e84e94dbf70b62c8beadfeec36cc;
head-contact-band-build/result.json0. Twelve lanes cover native X, native
Zero shape and actual co-op for each seat/roster. X retains HP across8 real
head-band opportunities, while native Zero takes2 damage at its first true
head-only opportunity. Co-op X/Zero exactly match their respective controls.
Separated teammate HP stays unchanged, both remain ALIVE, team lives stay2;
four co-op actual canonical rollback checks and the full fresh-process/reset/
plugin/resume tail pass. Two common completion markers. No energy, authored
spike/crush, full hurt-sequence or broader geometry acceptance is inferred.

The first source0557dd1/QA3fc3cc9f3fd1ca1e76027c4248b7423c8a86e6b31980f49cac16d9c4690d42b7
builds0 but head-contact-result.json1 rejects its longer setup: native X has
12 clear opportunities, then ordinary full-body contact at tick15; native
Zero has the intended head-only hit at tick3. This is not a product defect.
The accepted reassessment stops after8 tested-seat native opportunities and
requires every one to remain inside the extra-head band. It retains the
original native collision outcome and never assigns its result. Stop unchanged
head-only reruns. Remove the first rejected frozen binary; keep raw exact
jobs/logs/results and the qualified eff2d70 binary/helper. No captures/video
or owner ROM/save/profile changes; disposable test profiles are cleaned by
the existing wrapper. Production9929f22 and framework pins remain unchanged.

Counts202PASS/38I/44U=82open. Distinct spike/crush terrain/solid paths keep
DMG-011 U. The bounded focus review selects VIS-018 clipping/hidden-body
behavior next using existing frozen-frame/OAM/X3/body-removal controls, without
new rooms or handler searches. Retain experimental independent-view coverage
explicitly; a unified-view pass alone cannot close that whole criterion.


## E144: Retire inconclusive boss-edge clipping comparison

VIS-018 stays U; no full pass or product defect. The qualified native stage2/
checkpoint2 room supplies actual camera6144/0 and Zero centers6152/6392,175
after original updates. Imported original pose/facing pixels and all guest
RAM remain exact through the reached display controls. Native source renders
three X-first edge cases, with0 changes outside Zero's opaque mask.

Attempts (all build0/native result1):

| Source | Frozen QA SHA256 | Job/result stem | Decision |
| --- | --- | --- | --- |
|740ecb8|47e8315a2313b6e97798952b2fba068e36e4539df83069b51de2b164a5d46d5f|clip-visual|Native Right sets flip bit64; the initial facing guard was reversed. No picture verdict.|
|05e77d0|3bb5b278a429edd083747159d62f5998813824d5ba78d9f35b986ef238792591|clip-facing|The fixed1164 center differences include the approved outward boss-bar anchor; west-gutter prerequisite fails.|
|003d2cf|b4e0fd943704dc5372ce19f5a60276e3576253a20b929bbdbd60366450f7b577|clip-isolated|Excluding actual native boss HUD232..247/y<96 gives center_diff0. Native OBJ capture still does not establish the required standalone west-gutter witness.|
|e68467e|6cb4e41f21c502f836bb07a95308f02e37568780f57f4f5ef2c3fa0ec716b1ca|clip-contrast|Direct native OAM hiding and unused magenta backdrop do not resolve that prerequisite. Stop, without further control/coordinate variants.|

Reached picture counts are native/wide112/134,334/435,283/283; actual gutter
differences22,101,0. Source opaque pixels beyond the native edge are271,101,101.
The last west-facing case cannot supply the proposed unoccluded-gutter proof;
normal retained pictures show authored foreground at that boundary. Do not
turn this unresolved comparison-control behavior into a missing-body defect
or relax the acceptance witness. All three reached cases have outside-mask0;
final two attempts also have center_diff0 after both approved HUD anchors.
Only the initial common completion marker occurs: Zero-first, completed
Select-withdrawal pictures and full fresh/reset/plugin tails are not reached.

Retire the unused clipping probe and restore runtime test/overlap helper
exactly to qualified E143/e5299b9. Clean all four exact inactive frozen clipping
EXEs. Keep source history, raw jobs/build/native results/logs, four native PPM
pictures and two lossless PNG viewing copies under build-coop-checks. No owner
profile/save/source-ROM/delivery changes. Production9929f22 and framework pins
remain unchanged; Windows only. Counts202PASS/38I/44U=82open,64 OUT unchanged.

Read-only X1 reference8e88f96 confirms G039's specific remote-view failure:
unused OAM rows224..255 must not reappear after camera reprojection, while a
genuine sprite crossing255 needs unwrapping before projection. Current unified
clipping pictures do not qualify that independent-view contract. Preserve it
with the deferred camera work; no renderer replacement or new general harness.


## E145: Charged Crystal fidelity already has a demonstrated timing gap

WPN-006 moves U->I. Its charged timing contract is contradicted by E72's
retained actual original/P1 expiry181 versus P2-only/P2-first remaining held
through1200 native world updates in both rosters. Re-read original raw
crystal-orders-roster{0,1}-windows.log and result.json (both expected1):
activated P2 effect stays1F2B/1F4F=1/2, ended0,1199 held samples, failure
mask14. Original/P1 controls end181/179 held samples. Sourceb9ca90a and
QA3dc00f7640e19c74e2490b540bf1099a089e6e9015af97f5ef1ca6053dcc3348
remain the exact retained identities. Production/build definitions/framework
pins have no diff from that evidence. No new native run is necessary.

This criterion shares WPN-007's already-known time-effect owner defect; it
does not add another underlying bug, a pass or a runtime fix. Charged damage,
geometry, art/palette, cancellation and full native fidelity remain required
and unqualified for the final repair pass. Stop unchanged Crystal expiry
reruns rather than creating another oracle for a known counterexample.

The bounded focus review also rejects treating class3E's01:CB70 priority30
write as proof of a global broadcast requirement: it immediately calls native
08:DCDD in a captured-body/script context. No new priority test or applicability
claim follows. Preserve VIS-016's original scope and earlier stop rules.
Current284active=202PASS/39I/43U=82open,64 historical OUT. Continue independent
U before deferred repairs and dependent final controls/package/release gates.


## E146: Actual moving-support rejoin refusal and static-ground admission

LIF-002 moving-support subset passes on Windows for either sole rider in both
rosters. Reuse the qualified original type2C horizontal-platform constructor
and native carry fixture; only the two sole-rider scenarios run. Actual90-frame
Select withdrawal leaves the other seat absent. Native contact flags84/81 and
empty foot tile00 establish real platform support rather than map-floor support;
the visible owner has no global script/join locks or safe static candidate.

Each of four cases refuses32 genuine Select pulses, separated by neutral input,
with0 safe candidates/transport and actual rider/actor carry16/16px. Teleporting
only the owner back to its recorded original static-ground point then permits
the same absent seat's actual Select arrival (phase4, settled0). Both injured
HP5/9, all18 personal energy bytes and team lives2 remain unchanged. Actual
blocked-moving and ground-arrival canonical rollback pass. Native terrain,
contact flags, platform motion and enrollment/transport results are not assigned.
The seeded native descriptor and initial body positions bypass authored placement
and approach; this qualifies the shared support/admission mechanism only.

Test-only sourcec9a80d2, frozen mmx_platform_join_c9a80d2.exe SHA256
ad1ec7ab9a768e938c1a1f140aeee967025a7cf6432be3bea1341e4a1718bcf3.
platform-join-build-result.json and platform-join-result.json both exit0;
platform-join.log retains both common markers and full fresh/reset/plugin/resume
tails. Production9929f22 and framework pins remain unchanged. No new runtime
fix or whole-row pass. LIF-002 retains spikes/other hazards and transient floors;
current202PASS/39I/43U=82open,64 historical OUT. Stop unchanged moving-support
rejoin reruns and continue the distinct independent U checks before repairs.


## E147: Native vertical reversal passes; distinct slab transition stays open

Actual Windows qualification on SERVER exits0 for test-only source7c90c88,
frozen mmx_platform_drop_7c90c88.exe SHA256
2198ae418faf25f83e4d566ea259642262f619ac70424ef24d9a2a52a0e14fbd.
platform-drop-support-build-result.json and platform-drop-support-server-result.json
are0; the server log has two common completion markers and full fresh/reset/
plugin/resume tails. Production9929f22/X2RS19/X2CC10 and pins are unchanged.

Reuse the original type2C descriptor/constructor and shared carry fixture, with
subtype0 selecting its native vertical cycle. Both actors start at its support
height; velocity/fractions are cleared only for initial placement. Actual native
contact, platform velocity, phases, movement, rider flags and results are not
assigned. Read-only08:CCE7 identifies each actual top rider; already-routed
08:CC7F counts the primary support entry against the existing native world counter.
Both rosters traverse modes0/2/4/6: rise,16-update hold, deceleration and natural
downward reversal. Each supplies175 actual two-rider contact samples, one native
support/world update per tick, first downward tick145 and8 downward steps/8px.
Both riders get exactly the platform's1px on each of those same frames; foot
terrain is empty. Injured HP5/9, lives2 and actual first-/active-drop canonical
rollback remain exact. Descriptor/positions bypass authored placement/approach.

OBJ-004 remains U. A bounded independent focus review accepts this supported
vertical-cycle subset but rejects whole-row closure: it does not exercise the
distinct one-frame slab/collapse transition, its native drop/landing flags or
landing-frame input eligibility. Preserve original landing rules without forcing
ground flags or requiring Jump before native input becomes eligible. Stop further
vertical-cycle repetitions and support-counter instrumentation. Counts unchanged:
202PASS/39I/43U=82open;64 historical OUT.

Two preliminary runs stop before downward evaluation on inapplicable observers,
not product failures: f3a985c/QA6977a789391ef5a21fd3de57966287b76edfa7619d9a80223479cab5d63afb71
uses an item-loop counter that never sees this actor; dc72f81/QA87846a4e131c819b6b1a7e1ba9a05a4f44b2bbacc74fcf170450e115081d6bc2
uses a compiled parent entry that is not an opcode-observation boundary. Both
build0/run1 and show mask3/same native upward carry at the initial frame. The
qualified version reuses the existing routed support entry. Raw jobs, build/run
results/logs and source identities remain; rejected frozen executables are
disposable. Prepared SERVER support/runtime/ROM copies are task-only scratch,
cleaned after qualification; owner ROMs/saves/settings/delivery are untouched.


## E148: Solid obstruction is not a valid low-roof slide control

Native Windows standing-gate attempts ba6aa70/
d30baeb4e76e9ba93558c2449d979a19c3049361e6f10a55a19f1d433c163cc7 and
118351c/f283f7a0f901243b208a73e62172f040a54d27c4a53adc3896bd6977621579f0
both build0/run1 before Zero. The corrected second run samples x1378/1384/1390
at fixed body1384,943: X headY928, Zero headY920 and dash headY934 all read
class34, with native floor34 and cleared script locks. A genuine original
Right Dash already runs14/01/B045 after1 update, but its target clearance is
invalid. No original standing positive, Zero comparison or gameplay defect.

The first predicate incorrectly included13; exact native ceiling table08:D044
maps13 to D351/no collision,33..3D to D0DC/solid and3E/3F to solid damage
handlers. Correcting that mismatch leaves this source solid. Read-only original
X1 G081 fixes apply to original Zero's retained slide. X2's native9CEC/BA72
end selects action20, whose9D85 controller sets A153; this remains a source
lead without a valid gameplay counterexample. Native ceiling probes use the
second rectangle, offsets+6 minus+8; future clearance must match native physics.

A bounded independent focus review retains E137's64-request-per-seat/roster
join refusal, resources/lives and rollback where no safe placement exists.
Correct its earlier low-ceiling wording: it does not prove usable under-roof
clearance, traversal or standing-versus-dash behavior. LIF-002 valid low ceilings
and ZER-011/025/026 remain U. Stop this point for every slide/standing-gate
variant. Retire the unused probe in91af01a; runtime tests match qualified
E147/d6ec5dd exactly, and the known qualified7c90c88 QA artifact is restored
without claiming a new build/run. Counts202PASS/39I/43U=82open unchanged.

Raw roof-gate{,-ceiling}-{build,server} logs/results/jobs and source history
remain. Both rejected local/SERVER frozen executables and transferred support
ZIP are removed with exact identity/running/containment guards. About8.9MB of
owned reusable runtime/private copied ROM fixtures remains on SERVER at
G:/Temp/Codex/mmx2-coop-qa-server, with owner.json/support-manifest.json for
ongoing Windows qualification; clean it when no longer needed. No owner ROM,
save, settings or delivery change; production9929f22 and pins remain unchanged.


## E149: Actual native Wheel block destruction qualifies both rosters

WPN-016 U->PASS. Windows SERVER build/run0 for test-only sourcef04dc5b,
frozen mmx_wheel_clear_f04dc5b.exe SHA256
4697c75b736fbe1c5d259e57060d04a977c14efe9c9d8109defee39744ecafdb.
wheel-native-clear-{build,server}-result.json are0; server log has all8 native
lanes,4 first-mutation/active-child rollback checks, two common completion
markers and full fresh/reset/plugin/resume tails. Production9929f22,
X2RS19/X2CC10 and framework pins remain unchanged.

Actual original physics lands X at1384,895 above floor912, with full clear
standing space.60 native warm-up updates stream10 intact class64/sub1E
records at1384/1400,Y920..984. Real47-update Left movement and Right/neutral
input establish1325,895 facing the column. Native Fire creates class0A; its
first landing is40 at1341,903/B754. No target-bottom landing is required.
Native quiet leaves every block/cell intact. Original Fire and co-op X-only
are exact in both roster/X-seat cases: first clear89,6 blocks/cells consumed,
231 active updates,64 late retired samples, reserve1C00->1B00, lives2.

Both simultaneous native casts emit and debit individually; their Wheels
remain active185/190 updates then both have64 late retired samples.5 blocks/
cells are consumed, first clear78, in both rosters. The shared-world paths
need not clear a superset of one caster's route. A bounded independent focus
review rejects that inherited monotonic assertion. Preserve exact solo final-
terrain comparison; qualify the dual result through the actual native response.
Original02:D218 calls08:CBE5 on fatal contact; CC3C selects the block cell and
CBF4..CBF9 increments its descriptor once. Every consumed block has precisely
that +1 and air collision; every intact cell retains its descriptor, with no
unmatched clears or disappearance-only destruction. Both reserves, shared lives
and actual rollback at first clear, pre-landing and post-retirement all pass.

Inventory/initial position/protection bypass approach; actual walking, native
spawn/contact/HP/death/tile mutation/retirement results are not supplied. Body
position holds after Fire isolate the weapon/camera comparison, so this does
not qualify OBJ-004's player drop/landing or LIF-002's remaining geometry. Reuse
this now-positive native destruction source for a separately observed dynamic
floor check; do not repeat unchanged Wheel destruction for receipts.

Preliminary b26a3b3/3406382dde657b0d74b00c79deee7512117bf2e4d8bcbdbc2fa7e5f22547c934
build0/run1 establishes legal standing/10 blocks but Fire from the column
opens0; no co-op comparison.0dcf73b/3509d2a18772ed1a801acea084766371b17dccec514b19948786316d320b1fcd
build0/run1 obtains original/solo success and dual5 cells, then stops on the
invalid superset assertion; no product defect.63a7447 is build0 only; final
f04dc5b also adds the first-clear replay before qualification. Raw source/jobs/
results/logs and accepted frozen QA remain. Both obsolete frozen trials are removed
on each host; current qualified QA and owned SERVER runtime/ROM fixtures remain
for ongoing Windows qualification.
Current284active=203PASS/39I/42U=81open,64 historical OUT; no release readiness.


## E150: P2 lands early after actual native floor removal

Windows SERVER sourcebec847e, frozen mmx_floor_drop_bec847e.exe SHA256
78fdc28371d6500567061afa009e25e671c9a595c3991fe2cc41a33724a0fafe,
build-coop-checks/floor-drop-build-result.json0 and floor-drop-server-result.json1.
The native log reaches both rosters and all18 body decisions, then fails only
the final strict drop/landing equality check. One initial common marker is
present; the second completion/resume tail is not reached and is not claimed.
Production9929f22/X2RS19/X2CC10 and dependency pins are unchanged.

Reuse E149's actual intact class64 records and real original Wheel Fire. One
formation teleport at update60 places original X or both co-op bodies at the
clear upper landing1384,895. Bodies are already grounded, full native standing
geometry is clear, and28 natural support samples precede actual cell removal89.
After preparation only injury/protection prerequisites are maintained: no
position, velocity, action, collision, ground, landing or eligibility result is
assigned. Native destruction changes the exact descriptor0001->0002 once and
clears the corresponding floor cell.

Both roster assignments lose support89 and first move down93. P1 matches all194 compared
post-formation Y/ground updates of each256-update neutral, original-landing-frame Jump
and following-frame Jump trial. P2's downward velocity first differs92; its
first whole-Y difference is94, and its neutral landing is102 versus original/P1
106. The same seat-dependent difference remains when X and Zero exchange seats.
P2 differs38/163/40 samples in the three trials for each roster. Timed input
results also diverge; no generic rule that original landing-frame Jump must be
accepted or ignored is imposed. The original following-frame Jump has its
actual positive velocity control. Exact gravity/caller cause remains unassigned.

Every body retains injured HP5/9, all other reserves and lives2; only the X
caster spends one native Wheel unit. All6 actual-first-removal and5 exercised
actual-landing canonical rollback checks pass. Rollback success does not resolve
the gameplay timing defect. OBJ-004 moves U->I with no new PASS:284 active=
203PASS/40I/41U=81open,64 historical OUT. Retain E147's accepted moving-support
first-downward carry; distinct object-specific slab/collapse carry, flags and
full native input fidelity still require repair qualification. Defer the new
seat-dependent drop/landing defect with other I items and stop unchanged drop
repetitions. Bounded read-only focus review accepts this defect disposition
without inferring a precise gravity cause or the remaining slab/carry pass.
No runtime repair is included in this checkpoint.

The source, frozen diagnostic executable, exact jobs/logs/results and existing
SERVER support folder are retained for the deferred repair. Disposable runner
profiles are automatically removed; owner ROMs, native saves/settings and
delivery folders are untouched.


## E151: Actual native spike contact passes; crush remains distinct

Windows SERVER source784d24d, frozen mmx_spike_damage_784d24d.exe SHA256
b573862640972bac3b7ad7a7b057dcf44a92abc4a3c581bd0a75658f70cc0324.
spike-damage-build-result.json0 and spike-damage-server-result.json0 retain
the exact build/run jobs and raw logs under build-coop-checks. All24 native
body decisions and8 co-op canonical rollbacks pass, with two common completion
markers and full fresh/reset/plugin/resume tails. Production9929f22, X2RS19/
X2CC10 and dependency pins are unchanged.

Reuse the original stage7 checkpoint2/leg-room loader and natural co-op
enrollment. A bounded lookup in that loaded native scene chooses one actual
class3F cell at6744,4704; no hazard descriptor/tile or actor result is supplied.
The original X and independently selected imported Zero geometry each run
against both seats' prepared body source. Position/previous position, initial
velocity/fractions, injured HP and separated-peer protection bypass approach
only. Actions, terrain/collision, damage and death results remain native.

All12 clear-height controls start6744,4675 and retain HP5 with no native fatal
damage. All12 contact trials start6744,4688 and reach HP5->0 at6744,4689 on
the fifth native update (logged zero-based tick4). The existing routed08:C325
terrain-return boundary observes native damage7F beside the actual3F cell
before body projection; no new production routing is added. Original floor
3F dispatch08:D515 supplies7F atD51C. Either co-op victim alone becomes FALLEN
with native death action0C/00, while the separated peer remains ALIVE/HP9.
Both18-byte personal reserves and team lives2 stay unchanged. Actual contact
and no-contact control each retain exact canonical rollback in both seats/
rosters. This is geometry/victim-isolation acceptance, not a broader survivor
movement, crush, join-safety or hazard-location audit.

DMG-011 stays U only for its distinct native crush component; E143 head-only
contact and these spike results are accepted and must not be repeated without
a relevant change. Current284 active=203PASS/40I/41U=81open,64 historical OUT.
No whole-row PASS, new implementation gap or runtime repair is claimed.

Three rejected prerequisites/oracles remain in source/raw evidence:6be4161/
a8227799848f7f50e8bf5d2ab59f37815c6b6c8b6316dc0e073c30a417d8f90c
build0/run1 finds no qualifying head-room approach.0e8313e/
7c0e1c5b4954013e0426c79527b1ae9d54d787fcdefd45af16a01c2dafc47792
build0/run1 finds the actual leg-room cell but stops before original descent.
Bounded focus review supports one fixed-source natural-fall budget correction,
not coordinate searches.5e2e7be/
464aebd24aded3ad0bbed31e7d4b7517fa6cd32c1fa3171aead174c24127ef3a
build0/run1 reaches actual original HP0 but its inner CB5F query counter is
inapplicable to this floor path. The qualified version reuses the already
routed terrain return to read the actual fatal command. These failures do not
establish a co-op defect. Stop further spike/checkpoint/query-counter variants.

The three obsolete frozen executables are removed locally and from the owned
SERVER support folder after exact hash/containment/reparse/running checks.
Keep their small raw jobs/logs/results and the final qualified executable for
reuse. Existing SERVER runtime/private ROM fixtures remain for the active goal;
disposable runner profiles auto-clean. Owner ROMs, native saves/settings and
delivery folders are unchanged.


## E152: Generic underside crush passes; P2 misses the separate lateral fatal check

DMG-011 U->I, with no whole-row PASS or production fix. Active284=203PASS/
41I/40U=81open;64 historical OUT. Reuse E143 head-only/E151 spike evidence.
Production9929f22, X2RS19/X2CC10 and dependency pins remain unchanged.

Windows SERVER source1866817, frozen mmx_crush_underside_1866817.exe SHA256
c20f3a157802ab17ed539631a913b18033dc2345f46220dbcbe2945debbb1f77.
crush-underside-build-result.json0/server-result.json0 retain24 native body
decisions,8 co-op canonical rollbacks, two common completion markers and full
fresh/reset/plugin/resume tails. Native class39's constructor supplies the
actual D164 solid rectangle; the native helper permits crush for this actor.
Class2C was rejected by source before testing:07:DCAA/DCAC writes2C:80 before
each contact, deliberately suppressing the generic fatal branch. No suppression
flag is cleared to manufacture a positive.

Actual48-update Left prepares grounded positions128,943 and64,943. Full body
clearance and non-hazard static ground are checked. The native solid helper
selects a vertical response only for overlap<8; each detached original X/
imported Zero rectangle independently supplies a2px head overlap. Co-op reuses
those original heights (actorY904/X,896/Zero), not its own calibrated result.
Original08:CCFE/CD0B supplies genuine grounded underside fatal damage at body
Y943. Either co-op victim alone falls, while the separated peer staysALIVE/
HP9, both personal reserves and lives2 remain exact. Original controls and
co-op both take5HP; the separated controls remain unhurt. Descriptor and
position/previous-position/protection assists bypass placement/approach only.
No collision, ground, phase, hit or death result is supplied.

The separate class39 caller at2A:C8BF/C8C3..C8D4 checks actual combined lateral
flags only when its native phase is active. It reads absolute0A03/0A04 after
the paired helper has restored the world body. Windows sourcefcc245a, frozen
mmx_crush_pinch_active_fcc245a.exe SHA256
a06285517cadf420b78b58674312fb31e17efd57c3ced93574c8e81dae933b5f,
crush-pinch-active-build-result.json0/server-result.json1 reaches all24 body
decisions, then fails only the final strict both-roster gate. There is one
initial common marker, not the second completion/resume tail. All8 exercised
canonical rollbacks pass; logged team lives remain2. Full lateral resource/
lifecycle/fidelity acceptance remains required with repair.

Two actual original constructors supply the solids. An explicit formation/
camera position bypass crosses the native06:D16E player-X threshold; original
C8EC/CA2A naturally reaches mode2/2 in1 update. The players return and genuinely
regain non-hazard ground and ordinary unlocked gameplay before contact.
Native side geometry derives10px overlap from the original rectangles; both
real side contacts at CCD7 yield the low mask03. No activation, collision or
fatal-result flag is assigned. All separated/non-pinched controls take0 damage;
some receive one-sided native pushing, which is not a pinch. Original X/Zero
and co-opP1 reachHP0 on the first update with2 side contacts/1 pinch; co-opP1
becomes FALLEN.
P2 retainsHP5/ALIVE after8 native pinch updates,16 real side contacts and8
mask03 observations, in both character assignments under P1 world ownership.
The underside fatal path is never taken. The recorded low predicate bits agree
even though native high flags differ after death. This is a lateral fatal-
ownership defect, independent of geometry misses or the accepted underside
response. Defer repair and stop unchanged pinch/underside/placement/fatal-writer
work. Related05:93B5 remains source-only, not another measured defect/pass.

Rejected setup sources/raw jobs/logs/results remain: e193c75 and9492bcf build0/
run1 stop at the obstructed fixed240,943 footprint before any native crush;
658ba5e build0/run1 reaches legitimate ground but its deep overlap correctly
chooses a side push, not underside crush.62b3d10 is build0 only; source shows
that the lateral predicate requires a real active phase. The three obsolete
frozen binaries are removed locally/SERVER with identity/containment/reparse/
running guards. Keep the qualified underside and failing lateral executables,
small raw evidence and the existing owned SERVER runtime/private ROM fixtures
for repair. Disposable profiles auto-clean; owner ROMs/native saves/settings
and delivery folders are unchanged.

## E153: Native small-pool custom lift omits the second rider

Windows SERVER qualification source3dbfe27 uses production9929f22 unchanged,
X2RS19/X2CC10, pinned engine05786e50/UI0546fbcb/net01b83e11/rbengine2a03e736.
TRACE OFF/REVERSE OFF build lift-reference-build-result.json exits0. Frozen
build-coop-title/mmx_lift_3dbfe27.exe SHA256
2ac0d1294aadedc0e6af65a890a194be9d093ebbb540b28545918f302bf9a41d;
lift-reference-server-job.json preserves the SHA guard, dummy output devices,
private ROM/catalog/runtime paths and disposable fresh/resume wrapper.
Actual server child exits1 at the strict final both-roster acceptance gate.
One initial common state marker and eight exercised canonical rollback checks
pass; no full co-op fresh/reset/plugin/resume tails or separate resource pass
is inferred from this failing run.

The native small-item dispatcher constructs item12 at1518 from an ordinary
seeded descriptor160,892. Original init supplies Y980, box06:E6BA, mode2/0,
native graphics cache values00/00 and active proximity checks. This evidence
qualifies collision/boarding/carry behavior, not independent visual fidelity.
A one-time rider approach160/164,871 and non-rider64,943 bypass location and
approach; initial velocity/protection/inventory prepare the test. No boarding,
phase/timer, support/collision, travel, carry, damage or success result is set.
Original X and independently imported-Zero geometry controls both genuinely
board, enter phase2, wait the native delay and start phase4 at update12. Four
initial1px steps produce matching rider movement before the map floor below
can interfere. Each original control is repeated in both roster source scenes.

Co-op quiet mask0 remains native phase0 with no movement. P1-only mask1
matches original: first motion12, four steps, top contacts1 and carry4.
P2-only mask2 remains phase0 through40 actual native updates, zero genuine
top contacts/carry/motion. Both-rider mask3 starts at12 but contacts remain1
and only P1 receives the four carry steps. The failure follows P2 in both
character assignments. Every completed item update is observed at the existing
00:CFB0 route, and actual support at existing08:CCE7; the world updates once.
Eight co-op outcome snapshots replay their canonical future. No owner source
ROM, native save, settings, delivery folder or visible window is changed.

OBJ-006 moves U->I:284 active=203PASS+42I+39U=81open. This is a confirmed
ownership omission, not criterion completion or a completed production fix.
Small-pool item17 remains a distinct unqualified custom-platform subcase.
Stop unchanged lift placement/carry runs; repair the small-item path first.

The preliminary ffd874e build also exits0 (frozen SHA256
9f089b951da6dfdae6ead5e65564a3cdc5ea8f9d9c7be077fc30ad7cbc2cd803).
Its lift-server-result.json exits1 after the genuine original-X positive,
because the next detached reference selected the other character without
updating its reference anchor. Test-only3dbfe27 corrects that ownership
prerequisite and a printf argument; this was not a product failure.
Retain final diagnostic binary, exact jobs/logs/results and existing owned
SERVER runtime for repair. The preliminary binary is disposable once its
exact source/hash/raw evidence are retained and ownership/running guards pass.

## E154: Native bike7C/7D are exact already-qualified graph tails

Native X2 group0 directory2F:A222 contains7B offset013B,7C013E and7D0141.
The exact original11-byte sequence is08 00 68 08 00 6A 08 80 69 FD FF.
Thus7C begins at7B's second native8-tick record, and7D at its final native
record and loop. They introduce no different native pose, palette, duration,
loop handler, sprite geometry or original-X3 presentation path. This identifies
the actual data relationship; absence of immediate7C/7D callers is not the
basis for acceptance, and no unsupported generic X3 graph alias is added.

The current Windows component executable built frombaf2499 checks the verified
original X2 ROM identity, exact root/offsets/full record bytes and deliberate
absence of generic7B/7C/7D aliases. pilot-tail-build-result.json and
pilot-tail-map-result.json both exit0. Component binary SHA256
2539a28a926886337103bd3c19fe81c81c0795ecf5d8ae014eb3e126aa330251.
The original X3 asset payload and importer are unchanged; existing verified
zero-reference.bin is reused without another ROM/cache inventory or extraction.

Actual X2 gameplay acceptance is reused from E30 and E37, whose relevant
native renderer/presenter paths have no behavioral change. E30 executes all
three7B native records68/6A/69 and verifies523 native/Zero rider samples,
original source pixels/facing/helmet alignment,691-update original/co-op
choreography, composed OAM restoration and actual8-update rollback in both
rosters. E30/E15's both-seat native Chaser controls and E37's native pilot
ground/jump/fire art retain both pilot roles and original-Zero presentation.
The renderer selects this helmet crop by native pose/group, not by which
of these three directory pointers started the byte-identical tail. Direct7C/
7D requests are not newly observed; this is an exact same-handler/data
subsequence disposition using already-measured X2 behavior, not source-only
similarity to X1, a new graph guess or a new gameplay matrix.

ZER-016 and ZER-017 move I->PASS. Current284active=205PASS+40I+39U=79open;
64 historical OUT unchanged. Generic mapping stays127/133 because native
vehicle presentation is deliberately separate. Original audio, low passages,
other implementation gaps and human/release acceptance remain open. Production
behavior/pins/formats are unchanged at9929f22/X2RS19/X2CC10; the runtime change
inbaf2499 is explanatory comment only. No ROM/save/settings/delivery changes,
owner-facing game launch or source-derived output is committed. Stop searching
for another full-body graph or guessed alias for these identified tails.
## E155: Reject the initial authored-machine rider prerequisite; begin repair integration

OBJ-008 remains U. Test-only42f8b3f builds0, frozen
mmx_machine_rider_42f8b3f.exe SHA256
14d8166b69acd7d661c497e726d9631cefd7fcfb48eb9a8fe80fe07ec6ebe0f2;
machine-rider-server-result.json exits1 before any original rider control.
The actual stage10/variant1/checkpoint1 loader allocates native class61 parent
0D18, four living subtype2 cannons, and original linked machinery. The parent
is still mode0/4 with DB5B, rather than the required active DB5F ledge path.
No collision/carry or co-op defect follows from loading that encounter.

One bounded source reassessment identifies native03:D240's phase4 predicate:
cameraX must equal0A80 before its own phase6 motion/countdown enter mode2.
Test-only5b3ecc7 uses actual Left/protection and native-world update sampling
from that same loaded source, without assigning camera, phase, timer, actor,
collision, support, carry or success results. Its build exits0, frozen
mmx_machine_entry_5b3ecc7.exe SHA256
5ffbf4a4181f31deee479f27ad88037d0c0783139e4ab1cda7d855bdb3ad8a43;
machine-entry-server-result.json exits1 in the detached original-X control.
After256 actual native updates, camera0A00/0100 and player2582/383 leave the
parent0/4, DB5B. Original-Zero/rider/co-op comparisons never start. Neither
attempt supplies original support or motion positives; no whole/resource/
rollback/fresh-reset-plugin-resume acceptance is inferred. View/camera cause
is unassigned. Stop this approach rather than extending input/placement runs.
The rejected opt-in probe is retired in0e7d27b; exact source, raw jobs/logs/
results and frozen diagnostics remain available for a later genuinely valid
native prerequisite. No count change:205PASS/40I/39U=79open,64OUT unchanged.

The deferred coherent production repair sweep has now begun integration on
feat/x2-coop; integrated source is not yet a qualified candidate or PASS.
Prepared weapon/charge/render roots3d61468..62156f2, Zero door entryd34f18a,
final-Zero entrant9868966, capture ownershipd88933f and native lateral/small-
item/acceleration1bb7da9/a0eb04c/8372b0f are being combined serially. The
independent-view renderer and exact original-X3 audio remain separate active
implementation work. Low-passage slide preparation808d14c is still isolated
pending a valid native prerequisite. Engine rewind/checksum repairs87fabe34/
49065432 are isolated at G:/Temp/Codex/mmx2-coop-render-engine; the shared
pinned engine checkout is unchanged and no framework PR is merged. Combined
runtime/context formats and the candidate engine reference must be finalized
before the next build. Existing failing gates, rather than new inventories,
will decide each affected criterion. Capsule cadence and claw cadence are
separate matched workloads; original claw57/co-op54/original57 is measured
over64 hardware frames, while600/600/600 belongs to the quiet workload.
No10x host slowdown or common capsule/claw root is established.

All captures remain muted with private disposable profiles. Original ROMs,
native saves, owner settings, delivery directories and visible windows are
unchanged. Retain the ongoing known QA runtime/evidence and isolated source
worktrees until repairs and human handoff no longer need them. No release or
human-validation readiness is claimed.

## E156: Qualify native first-contact results and charged Crystal expiry

Windows source172671876ad090704ff84a0e78775f5a9f9bb8fa combines the repair
batch with isolated engine490654327c6b5ba4fd88c4c85c948102cc9f9950; shared
pins remain unchanged. FormatsX2RS22/X2CC11, context2790 bytes, core14123,
complete runtime318473. Build-result child0; frozen
`mmx_repair_batch1_1726718.exe` SHA256
7507e5261ea8df3011f3e47b2ca49c5cf352d27ba9b5b220d4de0af7c3856347.
Source profile83af22af32071008506e123a4a043f088f66d000a6b47decaae3a57e9529cde8;
loaded asset identity5670ff4020763a3e6464d3fda02b5522df2286e1843a3be77a29f472a0b3c160.
The new isolated catalog explicitly supplies online-cameras; adjacent build
packaging is still stale and cannot establish package acceptance.

SERVER's existing muted/disposable baseline finishes child0/two common
markers, including both-roster native mechanics, canonical save/rollback,
fresh-process replay, repeated reset and launcher/plugin gates. The same
frozen binary then finishes four affected jobs child0/two markers each:
`batch1-first-contact-caller-{reflect,boss}-result.json` and
`batch1-crystal-orders-roster{0,1}-windows-result.json`.

WPN-003 passes: original/P1/P2 actual Crystal80 lanes retain four deflections
each, native A00/V1 and matching96-update shot histories, with no bad returns
or forbidden retries in either roster. The affected boss lanes retain real
damage, zero-response immunity and original scan opportunity, also no bad
returns/retries. Reuse E100's native controls; only D7D4 now denotes a miss.

WPN-007 passes: original and either single caster expire181 native updates,
179 held samples, in both rosters. Both actual dual-cast orders activate both
requests and finish183 hardware/182 world updates with179 held samples.
All ten lanes end shared gates0/0; active and expired canonical rollback and
fresh/reset/plugin/resume tails pass. The native frozen-shot updater now runs
for either owned pool. WPN-006 retains broader charged damage/art/cancellation;
the other integrated repairs and independent views earn no pass from these
results. Current207PASS/38I/39U=77open;64OUT unchanged. Keep qualification
serial and use the existing affected gates. No human-ready or release claim.


## E157: Qualify either-seat native pinch and item12 carry; retain failed repairs

Same Windows candidate/source/engine/SHA as E156. Existing
`batch1-{lift-reference-server,crush-pinch-active-server,crush-underside-server}-result.json`
all finish child0/two markers and full fresh/reset/plugin/resume tails.
DMG-011 passes: both class39 paths retain24 original/co-op geometry/contact
decisions each, actual fatal damage only for the colliding victim, peerHP9,
private reserves/lives2 and eight canonical rollbacks per gate. Lateral
mask03 now reaches original fatal7F for either seat/character. Reuse unchanged
E143 head and E151 spike subsets; do not repeat their full matrices.

OBJ-006 remains I: item12 native quiet/original X/imported-Zero and P1/P2/
both-rider cases now agree in both rosters. Contacts1/2/3 start motion at12;
four1px steps carry each real rider and no non-rider. Shared update count,
resources/lives and eight exercised rollbacks/full tails pass. Distinct17
and its authored parent-controlled phases still need real qualification.

Two existing strict gates still finish child1/one base marker, so no full
tail or whole acceptance follows. Floor drop keeps P1 exact194 samples/
landing106, P2 landing102 in both rosters/all three input lanes. The first
whole-Y difference94 has acceleration0040/0020, VYff00/ff60, fraction128/192;
waterline/physics/effect fields match. Native29:D298's regional gravity writer
updates only absolute09F6, selecting the next coherent repair. Capture still
keeps its victim pinned160 with no release after valid world projection;
fixed-owner/native release18 remains positive. Its construction binding and
actual input reads require a bounded observation before further changes.

Held Bubble reserves now equal original0240 for both casters, but the old
dual-vs-isolated mask comparison fails0F. Native shared RNG calls set speed,
retention timer and variant, so unequal simultaneous masks alone do not
establish a remaining product defect. A small per-birth/lifetime native
oracle must decide that outcome; do not add private RNG or force fixed masks.
No Bubble pass is claimed. Current208PASS/37I/39U=76open;64OUT unchanged.


## E158: Qualify repeated-render canonicalization; retain rewind/script residuals

Same Windows source1726718/engine49065432/frozen SHA as E156. Existing
`batch1-{render-stock-control-local,rewind-consecutive-windows,capsule-fatal-witness}-result.json`
all finish child0/two completion markers/full fresh-reset-plugin-resume tails.

VIS-017 passes. Detached original old/native plus both co-op rosters under
old/native256, new/native256 and new342-wide yield seven real gameplay
comparisons:16 actual hardware frames,1..3 extra renderer calls per tick,
exact638861-byte canonical prefixes, identical complete WRAM/sampled CPU and
final pixels. Native old/new co-op picture hashes agree per roster. The
separate residue stress confirms presentation-only motion history stays out
of the inner hashed execution chunk, full local presentation residue restores
exactly, and actual guest-visible OAM port changes still alter the checksum.
Reuse source-backed X2 incremental-capture non-applicability; no raster
replacement or fallback removal. Shared issuebeads-8wg.2.201 retains its
separate integration/owner-merge gate; no shared pin or PR is merged here.

NET-008 remains open for full desktop compositor/physical flow: real native
charged history2 now draws2 thumbnails; native-menu history6 draws6, both
rosters, failuremask00. Actual event-pump oldest selection, cancellation,
confirmation, canonical eight-frame future, trimming and modal clock pass.
Do not count this panel-only result as physical-controller validation.

SCN-016 retains distinct recorded-movie mapping and affected role checks.
Actual arm-capsule dialogue fatality now leaves only X FALLEN, healthy Zero
ALIVE/world owner, HP/private reserves and lives2 retained, original grant
unchanged, mode4/4/locks0, and actual post-recovery Left moves1449->1430 in
both rosters. Pre-fatal/outcome canonical rollback passes. No death/scene/
recovery/award flags are supplied. This resolves E120's demonstrated retry/
heal defect but does not claim the untested phase8/14 mapping path.

Current209PASS/36I/39U=75open;64OUT unchanged. Other source repairs,
independent-camera implementation, package and human/release gates remain.


## E159: Qualify custom rider latches, Chaser return and independent presentation/agreement

Native Windows source151f1ffe3c54178c10e0a2bcba14f3a981a43239, isolated
engine490654327c6b5ba4fd88c4c85c948102cc9f9950, X2RS22/X2CC11. Frozen
`mmx_repair_batch3_151f1ff.exe` SHA256
e66916e7432835e5e280b5204b30bbecb52d403315b4bcedd2f9b28e7fe43089;
source qualification9c5c6703bedaf35908465eaf7fdef0a4ff348b5d03650f1637363db333352222,
loaded assets5670ff4020763a3e6464d3fda02b5522df2286e1843a3be77a29f472a0b3c160.
`batch3-{item17,chaser-return,independent-native,bubble-precharge,zero-audio}-result.json`
each finishes child0/two completion markers/full fresh-reset-plugin-resume tails.

LIF-008 passes. Actual P1 withdrawal90/arrival28 completes beside the native
P2 Chaser in both rosters: real floor823,5519, chassis793,5523, unshifted safe
return819,5520, original owner1/pilot/lives2 retained. All16 native pilot
samples ignore P1 input; P2 Right reaches748 versus braked722. Actual arrival/
control rollback passes. Keep existing Rabbit/script-owner evidence.

OBJ-006 passes using E157 vertical12 plus actual horizontal17. Both original
character geometries and P1/P2/both/neither cases match:17 moves8 steps and
carries each true rider7 after boarding, no non-rider carry;12 retains four
vertical steps after its original delay. Native calls, resources/lives, eight
rollbacks and full tails pass per gate. Later17 mode2 uses the same boxE714,
2C80, native CC7F atE187 and CD2E atE19A; its motion helpers change only the
platform's own state. The adapter selects by item kind/native helper, not
caller/phase. This exact shared ownership path supports representative
latch acceptance; later parent motion itself was not played, and its separate
E19E camera writes/story transitions receive no pass.

NET-022 passes. Genuine original inputs move X467/466px with native pan462/
468. Independent views separate458/471px, stationary peer drift0; six BG1
source samples per roster compare164448/164880 pixels, all nonblack, zero
differences (CHR/palette phase0/0 only). Drawing either seat preserves exact
canonical state;24-update alternate-view/extra-redraw replay preserves the
full canonical future and both pictures. Actual history survives load/re-enable.
BG2/transitions/authored pans/diagonal native admission/visit/pool gates remain.

NET-020 passes. Existing actual local-Windows peer jobs
`batch3-plan-{x,zero}-{agree,refuse}` finish child0; refusals are tick0/finished0
and preserve offline options/resources. `batch3-net-independent-match` finishes
child0, both peers600 frames with agreed boot/profile and no offline autosave.
`batch3-net-camera-refusal` rejects independent/unified before0 on both.
`batch3-net-profile-refusal-v2` finishes0: source151f1ff versus0079a7f
(SHAde4eaf29f0b2148057194ca61647f2897b397c4d7cfe2a5f3c9912fcab3433e6)
loads distinct actual qualificationsd0c45c72/8df8c90d and stops both at
simulations0 without boot/profile agreement. One peer may receive BYE after
the other rejects; v1's requirement for identical reason strings was a test
ordering error. Corrected9c80fc8 requires differing actual loaded identities,
at least one explicit execution-profile refusal and no simulation/agreement
on either peer. These same-host tests do not imply LAN/WAN/gameplay acceptance.

Partial findings earn no further passes. Bubble precharge now verifies native
shared RNG births, timers/retirement and private masks with oracle_bad0, strict
0240 reserves and rollback; full charged orbit/contact stays open. Original
Zero charge/beam/saber delivery passes actual CPU/SPC/PCM phases; overlap
setup incorrectly placed shared inventory bits into private meters and aborted
before charging, corrected in52830b1, with no product-overlap verdict. Spike
join setup fails before real withdrawal, not a hazardous-join verdict. Floor
motion/landing now matches both seats; raw acceleration-only differences need
matched native consumption-phase measurement. Capture trace proves correct
construction tag2 but tag0 during pin: the child-to-parent forced96 handoff
was discarded before the pin bit appeared; eb8ecd4 retains that binding,
pending native qualification. Current213PASS/33I/38U=71open;64OUT unchanged.


## E160: Qualify native Zero door fire locks; reject the claw cadence candidate

ZER-028 passes by completing E135's remaining native door-entry lock. Reuse
E128 menu/death, E129 stage-clear, E132 capsule movie and E134 capture locks.
`art3-zero-door-{plain,saber}-result.json` both finish child0/two completion
markers/full fresh-reset-plugin-resume tails. Actual Windows/native source
151f1ffe3c54178c10e0a2bcba14f3a981a43239, engine49065432 and frozen
`mmx_repair_batch3_151f1ff.exe` SHA256
e66916e7432835e5e280b5204b30bbecb52d403315b4bcedd2f9b28e7fe43089
retain E159's full identities. Both rosters have positive16 ordinary-buster
and10 prepared-saber observations before real Zero-owned native1F28 door walk.
Each lane then observes251 locked updates/131 Fire requests and zero untagged
shots, tagged attacks, offensive geometry or slash states. The actual door
finishes at boss0D18 with living owner/partner status, private resources and
lives2 preserved; active-script and completed-arrival canonical rollback pass.
No attack/lock/script/arrival result is supplied. Current214PASS/32I/38U=70open;
284 active/64 historical OUT unchanged. No related art or audio pass follows.

REL-012 remains I. Matched native claw cadence is57/54/57 for original and
candidate in both rosters: `batch3-claw-baseline` and `batch6-claw-candidate`
finish child1 at the strict cadence gate. The portable C translation0079a7f
does not improve its intended native timing and has no qualified built-runtime
throughput benefit. Remove its production fast path/source guard in6c82bc1;
retain the native fallback and meaningful boundary-contact test coverage.
This rejects that optimization candidate, without claiming the cadence defect
fixed or interpreting different host-pressure wall times as a speedup.

New failed prerequisites earn no product failures or passes. Art7's nine
frozen d243635 jobs stop at the same test-only presentation-width restoration
assertion after original positives, before co-op comparisons. The original
D637 independent-visit candidate never becomes visible and is rejected; stop
unchanged variants. The detached floor observer needs its real opcode route;
audio overlap needs actual input separation; capsule movie already earns the
native grant but its compiled callee does not publish the opcode counter.
e1b6e0c fixes those three specific prerequisites without supplying outcomes.
Capture7953ef8 follows actual child-success/release/allocation events; engine
48edf0fd restores the saved raw input aliases before pending-frame resume.
Both remain prepared and unqualified, with exact mismatch snapshots available
for the Cx4 fraction discrepancy. No shared-engine pin/merge, human-ready build
or release is claimed.


## E161: Capture binding qualifies; floor drop matches; returned suspension exposes tier timing

Actual Windows source4140a8563d98691ba3f4233c44747dabeab95c42,
engine48edf0fd90b0fcf3bcb89e925a0b6cae1f675270, X2RS22/X2CC11 and
X2LL+4/80. Frozen mmx_repair_batch8_4140a85.exe SHA256
3fad57c81f6ab530652e838578bcbfce09caf3065fdc02648ed6181bb9bfe313,
loaded source8e47f6f889dd1de4ae7bb29128dbcaeef254dbe8f58947f0772405514e6553cd,
qualificationba5db6f7; loaded assets5670ff4020763a3e6464d3fda02b5522df2286e1843a3be77a29f472a0b3c160.
All overrides remain isolated; no shared pin or engine PR merged.

batch8-{baseline,capture-binding,floor-drop}-result.json each finishes0/two
completion markers/full fresh-reset-plugin-resume tails. DMG-015 passes:
actual class34/subtype2 child construction hands its owner to the parent
across native successful child retirement. Original/fixed co-op/changed-owner
lanes all pin16/release18 in both rosters, stolen0. Valid assisted projection
at completed008100/8103 retains native fields and selected collision profile;
post-switch victim8/partner-free8 remain correct before actual escape input.
VictimHP5/peerHP9, personal reserves/lives2, active/changed-owner/released
canonical rollback pass. No capture/release/result flags are supplied.
Multiple-captor DMG-016 is not covered.

OBJ-004's E150 floor-removal defect is repaired, without whole-row credit.
All18 original/co-op body decisions match across neutral, original-landing-
frame Jump and following-frame Jump, both rosters: mutation/loss89, down93,
neutral landing106, actual landing-input jump111 and following jump107.
Y/fraction/VY/ground and matched real controller-entry gravity differ0; raw
frame-end acceleration may straddle its native reset/rewrite. Each has28
supported samples, exact HP/reserve/life decisions and actual removal/landing
canonical replay/full tails. Reuse E147's moving-support first-downward carry;
distinct object-specific slab/collapse carry remains unqualified.

NAT-013/NET-009 move U->I. batch8-native-suspend finishes1/one base marker.
The new real returned controller pass1 reaches PC08D71C/S012D, keeps a valid
bound state and pending deadline, rejects an invalid deadline before writes,
and resumes/counts the same hardware frame once. Its exact eight-frame future
still differs at170506/638885 (Cx4.frac). Retained SERVER snapshots
batch8-native-suspend.r0-t0-p1-{expected,actual}.state reveal only timing/
residue differences: sliced final master timestamps/hPos are14 clocks early,
while architectural CPU, WRAM, PPU memory and APU guest state match. The
suspension abandoned generated callers and resumed their code in the byte
interpreter, whose clock attribution differs. Preserve real clocks/Cx4 state;
repair the tier continuation rather than normalizing state or substituting a
slower test profile. Remaining actual controller/contact/draw/solid/item cases
are pending. Engine issuebeads-8wg.2.203 stays in progress.

Other failures earn no pass. Audio reaches actual separated sources128/160 and
exact02/7D cues, then incorrectly requires native X's charge bit to match
imported Zero's; the same predicate blocks real surviving-X audio handoff.
0823f09 corrects per-character ownership, pending SPC/DSP qualification.
Capsule movie earns the real grant00->02 and reaches phase8/14; its detailed
ownership prerequisite fails before hazard placement, so there is no movie-
fatality verdict. Art9 reaches model/pixel comparisons after004e0b9 fixes
nested aspect restoration; initial Buster follow-up model/tile/palette match
but native streak pixels remain absent. Those separate repairs stay open.
Current215PASS/33I/36U=69open;284active/64OUT unchanged. No human-ready or
release claim.


## E162: Charged Mine fidelity qualifies; five art gates complete their tails

Actual Windows/native source004e0b9c93b625197af0fac47d80b0b3667cc169,
engine48edf0fd90b0fcf3bcb89e925a0b6cae1f675270; frozen
mmx_repair_batch9_004e0b9.exe SHA256
9a52deb1c8a628968ba9e76ecf9f2ccaf66bbfaa9f789c5b14cb0f53c3b2d2ca.
Loaded sourcef89f759e29436d1d156daeed198f63634bcc46efac4cbcc72b79da3172b68f8e,
qualification323f8e8e, same E161 asset identity/runtime22/context11/X2LL+4/80.

art9-charged-{mine-matched-right,burner-right,slicer-matched-right,silk-native,
bubble-matched-right}-result.json all finish child0/two completion markers
and full fresh-reset-plugin-resume tails. Nested aspect restoration now
restores the actual prior override and canonical widescreen fields through
ordinary snapshot load; no direct field normalization is used. Each native
cast uses its existing actual input/original world comparison,96 real world
updates, all9-slot/24-field models, exact paired native debit and strict pixels
in both X seats. This resolves the known art subsets without inferring each
weapon's separate damage/cancellation/orbit acceptance.

WPN-027 passes by completing its sole remaining E116 blocker: original and
co-op charged Mine have96/96 equal models,96 visible samples, zero different
pictures and0400 debit (1C00->1800) in both rosters, including the formerly
missing P2 pre-emission effect. Reuse E116's actual512-update free-flight,
contact/hurt/lifecycle/cancellation/withdrawal/resources/rollback qualification;
those unchanged mechanics are not repeated. VIS-014's other effects/lifecycle
and the other weapons' broader contracts remain open.

Buster follow-up/Wheel/Chain remain I. Both Buster facings have96 exact models
per X seat; first group54/pose03 follow-up at41 still loses native pixels,
with referenced actual tile bytes and palette entries identical. Wheel has
private-only100 pixels at20; Chain has native-only42 at12, both96 exact models
per seat. Existing export-only frozen9 Buster rerun retains the exact two
original/private comparison PPMs underart9-buster-followup.w0.r{0,1}.ppm for
that concrete primitive/submission decision; no new scene or masked check.
Current216PASS/32I/36U=68open;284active/64OUT unchanged. No whole-family,
human-ready, shared-pin/merge or release claim.


## E163: Giga radial presentation and capsule recorded-fatal recovery qualify

Windows source801e7a6f6fc31ce6ea271ae75c44e8e8113d42fd,
engine18fc22bbbdfd3e43c4d150849bd716b907331628, frozen
mmx_repair_batch12_801e7a6.exe SHA256
3ace6cc77a56f2bf2280ea816be89930b26a0b0421c0d9cd93a08164857254d9.
Loaded sourcef7b55566ea318cb43659ce84a7e6bafed204cfe2506ed99e27b3d8484331086a,
qualification4129c7f0; same E162 assets/runtime22/context11/X2LL+4/80, RBRS8.
Default batch12-baseline, batch12-giga-radial and batch12-capsule-movie each
finish child0/two completion markers/full fresh-reset-plugin-resume tails.
No shared pin/merge occurred.

WPN-032 passes. Native08:A1C7 allocates four class0/subtype0..3 auxiliaries;
01:832A uses group83, and its real parity branch submits throughD834. That
compiled unified route bypassed auxiliary queue-owner tagging, so D42A later
selected seat0 for P2 rays.36ea1cc restores the ordinary existing co-op route.
Original OAM has100/104/100 radial pieces on37/39/41; old co-op has0/0/0.
Repaired native OAM matches original tiles/attributes/sizes/Y exactly with
uniform cameraX+4. Read-only review of actual repaired P2-X paired pictures
confirms visible blue rays in all four quadrants; aligned RGB140/189/255 outer
samples412/506/300 differ0. All four actual caster/roster pairs retain230
native updates, effect_equal1/commands_equal1, target outcome, active-effect
rollback and full tails. Reuse E34 Zero poses/E121 sound attribution. This is
targeted primitive/render fidelity, not whole-scene byte identity: HUD/partner/
body/framing differ. A70-vs71 signature count on one P2-Zero parity sample is
not missing visible rays; the retained original/co-op pair both has no outer
ray color on that true parity frame. Native cadence remains REL-012, not a win.

SCN-016 passes, completing E158's dialogue-fatal repair and accepted E119/E16/
E39/E111 role/withdrawal/door components. Actual phase8/14 has grant02 already
earned from00, active recorded input and original native06:F1F9 action map.
1F45 is naturally0 here; require the installed original recorded map instead
of an invented nonzero transient animation/weapon lock. In both rosters the
single real pit placement kills only X. Through3000 recovery updates X stays
FALLEN/HP0, Zero staysALIVE/HP5/world owner, wrong0, reserves/lives2 and already
earned02 retained. Native saved mapping restores exactly, pools00/00, mode4/4,
locks0 and actual Left1449->1430. Pre-fatal/outcome rollback/full tails pass;
no death/status/recovery/grant result is supplied.

Retain partial findings without extra passes. Native11 baseline and actual
Bubble hostile-contact gate finish0/two markers. Bubble native shield contact
lowers real boss HP in all eight caster/counterpart lanes; quiet/dual validation
still fails its retirement oracle after otherwise matching actual RNG/geometry.
Native01:9F2F falls through9F70 and allocates its first child before returning;
801e7a6 corrects that count. Native12 quiet roster0 both seats then has960
passes/18 births/18 RNG matches/18 charged retirements/oracle_bad0, but roster1
finds normal-slot retirement bit8.0e71a4a now checks actual post-dispatch
retirement before a later charged parent may reuse the slot in the same loop;
that candidate is unqualified. No fixed random mask or private RNG is used.

Native11/12 controller pass1/2 retains exact canonical future/picture/PCM for
both rollback and ordinary save. The next contact request returns only after
its pass ended: size318473, flag0, StateValid1, all native-pass flags0,
CPU01:BF1E/S012D. This is missing explicit deadline polling inside nested byte
fallback, not a validator failure. Exact source02322b97 adds that polling only
for requested finite suspension; ordinary deadlines/strict validation remain.
The full remaining contact/draw/solid/item gate is still pending. Audio12's
late isolated audibility assumption also fails before release;8c44c49 compares
the full original160-frame driver/voice/PCM sequence instead, unqualified.
Native10 spike join subset passes both seats/rosters with real safe positives;
low usable roof/other hazards/transient floors remain LIF-002. The personal
trap candidate stops at its first original world-boundary prerequisite, before
allocation/contact; no force-gameplay defect or pass is inferred.
Current218PASS/30I/36U=66open;284active/64OUT unchanged. No human-ready package
or release is claimed.


## E164: Native Bubble ownership and representative carry/drop qualify

Windows source69c491ef96c1a4cc6536a43e57b78bf9c579476d,
engine02322b97b6d1d9c97735bce8ce01dfbb95ef87fc, frozen
mmx_repair_batch13_69c491e.exe SHA256
e7cf811141fca09518f56bfaa519939453382e6f3522928a6027bd48ef990a42;
loadedsources41f8d6d79740b840ca7be6f3b247901276412737ea38ffcd4c5675584dd5a84b,
qualification3fb28ce1, same E163 assets/runtime22/context11/X2LL+4/80/RBRS8.
Native13 baseline and bubble-quiet each finish0/two completion markers/full
fresh-reset-plugin-resume tails. Native11 bubble-contact retains its separate
source994d3fc/engine18fc22bb/frozenSHA7e4298d1613c792d0dd863595ec39809cd525eafb5c97d1ef62f8c9bfcc631be
and0/two markers/full tails; the later nested-poll change affects requested
finite suspension only, inactive in Bubble qualification.

WPN-010 passes. Actual creator/counterpart-motion/weapon-change and dual-cast
quiet comparisons run960 native updates per lane, both rosters. Each dual
seat has18 actual charged births/18 real shared-RNG matches/18 retirements,
nonzero native delay/script/geometry updates and oracle_bad0. All private
reserves/masks deplete naturally. Initial hold retains qualified0240 reserve,
source geometry and shared RNG history from E159. The corrected oracle observes
actual post-dispatch normal-bubble retirement, before a later charged parent
legitimately reuses that lower slot in the same native loop. It does not force
allocation/retirement, RNG, trajectories or masks. Native11 contact separately
proves genuine shield hits lower actual boss HP for each caster/counterpart
lane against original X and quiet imported-Zero controls. One collector's
reserve is spent; the quiet counterpart retains0400 and an unused pool. Actual
active-effect rollback/full tails pass. WPN-009 broader cancellation/art scope
is not implicitly closed by this creator/orbit/contact criterion.

OBJ-004 passes by combining E147's direct native two-rider transition/carry
and E161's repaired actual one-frame floor loss/physics/landing input with
exact X2 handler evidence. Native type2C07:DC5A resets shared2C atDCAA,
callsCC7F/D651, performs its own motion atDCB8, thenDCBB->DDF2 tests bit0 and
DDF7 callsCD2E. Transition statesDCD4/DD08/DD19/DD38/DD4B change that actor's
own movement/countdown; no separate player displacement precedes that carry.
This is the actual path E147 measured:175 two-rider samples, first down145,
8 same-frame1px carry steps, one support/world update, HP/reserves/lives and
first/active-drop rollback/full tails. E161 separately matches all18 original/
co-op floor-loss/landing/input decisions, resources/replay/full tails.
E157/E159 retain the different small12/17 owner-mask coverage. The unnamed
extra slab reservation came from verified X1 item08's82:E64E..E666 direct
body2px/ground-flag write before84:AB81 (8371f13), a path not identified in
the actual X2 evidence. Do not add an unlocated X1 slab-placement audit to
this representative X2 contract. All existing acceptance checks are retained;
this is exact handler proof plus measured behavior, not a claim that every
X2 platform placement was audited.

Partial/failing gates retain their limits. Native13 contact now actually
suspends pass1 at08:D754/S012A with a valid bound state, but exact future
fails65572 (Apu.cycles), four CPU cycles/twenty master clocks later than the
uninterrupted path. WRAM/final architecture match. Real JSL01:BF1A returns to
interior AOT blockBF1E; discarded caller continuation is interpreted on resume.
Preserving real native caller continuation is required; no timing/APU masking
or alternate slower profile is accepted. Other native cuts remain pending.
Audio13 reaches both exact cues/receipts/held ownership, then over-requires
native X's centered initial02 pan to equal its body pan. Verified08:BC4E
calls centered008549;55d2e67 corrects that expectation and adds an exact witness,
with the full160-frame native-priority PCM/voice gate still unqualified.

Both cam13 native256 attempts reject before gameplay: ordinary co-op boot
succeeds, but TRACE OFF substitutes no-op debug_server APIs and omits the real
TCP implementation. Timeout is a setup failure, not CAM010 evidence. An
isolated source24a7af9/engine d8ad394e TRACE ON/REVERSE OFF regular-target build
uses a private generated-source copy and current catalog; first compile
revealed its missing generated1113-byte recomp/funcs.h, copied from the same
known generator output before retry. Existing native-state TRACE OFF build,
owner settings/saves and shared dependency pins remain separate. No extra
entry/width matrix or protocol shim was introduced.
Current220PASS/28I/36U=64open;284active/64OUT unchanged. Human/package/controller/
WAN and later release gates remain; no human-ready or release claim.

## E165: Repaired native-width P2 final-Zero admission

The isolated regular Windows TRACE ON/REVERSE OFF candidate is title
24a7af97ec80758498b48c73be9fa17bec033fa5, engine
d8ad394e8954b1feba74f80d179e484451aa61e4, frozen
mmx_cam_trace_24a7af9.exe SHA256
7c10153d613dccc4b6f11e9d755d9a04e9ef39de5894ddd77382672963351cc4.
cam-trace-native-{x,zero}-p2-result.json each records child0; each run's own
result.json records passed=true. The actual native256 picture, real story
class68 allocation and counterpart parking qualify the previously failing
admission subset in both rosters. By240 requested Right frames, camera is
3584/272, control58, both players remain ALIVE/HP16, P1 is genuinely parked
and P2 is the unparked entrant at3642/447. Existing E142 original/P1/native
and448-wide controls are reused; fight/aftermath and the broader distinct
fortress/width contract are not newly claimed by an entry-only run.

The guard repair5f1112b removes the impossible pre-entry cameraY<=272
requirement: the actual native pre-entry camera is280, and original admission
29:BA71..88 sets272 only after its real threshold. Stage/variant, living-body
height, shared-camera ownership and actual entrant threshold remain. Assisted
checkpoint approach and earlier collection eligibility are declared; no actor,
admission, parking, control or camera-result flag is supplied. Physically staged
current catalog manifest is2212 bytes/SHA256
7d0034ef1a45d9634d6554d2993b3213f57a6ca8231bd88938d0dcc243666483.
All unattended audio/video is dummy; no owner-facing window or profile changed.

Continuation repair d8e5c89f was integrated into the active engine as91301ef3;
title enablement f86648d integrated asf1be86d. It retains up to16 pointer-free
actual generated caller/block tuples inside the existing1024-byte interpreter
residue, RBRS9, preserving original variants/after-call labels and return ABI.
No clocks/APU/Cx4 are normalized. Regeneration is required; relinking old C
cannot qualify the repair. Initial generation setup failures exposed the absent
pinned Diz dependency and isolated Python/analyzer paths. The dependency is
now exactlyc16f01134f29e4a61b41a3d8ddf5121b556cbdc7. The reused analyzer's
source stamp matches current Rust sources exactly:
03e1938ea65e6245c180fcbcd738f8b166ccce2840f170effef3caac96782d47;
binary SHA25620f6f955a3622c987e95d3a4d58ef40c211cd5ece2daebf1e716357f02e4f5ec.
Supported regeneration and single-worker Windows build finish0 at source
2e7f5c69f83d95a7d77e05f1c34962a8e07b0cad/engine
91301ef37a0f097f2b280cceb54cf14ab277cb06. Frozen native15
mmx_repair_batch15_2e7f5c6.exe has SHA256
6bbd1e3a8ddce1386483fe29fc4c853fb6666b301ad1201adb8bce6af3285669;
full native qualification is pending. Keep the ordinary full160-frame native
audio replay and matched REL-012 cadence decision next; no more isolated audio
oracles, exhausted placement sweeps or claw C translation variants.

The additional claw-top source lead is rejected before a new fixture/run:
native top core requires|DX|<=10, whereas the old sample was14px off-center;
the retained uppermost segment additionally fails native0E viewport eligibility.
The initialized regular item3 path callsCD2E before horizontal motion, so that
path has zero support delta at that point. This does not prove global absence
or erase OBJ-003; no nonzero native carry positive was demonstrated and no new
height/visibility/phase result is supplied. Camera-transfer production already
contains the X1 origin/previous/current-limit/target-limit adapter; the next
bounded check extends the existing actual native door gate instead of adding
duplicate camera machinery. Current220PASS/28I/36U=64open; no human-ready build,
shared merge, release or criterion-wide camera pass is claimed.

## E166: Actual finite native continuations retain their complete future

NAT-013 and NET-009 pass. Windows native15/source
2e7f5c69f83d95a7d77e05f1c34962a8e07b0cad, engine
91301ef37a0f097f2b280cceb54cf14ab277cb06, frozen
mmx_repair_batch15_2e7f5c6.exe SHA256
6bbd1e3a8ddce1386483fe29fc4c853fb6666b301ad1201adb8bce6af3285669;
loaded simulation sources35d4e8de40238729f0c5df9d7ec216b6f9606ff8f9e3b04e0039f0d22d108994,
assets5670ff4020763a3e6464d3fda02b5522df2286e1843a3be77a29f472a0b3c160,
qualification7cc23d6d, context2790/runtime318473, X2RS22/X2CC11/X2LL+4/80/RBRS9.
batch15-baseline-result.json and batch15-native-suspend-result.json each record
child0; each log has two MMX STATE CHECKS PASSED markers and full fresh/reset/
plugin/resume tails. No new platform or general encounter matrix was added.

All18 real finite cuts qualify: nine per roster. Controller entry08:9430
returns pending08:D71C/S012D in passes1/2; contact08:D752 returns08:D754/S012A
in passes1/2; native owner draw00:D42A returns00:D42C/S0134 in its actual
pass1 for X-first/pass2 for Zero-first; large-solid and small-item08:CC7F each
return08:CC80/S012B in passes1/2. Draw is one real owner submission, not a
fabricated second draw pass. The existing observer requests a finite bound
inside the real handler; actual CPU execution crosses its entry before it
returns fully unwound. Bound contexts and native cursor/stack validate while
the hardware frame remains unpublished/uncounted. No native pass, return,
clock or completion state is supplied.

Each cut restores twice: rollback, then rollback plus ordinary current-build
save/load. It resumes the same pending hardware frame exactly once, keeps its
saved inputs despite different incoming pads, and compares the entire next
eight-frame canonical future, actual composed picture and complete muted PCM
against the uninterrupted original path. Actual pre-cut PCM concatenated with
resumed PCM is identical. Malformed pending deadline and native execution
records reject before mutation and leave the complete live machine unchanged.
E103's five actual terrain/owned-object identities per roster retain their
separate accepted coverage. The first authored enemy supplies real contact;
qualified class39/item12 descriptors, initial approach and protection prepare
the support cases. Their constructors produce the actual native rectangles;
contact, native progression and pending-state results are not seeded.

Engine91301ef3 preserves the real generated caller chain/variant/after-call
labels and local return ABI inside existing pointer-free residue. The former
contact four-CPU-cycle/twenty-master-clock discrepancy is gone without changing
the original frame policy or normalizing CPU/APU/Cx4 fields. Generated sources
remain ignored and the supported new-emitter regeneration is retained in the
native15 build receipt. Shared engine/net pins and merge gates remain separate.

Audio's native15 compound gate is still open: first order0/stop1/release case
matches all160 actual voice frames and85441 stereo samples exactly against the
original SPC/DSP driver at the real timed port writes, then passes final-release
cleanup. The following actual weapon-cycle cancellation case fails its charge
clear assertion before the next compound reference. Preserve this specific
failure; no blanket audio pass, extra isolated oracle or speculative pan fix.
Native16 test-only camera-adoption extension5cceed5929e4ef739e11f209eb090f0776a212a3
builds0 and is frozen atSHA256
4783c991995090c36c73980bcbd5b0c0a6f3bb57b1077808fef127dcbba3c7d4;
its actual independent remote-door qualification is pending.
Current222PASS/26I/36U=62open;284active/64OUT unchanged. No human-ready package,
shared merge, release or completion of the broader goal is claimed.

## E167: Compound charge audio qualifies; cadence and camera prerequisites remain

Native18 source d1e8b1740f6bdef08e30e847a112b3ab74c1913d,
engine91301ef37a0f097f2b280cceb54cf14ab277cb06, frozen
mmx_repair_batch18_d1e8b17.exe SHA256
abd7fca72eb0be8fa1bbfc51f802842a723c2360f5ebac0206279a0670e58871;
same E166 production sources/assets/qualification/formats. Build0 and
batch18-zero-audio-overlap-result.json child0; log has two completion markers
and full fresh/reset/plugin/resume tails. All16 compound cases qualify both
rosters, both charge orders, either stopped owner and release/weapon-cycle
cancellation. Each compares all160 actual eight-voice states and the complete
64+96-frame PCM interval against the original native SPC/DSP driver at its
actual timed port writes. Each retains exact PCM, proper owner/pan/cue receipts,
the held counterpart's charge, no false global03 stop, and final real release.
Simultaneous release stops both without restarting either cue. Native X's
original centered requests remain centered; imported Zero and transferred
held-source requests retain their actual spatial argument.

The former cancellation failure is a rejected native prerequisite, not a
remaining product defect: original08:BEDC refuses shoulder cycling while that
body's35 projectile count is nonzero. Native18 observes the initial shot still
live in the affected case, keeps real Fire held until genuine retirement, and
issues one real R edge at observed ticks0/3/9. Remaining native switch guards
are clear; actual weapon02 and cleared native/imported charge follow by+3.
No counter, weapon, charge, DSP voice or PCM result is supplied. The original
full160-frame comparison is retained. E159 individual charge/beam/saber phases
are reused. ZER-012 remains open for remaining movement/spatial fidelity;
compound audio does not grant its broader whole-row acceptance.

The bounded native15 REL-012 clock diagnostic still fails the strict cadence
gate: both rosters retain original/co-op/original57/54/57 actual CE73 world
entries over64 hardware frames after32 warmup. Actual native entry omissions
shift deterministically. At matching host_frame4440, original/co-op/original
master clocks are1586780056/1586781546/1586780056, each with5 slices. A1490-clock
endpoint difference within one hardware frame does not establish cumulative
frame drift or explain three lost world updates. Verbose diagnostic host wall
times are not performance acceptance. Reuse actual pass boundaries for the
smallest clock attribution; no further C-fast claw translation, clock adjustment
or repeated CE73-only run. The distinct capsule654/765 movie cadence remains
separate. No cadence improvement or full common-tail pass is claimed.

Camera native16's test option did not reach the intended outer encounter
dispatch, so its final seen-mask rejection is setup-only. Test dispatch710394c
fixes that path without a production change. Frozen native17 source710394c,
SHA2562a1797da70d7615d4ff8434034cfe9907ca03bdd5210f4e3459129a3090623e6,
then reaches real DFC8/DFEE admission and current1/anchor1, but its actual entrant
and previous world camera origins are equal. That fails the required distinct-
origin prerequisite before a camera-transfer verdict. Preserve the all-field
adoption assertion; no synthetic camera history or blanket CAM-014 pass.
The existing original arms-capsule target install/restore is the next bounded
native stationary-pan lead, prepared only; an actual same-axis bidirectional
stationary original positive must precede a co-op comparison. Current222PASS/
26I/36U=62open; no human-ready package, shared merge or release is claimed.

## E168: Actual linked weapon primitives render; bounded timing/camera decisions

The missing Buster extensions are real native auxiliary05 actors, allocated
at2A:C4AB..C4DF and positioned from actual7F history by01:8539. Chain auxiliary03/
group47 and Wheel auxiliary07/group46 have the same private-CHR omission.
Production repair5917af7, integrated71cea6c, retains their actual lateD42A
submissions in the existing queued/completed/DMA-visible128-record list and
uses the creator atlas. Native02/04/06/armor/charge/debris resources retain
their existing paths. No extra histories/core-size fields or guessed offsets
were added. Pixel scratch is bounded128 canvases/16MiB BSS; runtime cost and
resource acceptance still require their separate gates.

Native20 source72b3800b565b4dfc816b4b82289dc2b6544f840b, engine91301ef3,
frozen mmx_repair_batch20_72b3800.exe SHA256
d5af50c4efbc513e36bdb218b912dfc4d8bad722686bfb4ac884b2909947e7f2,
finishes the first Buster follow-up facing0 gate0/two markers/full tails:
both X seats have96/96 equal native models and zero different pictures.
This is a causal repair result, not yet whole VIS-011 acceptance.

Follow-up0ec868a/integrated918131e corrects global private submission order:
the actual native list index precedes the creator bit in a shared slot108
order value. The title-only decoder retains reliable creator identity; tests
verify it against captured native descriptors. Source34e970a supplies component
machine counters; the real PPU/legacy/shadow compositor component passes both
overlap directions. Earlier standalone link attempts lacked actual engine
dependencies; the final existing fixture links real PPU/legacy/shadow and passes,
without a replacement compositor or weakened pixel assertion.

Frozen native21 source34e970aa3b7e40aedfdc7e408b5da7e4c65e321f,
SHA2565e99d1371330f51f45e04bdee6eaeecbdb0eef5609367489fb38afecabd7bdd4,
sources8183bd107ed167913ca4bc0545a3f629ab14842b400aaee14d2df5c68702cd57,
qualification6412a793, same assets/runtime/core/context/execution formats,
passes full baseline0/two markers/full tails. Buster follow-up facing64 and
valid facing0 Wheel/Chain each finish0 with both X seats'96 native models
equal and zero different pictures. Pending beam-kind/facing and affected
state/rendering regressions retain their independent gates. An initially
duplicated Buster-facing job set the presence-based FACE option to0, which
still selects64; its actual evidence is facing64, not another direction.
Queued opposite-facing jobs now omit FACE, and a separate actual facing0
follow-up is scheduled. No direction credit is inferred from filenames.

Wheel facing64 rejects before co-op: original clock200 still has normalclass0A
in retirement mode8/2, only6 visible samples, rather than charged13. Native
08:B837..B856 requires its original35/7D locks clear. Test-only readiness021e46e
is prepared to wait for actual retirement inside the existing600-update hold
bound, retaining charged-family/cost/model/pixel checks. No co-op defect or
changed coordinates are inferred from that original prerequisite failure.

Native19 sourcee01438f/frozenSHA256
6e0759a6083c7f06db8553981e5a47d68a5ddbd96aa5729e9795cd779ed87a94
retains actual pass-clock attribution: each co-op64-frame window has about
3.109M secondary elapsed master clocks out of22.877M; controller1.002M,
terrain1.076M, owned0.293M, contact0.023M and item0.715M, with no overlap or
carried intervals. Interrupt time is explicitly inclusive. Original lanes
have zero secondary clocks and repeat57 world entries; co-op remains54.
Instrumented host wall is not speed evidence. Existing bridge/SA1 facilities
do not provide the needed synthetic CpuState timing contract; refunds would
break real hardware/finite deadlines. Isolated engine issuebeads-8wg.2.204
will evaluate separate monotonic executed-work/hardware accounting. That is
an unaccepted runtime candidate; active engine91301ef3 and shared pins remain.
The separate765 body-capsule gate is ready on current code: existing775e80e
retains actual native projectile-upload work and postdates the654 observation.

The body-Y-only door prerequisite still pins both origins5888/0 and current/
target interval5888..5888, with no Left step. It is rejected;9b0296e removes
that unsuccessful ROM-arrival experiment. Stop cp2 body-height/Left variants.
Original arm-capsule observation does supply stationary pans of both signs:
at native update17, body1456/687 stays fixed while camera1289/514->1287/512;
at1110 the same body stays fixed while1280/512->1282/514. Real grant00->02,
movie814 and endpoint1439/687 pass, then old effect/grant call counters remain0
and fail their assertion before the new summary. This is a bounded positive
pan observation, not a full original-gate pass; fix the observer mismatch
before whole camera qualification. Native22/source2b0b38c is built/frozen
SHA25611d751e07892a4656b9064971c05a7e8d107e2f5b9a6e13dff5fb393f4e287c8
with the smallest real movement-audio gate; native qualification is queued.
Current222PASS/26I/36U=62open. No human-ready, shared merge or release claim.


## E169: Charged-beam fidelity closes after affected native regressions

Native21/source34e970aa3b7e40aedfdc7e408b5da7e4c65e321f and engine91301ef3
retain the E168 frozen binary/source/profile identities. Eight distinct Buster
jobs qualify partial charge48, full unarmored, full armed, and actual second
follow-up, each at actual facing0 and64 in both X seats. Every96-frame case
has96 equal native models and zero different composed pictures; original
class01, class03 and class1D/group54 positives precede their comparisons.
The follow-up contains its real parent/linked auxiliary primitives, native
palette/partial upload and inherited tiles. Both actual facing jobs are
identified by their printed facing values, rather than the historical filename.
The duplicate facing64 run earns no additional coverage.

The full native21 baseline and affected native-suspend, render-purity and
independent-native jobs all finish0, each with two MMX STATE CHECKS PASSED
markers and complete fresh/reset/plugin/resume tails. Native suspension retains
all18 full canonical/picture/PCM futures; independent composition compares
164448/164880 nonblack pixels with zero differences and zero stationary drift.
The real PPU overlap component retains both global creator orders. Reuse E91
short-upload/growth and E92 independently checked parent/two-child palette/order.
VIS-011 moves I->PASS. WPN-015/021 retain damage/cancellation requirements even
though their actual facing0 Wheel/Chain picture gates also finish0, each with
96 equal native models and no picture differences in both X seats.

The current strict body-capsule job still fails its cadence criterion: actual
131-command hashfe6e323a5b120c3c, grant00->04 and final1551/1183/action00/02
are correct, but co-op demonstration updates remain654 versus required765.
The later native projectile-upload repair alone does not resolve that gap.
Do not repeat this unchanged baseline. Engine52e61524/title dab4480 introduce
an isolated supplemental-timing candidate with separate monotonic executed-work
and hardware accounting, preserved original interrupt dispatch and serialized
clock validation. Source checks are preparation; supported regeneration, build
and unchanged strict native qualification must precede adoption. Active engine
91301ef3/shared pins remain unchanged.

Native23/source903957f955bbe5a0662208f89ee32f782bcd3cd3 builds0 and is frozen as
mmx_repair_batch23_903957f.exe SHA256
fe43f2a3088010c51805cb6fe56a5d0c4f70dd321dde0ed982054599e60d1d08.
Its test-only Wheel readiness waits for the original normal projectile's real
retirement; the expanded dash comparison uses actual OAM/VRAM/CGRAM flame pixels
and counterpart uploads. Those native jobs and native22 movement audio are
queued, without acceptance credit. Current223PASS/25I/36U=61open;284active/64OUT.
No human-ready package, shared merge or release is claimed.


## E170: Charged Bubble closes; actual dash and sound phases select repairs

Native24/sourcef97ccc1d1f23fdbf50442bbb32dff946209bedeb, engine91301ef3,
mmx_repair_batch24_f97ccc1.exe SHA256
421e6de7c70c1a15ac3d0359d61ed9c54c59dbc8ecadd6ceeee671d19ac18492,
finishes both actual Bubble4 active-R/facing jobs0/two markers/full tails.
Both X seats match all96 native models and composed pictures, with exact paired
reserve debit02e0/0340. Original and co-op both refuse active R4->4; no successful
switch is claimed. E162 non-cancel timing/geometry/art and E164/native11 actual
hostile HP loss1/private isolation/rollback complete the contract. WPN-009 moves
I->PASS. Two earlier mislabeled cancellation jobs selected native weapon2 and
rejected their original visible-charge prerequisite; they supply no Bubble
verdict. Corrected jobs explicitly use native Bubble4.

Native23/source903957f finishes real Wheel64 and Chain64 picture gates0/two
markers/full tails: both X seats retain96/96 native models and no different
pictures. Together with E168/169 actual facing0, their picture scope is complete;
charged hostile damage/cancellation remain independent WPN-015/021 requirements.
The existing charged-Mine original-positive hostile-contact gate is minimally
adapted for one Wheel8 or Chain12 contact lane,512 actual native updates,
matched9-slot/24-field descriptors/HP/mode/reserve/owner counters, counterpart
isolation and active/late rollback. Test240a21f/integratede132ea7 is prepared,
not a measured damage result.

Native24 dash test reaches all real facing prerequisites after9ffeac1/f97ccc1
corrects the test's reversed body69:40 expectation. Original controls retain
nine flame updates/eight visible draw samples. Both P2 cases lose the effect
after one update; P1 Zero retains lifetime but has eight different pictures.
Failuremask0e is a real remaining VIS-010 result. Default ownership hooksF712/
F716 existed but compiledF712 bypassed them;152b4f8/integratedca19d6d routes that
existing outer updater. The separate native group60 low-body-CHR omission is
addressed by89cf3f6/integrated6bc8d9a: capture actual body uploads in the existing
creator atlas, queue actual tagged flame submissions through the existing
completed/OAM-visible private compositor, and retain imported Zero body art.
This follows the frozen X1 native-game flame contract without adding a separate
imported flame asset or changing current state sizes. Qualification is pending.
Native25/ca19d6d builds0, frozenSHA256
445ebd5dc7433e4229bb1207dc8eac86fb1a1146a8beea2ee7cf4e9ad5887a52;
its earlier dash job is superseded by the coherent pending CHR repair gate.

The retained original SPC probe37479343aa3cc4690abbc08e7dda877f82604f150daccd2c7dde0074484d212c
finishes the sole missing07 original-X3/imported-X2 comparison0: zero different
samples over128160frames,16179active samples. Existing08/09/0A comparisons
remain accepted. Native24 movement observation now uses the genuine routed
sound gateway/return stack and actual queue writes; the first roster produces
08/09/0A in original and Zero, with noncentered Zero pan and actual SPC reads.
Its mandatory07 wall assertion was a mistaken phase classification: source
08:9C70/action14 and matching X3 velocity0375 establish0A as dash entry;
X3AF13/AF62 emits07 for pending second-beam/saber readiness on actual09CC phase.
That source-backed correction does not grant a whole ZER-012 pass. Imported
ready07 behavior and both-roster movement qualification remain pending.

Supplemental timing pilot source dab4480/engine52e61524 is built/frozenSHA256
ce233ec9afaf92348f854b9d06a08e4868e15ffb0b468581b8b88c1b36e3f35a.
Its full baseline finishes0/two markers/full tails, productiona4b4eaaea7924be5f3a35636d057261e8e846990e43cca159ddcced0f5069fa2,
qualification95a65a3f, CPU72, X2LL+5/88 and RBRS10. This is an isolated pilot,
not adoption. Independent review selects physical BRK/COP/WAI/STP charging in
both tiers, including bareRTI, fixed in engine48fb6d73. Supported regeneration
and build finish0; final isolated timing2 binarySHA256
55afbbb54fd350cb9b9b74ca4cc10ea7481f4235200ed40fe6761719a6f067aa
still requires strict native cadence/continuation/PCM qualification. Active
engine91301ef3 and shared pins remain unchanged. Retain the supplemental title,
three isolated candidate engine trees, known build outputs/EXEs and exact jobs
for ongoing decisions; cleanup follows qualification, not during healthy work.
Current224PASS/24I/36U=60open;284active/64OUT. No human-ready package or release.


## E171: Original Zero audio closes; native cadence subset preserves continuations

Native26/source6bc22c6b5eb977b490a8b462ef6104a84215f8e3, engine91301ef3,
mmx_repair_batch26_6bc22c6.exe SHA256
6e85fb3b8da2977204da7850ce583b6159679c84f98943a32030b01a8598a298,
qualifies movement, original-ready/two-beam/idle/saber, and full compound audio:
all three jobs0/two markers/full fresh-reset-plugin-resume tails. Both rosters
retain actual08/09/0A caller/queue/SPC delivery, real airborne/dash/ground-contact
controls and noncentered Zero pans. Source6dda1c7/integrated6bc22c6 restores
periodic pending-beam/saber07 on actual09CC phase without new state or clocks.
Native X pending-shot controls precede Zero's real201-frame/two-beam/idle/saber
checks. Actual X3 AB61/AB64 consumes shots/saber before AB67 callsAF13; saber
clears8F/B7 readiness before the07 test. All16 compound cases again retain
160/160 voice states and complete original-driver PCM (85441/85442 stereo
frames), with actual private phase/pan/priority and release/cancel ownership.
Reuse the independently matched original waveforms including E17007.
Baseline, full18-cut continuation, render-purity, independent-native and the
body-CHR-affected Buster follow-up all finish0/two markers/full tails.
ZER-012 moves I->PASS. Current225PASS/23I/36U=59open;284active/64OUT.

Native26 now retains all dash lifetimes:9 updates/8 visible samples in every
creator/facing/roster. The old test sees no guest draws after intentional private
D42A suppression, so it still fails models/pixels (mask0f); no whole VIS-010 pass
is inferred. Test4915ad9/integrated889ceb7 observes the actual DMA-visible native
list at existing7E2073 instead, retaining the independent original OAM oracle
and real PPU compositor. Native27/source889ceb73ca3bd456bb4eb38986a31f557dc7774e
builds0/frozenSHA374d9203186b4f71cb8c2057fba228bd54775f95ac6d1ee6b13d6edc0d282432;
its dash and corrected original/co-op arms-pan/history gates are queued.

Isolated timing2/dab4480/engine48fb6d73/frozenSHA55afbbb54fd350cb9b9b74ca4cc10ea7481f4235200ed40fe6761719a6f067aa
finishes baseline, all18 finite cuts and matched claw0/two markers/full tails.
Both rosters improve native world progress from original/co-op/original57/54/57
to57/57/57 over64 actual hardware frames after32 warm-up frames. Full canonical,
picture and prefix-plus-resumed PCM futures and malformed-clock prewrite
rejection remain exact. Inclusive instrumented host wall is not a throughput
win. Strict body capsule still reproduces654 rather than765, with its correct
131-command hash/grant/endpoint; it is a separate remaining REL-012 defect.
The coherent isolated title622409bf049efb4fcd0ed330d1ce7f5ef5edad0f includes
current dash/audio repairs plus source-backed capsule-X native Cx4/OAM draw
retention, without duplicate private planes or clock/timer normalization.
Supported regeneration/build0; frozen timing3SHA256
60b9996f45ba8d1b183cab8e614d5da4be3a02837c0a020b68d1ccbe38395b0e
awaits its unchanged strict765 decision. Active engine/shared pins remain913;
no human-ready package, shared merge, or release is claimed.


## E172: Dash fidelity and native bidirectional pan/history qualify

Native27/source889ceb73ca3bd456bb4eb38986a31f557dc7774e, engine91301ef3,
frozenSHA374d9203186b4f71cb8c2057fba228bd54775f95ac6d1ee6b13d6edc0d282432,
finishes dash, original arms-pan, then co-op arms-pan0/two markers/full tails.
Dash failuremask00: both creators/facings/rosters retain9 native flame updates,
8 visible samples and exact80-frame models/pixels, including actual counterpart
Run/Fire, native/private admissions, creator tags, complete retirement, private
resources and active/late rollback. The test observes the actual canonical
DMA-visible list after production's D42A suppression; an empty list or missing
real PPU plane still fails. Original OAM/VRAM/CGRAM remains independent. Native26
baseline/full18cuts/render-purity/independent-view/Buster regressions pass;
E82 native class31 dust is unchanged. VIS-010 moves I->PASS.

The original native arms effect now supplies real C690/C673 return-frame and
D859 award witnesses, rather than unobservable compiled-interior counters.
Original and co-op retain actual grant02,291-command hash2646c86bcbe5e9e3,
movie814 and endpoint1439/687. Both co-op rosters have stationary body1456/687,
negativeY at native update17 and positiveY at1110. Both seat-view queries follow
actual native pans; each observed direction retains canonical rollback and all
300 history bytes, with valid bounds/history/resources/lives at natural release.
CAM-015 moves I->PASS. E159 already qualifies restored-history enabling and exact
canonical/picture futures. The unchanged enabling handler never resets history
or branches on pan values; E172 adds real mid-pan/release restore coverage.
Together these qualify CAM-016 without a duplicate fixture. Remote-entry origins,
other widths/paths and NET-030 resources remain separate, as do physical network
peers and WAN. Current228PASS/20I/36U=56open;284active/64OUT.

Native26 Wheel contact reaches real original HP32->31, but its hardware-frame
geometry retries/partial-update sample first differ at world17 root retirement;
that is an unresolved qualification boundary, not yet a source-proven product
regression. The existing strict512-sample gate is being corrected to one native
assist and one completed-update sample. Chain's original contact gets no HP
loss, so that geometry rejects before any co-op verdict. No unchanged reruns.
Timing3 capsule draw retention still yields654, with the same131-command hash,
grant and endpoint. Stop further work-skipping tuning after the two unsuccessful
upload/draw hypotheses. The next decision uses the same current binary's original
body-capsule control to verify the retained765 baseline before more code changes;
the strict criterion is unchanged. No human-ready package or release is claimed.


## E173: Charged Wheel qualifies; class51 exposes a separate P2 pinch omission

Native28/sourcef4a0dd81db7707d2b586150f4e3f5e31f3a5b90c, engine91301ef3,
frozenSHAbc7604ab20d741c21095a59b90eafc410dff8076a037f20d420fd2c50e856290,
finishes fair Wheel contact and both-facing active-R jobs0/two markers/full tails.
A single existing contact assist at nativeCE73 and all512 completed-world CF4E
samples retain exact9-slot/24-field models, targetHP/mode, owner counters and
reserve, original then both X seats. All have HP32->31, live83/charged253 and
zero mismatches; private counterpart isolation and active24/late384 rollback pass.
The earlier hardware-frame geometry retries and partial-update sample were a
test bias, not a selected product regression. Active R retains original8->8
refusal, both-facing96/96 models/pictures and exact0400 debit. Combined with
accepted linked-primitive art, this closes WPN-015.

The one native class51 candidate reaches genuine phase6/step2 after42 updates.
Detached original X/imported-Zero contact controls invoke actual05:93B5 and kill
HP5; separated controls do not. Co-op P1 matches in both rosters. P2 instead
retains HP5/ALIVE through8 actual side-mask03 pinch contacts, while both native
source controllers update once. This source-specific RTS predicate is not
covered by class39's existing2A:C8C3 tail. DMG-011 reopens PASS->I for that gap;
accepted class39, head-only and spike coverage is retained. No phase/force/
collision/damage/death result was supplied. Source repaird466ed5 reuses the
predicate/projection/return policy and admits its current-build continuation,
without replaying AI/timers/allocators or adding state fields. Four new finite
cuts reuse the existing full8-frame canonical/picture/PCM oracle (ab728bb);
actual class51/class39/baseline/finite qualification is pending. Net counts
remain228PASS/20I/36U=56open;284active/64OUT.

Current timing3 original body control again observes765 with the exact131 hash,
grant04 and native endpoint; its old interior effect counter then rejects.
Generalized genuine effect/award observation is prepared independently of pan.
Source analysis separates523 native capsule prelude calls and131 actual recorded
countdown callbacks: co-op654 lacks the original Giga's111 paused calls. The
9430 exclusivity guard treated native29:9503's capsule1F4F reservation as a
competing player and blocked its scripted Giga. Source037c9c3/integrated4390c57
permits only the live anchored X capsule movie with real1F63, preserving ordinary
exclusivity; no timer/clock/result padding. Native29 builds0/frozenSHA256
61b6fdc067a12cb14f32df20011e773b60cd8e92a83e8c45caceec3112ee29e5;
its unchanged765/131/hash/grant/endpoint gate is running. Rejected physical-draw
candidateba4a530 is reverted in the isolated integration; native upload policy
is retained. Coherent timing4/d032a86/engine48 is building, not adopted. Shared
pins and active engine913 remain; no human-ready package or release is claimed.


## E174: Class51 and its suspended RTS return qualify; capsule Giga timing restored

Native30/sourcef0971be706688d61a6de9867b3b952a90533f53a, engine91301ef3,
supported regeneration/build0, frozenSHA256
de9dd05ac486c07af91f2886dce034fdda823cea510b330c90a6550984cc80a0,
finishes baseline, class51 pinch, class39 pinch regression, new class51 finite
cuts, existing18 finite cuts, and original body-capsule control0/two markers/
full fresh-reset-plugin-resume tails. Class51 now gives original fatal behavior
for either victim/roster, with one native AI/world update and private resources/
lives/rollback retained. Only the original21-byte predicate/JSL is repeated;
its RTS and class39's original JML each retain their actual return policy.
DMG-011 recloses. Current229PASS/19I/36U=55open;284active/64OUT.

Four new actual requests at05:93B5 (both passes/rosters) each return pending at
05:93B8/S012D on the first attempt. The unchanged oracle retains complete8-frame
canonical/picture/prefix-plus-resumed PCM, ordinary+rollback restoration,
saved-input/one-frame publication and prewrite rejection. Together with the
rerun18 this gives22 current native cuts; no new state fields or weakened oracle.

Native29/source4390c57/frozenSHA61b6fdc067a12cb14f32df20011e773b60cd8e92a83e8c45caceec3112ee29e5
restores exactly765 body-capsule display calls in BOTH co-op rosters, actual131
countdown-state hashfe6e323a5b120c3c, grant04 and1551/1183/action00/02 endpoint.
Ordinary simultaneous native Giga also finishes0/two markers/full tails,
retaining one shared owner. Original native30 control independently retains765
and now passes its genuine effect/award observation too. Native capsule1F4F
reservation was falsely blocked by the multiplayer Giga guard; the live anchored
X movie exception restores its actual111 paused calls, without timer/clock/result
padding. This resolves the capsule subset of REL-012, not its remaining cadence/
cost/combined-profile gate.

The isolated timing48 candidate is NOT adopted. A bounded source audit found
that AOT aggregate charges precede actual4204/4206 device writes and4214 reads,
while plain generated memory helpers do not classify them. Existing LLE does
classify actual accesses before charging each opcode. Engine4237fa37, isolated
atG:/Temp/Codex/mmx2-coop-supplemental-aot-engine, keeps supplemental work on the
existing balanced LLE path until a real physical touch, then permits physical
AOT. Exact saved native locals/PC/entryS/hrv and real returned landing are kept;
no clock refund or new continuation fields. Seventy-one existing pure emitter
functions pass via direct execution; this is not the full pytest suite.
Supported regeneration/native22-cut/cadence/device/PCM/cost qualification is
queued on that engine. Engine48 binaries4/5 are retained as superseded failing
architecture candidates, not gameplay acceptance or delivery. Shared pins and
active engine913 remain. No human-ready package or release is claimed.


## E175: Charged Slicer qualifies; corrected timing retains native cadence with measured host cost

Native32/source05583a7148823e48ae1acdc18daa34fb67916148, engine91301ef3,
frozenSHA2568821159ed54fae51773d0ca5d210d1f619467b9002ab20342ba78b35ab1d73c8,
finishes batch32-slicer-{damage,cancel0,cancel64}-local child0/two markers/full
fresh-reset-plugin-resume tails. Windows original/co-op controls stay matched
on this PC with disposable muted profiles. Charged class14 lowers native
Cocoon HP31->30; all512 completed-world samples match9-slot/24-field models,
targetHP/mode, counters/reserves, private counterpart and active/late rollback.
Live/charged samples are86/245 X-first and84/220 Zero-first, equal to each
matched original;128 late samples retain natural retirement. Facings0/64
retain original active-R10->10 refusal,96/96 models/pictures per roster,
failuremask00 and debit0280. WPN-018 passes; WPN-019 terrain/split-shot ownership
stays separate. Current230PASS/18I/36U=54open;284active/64OUT unchanged.

Native31/sourceb89ae8a/frozenSHA
cac5a6644ba4ae1c0549d1262156d7ceb23192c115c7545418b2611aed97c3a0
qualifies the X-first Chain contact subset at the one native tick2 assist:
original/co-op HP32->31,28/28 live/charged samples, zero model mismatches and
co-op rollback2. Zero-first original has42/42 live/charged samples but HP32->32,
so the full job rejects before that co-op verdict. WPN-021 stays open; stop
clock/geometry variants. The earlier visible-retry route rejects original hit
selection; its source observer is corrected below. A
subsequent concrete observer defect is corrected byd4a2508: normal Fire uses
06:AF22[body59>>1] at08:B862..B86A, then weapon0 branches08:B881..B885->B926
before the laterAF61 special table. AF61's class1 filter was wrong; AF22
supplies normal class00. All actual visibility/record/return-stack/HP-drop/
hitflag checks remain. This source fix justifies one same-route prerequisite
rerun. Collected-SubTank, native capture, paired-shot/presentation and held-charge
withdrawal candidates remain prepared test-only work, without pass credit.

Timing6/titlea3cc14e/engine4237fa37 builds after supported regeneration,
frozenSHA256c57f2c0db9911774a28c75b153d2b5789f5e7be3a64c67e8667caa3660a23c3d.
SERVER baseline,18 finite cuts,4 class51 cuts, original/both-roster capsule765,
claw/quiet cadence, movement/ready/compound audio, independent native views,
render purity, ordinary Giga and class39 pinch finish0/two markers/full tails.
Full canonical/picture/prefix-plus-resumed PCM acceptance stays unchanged.
Claw is57/57/57 both rosters versus matched current913 native32 control57/54/57,
which retains its expected final cadence failure. Quiet is600/600/600 for both
profiles/rosters. Uninstrumented same-SERVER co-op windows cost3146/3196ms per
600 quiet frames versus2889/2863ms current; claw329/330ms per64 versus270/271ms.
Raw samples and host telemetry are retained. Restored cadence costs roughly
9-12% more host CPU in quiet and22% in claw; measured throughput remains above
real time. This is not a host-throughput win or a universal cost estimate.

E103's natural-frame Burner interruption prerequisite now observes no suspended
passes and rejects its final reachability check. Preceding owner/model decisions
report zero mismatches; the failed full job is not accepted. Testa50694d reuses
actual lane8/right/tick32 held Fire and the existing explicit finite oracle for
C31D passes1/2, D107 passes1/2 andD0A0 pass2 in each roster, requiring actual
live auxiliary and normal0E flame pools. The complete8-frame canonical/picture/
prefix-plus-resumed PCM, ordinary+rollback, input/frame and prewrite checks stay
intact. No new timing engine, clock/result seed or normalization is introduced.

Timing7/titlecf269f952eaad34cbdee5fce670dd5cd1a785c85 uses the same4237 engine;
production sources/routing hooks are byte-identical to timing6. Build0, frozenSHA
202b9aa556c85e6a7f0e5e606aa27240fae1ab01b77f60b60256137d80b71191.
New10 finite cuts and prepared gameplay candidates are running, not accepted.
Supplemental timing remains isolated pending these affected continuations.
Active913/shared pins remain unchanged. No human-ready package, owner handoff
or release is claimed.


## E176: Qualify corrected C3 timing and creator simulation views

Timing7/sourcecf269f952eaad34cbdee5fce670dd5cd1a785c85/engine4237fa37,
frozenSHA202b9aa556c85e6a7f0e5e606aa27240fae1ab01b77f60b60256137d80b71191,
finishes Burner finite, independent effects, independent capture and Slicer
damage/both-facing active-R jobs0/two markers/full fresh-reset-plugin-resume
tails. Timing6's unchanged production/routing sources retain the E175 baseline,
22 earlier finite cuts, audio/render/view/cadence/capsule/Giga/crusher passes.
Feature integrationeca5940 adopts this qualified C3 profile; use external engine
G:/Temp/Codex/mmx2-coop-supplemental-aot-engine at4237fa3790816d498d1759a7dc73c016c3b155de.
No shared engine/net pin or PR is merged. X2LL+5/88 andRBRS10 identify this
72-byte CPU profile; current-build state/rollback remains exact. Native saves
and owner settings are untouched; old snapshots have no compatibility promise.

E103's ten explicit cuts all reach pending on the first attempt in both rosters.
Real held-Fire lane8/right/tick32 supplies each living owner's native auxiliary
and normal0E flame pools. C31D passes1/2 return08:C31F/S0131; D107 passes1/2
return00:D109/S0134; D0A0 pass2 returns00:D0A2/S0134. All retain the complete
eight-frame canonical/composed-picture/prefix-plus-resumed PCM future, ordinary
save/load+rollback, saved input, one-time frame completion and invalid-state
prewrite rejection. Total32 qualified cuts across the corrected profile. This
replaces accidental natural-frame reachability for these identities, without
clock normalization or weaker future checks. Source/ABI/state fields remain
authentic. REL-012 retains staged desktop pacing/current-profile LAN work.

NET-029 passes: both rosters/both replay branches show X30 live native00 samples,
24 creator-only visibility samples and30 tagged native DMA submissions; Zero
24/20/23. Actual separated views make the wrong-display case positive. All
24-step shot/aux bytes, full canonical future, both pictures/history, private
HP/reserves/lives match despite alternating displayed seat/extra rendering.
The unchanged D813/D834/D859 policy uses the explicit projected/serialized/D5
creator via common ForPlayer, with no weapon/local-seat simulation branch.
PrepareFrame alone reads local presentation seat for drawing. E169 native
Buster/aux, E172 direct dash tags/retirement, E173 Wheel and E102 Burner supply
retained ownership/lifetime coverage for those shared/direct paths; no redundant
family matrix is needed. Unowned-world rectangle unions remain NET-021.
Current231PASS/17I/36U=53open;284active/64OUT unchanged.

Independent capture's actual living construction/captured eligibility/caller
restoration subset passes: roster0 caller1/victim0 and roster1 caller1/victim1.
Original victim controls, actual tag/pin/release, private resources and rollback
remain intact. NET-027 still needs actual fallen-target eligibility; unified
fallen ownership evidence alone does not qualify its independent selector.
Slicer retains full E175 damage/model/picture/switch/retirement fidelity on C3.

Correction E177: the visit job is not an original prerequisite rejection.
Corrected AF22 genuinely hits visible record29:D646 at643/880, flagFA16/slot0D58,
HP8->5 with normal shot10D8/camera436/760. Original living departure/reentry,
actual kill, stationary120 and defeated departure/reentry all pass. Co-op
passes living departure/reentry, actual kill and stationary120, then fails
its second departure with one counted actor. E177 attributes that count to
an unrelated native child with stale slot+0C; the full visit gate remains
unqualified pending a correct constructor-identity observer. Collected
DBEF SubTank leaves its original rectangle after55 Right updates, but cannot
return with320 Left after cameraY drops512->760; earned40/tank80/stream01/pool0
remain correct. Stop that return-route candidate. Held-charge withdrawal rejects
its original quiet auxiliary/pool/full-viewport prerequisite before held-Fire
or co-op comparison; its conjuncts have no separate measured verdict.
No new product defect or whole-world/auxiliary pass follows.

The next gate uses regenerated current main/engine4237 builds and the existing
qualified setups; preserve individual unverified clauses and later owner/package
checks. No human-ready package, owner playtest or release is claimed.


## E177: Native lifecycle and fallen-target gates close; current-profile physical LAN passes

Native34/source8ba31aa811d7ce243631097cf92e23de2dbf124c, engine4237fa37,
frozenSHAeaf67ed040a7f11552f1ecbe8297a234e8ecef091222e08ed38fe50f1ff3c8e1,
finishes batch34-charge-withdraw and batch34-fallen-target child0/two common
markers/full fresh-process-reset-plugin-resume tails on Windows SERVER.
VIS-014 closes by combining the actual new held-charge lifecycle with retained
E169 beam/linked auxiliary growth/retirement, E172 dash/dust, and E116/E162
Mine withdrawal and resource ownership. Original quiet pixels716 belong to
positively fingerprinted native HUD OAM0..15; auxiliary/pool/gameplay pixels0.
The corrected observer only removes those confirmed HUD slots from lifecycle
full-viewport scans, preserving ordinary body-local and native art comparisons.
Both X seats retain the original84-pixel armed pre-emission auxiliary with
zero model differences/no shots. Actual held Select90, departure28 and return34
retire auxiliary/owned pools/gameplay pixels, retain zero returning effects,
private HP/18 meter bytes/lives and active/absent/returned canonical rollback.

NET-027 closes with E176's actual living/captured construction/tag/pin/release
and balanced caller restoration, plus four genuinely fallen victim/roster cases.
Each reaches death through actual hostile contacts; the fallen0HP body remains
closer in all180 samples. Class11/00 reads the survivor with29 dying and151
completed-death entry/read/return samples, matching balanced stacks/pending0.
Private HP/18 meter bytes/lives and8/120-step rollback retain their full gates.
No fallen status, AI target, result or shared-timer replay is supplied.
Current233PASS/15I/36U=51open;284 active/64 historical OUT unchanged.

Current-profile real physical LAN jobs c3-lan-{pc,server}-{x,zero} all finish0
with X2 NETPLAY PAIR CHECKS PASSED. Local PC192.168.4.228 and SERVER use frozen
timing7 SHA202b9aa556c85e6a7f0e5e606aa27240fae1ab01b77f60b60256137d80b71191,
actual portable profile0/transcript6d586bb5/qualification22a57ead, 110ms guest
delay and forced wrong-late inputs20/19. All720 ticks retain charge201, beams1,
saber1, menus3 and both HP16 without a digest fork. X-first PC/SERVER confirmed
713/719, rollback episodes46/44 and replay51/48; Zero-first713/719,42/41,83/85.
Fresh current-profile teardown/disconnect+offline fixtures also pass both rosters.
This is unified two-Windows-machine LAN; independent views/WAN are separate.

Regular desktop/source0084d80/engine4237 full regeneration and TRACE-enabled
build finishes actual child0, frozenSHA52382fb4f81473b118061b75d2f83e6697be058f66e0fca8e127c6de63ca3203.
Two actual normal OpenGL windows use isolated disposable profiles, physical
pads disabled, normal audio emulation/dummy output, and SDL no-activation hints.
Foreground HWND remains66816 for both (game PIDs14072/17584 differ from owner20940).
Quiet presents600/600 frames in10.182s; active movement/charge presents601/601
in10.199s. Both remain stage1/mode4/4/bodyHP16. Raw startup-inclusive59fps
wrapper gates finish1 and are not rewritten as automated passes. Existing dump
frame/timestamp evidence after60 warm-up frames gives540/9.0179291s and
541/9.0346236s, both59.8807fps, with no skipped presentations. Cold initialization
and dump costs stay visible. c3-desktop-pacing-analysis.json retains this bounded
interpretation; REL-012 remains open for the completed staged-candidate decision.

Native34 Burner facing64 qualifies96/96 native models/zero different pictures
and actual16->16 active-R refusal in both X seats with child0/full tails.
Facing0 exactly repeats E114's known X7/native vsX8/co-op boundary policy:
73/96 models,10 different pictures, first28. No new C3/ownership/art defect is
inferred. Damage's inherited tick16 fails to find an original live aura.
Source2c13bcf/5df47b3 replaces only that unsupported age assumption with the first
actual initialized class17/box and creator5C/5E at the same CE73 gateway.
Native36 observes it at world2 and one creator-body-only approach, but actual
original HP32->32 after512 complete native worlds; no damage or whole-row pass.
Stop unchanged Burner contact variants. WPN-024 damage remains unqualified.

Native35/source4c8530b/engine4237, frozenSHAbbd42633cdc6cf629b8a4f96e411806226e51e200169bca26a3cde2e516bf4bc,
corrects E176's visit classification on the unchanged D646 route. Original fully
passes; co-op's second departure counts slot0D98 class02/07 at896/928, HP0,
allocator return29:D232/parent1858, no stream constructor, own_inside1. This is
an unrelated native child reusing an uncleared+0C=FA16; record flag00/seen0 is
already outside both812/760 and7/760 views. NativeDAE5's allocator andDB4B
retirement preserve old+0C. The subsequent native36 provenance filter fails
its first original record count because the DD95 constructor observation is
still wrong; do not accept that full job or hide unknown identity failures.

Production4c8530b restores earned transport head group18 and aux groups5D..5F
in original back-to-front order within the existing single native-priority plane.
Native35 head/leg original earned loader references both supply allfive poses
3E..42 at417 updates. First co-op facing0 has exact actual original pixels for
allfive, including initialized earned overlays and composed rollback. Full jobs
then fail a resource comparison; native36 identifies partner rawHP133->5 with
same actual7-bit HP5, identical energy and ALIVE status, rather than resource
loss. The health observer is corrected to compare7-bit health; hurt-state high
bit may naturally clear during real withdrawal/return. Other facing/roster,
returned-body and actual fade windows remain unqualified, so VIS-009 stays I.
Native36/sourcec14a4ea SHA28edde50cc62457022f8645f8088365ce09fddb0d5aabee7e10c6e0835585b55
and both failed jobs are retained. No human-ready package or release is claimed.


## E178: Experimental physical LAN and native visit history qualify

CAM-013 passes on native38/source d891b07dd3374167521059b26060a4cfe7490838,
engine4237fa37, frozenSHA5a112f86839650967960d949199efc8b3665ddb4d95c36a1aa6dd6edb76ea433.
Actual local PC/SERVER independent jobs c3-indep2-{pc,server}-{x,zero} all
finish child0 with X2 NETPLAY PAIR CHECKS PASSED. Portable common profile0,
transcriptf13bc168/qualificationb7f01f7d agree before frame0. Source fingerprint
db6b1303310906cb594542c8e51751d28f83eb1d66bf556f6e783130a2c1829b,
assets5670ff4020763a3e6464d3fda02b5522df2286e1843a3be77a29f472a0b3c160,
context2790/runtime318473/CPU72 identify the retained C3 simulation/armor build.

Same actual720 gameplay ticks, charge201, beams1, saber1 and both native menus3
remain required. X-first distances369/367 at320 have authored views456/760
and89/760; final X coordinates599/217 and both HP16 agree. Confirmed711/719,
episodes41/42, replay110/219; separated histories restore70/143 times.
Zero-first distance483 has views39/760 and520/760; final X167/664 and HP16/16
agree. Confirmed711/718, episodes42/42, replay107/177; separated histories
restore61/84 times. All four retain correct local session-seat presentation,
different local/other pictures, exact before/after rendering canonical/history,
all18 private meter bytes/lives and restored offline simulation/presentation.
Both peer roles use110ms guest delay and forced wrong-late20/19. No position,
camera, actor/result or history seed supplies these outcomes. This is real
LAN, not WAN or a whole independent-world acceptance claim.

The first native36 independent X-first pair reached distance318 and real
separated rollback97/221, then rejected final HP14/16. Its body28 protection
was ineffective for actual X2 contact admission. Native D752 reads body88/8A,
while943C..9443 folds88 into8A and guards Fire. Testac26935/d891b07 clears88
at9430 and arms its high bit at94C1 after actual controller/Fire work, before
94C3 projects the next seat. State remains in the native serialized body and
is replayed identically; no HP/result reset or weakened resource assertion.
The corrected measured run above retains full HP/resources. Initial failing
jobs/logs are kept. No production combat change is inferred from this setup.

NET-025 passes on native39/source532a5691c8e1773815f8ded59f948e23441b1408,
engine4237fa37, frozenSHA0e36ec3b1fdce6848ce8abea4256ab22cb77c4a6bc88ba19473fe1200a862484.
Batch39-independent-visits child0/two common markers/full fresh-reset-plugin-
resume tails retains both original and co-op roster controls. Original real
normal-Buster hit selects D646/class11/00; actual living leave/reentry, real
native HP-drop kill, stationary120 without respawn and defeated leave/reentry
retain the full original flag. Real own-view separation/gap, one finite native
stream instance, private energy/lives and defeated-history canonical rollback
all pass. X-first/Zero-first cull295/275, outside returns1/1, bad0/0. Native
reentry allocates exactly one actual stream record; no visit/result flag is set.

The original AOT DCE9 constructor bypasses a DD95 opcode observer. Corrected
source7947b66/86a7ae2 observes common successful allocator DAFF's native return
00:DD54 and real DP14/18 recipe, then corroborates initialized flag/class/sub/
+0C before counting a stream birth. Reallocation resets provenance; unknown
identity still fails. Unstreamed child29:D232 cannot inherit an old+0C pointer.
Native38 then demonstrates the remaining Zero-first approach test error:
canonical anchor0/760 but actual X view443/760, visible real D646 at643/880,
flagFA16/live01/seen1 and observed correct DD54 birth. Its generic sampler
used only canonical WRAM camera. Testf8118ca parameterizes that decoder's
camera input only for this independent visit's approaching seat. Original and
all other callers keep canonical sampling; exact32..224/32..192 rectangle,
stream/ROM/class/sub/visibility, route300 and all outcome checks remain intact.
The fully passing native39 result follows these source-backed corrections.
Current235PASS/13I/36U=49open;284active/64 historical OUT unchanged.

Native38 batch38-armor-{leg,head} both finish0/two markers/full tails. Genuine
native awards08/01 supply original stage-loader arrival references; allfive
poses3E..42, both actual arrival facings/both X seats match original native
OAM/VRAM/CGRAM pixels/order with zero differences and composed rollback.
Twelve-frame original/private acquired and returned-body samples match both
facings; either actual native menu-return window positively changes palette/
brightness and remains pixel-identical. Private7-bit HP/all18 meter bytes/lives
and native awards survive all branches. Actual safe return copies the surviving
anchor's facing; test2dd35db turns that seat rather than the withdrawing X,
retaining mandatory source/arrival facing masks3. The former health133->5 is
the legitimate hurt-bit transition with unchanged HP5, now observed separately.
VIS-009 remains open for the distinct simultaneous auxiliary overlap case.
Native40/source7251a5c, frozenSHA
cad1bc1066b11f833dfe404da6f0995b861a9e46d8b4f7fc8bc54a57dab56ea3,
prepares one full-prior-progress rendering profile after an actual award.
Only earlier-progression armor bits are prerequisites; actual native C335/
stage loader must initialize all three parts and the same strict full pixel/
facing/fade/resource/rollback gate. No all-awards result or full row pass yet.

Native39 machine rider job rejects before intro/support at unchanged strict
one-world helper:16 physical frames, CE73 delta0, D0/D1=02/04 and D2/D3=00/00,
body02/0C/06, XY2691/433, native09CCF3 unchanged, camera2563/256 limits2560..2688,
1F18=1. Parent0/4/timerF0/four cannons stays unchanged while actual CPU/master
advances. This source is not normal gameplay. No larger clock budget, phase,
health, camera or success seed is introduced; actual normal/alive original
readiness must be established before the earned ledge decision. OBJ-008 stays U.

No human-ready package, owner handoff, shared pin merge or release is claimed.


## E179: Full native armor fidelity qualifies

Native41/sourceed0652de71e2d82288f73f53363472edc1fa6950, engine4237fa37,
frozenSHA899522904a1031ebe1bc41110dbea81ac6fd7d00a6e0a4d734e4b471b05fdfe8,
batch41-armor-full finishes child0/two common markers/full fresh-reset-plugin-
resume tails on Windows SERVER. E178 native38's genuinely earned head01/leg08
controls remain accepted. One additional combined profile supplies earlier
armor bits0F solely as an explicit rendering prerequisite after a genuine08
award; this does not claim all four awards. Actual co-op stage loader/C335 must
initialize native body18 and allthree visible5D..5F parts before the existing
strict visual gate; no auxiliary/art/pose/phase/result is supplied. The earned
source/award is restored afterward.

Both X seats reach actual both-player idle/control readiness at417 updates.
Actual original detached drawing requests allthree auxiliary parts (mask7).
Allfive original arrival poses3E..42, both source/inherited arrival facings,
full overlapping pixels/order/priority/alignment and composed rollback match.
Each12-frame acquired and actual-return body sample matches both facings;
either genuine personal-menu return positively changes native palette/display
brightness and remains exact. Both private7-bit HP/all18 meter bytes, shared
lives and original grant survive. Production4c8530b's native head18/three-part
transport rendering in0,2,1 order within the existing priority2 plane is now
qualified for the distinct simultaneous-overlap case. Together with accepted
actual head/leg mechanisms, VIS-009 passes. No new cache/state format or native
AI/frame replay was added by this rendering repair.
Current236PASS/12I/36U=48open;284active/64 historical OUT unchanged.

The first full-mode native40/7251a5c run passed X-first completely, but its
Zero-first source was accepted at404 updates with primary Zero still eligible
for native arrival. Facing input to that surviving source was premature. Test
276fc81/ed0652d requires both actual native bodies to reach idle/control rather
than merely the already-idle P2 X. Native41 records both directions actually
consumed (native actions0200/0100), source facings0/64 and successful full
lifecycle in both rosters. Mandatory both-facing, original pixel, resource and
rollback checks stay unchanged; no tick extension, action or facing seed.

The same native41 build evaluates three independently justified prerequisites:

- Authored weather: stage2 record29:DAE5 type1/class19 really reaches native
  state8/4 after the selected body-region approach. The original approach then
  rejects at128 calls: reference bodyY768, native camera1024/768 cannot yet
  show bodyX1648. This is not the old clear-weather absence and supplies no
  composition/owner/width pass. Native entry/controller readiness and actual
  camera-limit admission must precede this position bypass; no larger budget,
  camera/limit/queue/weather-state result is supplied.
- Resource spans: actual stage1/checkpoint1 yields native palette1/camera2560/256
  at347 calls, but bodies2688/304 and0/0 have ground00/00. It rejects before the
  native grounded-control prerequisite or palette crossing/pixel comparison.
  Source lists confirm stage1 CHR0/1/2 are empty, so a later palette success
  alone cannot close the full NET-030 resource contract.
- Crystal rider emission: the exact retained original D911 setup starts native
  body02/0E/02. Fresh held/edge4000 has no observed Fire/allocation entry; all
  explicit guards remain clear (35=0<67=1,1F1E0,A50,AA0,pool0,reserve1C00,
  7D/3D0, frozen1F450). It reaches body0A/02 by120 calls while edge is already0,
  with no class07 or reserve debit. This rules out the earlier guessed target/
  dispatch/counter conditions without proving why an unobserved gateway was
  skipped. Native action/control readiness and effective approach protection
  need source attribution before another actual fresh Fire edge. Target D646
  remains ineligible (native response80); D911's response01 remains eligible.

All three full jobs exit1 at their original setup gates; no co-op verdict,
new implementation defect, N/A disposition or pass follows. Their exact raw
logs/jobs are retained. Source-backed early machine-platform and collected-
SubTank return preparations remain queued separately. No repeated old flat
Right, Left climb, clear-weather wait, clock, target or coordinate variants are
accepted substitutes. No human-ready package, merge or release is claimed.

## E180: Charged Silk qualifies; collected visit subset retained

Native44/source dae727810314e4d546d01c5f84c9e60af50b3004, engine
4237fa3790816d498d1759a7dc73c016c3b155de, Windows SERVER frozen
`mmx_repair_batch44_dae7278.exe`, SHA256
b98ac3ec28eb172db9920a6fd29ae6413bb13fbaa8aa515dc34e93d01f44f1c0.
`batch44-silk-damage` and `batch44-silk-cancel` each finish child0,
two common markers and complete fresh/reset/plugin/offline-cleanup/resume tails.

E162's accepted96-frame native charged Silk geometry/art/palette, all nine
slot/24-field models and original0300 debit remain unchanged. The new damage
case uses the same explicit room material2 prerequisite; actual B990/A1B7
chooses class20. Real held Fire reaches8C/08 collector readiness, continues64
completed worlds, then releases naturally. Only after eight real offensive
pieces initialize2/4/1, clear30 and acquire a native attack box does one CE73
contact-position assist place the existing enemy. No shot/damage/HP/action or
success result is supplied. All four original/co-op/X-seat cases qualify the
same first actual contact at world66 and Cocoon HP32->31. Each retains512
consecutive CF4E completions and every nine-slot/24-field state; original/co-op
models have zero differences, private peer resources/counters/lives remain
correct, and each co-op case passes active/late eight-frame canonical rollback.

The second job uses the existing native96-frame renderer/model/debit gate with
actual R at16. That input intentionally omits Y for one frame, including its
native release interaction before resumed held Fire; it is not a heldY+R claim.
Both X seats preserve the actual original switch/refusal, native pictures,
all nine models and exact reserve debit. Together with E162, these qualify the
whole WPN-012 contract. Current237PASS/11I/36U=47open;284active/64OUT.

Native43/source c6e1ca17036eb49fa805009404ca9627fb389d7f, frozen SHA256
bb51b93bb5c89542c3fe267d24fa2c793bd90cc842cf66bd9ffeb3cf46cd8b32,
`batch43-subtank-return` also finishes child0/two markers/full tails. Genuine
DBEF grants retain streamFAC0=01, earned40 upgrade/tank80 and zero finite-pool
instances. Both original references and all four collector/roster cases preserve
that actual native collected state through one occupied view, both views outside,
and both views returned, then120 neutral checks at every boundary. Genuine Right
creates departure; return bypasses the reverse climb and hovers only XY at the
actually observed acquired2165,575 until ordinary scrolling admits the record.
No camera/limit/history/velocity/action/ground/flag/award/resource result is set.
Actual current and target bounds must already permit reentry. Original and all
co-op returns take20 updates, with all private HP/18 energy bytes, lives and
canonical/history rollback retained. This qualifies collected-state/reentry,
not static support or the whole NET-026 entry-timing contract: DBEF is already
allocated before independent mode starts. A representative unconsumed one-shot
must still prove no premature allocation and original eligible first admission,
including a remote-only view. E172's native pans do not measure that frontier.

The other native43 jobs reject original setup prerequisites: machine releases
from an actual living intro/platform source but its live predicate excluded
legitimate landing0A; the failed body itself was not printed, so causation is
unproven. The low-roof approach stays atY991 with native cameraY760/limits512..760,
below its authored1183 entry; it gains no low-roof/slide verdict. Crystal reaches
neutral idle/support but an interior9631 opcode witness is absent under original
AOT; this is not evidence that native Fire is unavailable. Weather genuinely
activates state8 at178 calls/camera1440,784, then an extra neighboring standing-
floor prerequisite fails. Resource checkpoint1 genuinely supplies both idle
controllers and3B floors at380 calls, then its48-color ROM/CGRAM check fails.
None establishes a new co-op defect or pass. Native44's source-backed landing/
Crystal readiness corrections and first palette mismatch diagnostic are bounded
follow-up preparations; their jobs are not accepted by the Silk result.

## E181: Original prerequisites select the next bounded evaluations

Native44 identity remains E180's dae7278/4237/b98ac3ec. Four other jobs
finish child1 at original prerequisites, with no co-op acceptance inferred:

- Charged Crystal:179 real BG1 raster samples change, but original full field
  does not retire within512 physical frames; R at181 has no observed BEE5 entry.
  This is distinct from the accepted181-update shared freeze. Source9EAE loads
  the later240-count timer while98D6..98EB skips alternate worlds; the next
  bounded full-lifetime comparison must account for that source cadence and
  observe an actual controller-read R, without setting a timer/phase/flag.
- Ordinary Crystal: fresh actual Fire now emits class07, reserve1C00->1B00,
  then links/freezes eligible D911 with HP4->3 at31. Original rider has two
  actual top/carry observations and reaches relativeY-34, but retained=0.
  Test9f1859b corrects its terrain-only2B check to native support2B|2C:
  CD29 sets absolute0A04/body2C and9436 folds both. Height, actual contact,
  retention count, resources and rollback remain strict; runtime pending.
- Machine: the released16-update support prerequisite now succeeds. Original
  intro later rejects live control; no failed body was printed. Test0ec987c
  adds failure-only mode/HP/support/actual28/88/8A context. No causation or
  invulnerability repair is inferred from the unobserved failed state.
- Resources: both actual idle bodies stand on3B at380 calls. Seven native
  palette colors differ from raw ROM, first index71: ROM7BDD, CGRAM6379,
  native0300 shadow6379, pendingA1=0. It rejects before independent pixels;
  source attribution must precede changing the static palette prerequisite.

Native45/source202339b5c46f007145e48850b1bc64accccd0385/engine4237,
SHA52fccffb9d3aac46c5327453593ca3076f2541ea74b0046f652efefa75f935a5,
`batch45-weather` finishes child1. Its explicit XY/previousXY/velocity hover
bypasses standing/travel solely for the raster comparison, including actual
Select withdrawal; it does not qualify terrain, enrollment or wind forces.
Original native weather stays state8/4/backdrop0D58/main1B/sub04/math13 with
scroll8/163, but active=0 because the test required main19 exactly. The extra
native BG2 bit is not absence of weather. Teste9df01b permits that bit while
retaining all other native state/backdrop/subscreen/math and strict pixel,
resource and canonical/RAM/CPU-purity gates; runtime pending. First-admission
prepared4568666 separately requires actual F0A3 region commands and original
unconsumed DBEF admission before any remote-only comparison. Neither preparation
is a measured pass. Current237PASS/11I/36U=47open;284active/64OUT.

## E182: Native moving-weather composition and owner transfer qualify

Native46/sourcea0bcd58e82fefca8c1c647de570c250172ad2aaa/engine4237fa3790816d498d1759a7dc73c016c3b155de,
frozen `mmx_repair_batch46_a0bcd58.exe`, SHA256
4ef83ee35304d5591590a4cd7755b2fbb1e0d66c89153677979290b64af59440.
`batch46-weather` finishes child0/two common markers/full fresh-reset-plugin-
offline-cleanup-resume tails on Windows SERVER. CAM-011 passes.

Original native stage2/DAE5 really allocates the weather controller and its
class02/sub02 backdrop, then reaches state8/4/main1B/sub04/math13 with moving
BG3 scroll. Native main1B legitimately includes BG2; the corrected predicate
retains every other actual state/backdrop/subscreen/math condition. Explicit
real-body XY/previousXY/velocity hover keeps the source in its authored region
through camera approach, weather wait and actual Select withdrawal. No terrain,
standing, enrollment or personal-wind verdict follows; weather state, stream,
queue, PPU, camera and limits remain native and are never supplied.

Both rosters compare native256/adaptive428 with/without the BG3 overlay. The
original has1607 center/548 west/540 east changed pixels; co-op owners have
1567/536/548 then1723/596/604 in X-first, and1571/536/548 then1732/596/604 in
Zero-first. Every native/adaptive center comparison has zero differences.
Both-player opaque HUD1432 pixels and surviving-owner HUD716 pixels remain
identical across width and weather controls. Real P1 Select withdrawal gives
P2 actual world ownership; both private injuredHP5/9/all18 energy bytes and
team lives remain correct. Each render preserves the complete canonical
simulation prefix, actual CPU/register/clock state and all guest RAM; active
weather/owner cases pass eight-frame canonical rollback. This is the required
composition/owner/view decision, separate from DMG-013 wind forces.
Current238PASS/11I/35U=46open;284active/64historicalOUT unchanged.

Other native46 jobs are not accepted: charged Crystal original full663-frame
field/R refusal and post-retirement2->4 switch now qualify, but the co-op lane
has661 composite-state differences starting1 and an unobserved interior R
witness. First category attribution and a source-valid completed-controller
observation are needed before a product verdict. Ordinary Crystal genuinely
creates the native D911 freeze and two actual support/carry contacts; the
corrected support union still retains only2/required8, so its original rider
positive remains incomplete. One-shot setup genuinely executes F0A3 at122 calls
and reaches native camera1824/512 at135 calls with DBEF still unconsumed; its
first-admission oracle rejects before a co-op verdict. Machine's actual original
intro at149 updates retains HP16/world4/4 but reaches body02/1E/04 and parent
00/06; its ordinary-control predicate excludes that state, with no hurt/death
or damage demonstrated. These source prerequisites remain separate decisions.

## E183: Full charged Crystal field and native cancellation qualify

Native48/sourcebebb30ae646c048eddd103ee33a3704626ec8222/engine4237,
frozen `mmx_repair_batch48_bebb30a.exe`, SHA256
3c085b946d39aa3b637224c7e7d7bec1ae687b77f7473d182e2882c70c4fe574,
`batch48-crystal-field` child0/two common markers/full fresh-reset-plugin-
offline-cleanup-resume tails on Windows SERVER. WPN-006 passes.

Both actual original/co-op X seats naturally allocate one class10 controller,
produce179 positive native BG1 distortion pictures and retire after663 physical
frames. Every frame matches all nine-slot/32-field descriptors,30 effective
queue/effect bytes, both native WRAM HDMA tables,128 BG palette colors and every
256x224 BG1 pixel. Actual held+fresh-edge R is read at completed94C3 and refused
while active; after natural retirement actual R switches2->4. Private HP/all
nine meter/fraction pairs, native debit, shared lives and counterpart selection
remain correct; active and retired canonical rollbacks pass. Native9CEE leaves
+30=6 throughout allocation, so nativeD7B6 skips direct enemy attack-box damage;
the source-defined charged result is the raster/time field, not OBJ flight or
a direct-damage projectile. E156's181-update shared freeze/dual orders remain
accepted and were not repeated.

Native47/source26e0c16/SHAaea5c1d8b90b7325c08e5e26d20192db1ec8d287c377a2d904d8459a6eb1b543
established that its661 differing samples contained ONLY raw1F45; shots, HDMA,
palette and BG1 pixels were already exact. Runtime weapon_latch deliberately
virtualizes weapon INC/DEC into each caster's weapon_lock and ORs it with the
shared scene/capture reservation at nativeBEE8. The corrected oracle compares
that actual effective native read for this one field; all other bytes, all
pixels and full lifetime comparisons remain unchanged. It does not write or
select simulation state to manufacture equality. Native48 has zero differences
and one real active-R refusal per original/co-op/X-seat lane.

Native47 resource spans now pass all48 original colors:41 literal source plus
one coherent seven-color class33/sub1E animation frame, actual controller1818,
source05:EA2C. Its original Left route moves368/pans383 from2576 to2193 while
palette1 remains1; the actual nativeFD77 predicate is bodyX<2304, not cameraX.
It rejects before independent pixels. The next bounded raster-only approach
must let nativeFD77/FDDF/B1A8/NMI earn phase0 without supplying phase/colors/
camera/limits. No production resource-cache patch or whole NET-030 pass follows.

Native47 one-shot original first admission genuinely occurs at scan90/eligible90
with zero lag, one DD55 return/one birth in1518, and16 earlier negative scans.
Its old outside-unallocated assertion incorrectly continued after birth into
native live culling;0dd4023 limits only that negative to pre-admission. Native48
then preserves24 once-per-scan native item updates and unconsumed ownership,
but the original lane fails private HP/reserve conservation. This is still an
original setup prerequisite, not an independent co-op entry verdict. Machine
and ordinary Crystal follow-up gates remain independently pending.
Current239PASS/10I/35U=45open;284active/64historicalOUT unchanged.

## E184: Noncreator frozen-block support is a measured implementation gap

Native49/source1b8cb051aa29beba985474b5a11baee7ded32f8c/engine4237,
frozen `mmx_repair_batch49_1b8cb05.exe`, SHA256
a54734922c3750a1ce39cffb5f7bea4d6175664115adb876aed910f6046600b9,
`batch49-crystal-rider` finishes child1 at the final both-roster gate.
WPN-033 moves U->I; no pass credit. Current239PASS/11I/34U=45open.

The original genuinely emits Crystal and freezes native D911. Initial phase4
falls, phase6 bounces, then source8EDC..8EE4 naturally enters settled phase8;
8EFC omits motion integration. It settles at98/120 existing creation calls,
with native floor04/static current-prior XY393,938/linked live frozen parent06.
No projectile/parent position, phase, floor flag or timer is supplied after
freeze. Original top/carry13/13, landed21, retained13/13 and native height-34
provide the required positive. The four creator cases across both rosters also
retain13 contacts. All four noncreator cases genuinely cross the same height/
footprint (eligible4) but receive top0/carry0/land0, falling through dy-80..5.
Canonical subcase rollbacks execute, but the complete job remains failed.

Native48's earlier two contacts were real transient contacts on a falling
block, not a hardware-frame/cached-ground artifact:32 native world/controller/
parent completions occur. NativeD9C8 subtracts VY fromY, so negative VY is falling;
its blockY869->872 outran the rider. The settled original prerequisite resolves
that fixture failure without weakening the existing>=8 retention requirement.

Generic solid handling cannot project another body into an owned10D8+ slot
without swapping that body's own shot pool. Prepared isolated4dfeb38 adds a
pointer-free owned-support continuation, native helper/caller reuse, displaced
slot preservation and format23 encoding. Source review d434fb2 preserves guest
clocks for the sole other-rider carry; dc81999 applies the same displaced-slot
correction to visible frame latching as canonical saving. No production candidate
has yet been built/adopted; current main runtime remains format22. Standing pose,
occupied actual pools, native caller refusal and suspended helper/caller state
still require direct qualification before accepting the full repair.

Other native49 decisions remain rejected original/test prerequisites, not new
co-op passes: Burner has no accepted D865 offensive-entry witness; original
one-shot admission/conservation advances, but core DC59 redirect skips the later
co-op scan observer, requiring balanced DCE5 observation. The palette raster's
single authorized approach at2272,367 occurs at229 after native camera2260,256;
subsequent native Left excludes teleport distance (move372/pan502), genuinely
earns palette1->0 and all48 native phase0 colors, then fails private resource
conservation. Native damage protection uses body88/8A, whereas its old approach
used28. Corrected protected-controller preparation and the separate nonempty
stage0 CHR candidate are prepared for the next original/pixel decisions.

Native48 machine intro completes388 actual updates with parent2/0/count4/DB5B,
then the16-hardware one-world helper stops in native SPC upload83DF..83FE.
NativeA/X/Y, source pointer and actual port latches were not retained, so byte
progress/completion remains unproved;347e844 adds only those failure diagnostics.
No APU acknowledgement/result, wait budget or profile is changed. Remaining
WPN-024 R acceptance reuses native34 cancel64 child0/two markers/full tails.
The failed cancel0 explicitly reaches slot0 field05 original07/private08 at28;
FACE0's native AD8F path moves left and B10C follows its creator, while the
unchanged shared-screen constraint enforces the already accepted X8 boundary.
Both cancel0 rosters genuinely refuse R16->16 before that divergence. Native
BECC..BEF2's refusal path is independent of facing/position; retained E162/E102
art/movement controls remain accepted. No full cancel0 pass is inferred and
Burner's separate damage prerequisite is still unqualified.

## E185: Native one-shot timing closes; owned Crystal helper gates qualify

NET-026 I->PASS. Current240PASS/10I/34U=44open,284active and64historicalOUT.
Native52/source739914e5b3e773193cd633396cb26601bd78fda4/engine4237fa3790816d498d1759a7dc73c016c3b155de,
frozen `mmx_repair_batch52_739914e.exe`, SHA256
bd4f0f03a805abebd0cf24101e92bb648039ce2d5d0d224690b08b7c4f764f12.
Production sources75a40a69c41040be931b8c73afffbdcd98297293dd0eafc38e31edf4e223747a;
assets5670ff4020763a3e6464d3fda02b5522df2286e1843a3be77a29f472a0b3c160;
context2790/runtime318583/CPU72/qualification24ae689d, X2RS23/X2CC11.

`batch52-oneshot-entry` and `batch52-independent-visits` finish child0 with
two completion markers and complete fresh/reset/plugin/offline-cleanup/resume
tails. Both original and remote-only independent unconsumed DBEF lanes admit
at scan90/first-eligible90/tick74/lag0, one actual DD55 return and1518 birth,
matching record/flagFAC0=01. Sixteen actual earlier negative scans,24 native
once-per-scan item updates, private HP/all meters/lives and rollback pass in
both rosters. E180/native43 collected award/ownership/reentry is reused; it
remains a separate already-qualified subcase, not first-admission evidence.

Native50 at1739681 instead measured original90 versus remote116, lag26.
DC86..DC9D/DCF2..DCF4 admits whole scripted columns: DBEFX2168's column2144
enters at camera1888, before its exact pixel. Production73c3d35 expresses
those inclusive scripted columns through the existing half-open view test.
The broader preliminaryee40cd9 also quantized retrying hostiles; native51
then admitted D646 before its live-cull rectangle, retired it while retaining
its visit, and rejected subsequent approach. That regression is repaired by
retaining the previously qualified retry-actor rectangle. Native52 again
qualifies genuine original-hit D646 births, living departure/reentry, actual
Buster retirement, gap/culling and reentry in both rosters; independent cull
calls298/275 have one actual outside return and zero bad results. No visit,
collection, actor, camera-limit or award result is supplied.

The owned Crystal repair4dfeb38 and correctionsd434fb2/dc81999 are now
integrated as8e6e086/a0a0c71/72d7a04. Native52`batch52-crystal-finite`
finishes child0/two markers/full tails, support failure mask00. Actual native
freeze/settle and original/creator/noncreator controls, simultaneous riders,
retained grounded idle/zeroVY and original Zero idle-graph pose/timer, living
nonrider exclusion, once-per-world block/shared-parent updates, private HP/
all18 energy bytes/lives and canonical rollback pass in both rosters.
Actual counterpart Fire changes its matching empty10D8 slot to a distinct
live class07 and debits1C00->1B00; the optional interiorDAFF callback is1/0
by roster, not a required allocation backend. No live-slot/result is seeded.

Four actual pending-frame cuts reach CC7F/pass2 and CD2E/pass2, one of each
per roster. Snapshot/rollback, complete canonical/picture future, actual
prefix+resumed PCM, both logical576-byte shot pools and the raw borrowed
slot remain exact. Real90-Select withdrawal removes the other rider while
the original frozen support stays alive; its body/contact/carry remain
unchanged afterward. Native8F77 caller-refusal remains unverified: retained
support points393,904 and350,840 contain no real class12 ladder. WPN-033
stays I; a native checkpoint3/D911 lower-room candidate is prepared rather
than supplying a ladder action or claiming nonapplicability. Native51's
counterpart failure had an actual live class07/debit but no interiorDAFF
observer return; db895c6 measures the actual empty-to-live Fire result and
retains the callback separately. The unchanged owned-runtime portion also
passes the native51 default combined local co-op regression job, child0/two
markers/full tails; the scripted-frontier correction is separately qualified
by the actual native52 entry/visit jobs above.

Native50`resource-spans` and`chr-spans` both finish child0/two markers/full
tails at1739681, frozen SHA256
5be3ac9e0e764450e5e52be17928bebc8ae5e84242e0c66c160b6bf4a5c4f2c0.
Original real palette1->0 and both native animated seven-color frames are
source-qualified; separate original CHR0->1 changes2163/2208 words and
completes the actual4416-byte upload. Large opposite-span BG1 pixel equality,
private resources, canonical rendering purity and24-update futures/both
pictures/history pass in both rosters. However the compared pixels have no
positive dependency on those changed resources. NET-030 therefore stays I.
Native52 adds only an original scratch-redraw sensitivity control using
copied PPU/DMA, actual pre/post CHR words and actually presented animation
colors inside the existing comparison masks. Source/pixel passes are not
inflated into full resource-binding acceptance.

Native51 low-roof source fails its original assertion that one Wheel clears
all five column rows. E149 already proves the actual one-Wheel result is
three rows/six cells across both columns. The next bounded setup uses a
subsequent real cast from the genuinely exposed lower native floor, retaining
one-unit debits, exact native descriptor increments, retirement and actual
room-limit commands. No roof/terrain/camera/action result is supplied. Native50
SPC diagnostics prove cursor progress across genuine instrument uploads;
Serges's native music1B declares exactly3E00 source bytes. The native52
machine-only prerequisite drains that exact transaction with strict source
progress and a source-byte bound, preserving the ordinary16-hardware guard
and512/128 actual-world budgets. These original prerequisites and the new
ladder/resource decisions remain pending; they grant no additional passes.

Native51/52 EXEs, raw jobs/results/logs and finite PCM/state evidence remain
in the existing owned QA folders; new bounded build temps live under
build-coop-title/temp-batch51-* and temp-batch52-*; the default co-op local
profile temp is build-coop-checks/temp-native51-core. Wrapper-created profiles
are cleaned. Retain needed evidence and clean disposable temps at handoff.
No final staged package, owner selector/controller handoff or release is claimed.

## E186: Real rewind modal, compositor and SDL pad flow qualify

NET-008 I->PASS; current241PASS/9I/34U=43open,284active/64historicalOUT.
Native53/source0221956952eecac36c84a9080d88c89cfa36c9af/engine4237,
frozen `mmx_repair_batch53_0221956.exe`, SHA256
6a810319d82b6b0ced0380089e634ecb184cb86a509290a650edb7a53e93e2b2.
`batch53-rewind-modal` finishes child0/two completion markers/full fresh/reset/
plugin/offline-cleanup/resume tails. It uses the existing
SNESRECOMP_OVERLAY_SELFTEST_PAD=0 SDL virtual-device option with unattended
dummy video/audio, not an owner-controller or visible-window claim.

The real shared modal records both actual201-held-frame Zero full charge
and actual native personal-menu scenes, with2/6 history entries per roster.
All retained keyboard event-pump oldest/Right/Left/ignoredF1/cancel/confirm
checks pass; actual filmstrip thumbnail count matches2/6, failure mask00.
The existing short-history renderer repair from E158 is reused unchanged.

The real RunRewindLoop/PresentFrozenWithOverlay now also executes with
saved/restored scratch renderer callbacks, actual native center frozen pixels
and the actual panel/OSD. Every pixel of the complete512x448 scaled field
and bottom512x176 strip matches, including positive actual panel coverage.
The existing SDL virtual-controller attach/device-added/button path owns
seat0; no input word or rewind selection is assigned. Actual Left/cancel
and multi-edge Left/east-confirm close all eight roster/history/modal cases
at16/21 presentations, before the existing40-pump fallback. The held closing
edge is excluded from guest input. Cancel retains exact latest canonical
state/guest clock; confirm restores exact oldest canonical state, reproduces
the original8-frame future and trims abandoned history. The test detaches
its own pad and restores renderer/frozen buffers/device/config state. Physical
owner input/reconnect and packaged presentation remain their REL handoff gates.

Other native52 decisions remain separate original prerequisites, without
pass credit. Its new lower-room checkpoint3 reaches both native idle controls
at374; actual original camera follow admits D911 once through DD95 at3664,
1136, flagFBF6=01, genuine initialized HP4. At68 approach calls the live target
is3667,1139/camera3656,1096. That exact native viewport contains no class12/13,
so the ladder query rejects rather than manufacturing a refusal action.
Source5be0237 instead identifies one authored class12 at3448/1080 (raw byte12
at16:E4EB through screen36/block0147) and clear target3496/1080/floor1120.
It preserves real D911 initialization and uses position-only earlier approach
before genuine Up; freeze/teammate/occupied-pool/caller11 remain unverified.

The native52 machine prerequisite advances1758/15872 then samples83C8 at
source4F start2160: a genuine402-byte advance, not a stall. c218a95 recognizes
that source-initialized readiness handshake. Native53 then advances40 hardware
frames to15580/15872 before sampled PC7E26D4/X1/Y0/pointer69:0A9D no longer
represents an uploader cursor or the selected frame-wait return. Observe the
actual final native terminator/return before declaring transaction completion;
no broad PC allowlist, ports/results or ordinary/world budget changes follow.

Native52 resource/CHR sensitivity controls keep exact unchanged scratch
redraws, canonical purity and prior native source/pixel/future results, but
all chosen compared masks have0 resource-sensitive pixels; the palette BG2
central contrast is also0. NET-030 remains I. Source4237 has no decoded-tile/
RGB-palette cache requiring invalidation. f67899e prepares a single visible
native-color direct-copy versus CGRAM-port control before another scene;
no acceptance mask, phase/result or production cache is changed.

Native52 roof setup's first real Wheel clears3/5 rows (E149's qualified
three-row/six-cell result); a second cast from the exposed floor clears0more
and rejects. Requiring the earlier column destruction was an unnecessary
added prerequisite. Native02:EB53 tests only body position for EF6F/F081;
it does not require destruction flags. Replace that setup with an explicitly
recorded earlier-route position bypass through1384/959 and1384/1136,
observing native maxY/X then minY commands. Disable assistance and require
actual camera/healthy-clear-ground entry1456/1183 before unchanged roof Dash
checks. No column clearance, earlier route or Wheel behavior is claimed.

Native53 Burner remains rejected before an offensive-overlap witness.
The earlier guard incorrectly compared the actual native row0x16 to decimal16;
26184cf corrects that source error and class17 table response06, without
moving an additional result or changing clocks. Actual missing entry still
needs attribution before an original damage or co-op verdict. Shared default
simulation/runtime remains the native52 accepted profile; latest changes are
qualification-only. No prepared owner package/selector/controller or release
is claimed. E185 is durably commented centrally; remote push helper reported
another sync in progress, so synchronization must finish through the normal
helper without deleting locks or restarting the database.

## E187: Charged Burner damage qualifies; representative human handoff gate

WPN-024 I->PASS. Current242PASS/8I/34U=42open,284active/64historicalOUT.
Native57/source d16f3808214e6aee7bd74e2c4ec3a7b3043d3d37/engine4237,
frozen `mmx_repair_batch57_d16f380.exe`, SHA256
5265421c4370e96810c51328892b7921825feeb9a74d7b4265c89ebbd890da61.
`batch57-burner-routed` finishes child0/two markers/full fresh/reset/plugin/
offline-cleanup/resume tails. Original and co-op casts in both X seats earn
actual native D865 overlap at world2, charged aura class17/BA39, targetrow16
(hex). The target takes native6damage32->26;11 live/charged samples and128
late retired samples match. All512 native9-slot/24-field/HP/mode/counter/
debit/lifecycle samples have zero mismatch. Both active/retired canonical
futures, counterpart inventory/empty pool and the retained private resource
checks pass. E162's96-frame native art/palette/model/0400-debit controls and
E102/native34 movement/wall/actual switch-refusal controls are reused. The
older left-world-edge cancel0 divergence is not relabeled a full job pass.

The missing original witness was an observation prerequisite: detaching
co-op disables compiled-entry routing, so D79A/D865 opcode hooks were not
observable in that original lane. d16f380 retains the existing native routes
for this specific original contact check. No extra projectile/body position,
phase or damage result is supplied; the contact assist moves only the existing
target at the actual post-update signed-box overlap boundary. The earlier
hex-row correction is retained. No new production Burner repair was required.

Other native56/57 findings are bounded setup/diagnostic decisions, not new
co-op failures or passes. Native56's genuine lower-room ladder source finishes
child0/two markers/full tails:36 native follow steps yield camera3432/1024,
living target3493/1074/HP4 and actual Up immediately enters body02/24/00 at
3448/1086. The separate full caller-refusal/occupied-pool case is prepared.
The exact native final SPC return also qualifies; native57's protected original
machine rider then has96 starts/96 completed updates,96 top/aligned/carry,
zero motion and HP5 preserved. A later separated-nonrider setup still rejects.
The roof's real commands/camera now admit clear grounded entry88/180 after
the separate source-distance approach, but the original release does not stop
inside the narrow corridor; it reaches native20/01. Do not require that
artificial original stop before demonstrating the actual Zero behavior.

Native57 mixed-XY setup reaches actual upper-viewY576 rather than its assumed
512; that is a position-to-camera setup error, not evidence of rectangular
union failure. Shared-pool stress genuinely reaches15 live actors and483
native refusals in distant views1120/760 and1648/760, with seven actual column
blocks; its assumed ten-block/named-east pending combination rejects. Neither
candidate supplies a demonstrated gameplay defect. Native56 resource scratch
controls positively change2027/6279 actual pixels and match real CGRAM-port
redraws, proving copied data is consumed; the selected resource-specific pixels
remain unused in those masks. A bounded source-pixel query is prepared rather
than repeating unchanged zero-sensitivity comparisons.

For prepared-validation readiness retain the complete feature scope, including
experimental independent cameras, with the expedited functional/human gate in
COOP_HUMAN_VALIDATION_HANDOFF.md. Representative gameplay in both rosters,
private controls/resources and current-build save/load/rollback remain required.
Extra exact pixel/frame parity and exhaustive native cuts are diagnostic unless
they establish an actual functional/determinism failure. Use runnable human
scenarios for visual judgments, complex interactions and rare edge cases;
keep their individual ledger items open until observed. Demonstrated gameplay,
state, input and resource failures still require fixes. No prepared/staged result
counts as delivered acceptance and no release is claimed.

## E188: real Crystal caller refusal completed

Native58 title04ccf2a7ec85bd2cc978ec0bf414166ac07c9e84, engine4237fa3790816d498d1759a7dc73c016c3b155de, EXEe91df53c1a6e82e5580ff942c5d3725d2980911754f674a1acea6ecedcafe601. SERVER batch58-crystal-caller finishes child0 with both fresh/resume completion markers and both rosters. Actual authored checkpoint3/D911 target freezes HP4->3 with reserve1C00->1B00, naturally reaches phase8/static3496,1098 after41 creation/settle updates. Teammate catches land8/retain13/resolved13 atdy-34. Actual creator Up enters native initialized2A/01; during refusal the other rider retains12/resolves12 while42 completed worlds, block updates, parent updates and each controller update remain42. Actual counterpart Fire occupies matching10D8 and independently debits256. Target11/pass2 is captured first attempt in each roster; canonical, composed picture, complete PCM, both576-byte pools, ordinary save and rollback comparisons all pass, with private HP/all18 reserves/team lives unchanged. Reuse E185 helper/rider coverage. WPN-033 closes;243PASS/7I/34U=41open.

The separate batch58-chain-damage job proves the original offensive BA17 overlap and native bossHP32->31 (live2/charged2/retired128), selected-meter mismatches0. It then rejects original casterHP16->8 across its512-world approach before any co-op comparison. That is a reference-fixture health prerequisite, not an observed co-op regression; WPN-021 remains open and goes to the prepared representative weapon scene under the expedited gate. No additional exact-parity matrix is required for human readiness.

## E189: prepared human candidate and representative GUI checks

Private GUI candidate a8814ebd/engine4237, SHA04c133e77dd0eeef45b128990d95dd44e71ff4c578515a513ad44e56857044c0, builds child0; full SDL3/libiconv PE dependency closure verifies. Portable private QA ZIP0500cea6c077b16d3492f2befa963ad79152bc28a86984cd2d58f7c6aa7642a5 has22 entries with no raw ROM, cached ROM path, owner selections/native saves or loading mods. TRACE is enabled only for local human preparation; final release packaging guard remains unchanged.

Actual GUI grounded loads, current saves and20 native Right inputs per seat pass both rosters with HP16/16 and movement isolated to its owner. Actual connected DualSense is assignedP2; physical response/reconnect remains human acceptance. Native59/source5663d0c/engine4237/SHA6271dca0d18d6f02f314e713f43e98e1186a2b1d5caff1f9aedc207ea6b3d5d9 supplies six source-only jobs, all child0/two completion markers. Their12 roster states actually load and round-trip in the frozen GUI: lower roof, initial real Serges platform, unlocked weapons and three native checkpoint route entries. All living HP16/ordinary initialized controls, no held/edge input or continuing native88/8A protection; weapons retain both private28.0 reserves and native charged-arms prerequisite. No shot/hit/ledge/route result is supplied or passed by export.

One bounded corrected mixedXY run proves no first birth in an actual crossed-X/Y gap and one DD54 birth after one full view admits the record. It then rejects its living-actor prerequisite before culling/reentry/second-roster checks. NET-021 remains open; no new co-op defect is claimed and no repeated fixture matrix is required for human readiness. Source-not-staged wind/stun/currents/dual-capture/wrap clauses remain explicitly Deferred, alongside actual-peer and later delivery prerequisites. Five selector bundles retain individual ID/roster/scene notes. E189 is preparation, not acceptance closure:243PASS/7I/34U=41open.

E189 handoff addendum: two actual GUI pre-door sources also pass current save/load in both rosters (stage5/variant4/cp0, living3408/3440,Y447, no intro/parked seat/Hunter flags), bringing GUI masters to16. Selector24scene/roster choices are wired. First package-controls/x-first owner game is open, normal1280x720/audio, paused frame2276 stable across read-only observations; selector starts at bundle5. Final SDL startup has no joystick, so the owner must wake/connect DualSense for the reservedP2 route before Resume. Earlier GUI smoke actually assigned that deviceP2; final physical response/reconnect is not marked passed. No additional acceptance closure.

## E192: Zero clearance, muzzle binding and finite-room presentation

Productionac059f7b6294afcaec3740382056d29d6c668be5 / engine4237fa3790816d498d1759a7dc73c016c3b155de. Native60 title8260f9f6a24a57cb3864455457c932cc690fef12 / EXEfdfa11e837b9d042bb9484e9ca5b80a8201e2aa6f3425fb2e509512e187ceb9c. GUI EXE52a345a8acfd3fe98dfce6f68d258d133356fbc8cf0052309868e0e9c23d5ac6. Simulationdff10e73e17729817dcb4b11b759b58a1e457f49c443961ac414d01c59b66893 / assets5670ff4020763a3e6464d3fda02b5522df2286e1843a3be77a29f472a0b3c160 / context2790 / runtime318583 / cpu72 / qualificationb6adf9ef. No wire-format/pin changes.

Zero low-clearance repair retains native14/B045 while actual standing rows are blocked, supports neutral stop/restart/reverse and lets native standing recovery run once clear. The interpreter retains actual9C70 boundaries; X branches remain original. Native60 focused functional job child0/two markers/seen06: entry1430 and1428/Y1183, eight-neutral VX0, Left escapes1399/1401, Right escapes1448/1446/facing40, eight native recovery updates per branch, no tall blocked body, unchanged uncommanded counterpart, both living/HP/all18 reserves/lives, current ordinary save/load and canonical rollback. Earlier-route positioning bypasses approach only; no controller/velocity/result is seeded after native room admission. True wall-stop cases are not silently qualified.

Muzzle adapter replaces native table bytes before native mirror/sign extension, reusing original X3 offsets at all14 compiled consumers and12 interpreter post-load PCs. It covers shared launches and Chain return/latch/link reads without shifting native body-centered effects. Actual frozen-GUI36 Zero normal launches (all eight specials and Buster, both facings/rosters) start at original pose49(+/-27,-7); four X controls retain(+/-16,-3). Four genuine charged Chains have corrected origins, three real return/retire paths and one early-contact retirement. HP16/16 and the idle player's exact reserves remain; Chain debits256. Both active Chain current saves/loads preserve binding and resources. Existing native X art/private-upload coverage is unchanged; damage/latch/full-flight matrices are not claimed.

Finite-stage gutters use a32px authored edge strip at negative worldX with hardware512-phase alignment; remote source sampling uses the same finite left edge. Fixed story-room backgrounds receive edge extension instead of resolving adjacent rooms; Sigma's original boss-canvas containment remains. Both rosters' actual GUI captures show filled stage edge/contained story gutters. Five matched X-first342x224 images retain native256 pixels with0 differences and full WRAM/VRAM with0 changed bytes; the left-stage gutter changes8342 pixels, story admission/+30 changes4272left/5124right, pre-entry0. Actual P2 route24P1Right+200P2Right retains class68/control3A/fixed3584,272. No inactive-cache claim or artificial result write. Derived post-frame policy fields reset and are not the screenshot oracle.

REL-005/007 remain accepted; VIS-004/ZER-011 close on these actual qualifications. Current246PASS/7I/31U=38open. Human follow-up uses only three prepared retests: naturally stopped roof escape, Zero hand alignment and an already-admitted room edge view. Earlier observations and caveats remain private and unchanged; other acceptance clauses stay open.

## E193: finite left edge during native retry arrival

Production9818b17c253eae6b882c961dea7b1ddf7e89c157 / engine4237fa3790816d498d1759a7dc73c016c3b155de. GUI SHA256 b3f70266c8b5a399699d54f5273d9f323c00821bd93f325753937d66546c73e5; simulation sources c664ac7d87a3712d28825be880c45918231c7e6eb58dcbc4f7667c7e2b19ae8e / qualification d63d2766. Assets, context/runtime/CPU sizes and framework pins are unchanged; no cross-build peer compatibility is claimed.

Actual stage5/variant4 dialogue uses ordinary B edges, then native boss contact reduces HP16->12->8->4->0 and a whole-party retry spends one life2->1. The new source is saved during the resulting native arrival, without assigning death, checkpoint, script or spawn results. Both background streams validate while D1/D2 is4/2 and the image has full brightness; the old stage-edge extension required4/4, exposing a left gutter until control began. Remove only that submode restriction, retaining gameplay-family/BG-mode/camera-edge guards and each layer's native-source validation.

The matched frozen-GUI arrival comparison passes both binaries' current save/load and both living players at HP16 with private reserves retained. Eight matched342x224 captures have zero differences in the native256 image, right gutter, complete WRAM and VRAM. Four visible4/2 captures change only8873 left-gutter pixels; the dark arrival and three4/4 controls are identical. The corrected gutter visibly continues the authored stage edge throughout fade-in. Current246PASS/7I/31U=38open: this repairs a presentation defect and does not close unrelated scene, peer, weapon or final-release clauses.

The new private candidate passes transitive DLL closure. Its verified21-entry QA archive SHA25619a1dcb92d2b6c69869933d808c79645f91e2d612924a8707aa8f69cc6322ade excludes ROMs, native saves, owner settings/keymaps and observations. A single ready-to-watch arrival setup replaces the completed local guide; original observations and prior candidate states remain private. No live owner game is restarted for this update.

## E194: short prepared checks for remaining physical behavior

The existing E193 GUI and package are unchanged. Two current-GUI grounded sources pass ordinary save/load in both rosters, with both living players at HP16, no held input or protection, and their original private reserves. Twelve native P2 Right inputs followed by four neutral updates move only P2 from135 to148 while P1 remains128; restoring the saved source restores both original positions128/135 atY943. These are usable starting points for physical disconnect/reconnect and local roster-transition observations, not physical-input acceptance results.

The private guide now presents two short reconnect questions with the controller hero swapped. It retains original observations/history and shows only the action and expected result. The remaining38 contracts group into25 local gameplay/presentation,4 network/independent-view and9 launcher/controller/release items; hidden state/timing, known code gaps and final package checks remain agent qualification work. Source preparation does not change246PASS/7I/31U=38open.

The earned-machine-ledge preparation is not advertised. Actual native cannon defeats reach count0/DB5F, but the resulting current-GUI source has a fallen partner and is unsuitable for a two-player support observation. This is a rejected starting point, not a co-op ledge verdict; OBJ-008 remains open. Earlier detached original positive samples must not be read as a passing co-op rider case. Disposable preparation runtimes/profiles are cleaned after bounded evidence is retained.

## E195: broad co-op gameplay sessions

REL-006 completes the previously missing physical disconnect/reconnect/released-input qualification in both roster roles, including keyboard isolation after hotplug, alongside retained mapper coverage. Current247PASS/7I/30U=37open. No other item closes merely from preparing a session.

The E193 binary and verified package are unchanged. The private guide groups cooperative stage play, unlocked combined combat, a complete boss encounter/death/retry and real-peer shared/independent-camera play into four sessions with overall verdicts and individual notes. Controller microchecks remain in history. Reconcile the mechanics actually encountered and each caveat rather than applying a blanket acceptance label.

Two existing admitted gameplay sources actually load/save/round-trip in GUIb3f7026. Reversed-roster unlocked combat retains both living heroes atHP16 and nine28.0 meters each; the original Serges encounter retains both living heroes atHP16 and four real full32HP cannons. Both have idle input and no script/protection flags. No new RAM, health, protection, kill, phase, support, victory or retry result is supplied. The complete boss fight replaces further attempts to automate a pre-earned ledge for the human session. Existing verified grounded masters supply ordinary stage play. Online guide launch explicitly returns to normal lobby control without trying a local debug connection; actual peer play remains unverified.

## E196: moving parallax and one-survivor presentation

Camera repaira9a5dda and corpse-palette repair6383e20 integrate as production79c01377bb69d2f9bf499bcd048c13b856e11fb9 / engine4237fa3790816d498d1759a7dc73c016c3b155de. GUI SHA256d1ac163dd8191f453adf04eff5461aa7dc808bff90cece72c046b2d4698bd173; simulation sources5bd0ebd76caba1fc8c4fa021b4ad14c1aad56c9dbd51838b3ea5453aba9376e3 / assets5670ff4020763a3e6464d3fda02b5522df2286e1843a3be77a29f472a0b3c160 / qualification234ec6b8. Context2790/runtime318583/CPU72 and X2RS23/X2CC11 are unchanged.

Thirty-two actual both-seat Right frames put foreground camera45/hscroll43 beyond margin43 while parallax origin22/hscroll21 still needs negative-world extension. The old foreground guard incorrectly disabled both layers. Each validated layer now decides from its own origin, including the analogous independent sampler. Six matched initial/32/64 captures across both rosters retain all131072 WRAM bytes, every native-center pixel and all unaffected margins. At32 exactly1371 pixels per roster change within nativeX0..21; initial/64 whole frames are identical. Actual fixed screenshots show filled sky. No independent-peer acceptance is inferred.

Native extra-corpse phase04 called08:C253 atA6FF, whitening shared colors0300..04FF while a teammate remained alive. Redirect only that extra pass's call toA702, preserving DEC4F/reset3, DEC8B, bursts and the existing final-retry guard. The sole full-team native owner retains its palette ramp. Extra passes already use the supplemental budget, so original world-owner hardware time is retained without adding serialized state.

Actual Serges baseline preparation adjusts only earlier P1 HP/position, then native pit death earns a pre-ramp source. Replaying that identical source in the old GUI reaches240 white colors while Zero remains alive; fixed192-frame progression stays at5, reaches native0C/06/timer0, and retains survivorHP16/private energy/lives2. Early8Right gives7px more progress than exact8-neutral on the genuinely left-moving support; a net-positive-world-X prerequisite was rejected as an invalid oracle. Fixed arena images remain legible. Healthy owner masters separately round-trip in the fixed GUI with both livingHP16, idle/unprotected input and four full32HP cannons; no death/support/retry result is supplied.

Native testa6597b0 / EXE8bf1b41299bca90105a4b9b9c5c42ca5eefcb402c6f6c7f40120b7e33755f7b8 passes the existing focused twelve contact-death cases: both rosters, either first victim and0/10/100 delayed second fatalities. The actual palette-call interval leaves survivor colors unchanged and the sole full-team death still changes them; native bursts/countdown, exactly-one-life retry, body presentation and meaningful rollback remain enforced. Fresh/resume wrapper exits0 and requires both completion markers. The first run stopped on an obsolete6-byte presentation-tail decoder; accounting for the current110-byte owned-platform suffix fixes the test-only reader without changing production format or weakening its assertions. The optional separate orb-pixel observer is not enabled; prior unchanged art qualification is retained.

LIF-011 requalifies after its concrete reopening. Existing REL-015 returns to partial observations pending local retest/later handoff. Current247PASS/7I/30U=37open; no other whole-row acceptance follows from broad combat feedback. Actual netplay remains deferred. Two local smoke retests replace the online/basic-controller flow. Current private QA ZIP8d2af9d426923bd1ae8cbdae8d1603dedaead328e0e5baf758db4bd669621acd verifies21 portable entries/exact GUI and3-PE dependency closure, excluding ROMs, private caches, native saves, owner settings/keymaps and observations. No final release or framework merge is claimed.

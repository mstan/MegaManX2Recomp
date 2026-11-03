# X2 co-op itemized acceptance burndown

Tracking: `beads-8wg.18.4`. Branch: `feat/x2-coop`. As of 2026-11-03.
The [area ledger](COOP_BURNDOWN.md) retains detailed findings/evidence.
The [X1 gotcha crosswalk](COOP_X1_GOTCHAS.md) maps actual reference failures to these IDs.

**348 acceptance items: 140 passed, 208 open**
(24 known implementation gaps; 184 partial/unverified).
These are case counts, not estimated effort or a percentage complete.
No complete campaign acceptance or release-ready package is claimed.

## Counting and evidence rules

- One stable ID names one acceptance contract. Seats/rosters are subcases unless explicitly named; pixels, assertions, builds and receipts do not increase counts.
- Checked means measured evidence for the stated bounded X2 contract. Source similarity, an X1 fix, prepared fixtures and compilation cannot check a gameplay item.
- Open **I** means a known implementation gap. Open **U** includes partial and unverified evidence. Source-backed non-applicability is a recorded disposition, not a gameplay pass; retain the reason and count change. Fixed old baselines and rejected prerequisites are not current gameplay failures.
- General contracts require applicable X-first/Zero-first and seat cases on Windows/Linux. Explicitly named bounded/platform rows carry only their stated scope; partial Windows story permutations remain open.
- Reuse accepted evidence when its code path is unchanged, retaining tested source/binary/host/settings and bypasses. Do not repeat closed checks solely to produce receipts.
- Derive campaign coverage from actual native content/entry tables. Cheats/teleports/earlier progression may prepare cases, but cannot set the tested success flags. Loading a checkpoint or screenshot is not route acceptance.
- Original X3 USA Zero and X2 native weapons are required. Approved X2 HUD/lifecycle scope governs; later X1 elective features and old-state migration are not added automatically.

## Current counts

| Area | Total | Passed | Open | Implementation gap | Partial/unverified |
| --- | ---: | ---: | ---: | ---: | ---: |
| IMP: X3 import and activation | 12 | 11 | 1 | 0 | 1 |
| NAT: Native context, input and ownership | 15 | 12 | 3 | 0 | 3 |
| LIF: Enrollment, withdrawal and restart | 17 | 11 | 6 | 1 | 5 |
| RES: Pickups, progression and personal menus | 16 | 13 | 3 | 0 | 3 |
| VIS: Bodies, native art, HUD and raster behavior | 18 | 10 | 8 | 0 | 8 |
| ZER: Original X3 Zero combat and animations | 28 | 12 | 16 | 9 | 7 |
| WPN: Native X2 weapons and special effects | 33 | 12 | 21 | 0 | 21 |
| DMG: Contact, capture, damage and death | 17 | 5 | 12 | 0 | 12 |
| OBJ: Platforms, solid mechanisms and vehicles | 20 | 7 | 13 | 0 | 13 |
| CAM: Shared and independent camera policy | 16 | 3 | 13 | 5 | 8 |
| SCN: Doors, native scripts and X-specific upgrades | 16 | 8 | 8 | 1 | 7 |
| BOS: Normal boss rewards, mechanics and native rematches | 24 | 16 | 8 | 0 | 8 |
| STY: X-Hunters, final Zero branches and endings | 14 | 2 | 12 | 0 | 12 |
| MAP: Systematic authored campaign routes | 56 | 0 | 56 | 0 | 56 |
| NET: Current-state, rewind, rollback and online play | 30 | 14 | 16 | 8 | 8 |
| REL: Launcher, controls, platforms and delivery | 16 | 4 | 12 | 0 | 12 |
| **Total** | **348** | **140** | **208** | **24** | **184** |

## Next implementation/evaluation queue

VIS-012 is qualified by E11; charged partial-DMA fidelity remains open in VIS-011. E36 qualifies all eight native rematch encounter/result contracts; normal boss pattern coverage and authored routes remain open. Next Zero targets are the existing vehicle presenter for7C..80 and native action42/Shoryuken81..84, not fabricated generic graph aliases.

1. OBJ-013/017/020: finish authored Ride Armor admission, vehicle destruction/pilot death and Chaser terrain/crush/fall/exit. E15 qualifies authored Chaser admission and rider-only brake/dash/fire; E12/E13 Rabbit pilot contracts remain qualified.
2. OBJ-003: authored intro-claw top support/carry remains open. The rejected top-contact prerequisites and detached-stock phase comparison do not establish a co-op carry defect; stop passive waiting/query expansion.
3. SCN-005/014..016: E16-E19 qualify all four normal capsules with X-only contact/grant/demo and preserved counterpart. Leg-capsule withdrawal/safe rejoin also passes. Native fatal/fallen/script variants, Shoryuken acquisition/use and broader character-correct story remain open. E20 resolves ordinary weapon-get recorded demos as source-backed non-applicable to X2.
4. DMG-008/012..016 and CAM-004..007: survivor boss immunity, capture/forces/stun, vertical catch-up and real pits.
5. MAP/BOS/STY: authored routes, remaining bosses/refights, actual X-Hunter parts and endings. Independent online world/camera items require implementation and real peers.

## Acceptance items

### IMP — X3 import and activation

- [x] **IMP-001** (PASS) Import the original X3 USA pack byte-for-byte against the independent frozen X1 extractor. Evidence/gap: E01 X1: G073.
- [x] **IMP-002** (PASS) Validate original body/blade/charge pixels, mirrored RGB15, palettes, bounds and muzzles. Evidence/gap: E01 X1: G031,G036.
- [x] **IMP-003** (PASS) Normalize a copier-header ROM to the same verified source identity and payload. Evidence/gap: E01 X1: G073.
- [x] **IMP-004** (PASS) Reject missing, wrong and truncated ROMs without damaging a previous valid cache. Evidence/gap: E01 X1: G073.
- [x] **IMP-005** (PASS) Reject malformed/incomplete imported packs before use/publication. Evidence/gap: E01 X1: G073.
- [x] **IMP-006** (PASS) Never accept the original source ROM as an output destination. Evidence/gap: E01 X1: G073.
- [x] **IMP-007** (PASS) Failed publication removes its own temporary output and preserves prior source/cache. Evidence/gap: E01 X1: G073.
- [x] **IMP-008** (PASS) The real provider rejects missing/wrong required sources and unsupported Zero variants. Evidence/gap: E02 X1: G073.
- [x] **IMP-009** (PASS) Import trusted assets before frame1 of active co-op in either roster. Evidence/gap: E02 X1: G073.
- [x] **IMP-010** (PASS) Import/reload an X3 source in a non-ASCII path on Windows and Linux. Evidence/gap: E35 uses Japanese and non-BMP filename characters through the real launcher provider, source-hash verification, plugin reset/reload, both configured rosters and actual native gameplay/input. Disposable copied ROM only. X1: G074.
- [x] **IMP-011** (PASS) Disable co-op, detach, and restore original ROM geometry/saber data. Evidence/gap: E02 X1: G001,G035.
- [ ] **IMP-012** (U) Regenerate required caches on a clean installation without development-workspace dependencies. Evidence/gap: Clean-package/cache case remains. X1: G073,G074.

### NAT — Native context, input and ownership

- [x] **NAT-001** (PASS) Run both ordinary controllers through real native entry/epilogue and balanced guest returns. Evidence/gap: E02 X1: G001.
- [x] **NAT-002** (PASS) Project verified X2 body/auxiliary/shot/energy windows without copying shared world pools. Evidence/gap: E02 X1: G005.
- [x] **NAT-003** (PASS) Run the separate native post-enemy terrain pass for P2. Evidence/gap: E02 X1: G014,G016.
- [x] **NAT-004** (PASS) Run owned native charge/projectile/effect loops for each seat and preserve the common return. Evidence/gap: E02 X1: G001,G004.
- [x] **NAT-005** (PASS) Advance scheduler, enemies, world objects and monotonic clocks once per two-player frame. Evidence/gap: E02 X1: G002.
- [x] **NAT-006** (PASS) Match the native configurable action mapper across its12,288 checked cases. Evidence/gap: E02 X1: G003.
- [x] **NAT-007** (PASS) Keep ordinary held/new-press action words private across NMI mapping boundaries. Evidence/gap: E02 X1: G003,G025.
- [x] **NAT-008** (PASS) Keep each firing command and shot-allocation latch private. Evidence/gap: E02 X1: G004.
- [x] **NAT-009** (PASS) Keep verified weapon-owned locks personal while retaining native global script locks. Evidence/gap: E02 X1: G004,G082.
- [x] **NAT-010** (PASS) Select X/original X3 Zero collision geometry whenever the projected character changes. Evidence/gap: E02 X1: G035.
- [x] **NAT-011** (PASS) Capture/restore both contexts transactionally with stable seat/character identity. Evidence/gap: E02 X1: G001,G071.
- [x] **NAT-012** (PASS) Checked native enemy/body contact restores its caller and preserves successful results. Evidence/gap: E02 X1: G006,G016.
- [ ] **NAT-013** (U) Save/load and rollback can interrupt every suspended native controller/object/contact continuation. Evidence/gap: Suspended-pass captures remain. X1: G001,G071.
- [ ] **NAT-014** (U) Native AI/environment helpers apply personal forces without replaying shared AI/timers/allocators. Evidence/gap: E33 adds original class45 height-map support05:87AF for both players while its shared floor actor/height-map generation runs once; actual stage8 return, boss fight/result and rollback pass both rosters/OSes. Other personal forces/mechanisms remain. X1: G002,G011,G064.
- [ ] **NAT-015** (U) Exclude one-shot story/upgrade actors from inappropriate generic contact retries. Evidence/gap: E16 Dr. Light class4D eligibility/contact uses only living X and is excluded from generic retries; other one-shot/story actors remain. X1: G015,G058,G059.

### LIF — Enrollment, withdrawal and restart

- [x] **LIF-001** (PASS) Automatically enroll the counterpart on verified clear ground in either roster. Evidence/gap: E02 X1: G012.
- [ ] **LIF-002** (U) Reject joins at actual spikes, hazards, low ceilings, transient floors and moving supports. Evidence/gap: Authored negative-placement cases remain. X1: G012,G029.
- [x] **LIF-003** (PASS) Stay present at89 eligible Select frames and withdraw at90. Evidence/gap: E02 X1: G046.
- [x] **LIF-004** (PASS) Either seat can withdraw beside its eligible living teammate. Evidence/gap: E02 X1: G046.
- [ ] **LIF-005** (U) Simultaneous requests and dead/dying/offscreen guards never remove the last playable actor. Evidence/gap: Not all negative/simultaneous guards are qualified. X1: G046,G047.
- [x] **LIF-006** (PASS) Voluntary rejoin preserves personal HP, energy and selection without healing either seat. Evidence/gap: E02 X1: G054.
- [x] **LIF-007** (PASS) P1 withdrawal transfers native world/input ownership to living P2. Evidence/gap: E02 X1: G046.
- [ ] **LIF-008** (U) P1 rejoin cannot steal a vehicle pilot's or active native script's ownership. Evidence/gap: Vehicle/script variants remain. X1: G026,G047.
- [x] **LIF-009** (PASS) Start from an absent seat cannot rejoin or take the survivor's menu. Evidence/gap: E35 holds absent Start in actual gameplay and the survivor's native menu; only survivor Start opens/closes it, while absent HP/selection/energy and enrollment stay unchanged. Both absent seats/rosters/OSes pass. X1: G003,G046.
- [x] **LIF-010** (PASS) Select cannot revive a fallen player under the approved X2 policy. Evidence/gap: E02 X1: G047.
- [x] **LIF-011** (PASS) A fallen actor remains out of play while its living teammate continues. Evidence/gap: E02 X1: G048.
- [x] **LIF-012** (PASS) A full team wipe charges exactly one original shared life. Evidence/gap: E02 X1: G052.
- [ ] **LIF-013** (U) Sequential/simultaneous fatalities retain both native death presentations without extra lives. Evidence/gap: E23 pit sound/orb counts, overlapping timers, single-life retry and post-retry control pass both rosters/OSes. E24/E25 original Zero body pixels/placement pass both seats/OSes during survivor play and full-team death, including native Zero ownership and rollback. E26 native X body/upload now passes both seats/OSes, with original-controller overlap/retry/rollback regressions. E29 adds original circle art/emitter colors and full-team composed rollback on both OSes. Direct rendered sequential-fatality overlap and remaining fatal/lock combinations remain open. X1: G052.
- [x] **LIF-014** (PASS) A different-stage native loader adopts fresh living actors in the configured roster. Evidence/gap: E06 X1: G053.
- [x] **LIF-015** (PASS) The checked native team retry safely reenrolls both actors with full HP. Evidence/gap: E02,E03 X1: G053.
- [ ] **LIF-016** (I) Voluntary transport uses original departure/arrival beam art and timing for both characters. Evidence/gap: Voluntary departure/rejoin animation remains unfinished. E21 separately fixes native Zero-owned stage-clear beam-out in both seats/OSes: all seven original X3 poses,60 pixel-matched visible updates per case and actual rollback; this does not close the voluntary contract. X1: G045,G054,G056.
- [ ] **LIF-017** (U) Every stage/checkpoint entry clears stale attacks/pose caches and uses correct native initial weapon selections. Evidence/gap: Partial next-stage/retry evidence; all selection/armor variants remain. X1: G053,G076.

### RES — Pickups, progression and personal menus

- [x] **RES-001** (PASS) A native large health pickup heals only its collector by the original amount. Evidence/gap: E02 X1: G042.
- [x] **RES-002** (PASS) Selected-weapon refill changes only the collector's native energy. Evidence/gap: E02 X1: G042.
- [x] **RES-003** (PASS) Automatic weapon refill chooses/refills only the collector's inventory. Evidence/gap: E02 X1: G042.
- [x] **RES-004** (PASS) Full-health overflow fills shared subtanks without healing an injured partner. Evidence/gap: E02 X1: G042.
- [x] **RES-005** (PASS) A native one-up grants one shared team life. Evidence/gap: E02 X1: G042.
- [x] **RES-006** (PASS) Both seats overlapping a one-up still grant exactly one life. Evidence/gap: E02 X1: G042.
- [ ] **RES-007** (U) Small health and remaining pickup sizes retain native collector amounts/overflow. Evidence/gap: The large-item cases are insufficient. X1: G042.
- [ ] **RES-008** (U) Actual Heart Tank acquisition increases shared maximum HP and updates both actors/HUDs. Evidence/gap: Natural upgrade acquisition remains. X1: G044.
- [ ] **RES-009** (U) Each actual Sub Tank unlock is shared, persistent and usable from either personal menu. Evidence/gap: Consumption is qualified; acquisition remains. X1: G044.
- [x] **RES-010** (PASS) Either living seat owns its original weapon/subtank menu in both rosters. Evidence/gap: E02 X1: G003,G041.
- [x] **RES-011** (PASS) The other seat cannot move the menu owner's cursor or selection. Evidence/gap: E02 X1: G003.
- [x] **RES-012** (PASS) Either menu consumes the common reserve and heals only its owner. Evidence/gap: E02 X1: G042.
- [x] **RES-013** (PASS) Menu close restores the original world anchor and resumes both controllers. Evidence/gap: E02 X1: G056.
- [x] **RES-014** (PASS) Start during original Zero saber opens/closes the native menu and the real attack resumes. Evidence/gap: E02,E07 X1: G003,G082.
- [x] **RES-015** (PASS) An airborne partner stops physics during native refill's collision freeze, then lands normally. Evidence/gap: E28 actual native jump and large-health refill, either collector, both rosters/OSes (8 cases): 33 locked updates with zero movement, suspended12px above the original floor, native landing without penetration, active-refill/release rollback. E27 supplies the production freeze behavior; original pickup descriptor/position/inventory are assisted prerequisites. X1: G043.
- [x] **RES-016** (PASS) Heart/Sub Tank special locks pause both players without false scene transport or stopped death countdowns. Evidence/gap: E27 actual stage1 Heart/stage2 Sub Tank, either living collector seat and either fallen seat, both rosters/OSes (32 cases). All living positions freeze, corpse timers advance through81/89/90 locked updates, native grants complete, lives/status/mode stay correct, actual lock rollback matches. Assisted native loader positions and pit placement bypass traversal/descent only. Ordinary airborne refill/landing and all acquisitions/HUDs remain RES-015/008/009. X1: G043,G044.

### VIS — Bodies, native art, HUD and raster behavior

- [x] **VIS-001** (PASS) Draw original Zero without corrupting X's native body CHR uploads. Evidence/gap: E02 X1: G031.
- [x] **VIS-002** (PASS) Draw native X correctly when he is P2 and Zero is P1. Evidence/gap: E02 X1: G031.
- [x] **VIS-003** (PASS) Buster pixels, opaque coverage and position match an independent detached stock capture. Evidence/gap: E02 X1: G031.
- [x] **VIS-004** (PASS) The36 normal projectile cases retain art/palette/position while the other seat changes weapons. Evidence/gap: E02 X1: G031,G036.
- [x] **VIS-005** (PASS) X keeps his live native charge palette through240 checked frames in each roster. Evidence/gap: E02 X1: G036.
- [x] **VIS-006** (PASS) Keep the approved four HP/weapon columns, original badges and empty buster columns. Evidence/gap: E02 X1: G041.
- [x] **VIS-007** (PASS) Partial/full HP pixels match the native20-case reference. Evidence/gap: E02 X1: G041.
- [x] **VIS-008** (PASS) All eight personal weapon meters/icons match native pixels after real selection changes. Evidence/gap: E02 X1: G041.
- [ ] **VIS-009** (U) Native X armor parts retain art, visibility, priority/alignment through arrivals and pause fades. Evidence/gap: Natural armor acquisition/fades remain. X1: G028,G076.
- [ ] **VIS-010** (U) Dash sparks/flames use original art, follow their creator and survive other-body uploads. Evidence/gap: Target X1's dash CHR/owner failure. X1: G031,G034.
- [ ] **VIS-011** (U) All charged-beam kinds and growth/flight/retirement poses preserve partial DMA/inherited bottom-row tiles. Evidence/gap: Normal shots do not cover this. X1: G032.
- [x] **VIS-012** (PASS) Reused shot slots ignore stale DMA pointers until native animation consumes the new pose request. Evidence/gap: E11; real charged-shot retirement/allocation, both seats/rosters, nine native weapon selections, 12-frame comparison on Windows/Linux. X1: G033.
- [x] **VIS-013** (PASS) Death circles retain original art and emitter colors while the survivor moves. Evidence/gap: E29 original native OAM/VRAM sprites, exact X1 blue-to-red shading for Zero, unchanged X, native queue camera/lag uploads and white death flash. Both seats/rosters/OSes pass256 frames per case,181 moving-survivor frames per Zero case, full-team overlap and actual rollback; six selected composed frames match across OSes. E23 retains all48 allocations/sounds. X1: G031,G052.
- [ ] **VIS-014** (U) Auxiliary/impact/dash/retirement effects stay with their creator through lifecycle exits. Evidence/gap: Selected primary shots only are qualified. X1: G034.
- [ ] **VIS-015** (U) X/Zero overlap follows intended character priority in either roster, preserving transparency/world occlusion. Evidence/gap: Target later X1 overlap fix. X1: G038.
- [ ] **VIS-016** (U) Authored stage sprite-priority changes reach the partner on the same frame. Evidence/gap: Initial copied priority is insufficient. X1: G037.
- [ ] **VIS-017** (U) Both existing raster implementations remain correct and fall back safely after partial capture failure. Evidence/gap: Other renderer/fallback remains. X1: G070,G077.
- [ ] **VIS-018** (U) Hidden/offscreen OAM, wrapping coordinates and large sprites cannot leak into wide/independent views. Evidence/gap: Broader OAM/view cases remain. X1: G039.

### ZER — Original X3 Zero combat and animations

- [x] **ZER-001** (PASS) Validate100 exact graphs,20 X3 X/Zero correspondences and landing70-to7E's original terminal hold. Evidence/gap: E01,E03 X1: G030.
- [x] **ZER-002** (PASS) Keep valid original animation through checked run/dash/jump/turn/air-fire routes in both rosters. Evidence/gap: E02 X1: G029,G030.
- [x] **ZER-003** (PASS) Reach original saber charge at201 held gameplay frames. Evidence/gap: E02 X1: G030.
- [x] **ZER-004** (PASS) Emit/recover the first ground burst at native8/18 timing. Evidence/gap: E02 X1: G030.
- [x] **ZER-005** (PASS) Emit/recover the second ground burst at native10/29 timing. Evidence/gap: E02 X1: G030.
- [x] **ZER-006** (PASS) Run original44-tick saber and real-enemy hit ownership/damage at frame7. Evidence/gap: E02 X1: G008,G082.
- [x] **ZER-007** (PASS) Preserve checked airborne first-burst timing and the native jump arc. Evidence/gap: E04 X1: G030.
- [x] **ZER-008** (PASS) Preserve checked airborne combo timing for the second burst. Evidence/gap: E04 X1: G030.
- [x] **ZER-009** (PASS) Use original air body/blade art and recover native landing deterministically. Evidence/gap: E03,E04 X1: G030.
- [ ] **ZER-010** (U) Keep held charge through eligible native jump/landing recovery. Evidence/gap: A valid landing pose alone is insufficient. X1: G030.
- [ ] **ZER-011** (U) Dash through a real low passage without forcing an invalid standing shape. Evidence/gap: Both stage1 corridor searches were rejected prerequisites. X1: G029.
- [ ] **ZER-012** (U) Original charge/beam/saber/movement sounds have correct owner, phase and spatial position. Evidence/gap: Audio fidelity remains. X1: G034,G082.
- [x] **ZER-013** (PASS) Identify native player sequence79 and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: E34 explicitly adapts original Zero30 forward burst, following X1 Hadouken presentation precedent. Native X2 events/timing and imported X3 records remain original. Both seats/facings/OSes pass original pose pixels and actual composed rollback. X1: G029,G030,G035.
- [x] **ZER-014** (PASS) Identify native player sequence7A and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: E34 explicitly adapts original Zero34 recovery, following X1 Hadouken presentation precedent. Native X2 events/timing and imported X3 records remain original. Both seats/facings/OSes pass original pose pixels and actual composed rollback. X1: G029,G030,G035.
- [x] **ZER-015** (PASS) Identify native player sequence7B and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: E30 identifies the native bike graph (intro request08:A8E1). Its original X2 animation drives the bike; the existing vehicle presenter uses original imported Zero idle helmet/shoulders because X3 has no authored bike graph. Both OSes pass523 native rider references,523 Zero rider/150 original jump samples, restored OAM, actual composed rollback and identical691-frame native arrival. E15 plus current both-seat/roster Chaser regressions retain original pilot pixels with zero alignment error. The strict generic graph map remains121; this explicit vehicle path is handled without inventing an unrelated graph alias. X1: G029,G030,G035.
- [ ] **ZER-016** (I) Identify native player sequence7C and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-017** (I) Identify native player sequence7D and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-018** (I) Identify native player sequence7E and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-019** (I) Identify native player sequence7F and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-020** (I) Identify native player sequence80 and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-021** (I) Identify native player sequence81 and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-022** (I) Identify native player sequence82 and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-023** (I) Identify native player sequence83 and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-024** (I) Identify native player sequence84 and qualify original X3 Zero graph/pose behavior in both seats. Evidence/gap: Explicit unmapped X2 animation; no guessed pose accepted. X1: G029,G030,G035.
- [ ] **ZER-025** (U) A wall-stopped Zero slide resumes when its held direction becomes legal. Evidence/gap: Target stopped-slide regression. X1: G081.
- [ ] **ZER-026** (U) Moving/wall-stopped slide turnaround restores correct facing and signed native dash speed. Evidence/gap: Target X1 turnaround failures. X1: G029,G081.
- [ ] **ZER-027** (U) Hurt/stagger retains or cancels charge exactly as the original native contract requires. Evidence/gap: Hurt/charge response remains. X1: G030,G081.
- [ ] **ZER-028** (U) Original saber/buster cannot fire through native capture/script/death/menu/stage-clear locks. Evidence/gap: Active-saber Start is not every fire-lock state. X1: G082.

### WPN — Native X2 weapons and special effects

- [x] **WPN-001** (PASS) Native busters create/move their own shots without consuming the other pool/firing command. Evidence/gap: E02 X1: G004.
- [ ] **WPN-002** (U) Simultaneous full-charge native busters retain all short-upload/growth/flight poses. Evidence/gap: Normal buster samples are insufficient. X1: G032.
- [ ] **WPN-003** (U) Hit, immune, reflected and blocked shots preserve the native first-contact opportunity. Evidence/gap: Explicit native response cases remain. X1: G007.
- [ ] **WPN-004** (U) Shot pool exhaustion/retirement/reallocation cannot starve or resurrect the other player's attacks. Evidence/gap: Pool-pressure lifecycle remains. X1: G004,G033.
- [x] **WPN-005** (PASS) Crystal Hunter: normal selection/fire spends only shooter energy and retains shared unlock bits. Evidence/gap: E02 X1: G004,G005.
- [ ] **WPN-006** (U) Crystal Hunter: charged timing, damage, geometry, art/palette and cancellation match native. Evidence/gap: Charged/auxiliary fidelity remains. X1: G008,G031,G032.
- [ ] **WPN-007** (U) Crystal Hunter: Staggered charged time effects share one native cadence without alternating permanent freeze. Evidence/gap: Authored special interaction/coexistence remains. X1: G008,G011,G023.
- [x] **WPN-008** (PASS) Bubble Splash: normal selection/fire spends only shooter energy and retains shared unlock bits. Evidence/gap: E02 X1: G004,G005.
- [ ] **WPN-009** (U) Bubble Splash: charged timing, damage, geometry, art/palette and cancellation match native. Evidence/gap: Charged/auxiliary fidelity remains. X1: G008,G031,G032.
- [ ] **WPN-010** (U) Bubble Splash: Native orbit/shield effects stay around their creator with correct contact/duration. Evidence/gap: Authored special interaction/coexistence remains. X1: G008,G011,G023.
- [x] **WPN-011** (PASS) Silk Shot: normal selection/fire spends only shooter energy and retains shared unlock bits. Evidence/gap: E02 X1: G004,G005.
- [ ] **WPN-012** (U) Silk Shot: charged timing, damage, geometry, art/palette and cancellation match native. Evidence/gap: Charged/auxiliary fidelity remains. X1: G008,G031,G032.
- [ ] **WPN-013** (U) Silk Shot: Debris/pull/pickup interactions preserve creator/collector ownership and one world update. Evidence/gap: Authored special interaction/coexistence remains. X1: G008,G011,G023.
- [x] **WPN-014** (PASS) Spin Wheel: normal selection/fire spends only shooter energy and retains shared unlock bits. Evidence/gap: E02 X1: G004,G005.
- [ ] **WPN-015** (U) Spin Wheel: charged timing, damage, geometry, art/palette and cancellation match native. Evidence/gap: Charged/auxiliary fidelity remains. X1: G008,G031,G032.
- [ ] **WPN-016** (U) Spin Wheel: Native terrain/block destruction, contact and retirement run once. Evidence/gap: Authored special interaction/coexistence remains. X1: G008,G011,G023.
- [x] **WPN-017** (PASS) Sonic Slicer: normal selection/fire spends only shooter energy and retains shared unlock bits. Evidence/gap: E02 X1: G004,G005.
- [ ] **WPN-018** (U) Sonic Slicer: charged timing, damage, geometry, art/palette and cancellation match native. Evidence/gap: Charged/auxiliary fidelity remains. X1: G008,G031,G032.
- [ ] **WPN-019** (U) Sonic Slicer: Native wall/terrain reactions and split shots retain shooter ownership. Evidence/gap: Authored special interaction/coexistence remains. X1: G008,G011,G023.
- [x] **WPN-020** (PASS) Strike Chain: normal selection/fire spends only shooter energy and retains shared unlock bits. Evidence/gap: E02 X1: G004,G005.
- [ ] **WPN-021** (U) Strike Chain: charged timing, damage, geometry, art/palette and cancellation match native. Evidence/gap: Charged/auxiliary fidelity remains. X1: G008,G031,G032.
- [ ] **WPN-022** (U) Strike Chain: A latched chain moves/locks only its creator and releases on contact/hurt/withdrawal. Evidence/gap: Authored special interaction/coexistence remains. X1: G008,G011,G023.
- [x] **WPN-023** (PASS) Speed Burner: normal selection/fire spends only shooter energy and retains shared unlock bits. Evidence/gap: E02 X1: G004,G005.
- [ ] **WPN-024** (U) Speed Burner: charged timing, damage, geometry, art/palette and cancellation match native. Evidence/gap: Charged/auxiliary fidelity remains. X1: G008,G031,G032.
- [ ] **WPN-025** (U) Speed Burner: Charged movement, collision, trails and cancellation affect only the appropriate actor. Evidence/gap: Authored special interaction/coexistence remains. X1: G008,G011,G023.
- [x] **WPN-026** (PASS) Magnet Mine: normal selection/fire spends only shooter energy and retains shared unlock bits. Evidence/gap: E02 X1: G004,G005.
- [ ] **WPN-027** (U) Magnet Mine: charged timing, damage, geometry, art/palette and cancellation match native. Evidence/gap: Charged/auxiliary fidelity remains. X1: G008,G031,G032.
- [ ] **WPN-028** (U) Magnet Mine: Remote control/detonation and native terrain/enemy interactions use creator input/state. Evidence/gap: Authored special interaction/coexistence remains. X1: G008,G011,G023.
- [x] **WPN-029** (PASS) Giga Crush energy/availability obeys the personal/shared-upgrade contract. Evidence/gap: E31 captures the ninth native word1FCA/1FCB with private charge/shared high inventory bits. Baseline one native grenade charges both actors; fixed both seats/rosters/OSes (8 cases) gain exactly0400 only in the recipient while both retainC000 availability bits. Original projectile initialization/contact/charge, active rollback and current-state/core/orb/component gates pass. Body-armor/unlock/spawn descriptor are assisted prerequisites; casting, input, world damage, art/audio remain WPN-030..032. X1: G005.
- [x] **WPN-030** (PASS) Giga Crush consumes energy and blocks only the appropriate native input. Evidence/gap: E32 fixes the caster being parked by its own world hold and reserves an already-queued Giga request before another seat can spend charge. Both OSes pass24 co-op casts (both rosters/seats,04/05 cost branches and simultaneous requests) plus4 original single-player cost references. Only the caster empties its full meter; the waiting seat retains its full charge and can cast with fresh Fire afterward. Native hold blocks counterpart movement/fire, both controls return, insufficient charge cannot borrow, and active/returned rollback plus core/pickup-lock regressions pass. Damage/boss response and presentation remain WPN-031/032. X1: G004,G082.
- [x] **WPN-031** (PASS) Giga Crush damages the shared world once and retains native boss response. Evidence/gap: E33 compares144 actual casts (36 original references,108 co-op) across a native enemy and all eight normal bosses, both rosters/casters, simultaneous requests and Windows/Linux. Terminal HP, sampled HP decreases and retirement match each original prerequisite; native1/2/0-HP boss responses are retained. One effect runs and active/result rollback passes. Shared AI/scheduler loops are unchanged and never replayed; only the original class45 floor lookup is additionally applied to the counterpart. Full campaign/fortress/other boss-phase coverage remains in MAP/BOS/STY. X1: G002,G008.
- [ ] **WPN-032** (U) Giga Crush presentation/audio/current-state replay works in both roster assignments. Evidence/gap: E34 qualifies original Zero body art and actual composed rollback in both seats/facings/OSes; E35 retains one native original/co-op phase/audio pair with the two Giga commands each written/applied/read once. One repeated-radius/frame difference and an extra pre-effect09 command remain explicit; broader native effect/audio fidelity is unqualified. X1: G031,G071.

- [ ] **WPN-033** (U) Applicable native X2 friendly projectiles that test/move a player retain their creator/actual riders, support flags and standing pose without replaying the projectile world update. Evidence/gap: Resolve native callers; if none exist, record source-backed non-applicability rather than porting an X1 ice sled. X1: G002,G023.

### DMG — Contact, capture, damage and death

- [x] **DMG-001** (PASS) Real native enemy contact damages only the overlapping seat in checked class17 cases. Evidence/gap: E02 X1: G006.
- [x] **DMG-002** (PASS) Both seats damage original normal-stage boss parents in qualified reward fixtures. Evidence/gap: E06 X1: G006,G008.
- [ ] **DMG-003** (U) Player shots, original Zero beams and saber cannot damage the teammate. Evidence/gap: Dedicated complete friendly-fire qualification remains. X1: G006,G008.
- [ ] **DMG-004** (U) Overlapping players independently walk/jump/dash without player-to-player blocking. Evidence/gap: Overlap prerequisites alone are insufficient. X1: G006.
- [ ] **DMG-005** (U) Each hurt actor retains native immunity/knockback/flicker, including after the other seat dies. Evidence/gap: Target X1 hurt-protection regression. X1: G049,G079.
- [x] **DMG-006** (PASS) A real fatal enemy contact hands ordinary control to the survivor without a life charge. Evidence/gap: E02 X1: G048.
- [ ] **DMG-008** (U) A survivor keeps damaging bosses across teammate death without permanent player-dead immunity. Evidence/gap: Generic enemy survival does not prove this boss-tail hazard. X1: G048,G079.
- [x] **DMG-009** (PASS) Either actual pit fatality follows the native level-bottom zone while its survivor continues. Evidence/gap: E22 original and either co-op victim reach fatal HP0 at update44/Y800; both rosters/OSes preserve survivor movement/lives, reject Select revival and match actual rollback. Death sounds/orbs remain DMG-010. X1: G051,G052.
- [x] **DMG-010** (PASS) Sequential/overlapping pit deaths retain both sounds/orbs and spend one retry life. Evidence/gap: E23 both first victims, delays0/10/100, both rosters/OSes: each emits one native sound/all48 orbs, one life spent, both regain control after native retry, overlapping-state rollback matches. Death-body art and emitter colors remain LIF-013/VIS-013. X1: G052.
- [ ] **DMG-011** (U) Spikes/crush/head-only contact use actual character collision geometry in either seat. Evidence/gap: Native Zero head-height/probe case remains. X1: G035,G051.
- [ ] **DMG-012** (U) Ground shock/stun affects each eligible grounded body and releases both on the native countdown. Evidence/gap: Authored X2 stun remains. X1: G013.
- [ ] **DMG-013** (U) Native wind obeys each body's facing/height and advances the source timer once. Evidence/gap: Authored X2 force remains. X1: G002,G011.
- [ ] **DMG-014** (U) Water/current/vortex/conveyor forces affect eligible bodies without replaying world updates. Evidence/gap: Native force and arrival/in-play flags remain. X1: G011,G012.
- [ ] **DMG-015** (U) A native capture pins/releases only its victim and retains ownership as the partner approaches. Evidence/gap: X2 capture-handler qualification remains. X1: G009.
- [ ] **DMG-016** (U) Two capture objects retain different victims; destroying one releases only its own captive. Evidence/gap: Multiple-victim case remains. X1: G009,G010.
- [ ] **DMG-017** (U) Two attackers share native enemy HP/immunity/hit history without duplicate responses. Evidence/gap: Sequential damage is insufficient. X1: G007,G008.
- [ ] **DMG-018** (U) Real Zero final hits advance native boss defeat scripts without undead zero-HP states. Evidence/gap: Preserve native transformations/scripted HP restoration. X1: G050.

### OBJ — Platforms, solid mechanisms and vehicles

- [x] **OBJ-001** (PASS) Checked type2C support carries both/either/sole riders by native delta and leaves non-riders stationary. Evidence/gap: E02; seeded descriptor, not authored placement. X1: G014,G018.
- [x] **OBJ-002** (PASS) Spawned intro item3 claws block both/either sole seat through native side contact and one world update. Evidence/gap: E02; authored side-contact checkpoint. X1: G002,G021.
- [ ] **OBJ-003** (U) An actual intro claw supports/carries each top rider, proving in-range contact and motion rather than map-floor height. Evidence/gap: Earlier height-only probe was not accepted. X1: G014,G015,G016.
- [ ] **OBJ-004** (U) Actual collapsing/slab/drop frames carry both riders on the same tick without native task/return corruption. Evidence/gap: X1 one-frame drop/panic regression target. X1: G001,G020.
- [ ] **OBJ-005** (U) Every actual rising/falling/flying support class accepts natural landings, including late classes. Evidence/gap: One helper/type is insufficient. X1: G015,G019.
- [ ] **OBJ-006** (U) Custom elevators keep independent boarding/rider latches. Evidence/gap: Authored caller qualification remains. X1: G014,G019.
- [ ] **OBJ-007** (U) Carry reaches each actual rider before camera reads and never moves a non-rider. Evidence/gap: Authored timing/ledge cases remain. X1: G017,G018.
- [ ] **OBJ-008** (U) Applicable standable X2 boss/enemy bodies support and carry actual riders. Evidence/gap: Resolve/test actual X2 callers. X1: G014,G019.
- [ ] **OBJ-009** (U) All authored crates/canisters/columns/scrap-like solids stop both bodies at native boundaries. Evidence/gap: Intro item3 sides are insufficient. X1: G021.
- [ ] **OBJ-010** (U) Native sensors/turrets retain the actual tripper for their delayed target response. Evidence/gap: Resolve/test actual X2 sensor callers. X1: G022.
- [ ] **OBJ-011** (U) Applicable bounce/jump mechanisms retain their triggering seat and ignore nearby non-riders. Evidence/gap: Resolve/test authored mechanisms. X1: G011,G014.
- [ ] **OBJ-012** (U) Returns onto conveyors/moving floors use native support and resume normal motion. Evidence/gap: Static joins/generic air return are insufficient. X1: G012,G045.
- [ ] **OBJ-013** (U) Either seat/character boards empty Ride Armor with correct native priority and pilot ownership. Evidence/gap: E12 seeded native Rabbit boards either seat in26 frames, preserves simultaneous P1 priority and P2-only ownership; authored placement/admission remains. X1: G024.
- [x] **OBJ-014** (PASS) P2 pilot receives independent newly pressed jump/dash/punch, beyond held horizontal movement. Evidence/gap: E12 actual native jump, dash movement, pilot-owned punch attack box and active rollback; both seats/rosters on Windows/Linux. X1: G003,G025.
- [x] **OBJ-015** (PASS) P1 rejoin cannot take an occupied P2 armor's controls/projection/camera. Evidence/gap: E12/E13 retain P1 HP5/energy7 and P2 projection/controls/anchor1; stationary P1=217 while P2 drives240 to272 and native camera follows112 to144 within its bounds, both rosters/OSes. X1: G026.
- [x] **OBJ-016** (PASS) Select cannot withdraw a pilot; rejected requests leave native pilot input running. Evidence/gap: E12 all eight cases per OS remain mounted after100 actual native controller updates of Select, then drive272 to230; both seats/rosters. X1: G027.
- [ ] **OBJ-017** (U) Vehicle exit/destruction/pilot death preserve inventory and correct survivor/team lives. Evidence/gap: E14 native Up+B first departure matches detached original on update2 with HP5/energy7/lives2 and actual rollback, both seats/rosters/OSes; destruction, pilot death and survivor variants remain. X1: G024,G027.
- [x] **OBJ-018** (PASS) Pilot art/facing/cockpit/helmet alignment follows the native vehicle in either roster. Evidence/gap: E13 original X3 helmet/shoulders, native Rabbit head layouts including split punch tiles, both seats/rosters/facings on Windows/Linux;868 Zero samples per OS match native X OAM reference with zero measured position error and identical original source pixels/facing. Native X armor acquisition remains VIS-009. X1: G028.
- [x] **OBJ-019** (PASS) Ride Chaser admission and rider-only steering/dash/fire work for either seat. Evidence/gap: E15 authored stage7/checkpoint1 bike, both seats/rosters on Windows/Linux; native occupied saddle and actual seat anchor, other-seat inputs match neutral, rider-only brake/boost and moving class24 Fire with private native attack boxes/pixels, actual rollback. Native bike composed visibility and original Zero rider art also qualify. Route/terrain/exit remain OBJ-020. X1: G024,G025.
- [ ] **OBJ-020** (U) Ride Chaser terrain/crush/fall/exit retain native collision, resources and safe return. Evidence/gap: Actual vehicle route remains. X1: G017,G027,G051.

### CAM — Shared and independent camera policy

- [x] **CAM-001** (PASS) Checked unified horizontal tether/camera keeps both visible and scrolls when both advance. Evidence/gap: E02 X1: G057.
- [ ] **CAM-002** (U) Odd midpoints round toward the world actor without direction-dependent pixel jitter. Evidence/gap: Formula exists; explicit odd-coordinate behavior remains. X1: G057.
- [x] **CAM-003** (PASS) Viewport-margin restore reproduces the checked native future across a stage change. Evidence/gap: E09 X1: G068.
- [ ] **CAM-004** (I) Either living actor left below the shared camera over real floor catches up safely, without healing/death. Evidence/gap: General vertical catch-up remains. X1: G057.
- [ ] **CAM-005** (U) True pits remain lethal; offscreen position alone must not cause rescue. Evidence/gap: Native level-bottom/floor distinction remains. X1: G051,G057.
- [ ] **CAM-006** (U) Shafts/forced scrolls/mixed upper-lower routes retain native limits and both actors' eligibility. Evidence/gap: Actual vertical campaign cases remain. X1: G055,G068.
- [ ] **CAM-007** (U) Same-stage checkpoint retry rearms native/wide scans and required encounter records. Evidence/gap: X1 stale wide-cursor regression target. X1: G061.
- [ ] **CAM-008** (U) Widened activation/culling retains native mechanisms/collected flags and finite pools across stages. Evidence/gap: Broader authored cases remain. X1: G060,G063,G065.
- [x] **CAM-009** (PASS) The qualified21:9 stage2 frontier cannot consume boss23 before its native door trigger. Evidence/gap: E05,E07 X1: G060.
- [ ] **CAM-010** (U) All other supported widths retain scripted-record timing, including Zero/fortress entrances. Evidence/gap: One21:9 checkpoint is insufficient. X1: G060,G074.
- [ ] **CAM-011** (U) Weather/subscreen layers cover the viewport with native center pixels, phases and HUD occlusion intact. Evidence/gap: Later X1 blizzard/X2 weather target. X1: G040.
- [ ] **CAM-012** (U) Map wraps move stored partner coordinates and camera history on the same native frame. Evidence/gap: Never interpret a stale pre-wrap body as a pit target. X1: G068.
- [ ] **CAM-013** (I) Experimental online views use the agreed session seat's authored view without the couch tether. Evidence/gap: Independent camera implementation remains. X1: G062.
- [ ] **CAM-014** (I) A remote entrant adopts current/previous camera origin and limits before scripted anchor transfer. Evidence/gap: Target X1 Sigma shaft fix6faeb10. X1: G055,G068.
- [ ] **CAM-015** (I) Independent views retain native stationary-body pans in both directions through encounter release. Evidence/gap: Target X1 pan fixbdc843a. X1: G069.
- [ ] **CAM-016** (I) Restoring/enabling a view retains its rollback-owned pan/bounds history. Evidence/gap: Target latest X1 fix7592a20. X1: G068,G069.

### SCN — Doors, native scripts and X-specific upgrades

- [x] **SCN-001** (PASS) Stage2 door accepts either entrant with both alive or either withdrawn/fallen teammate, both rosters. Evidence/gap: E05;12 native cases per OS. X1: G045,G055.
- [x] **SCN-002** (PASS) Stage8 P2-owned door visibly returns the living airborne partner retaining HP5/energy7. Evidence/gap: E05 return/resource scope; E33 fixes the missing counterpart support on class45 height-map floor that otherwise kills the returned player24 frames later. Both rosters/OSes now survive arrival and complete real boss damage, defeat, original reward and next-stage checks. X1: G045,G056.
- [x] **SCN-003** (PASS) Actual rollback preserves stage2 door and stage8 parked/returned ownership/resources/physics. Evidence/gap: E05 X1: G056,G071.
- [ ] **SCN-004** (I) Scripted counterpart transport renders original departure/arrival beams rather than park/pop. Evidence/gap: Visible beam transition remains unfinished. X1: G045,G054.
- [ ] **SCN-005** (U) X-specific story/capsule allocation and contact use eligible X, including when Zero owns the world/camera. Evidence/gap: E16 actual leg capsule follows eligible X under either world owner; broader X-specific story/final-Zero ownership remains. X1: G058,G059.
- [ ] **SCN-006** (U) Other normal/fortress doors work for either entrant and sole/fallen variants without revival. Evidence/gap: Named checkpoints only are qualified. X1: G045,G055.
- [ ] **SCN-007** (U) Every miniboss admits/releases its native camera/encounter without a trapped room or duplicate controller. Evidence/gap: Target X1 miniboss-camera reports. X1: G060,G067.
- [x] **SCN-008** (PASS) Original stage0 scripted arrival completes naturally in691 frames before safe counterpart enrollment. Evidence/gap: E02 X1: G053,G060.
- [ ] **SCN-009** (U) Complete intro boss/stage events and actual next-stage transition run once with both/sole rosters. Evidence/gap: Arrival is not intro completion. X1: G002,G059.
- [x] **SCN-010** (PASS) Acquire native leg capsule through original X-specific contact/grant/demo, preserving the counterpart. Evidence/gap: E16 actual authored class4D in stage7, both rosters on Windows/Linux; Zero-only contact stays idle, X grants bit08 and completes the original652-update demonstration to7014/4831 despite opposing input, with actual rollback. Living Zero returns7046/4831 HP5/energy7, X retains ownership. Traversal/initial positioning are assisted, not route acceptance; unavailable-X/death cases remain SCN-016. X1: G045,G058.
- [x] **SCN-011** (PASS) Acquire native arm capsule through original X-specific contact/grant/demo, preserving the counterpart. Evidence/gap: E17 actual stage8 class4D, both rosters on Windows/Linux; Zero-only contact stays waiting, X grants bit02 and matches the original814-update recorded demo to1439/687 despite opposing input. Actual rollback passes; living Zero returns1375/687 HP5/energy7 and X owns the world. Native checkpoint positions/camera bound and pod placement bypass traversal only; absence/death/other streams remain separate. X1: G045,G058.
- [x] **SCN-012** (PASS) Acquire native body capsule through original X-specific contact/grant/demo, preserving the counterpart. Evidence/gap: E18 actual stage1 class4D, both rosters on Windows/Linux: Zero-only contact stays waiting, X grants bit04 and matches the original765-update recorded demo to1551/1183 despite opposing input. Actual rollback passes; living Zero returns1519/1183 HP5/energy7 and X owns the world. Native checkpoint positions/Y-bound and pod placement bypass traversal only; absence/death remain separate. X1: G045,G058.
- [x] **SCN-013** (PASS) Acquire native head capsule through original X-specific contact/grant/demo, preserving the counterpart. Evidence/gap: E19 original/native stage6 class4D comparison and both co-op rosters on Windows/Linux grant bit01 and match all54 native command entries/hash75c4d49b3befd619, real terminator and3744/1441 endpoint. Zero-only contact stays waiting; actual rollback passes and living Zero returns3776/1455 HP5/energy7 under X ownership. Display counts602 original versus611/612 co-op remain timing observations for REL-012. Checkpoint/pod positions bypass traversal only. X1: G035,G045,G058.
- [ ] **SCN-014** (U) Acquire/use native Shoryuken without assigning an X-only grant/script to the wrong character. Evidence/gap: Secret-upgrade actor semantics remain. X1: G035,G058,G059.
- [ ] **SCN-015** (U) Capsule and weapon-get recorded demos own native pools/mapping until their real terminator, then return beside the final endpoint. Evidence/gap: E16-E19 all four normal capsule demos retain native1F63 input/pools through the actual29:9679 terminator and return the partner beside the final endpoint; secret-capsule handling remains. E20 ordinary X2 weapon-get recorded demos are source-backed non-applicable: the common stage-clear handler goes directly to native password; both rosters/OSes match their detached reference password pixels and actual rollback/continuation. X1: G044,G045,G080.
- [ ] **SCN-016** (U) Death/withdrawal during scripts and unavailable-X cases cannot softlock, grant wrong roles or revive fallen actors. Evidence/gap: E16 both seats resist Select during the652-update movie. Real90-update X withdrawal,120 Zero-only contact updates without dialogue/grant/forced return, safe Select rejoin and actual capsule reuse pass both rosters on Windows/Linux; native fallen-X/death/interruption variants remain. X1: G047,G056,G058,G059.

### BOS — Normal boss rewards, mechanics and native rematches

- [x] **BOS-001** (PASS) Normal stage1, parent3B to4B: both-seat damage, P2 real kill, stock award/lives/result, different native loader and both actors selecting the earned weapon. Evidence/gap: E06: stage1-complete{,-linux}.log; positive-HP assist except stage1 full multi-form fight. X1: G008,G050,G053.
- [ ] **BOS-002** (U) Normal stage1: all original boss phases/attacks/weaknesses, captures/environment and either survivor remain correct. Evidence/gap: Reward checkpoints are not full boss mechanics. X1: G009,G011,G013,G048,G049,G050.
- [x] **BOS-003** (PASS) Normal stage2, parent23: both-seat damage, P2 real kill, stock award/lives/result, different native loader and both actors selecting the earned weapon. Evidence/gap: E06: story-result-flow.log/story-linux.log; positive-HP assist except stage1 full multi-form fight. X1: G008,G050,G053.
- [ ] **BOS-004** (U) Normal stage2: all original boss phases/attacks/weaknesses, captures/environment and either survivor remain correct. Evidence/gap: Reward checkpoints are not full boss mechanics. X1: G009,G011,G013,G048,G049,G050.
- [x] **BOS-005** (PASS) Normal stage3, parent1E/sub0: both-seat damage, P2 real kill, stock award/lives/result, different native loader and both actors selecting the earned weapon. Evidence/gap: E06: stage3-transfer-{windows,linux}.log; positive-HP assist except stage1 full multi-form fight. X1: G008,G050,G053.
- [ ] **BOS-006** (U) Normal stage3: all original boss phases/attacks/weaknesses, captures/environment and either survivor remain correct. Evidence/gap: Reward checkpoints are not full boss mechanics. X1: G009,G011,G013,G048,G049,G050.
- [x] **BOS-007** (PASS) Normal stage4, parent38/sub0: both-seat damage, P2 real kill, stock award/lives/result, different native loader and both actors selecting the earned weapon. Evidence/gap: E06: stage4-boss{,-linux}.log; positive-HP assist except stage1 full multi-form fight. X1: G008,G050,G053.
- [ ] **BOS-008** (U) Normal stage4: all original boss phases/attacks/weaknesses, captures/environment and either survivor remain correct. Evidence/gap: Reward checkpoints are not full boss mechanics. X1: G009,G011,G013,G048,G049,G050.
- [x] **BOS-009** (PASS) Normal stage5, parent34/sub0: both-seat damage, P2 real kill, stock award/lives/result, different native loader and both actors selecting the earned weapon. Evidence/gap: E06: stage5-boss{,-linux}.log; positive-HP assist except stage1 full multi-form fight. X1: G008,G050,G053.
- [ ] **BOS-010** (U) Normal stage5: all original boss phases/attacks/weaknesses, captures/environment and either survivor remain correct. Evidence/gap: Reward checkpoints are not full boss mechanics. X1: G009,G011,G013,G048,G049,G050.
- [x] **BOS-011** (PASS) Normal stage6, parent1D/sub0: both-seat damage, P2 real kill, stock award/lives/result, different native loader and both actors selecting the earned weapon. Evidence/gap: E06: stage6-intro.log/stage6-focus-linux.log; positive-HP assist except stage1 full multi-form fight. X1: G008,G050,G053.
- [ ] **BOS-012** (U) Normal stage6: all original boss phases/attacks/weaknesses, captures/environment and either survivor remain correct. Evidence/gap: Reward checkpoints are not full boss mechanics. X1: G009,G011,G013,G048,G049,G050.
- [x] **BOS-013** (PASS) Normal stage7, parent35/sub0: both-seat damage, P2 real kill, stock award/lives/result, different native loader and both actors selecting the earned weapon. Evidence/gap: E06: stage7-approach-{windows,linux}.log; positive-HP assist except stage1 full multi-form fight. X1: G008,G050,G053.
- [ ] **BOS-014** (U) Normal stage7: all original boss phases/attacks/weaknesses, captures/environment and either survivor remain correct. Evidence/gap: Reward checkpoints are not full boss mechanics. X1: G009,G011,G013,G048,G049,G050.
- [x] **BOS-015** (PASS) Normal stage8, parent3C/sub0: both-seat damage, P2 real kill, stock award/lives/result, different native loader and both actors selecting the earned weapon. Evidence/gap: E06: stage8-air-resources-{windows,linux,deck}.log; positive-HP assist except stage1 full multi-form fight. X1: G008,G050,G053.
- [ ] **BOS-016** (U) Normal stage8: all original boss phases/attacks/weaknesses, captures/environment and either survivor remain correct. Evidence/gap: Reward checkpoints are not full boss mechanics. X1: G009,G011,G013,G048,G049,G050.
- [x] **BOS-017** (PASS) Native stage12 rematch of stage1 boss: original encounter, both-seat combat, real defeat flag and hub return without life loss. Evidence/gap: E36, original fortress variant3/checkpoint2, parent3B: both-seat native damage and P2 defeat set only bit01, return hub checkpoint1 with both alive and unchanged lives, both rosters/OSes. Full original cocoon/second-form kill; no boss-HP assist. Active/result rollback and source-stage future replay pass. X1: G050,G060,G067.
- [x] **BOS-018** (PASS) Native stage12 rematch of stage2 boss: original encounter, both-seat combat, real defeat flag and hub return without life loss. Evidence/gap: E10: native Wire Sponge checkpoint; HP1 before actual killing damage. X1: G050,G060,G067.
- [x] **BOS-019** (PASS) Native stage12 rematch of stage3 boss: original encounter, both-seat combat, real defeat flag and hub return without life loss. Evidence/gap: E36, original fortress variant3/checkpoint4, parent1E: both-seat native damage and P2 defeat set only bit04, return hub checkpoint1 with both alive and unchanged lives, both rosters/OSes. HP1 is the killing-shot prerequisite; the projectile/defeat/return remain native. Active/result rollback and source-stage future replay pass. X1: G050,G060,G067.
- [x] **BOS-020** (PASS) Native stage12 rematch of stage4 boss: original encounter, both-seat combat, real defeat flag and hub return without life loss. Evidence/gap: E36, original fortress variant3/checkpoint5, parent38: both-seat native damage and P2 defeat set only bit08, return hub checkpoint1 with both alive and unchanged lives, both rosters/OSes. HP1 is the killing-shot prerequisite; the projectile/defeat/return remain native. Active/result rollback and source-stage future replay pass. X1: G050,G060,G067.
- [x] **BOS-021** (PASS) Native stage12 rematch of stage5 boss: original encounter, both-seat combat, real defeat flag and hub return without life loss. Evidence/gap: E36, original fortress variant3/checkpoint6, parent34: both-seat native damage and P2 defeat set only bit10, return hub checkpoint1 with both alive and unchanged lives, both rosters/OSes. HP1 is the killing-shot prerequisite; the projectile/defeat/return remain native. Active/result rollback and source-stage future replay pass. X1: G050,G060,G067.
- [x] **BOS-022** (PASS) Native stage12 rematch of stage6 boss: original encounter, both-seat combat, real defeat flag and hub return without life loss. Evidence/gap: E36, original fortress variant3/checkpoint7, parent1D: both-seat native damage and P2 defeat set only bit20, return hub checkpoint1 with both alive and unchanged lives, both rosters/OSes. HP1 is the killing-shot prerequisite; the projectile/defeat/return remain native. Active/result rollback and source-stage future replay pass. X1: G050,G060,G067.
- [x] **BOS-023** (PASS) Native stage12 rematch of stage7 boss: original encounter, both-seat combat, real defeat flag and hub return without life loss. Evidence/gap: E36, original fortress variant3/checkpoint8, parent35: both-seat native damage and P2 defeat set only bit40, return hub checkpoint1 with both alive and unchanged lives, both rosters/OSes. HP1 is the killing-shot prerequisite; the projectile/defeat/return remain native. Active/result rollback and source-stage future replay pass. X1: G050,G060,G067.
- [x] **BOS-024** (PASS) Native stage12 rematch of stage8 boss: original encounter, both-seat combat, real defeat flag and hub return without life loss. Evidence/gap: E36, original fortress variant3/checkpoint9, parent3C: both-seat native damage and P2 defeat set only bit80, return hub checkpoint1 with both alive and unchanged lives, both rosters/OSes. HP1 is the killing-shot prerequisite; the projectile/defeat/return remain native. Active/result rollback and source-stage future replay pass. X1: G050,G060,G067.

### STY — X-Hunters, final Zero branches and endings

- [ ] **STY-001** (U) Final Zero missing-parts fight, X-first, P1 leads: native mechanical intro/transport, branch completion and both alive at Sigma67. Earlier parts/HP assists stay explicit. Evidence/gap: Complete branch/entrant/roster case remains. X1: G045,G055,G056,G059.
- [x] **STY-002** (PASS) Final Zero missing-parts fight, X-first, P2 leads: native mechanical intro/transport, branch completion and both alive at Sigma67. Earlier parts/HP assists stay explicit. Evidence/gap: E08: matched W/L scene input,31-frame exact replay, return and native Sigma intro. X1: G045,G055,G056,G059.
- [ ] **STY-003** (U) Final Zero missing-parts fight, Zero-first, P1 leads: native mechanical intro/transport, branch completion and both alive at Sigma67. Earlier parts/HP assists stay explicit. Evidence/gap: Complete branch/entrant/roster case remains. X1: G045,G055,G056,G059.
- [ ] **STY-004** (U) Final Zero missing-parts fight, Zero-first, P2 leads: native mechanical intro/transport, branch completion and both alive at Sigma67. Earlier parts/HP assists stay explicit. Evidence/gap: Partial: full Windows branch passes; matching Linux/configuration remains. X1: G045,G055,G056,G059.
- [ ] **STY-005** (U) Final Zero rescued-parts, X-first, P1 leads: native mechanical intro/transport, branch completion and both alive at Sigma67. Earlier parts/HP assists stay explicit. Evidence/gap: Partial: full Windows branch passes; matching Linux/configuration remains. X1: G045,G055,G056,G059.
- [ ] **STY-006** (U) Final Zero rescued-parts, X-first, P2 leads: native mechanical intro/transport, branch completion and both alive at Sigma67. Earlier parts/HP assists stay explicit. Evidence/gap: Complete branch/entrant/roster case remains. X1: G045,G055,G056,G059.
- [x] **STY-007** (PASS) Final Zero rescued-parts, Zero-first, P1 leads: native mechanical intro/transport, branch completion and both alive at Sigma67. Earlier parts/HP assists stay explicit. Evidence/gap: E08: matched W/L scene input,31-frame exact replay, return and native Sigma intro. X1: G045,G055,G056,G059.
- [ ] **STY-008** (U) Final Zero rescued-parts, Zero-first, P2 leads: native mechanical intro/transport, branch completion and both alive at Sigma67. Earlier parts/HP assists stay explicit. Evidence/gap: Complete branch/entrant/roster case remains. X1: G045,G055,G056,G059.
- [ ] **STY-009** (U) Enter Violen actual optional room, fight natively and earn its original Zero part without setting success flags. Evidence/gap: Supplied final-room eligibility is not actual part collection. X1: G050,G058,G059,G060.
- [ ] **STY-010** (U) Enter Serges actual optional room, fight natively and earn its original Zero part without setting success flags. Evidence/gap: Supplied final-room eligibility is not actual part collection. X1: G050,G058,G059,G060.
- [ ] **STY-011** (U) Enter Agile actual optional room, fight natively and earn its original Zero part without setting success flags. Evidence/gap: Supplied final-room eligibility is not actual part collection. X1: G050,G058,G059,G060.
- [ ] **STY-012** (U) Partial/all Zero parts persist across deaths/stage changes/native saves and select original branches. Evidence/gap: Actual acquisition/persistence remains. X1: G053,G059.
- [ ] **STY-013** (U) Complete native Sigma fights/ending without restored parts; distinguish co-op and story Zero. Evidence/gap: Sigma intro alone is insufficient. X1: G050,G059.
- [ ] **STY-014** (U) Complete native Sigma fights/ending with restored parts; distinguish co-op and story Zero. Evidence/gap: Sigma intro alone is insufficient. X1: G050,G059.

### MAP — Systematic authored campaign routes

- [ ] **MAP-001** (U) intro stage0 (original progression): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-002** (U) intro stage0 (original progression): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-003** (U) intro stage0 (original progression): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-004** (U) intro stage0 (original progression): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-005** (U) normal stage1 (variant0): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-006** (U) normal stage1 (variant0): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-007** (U) normal stage1 (variant0): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-008** (U) normal stage1 (variant0): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-009** (U) normal stage2 (variant0): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-010** (U) normal stage2 (variant0): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-011** (U) normal stage2 (variant0): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-012** (U) normal stage2 (variant0): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-013** (U) normal stage3 (variant0): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-014** (U) normal stage3 (variant0): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-015** (U) normal stage3 (variant0): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-016** (U) normal stage3 (variant0): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-017** (U) normal stage4 (variant0): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-018** (U) normal stage4 (variant0): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-019** (U) normal stage4 (variant0): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-020** (U) normal stage4 (variant0): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-021** (U) normal stage5 (variant0): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-022** (U) normal stage5 (variant0): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-023** (U) normal stage5 (variant0): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-024** (U) normal stage5 (variant0): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-025** (U) normal stage6 (variant0): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-026** (U) normal stage6 (variant0): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-027** (U) normal stage6 (variant0): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-028** (U) normal stage6 (variant0): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-029** (U) normal stage7 (variant0): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-030** (U) normal stage7 (variant0): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-031** (U) normal stage7 (variant0): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-032** (U) normal stage7 (variant0): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-033** (U) normal stage8 (variant0): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-034** (U) normal stage8 (variant0): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-035** (U) normal stage8 (variant0): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-036** (U) normal stage8 (variant0): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-037** (U) fortress stage9 (original fortress progression/variant): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-038** (U) fortress stage9 (original fortress progression/variant): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-039** (U) fortress stage9 (original fortress progression/variant): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-040** (U) fortress stage9 (original fortress progression/variant): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-041** (U) fortress stage10 (original fortress progression/variant): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-042** (U) fortress stage10 (original fortress progression/variant): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-043** (U) fortress stage10 (original fortress progression/variant): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-044** (U) fortress stage10 (original fortress progression/variant): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-045** (U) fortress stage11 (original fortress progression/variant): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-046** (U) fortress stage11 (original fortress progression/variant): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-047** (U) fortress stage11 (original fortress progression/variant): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-048** (U) fortress stage11 (original fortress progression/variant): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-049** (U) fortress stage12 (original fortress progression/variant): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-050** (U) fortress stage12 (original fortress progression/variant): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-051** (U) fortress stage12 (original fortress progression/variant): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-052** (U) fortress stage12 (original fortress progression/variant): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.
- [ ] **MAP-053** (U) final reused stage5 (variant4): All original routes/sublevels retain native terrain, collision, scrolling and hazards. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G014,G019,G051,G057.
- [ ] **MAP-054** (U) final reused stage5 (variant4): Actual content retains enemy/object spawning, interactions, culling and one-shot triggers. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G006,G060,G061.
- [ ] **MAP-055** (U) final reused stage5 (variant4): Original music, environmental sound and interaction/boss SFX work across the route/transitions. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G002,G040,G052.
- [ ] **MAP-056** (U) final reused stage5 (variant4): Actual checkpoints/death/retry and final exit/next-state work; special prerequisites/bypasses stay explicit. Evidence/gap: Full-route coverage remains; loading/screenshots/boss rewards alone are insufficient. X1: G050,G053,G059,G061.

### NET — Current-state, rewind, rollback and online play

- [x] **NET-001** (PASS) Current snapshots restore both contexts, original Zero combat and native ownership at qualified ordinary checkpoints. Evidence/gap: E02 X1: G071.
- [x] **NET-002** (PASS) Reject a mismatched roster save before guest mutation. Evidence/gap: E02 X1: G071,G073.
- [x] **NET-003** (PASS) Reject malformed co-op/viewport payloads transactionally. Evidence/gap: E02,E09 X1: G071.
- [x] **NET-004** (PASS) Ordinary both-input30-frame futures and actual rollback reproduce canonical actors/world. Evidence/gap: E02 X1: G071.
- [x] **NET-005** (PASS) Charged release, active beam and active saber/native-hit ownership survive actual rollback. Evidence/gap: E02,E04 X1: G030,G071.
- [x] **NET-006** (PASS) Personal native menus and shared subtank ownership survive checked actual rollback. Evidence/gap: E02 X1: G003,G071.
- [x] **NET-007** (PASS) Active native refill survives actual rollback with identical collector/resource result. Evidence/gap: E02 X1: G042,G043,G071.
- [ ] **NET-008** (U) Real co-op rewind UI renders oldest history, selects charge/scene frames and handles confirm/cancel/modal input. Evidence/gap: Memory replay is not the complete rewind UI. X1: G072.
- [ ] **NET-009** (U) Current-state capture interrupts all suspended controller/contact/item/platform continuations safely. Evidence/gap: Suspended-pass captures remain. X1: G001,G016,G071.
- [x] **NET-010** (PASS) Repeated hardware resets execute actual boot/NMI and reproduce checked canonical state. Evidence/gap: E02 X1: G053,G071.
- [x] **NET-011** (PASS) A fresh process imports its configured X3 source before restoring/replaying the checked active co-op save. Evidence/gap: E02 X1: G071,G073.
- [x] **NET-012** (PASS) Windows X-first peers finish720 ticks with original combat/both menus, matching HP/position and forced corrections. Evidence/gap: E07 X1: G003,G048,G073.
- [x] **NET-013** (PASS) Windows Zero-first peers finish720 ticks with both active menu owners and confirmed progress under corrections. Evidence/gap: E07 X1: G003,G073.
- [x] **NET-014** (PASS) Linux X-first peers finish720 ticks with original combat/both menus and matching confirmed gameplay. Evidence/gap: E07 X1: G003,G073.
- [x] **NET-015** (PASS) Linux Zero-first peers finish720 ticks with both menu owners and matching confirmed gameplay. Evidence/gap: E07 X1: G003,G073.
- [x] **NET-016** (PASS) Qualified Windows cold/control repair/save/load/cancel preserves offline settings/saves. Evidence/gap: E07; retained v8 cold/state-repair record. X1: G071,G073.
- [ ] **NET-017** (U) Current mixed Windows/Linux active matches qualify required gameplay/features beyond same-file loading. Evidence/gap: Cross-OS file replay is not a mixed-platform match. X1: G071,G073.
- [ ] **NET-018** (U) Separate-machine LAN/WAN sustains actual campaign mechanics and latency/disconnect handling. Evidence/gap: Loopback/prior bounded LAN is insufficient. X1: G073.
- [ ] **NET-019** (U) Actual peer rollback covers new final-Zero scene flags/release/return with both owners. Evidence/gap: New31-frame comparison is save/load replay, not this gate. X1: G055,G056,G071.
- [ ] **NET-020** (U) Before frame0, peers agree assets/roster/options/aspect/cameras and safely reject incompatible plans. Evidence/gap: Full host-plan mismatch cases remain. X1: G062,G073.
- [ ] **NET-021** (I) Independent activation/culling uses full rectangle unions, never mixed X/Y or the gap between views. Evidence/gap: Independent world activation remains. X1: G063.
- [ ] **NET-022** (I) Changing displayed peer/view never selects a simulation actor or writes guest state. Evidence/gap: Independent presentation remains. X1: G062,G066.
- [ ] **NET-023** (U) Peers settle one validated common CPU/backend profile before frame0 and keep it fixed. Evidence/gap: Required capability/profile gate remains unqualified here. X1: G073.
- [ ] **NET-024** (U) Online cancel/disconnect/offline return preserves native saves, controls and personal settings. Evidence/gap: Full host UI/session teardown remains. X1: G073,G074.
- [ ] **NET-025** (I) Rollback-owned dual-view visits prevent stationary respawn and rearm on correct leave/reentry. Evidence/gap: Independent visit history remains. X1: G065.
- [ ] **NET-026** (I) Dual views retain native collected/one-shot controller flags and original entry timing. Evidence/gap: Independent one-shot ownership remains. X1: G060,G065.
- [ ] **NET-027** (I) Native AI chooses an eligible living target and restores its caller, including captured-state eligibility. Evidence/gap: Independent/native targeting remains. X1: G009,G064.
- [ ] **NET-028** (I) Distant views retain finite native pools; no indefinitely-live culling workaround. Evidence/gap: Independent pool-pressure cases remain. X1: G063.
- [ ] **NET-029** (I) Shots/effects use creator simulation view, not local renderer/session seat. Evidence/gap: Independent owned-effect lifetime remains. X1: G066.
- [ ] **NET-030** (I) Background/CHR resources bind to correct source spans across independent views/native pans. Evidence/gap: Independent raster resource binding remains. X1: G069,G078.

### REL — Launcher, controls, platforms and delivery

- [x] **REL-001** (PASS) Development package defaults disabled and requires normalized original X3. Evidence/gap: E02 X1: G073.
- [x] **REL-002** (PASS) Real provider starts either roster and native P2 debug movement is isolated from P1. Evidence/gap: E02 X1: G003,G073.
- [x] **REL-003** (PASS) Provider disable restores stock behavior and original patched ROM data. Evidence/gap: E02 X1: G001,G073.
- [ ] **REL-004** (U) Final public catalog exposes exactly approved co-op/source options and no unsupported variants. Evidence/gap: Development activation is not final-package acceptance. X1: G073.
- [ ] **REL-005** (U) Owner's actual controller drives only its assigned player while the other uses keyboard. Evidence/gap: No physical-controller handoff yet. X1: G003,G074.
- [ ] **REL-006** (U) Reassignment/reconnect clears old held input; unassigned devices cannot drive the other seat. Evidence/gap: Mapper/debug tests are not physical device ownership. X1: G003,G074.
- [ ] **REL-007** (U) Normal-window/audio prepared tests offer reproducible switches, expectations and persisted owner observations. Evidence/gap: Owner handoff remains. X1: G074.
- [ ] **REL-008** (U) A clean non-ASCII install starts, finds game/source paths and preserves settings. Evidence/gap: Target X1 path/startup failures. X1: G074.
- [ ] **REL-009** (U) Portable Windows/Linux packages include needed runtime dependencies and work without development library paths. Evidence/gap: Local WSL libraries are not package portability. X1: G074.
- [ ] **REL-010** (U) Native progress/saves/settings survive enable/disable, restart and replacement deliveries. Evidence/gap: Disposable snapshots are a separate contract. X1: G073,G074.
- [x] **REL-011** (PASS) Current code builds/runs qualified native/standalone checkpoints on Windows/Linux with portable implementations. Evidence/gap: E02,E08 X1: G001,G070.
- [ ] **REL-012** (U) Matched production gameplay frame times/throughput/startup/RAM show no per-game regression. Evidence/gap: Instrumented functionality is not performance proof. E19 head commands match exactly while display totals differ602 original/611-612 co-op across prepared world histories; quantify timing with matched workloads before claiming performance acceptance or an attributed regression. X1: G070.
- [ ] **REL-013** (U) Owner defaults retain normal audio/window behavior, actual sound fidelity and widescreen enabled (prefer adaptive Fit to screen). Verify fresh packaged launcher settings and actual gameplay; preserve explicit saved aspect/mod choices on update. Evidence/gap: Muted automation is not an owner handoff; packaged widescreen defaults/gameplay remain unqualified (owner requirement2026-11-02). X1: G074.
- [ ] **REL-014** (U) One verified current archive excludes source ROMs/private caches/saves/credentials/workspace baggage. Evidence/gap: No release archive prepared. X1: G073,G074.
- [ ] **REL-015** (U) Read owner observations and resolve individual visual/physical failures before release readiness. Evidence/gap: No blanket pass from partial bundles. X1: G074.
- [ ] **REL-016** (U) Delivered restart/roster/controller/offline/online changes cannot retain stale session state. Evidence/gap: Final installed workflow remains. X1: G053,G073,G074.

DMG-007 was merged into LIF-010 during the initial duplicate review; the retired ID is not counted. No gameplay result changed.

## Evidence keys

Raw evidence: `G:/Temp/Codex/mmx2-coop/build-coop-checks`. The area ledger records exact source/binary identities and caveats.

- **E01:** six real-ROM import/map checks on Windows/Linux (`tests/test_zero_import.py`, `tests/x2_zero_import.c`), independent frozen X1 extraction and121/133 validated graphs. Twelve gaps remain in ZER.
- **E02:** native both-roster controller/mechanics/HUD/weapon/pickup/menu/launcher/fresh-process/reset gates, including `saber-start-full-server.log` and `saber-start-full-deck.log`. Contracts are in `tests/mmx_state_runtime.c`. These are bounded fixtures, not full stages.
- **E03:** `landing-fixed.log`, `landing-linux-native.log`: actual retry landing70, eight samples, original X3 graph7E, no missing animation and actual replay.
- **E04:** original air-combat qualification on Windows/Linux, including `air-linux.log` and the corresponding Windows record in the area ledger: first/second air bursts, body/blade and rollback. Other air/hurt/ceiling states remain.
- **E05:** `door-release{,-linux}.log`, `stage8-air-resources-{windows,linux,deck}.log`: actual scripts, private HP5/energy7, visible return, status guards and rollback. Seeded fallen status does not prove a death cause.
- **E06:** per-boss files named in BOS: all eight Windows/Linux, both rosters, stock comparison, real damage/kill, exact award/lives and different loader. HP1 assistance is explicit; stage1 follows the true3B-to4B fight.
- **E07:** `netplay-{x,zero}-{server,deck}-qualified*`, raw logs in `netplay-qualified`:720 ticks, both menus, closed UI/restored anchor and forced corrections, confirmed713..719. Same-platform pairs. Separate v8 cold/state repair is retained in the area ledger.
- **E08:** production01264b6, qualification879ca00; Windows `zero-story-{x,zero}-p2`, `zero-rescue-{x,zero}-p1`, final guarded `zero-story-x-p2-replay`/`zero-rescue-zero-p1-replay`; Linux `zero-story-x-p2-linux-matched`/`zero-rescue-zero-p1-linux-matched`, both exit0. Matched31-frame WRAM/private ownership/BMP futures and branch/Sigma intro agree across OSes. Actual parts, unassisted combat, X-specific dialogue, Sigma/endings and new-scene peer rollback remain separate.
- **E09:** viewport6f1677f: exact native future through stage change, margin chunk integrity and transactional malformed rejection; see area ledger.
- **E10:** native stage12/checkpoint3 Wire Sponge rematch (`boss-kill.log` and Windows/Linux full native boss gates): real damage, supplied positive HP before actual kill, native1FD9 bit02 and hub return. Original pad admission/seven other rematches remain unqualified.

- **E11:** `reused-shot-{windows,linux}.log`, both outer jobs exit0 with native/fresh/reset/plugin completion. `coop_reused_shot_check` retires actual charged shots offscreen through native cleanup, retains old directory words, then compares native reallocation against an otherwise identical lane clearing only inactive directory words. Per OS: 36 cases (nine selections x two seats x two rosters), 12 future picture samples each, 72 actual pending/stale samples in buster and Speed Burner. All private shot pixel/palette/position hashes agree. Existing native-upload cache needs no production patch. Full charged-pose fidelity/pool pressure remain VIS-011/WPN-004.
- **E12:** `armor-final-{windows,linux}.log` and matching result JSONs, both exit0 with native/fresh/reset/plugin completion. Per OS, four seeded native Rabbit cases x two rosters cover P1/P2 entry, simultaneous priority and P1 withdrawal/rejoin while P2 pilots. The actual initializer/terrain/boarding run; no occupied/action/result flag is supplied. Non-pilot Right leaves249 unchanged; pilot Right moves249 to272. All eight cases retain the pilot through100 native Select updates and then move272 to230. Native edges produce jump900 to869, dash230 to206 in mode14/16, and mode6 punch with11 pilot-owned class19 attack-box samples and zero foreign samples. Actual movement and active-punch rollback match. Rejoin returns P1 to201/927 with HP5/energy7 and P2 anchor1. Authored placements, camera follow, mounted art, damage/exits/death and Chaser remain separate open contracts. Exact QA binaries and current-format fixtures are recorded in COOP_BURNDOWN.md.
- **E13:** `armor-facing-{windows,linux}.log` and matching result JSONs both exit0, retaining fresh-process/reset/plugin checks. Focused native Rabbit qualification reuses the existing host and runs both directional facings through jump/dash/punch and active-punch rollback. Each roster supplies434 actual native X head OAM samples and434 original Zero helmet samples:868 Zero comparisons per OS, zero pixel/facing differences, maximum position error0/0px. The reference follows actual submitted OAM, including the adjacent8px head pair in unarmored punch pose0A; live next-pose tile guesses were rejected before any Zero comparison. Baseline `armor-native.ppm.mounted-0.png` shows the standing-body defect; `armor-pilot-fixed.ppm.mounted-0.png` shows the original helmet seated in the cockpit. Both rosters/OSes also observe P1 stationary217, P2 armor240 to272 and native camera112 to144, with P2 anchor1. Earlier full-suite `armor-camera-*` runs independently show249 to272/camera121 to144. E13 closes OBJ-015/018; authored admission, upgrades, destruction/death and Chaser remain separate contracts.
- **E14:** `armor-exit-transition-windows` and `armor-exit-linux` logs/result JSONs both exit0, with fresh/reset/plugin completion. Per OS, eight mounted cases each compare detached original against co-op frame by frame. All16 first departures occur on update2: action06/02, pilot230/895, armor230/900 with cockpit clear, HP5/energy7/lives2. All eight co-op departures pass actual rollback. The120-frame input replay returns aboard in both original and co-op; no permanent escape, destruction/death or authored route is claimed. A previous38-frame TCP sample missed the transient departure. OBJ-017 stays open. The authored stage1/checkpoint2 attempt is a rejected locked-room prerequisite (body3064/239, camera/bounds2816), not a boarding defect or acceptance; stop further checkpoint/debugger expansion.

## Reference and retained work

X1 reference 8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c plus committed later fixes through 7592a2005ff833b196807c3f7671e2467cabf5bd in its explicitly identified campaign worktree. The crosswalk names commits/tests and central issues. X1 working trees were preserved.

Optional non-forced cleanup of redundant private QA runtimes/replays was blocked by command policy before execution. Those generated copies remain in the task workspace. Original ROMs, user saves/settings and evidence are intact. Current builds, matched inputs and failing baseline remain for ongoing work; housekeeping does not earn a gameplay pass.

- **E15:** `chaser-composed-{windows,linux}` logs/result JSONs both exit0 with fresh/reset/plugin completion. Original stage7/checkpoint1 creates the actual type1/id35/sub40 event bike at824/5523; no vehicle/resource/result fields are seeded in this lane. All four seat/roster combinations board in25 updates and retain their actual pilot anchor. From matched states, neutral/other-seat/forward peak960; actual rider brake512; rider Dash1536. Fire produces12 own moving native class24 attack-box samples, foreign0 and1170 submitted opaque sprite pixels per case, with actual rollback. Submitted Fire pixels are not claimed as a composed-pixel measurement. Native bike13 OAM pieces contribute399/568/529/466 pixels in the final composed images on each OS. Per roster72 native X head and72 Zero comparisons use the existing NMI-latched presentation state and actual pose/facing: maximum error0/0px, exact original X3 source pixels. `armor-v10-{windows,linux}` also exit0; both Rabbit facings/actions retain434 native X and434 Zero samples per roster,0/0px error,100 native Select updates, P2-owned controls and rejoin camera. X2RS10 changes accepted pending Chaser ownership semantics without changing payload layout/size. E15 closes OBJ-019 only.

- **E16:** `capsule-final-reference-windows`, `capsule-final-{windows,linux}` and `capsule-core-{windows,linux}` logs/result JSONs all exit0, with fresh/reset/plugin completion. Original stage7/class4D grants bit08 through the actual01:CDDC effect; normal compiled co-op both rosters keeps Zero-only contact idle, gives the role to X, and matches the original652 recorded updates and7014/4831 endpoint despite Left+Dash+Fire. Actual demo rollback passes. Zero resists Select during the movie and returns7046/4831 HP5/energy7, X anchor0/1. Private checkpoint position fields and a post-load pod placement bypass traversal only; original actor, bounds, grant, dialogue, raised-base jump and demonstration are real. ABI11 reuses NativePass for X eligibility/contact, adds capsule scene ownership through the real29:9679 terminator and preserves native1F63 action words. SCN-010 passes; other capsule/story/absence/death contracts remain open.

- **E17:** Native arm capsule original comparison and compiled co-op both rosters on Windows/Linux pass, including814 recorded updates, bit02,1439/687 endpoint, Zero-only rejection, actual rollback and personal inventory preservation. See COOP_BURNDOWN.md for native bounds/position bypasses, exact jobs/binaries and rejected prerequisites. Head/body original streams are measured and their co-op fixtures are prepared; those rows remain open.

- **E18:** Detached original body capsule and compiled co-op both rosters on Windows/Linux grant bit04 and match765 recorded updates/1551,1183 endpoint, with Zero-only rejection, partner HP5/energy7, real terminator and actual rollback. Explicit position/Y-bound bypasses and exact binary/result identities are in COOP_BURNDOWN.md. SCN-012 passes; head timing/command comparison remains open.

- **E19:** `capsule-head-final-reference`, `capsule-head-final-windows` and `capsule-head-final-linux` result JSONs all exit0 with fresh/reset/plugin completion. Original and both co-op rosters/OSes match54 native command entries/hash75c4d49b3befd619, actual bit01/terminator/3744,1441 endpoint, preserved Zero HP5/energy7, X ownership and real rollback. SCN-013 passes. Display timing is explicitly separate; REL-012 remains open. No further timing-fixture tuning is warranted for this functional decision.

- **E20:** Ordinary X2 stage-clear dispatch00:9785/978A routes mode8 to00:99E8, whose completed countdown enters password mode10 at00:9A0D. There is no X1-style weapon-use recorded demo in this common result path. `weapon-password-matched-{windows,linux}` both exit0 with fresh/reset/plugin completion; each roster matches its own detached native password frame pixel for pixel, actual rollback, Start continuation and genuine award/next-stage use. SCN-015 stays open for the secret capsule; counts remain120/228. Zero beam-out visuals and other transport remain separate open acceptance.

- **E21:** Runtime fix `d7e7f1029f1c2b10aca9ea594fb78ffd3607ce35` keeps the original Zero plane through the real stage-clear action1A after gameplay suspension, suppressing the native X draw. `stage-departure-{windows,linux}` and `stage-departure-p1-{windows,linux}` all exit0 with fresh/reset/plugin completion. Zero P1/P2 each has60 source-pixel/placement matches, all seven beam poses and actual rollback; X controls and own native password references remain correct. Current standalone titles are rebuilt as x2-coop-d7e7f10. Voluntary and counterpart beams remain open; counts120/228 are unchanged.

- **E22:** 919bf8f: actual authored pit fatality matches detached original update44/Y800 for either victim/both rosters/OSes. Survivor keeps moving without life loss, Select cannot revive, actual fall/handoff rollback matches. Both affected core and active-capsule gates pass. DMG-009 passes.
- **E23:** b21b662: each actual pit victim retains its native action0C timer, one sound/all48 orb allocations, overlapping rollback and one-life retry. Both first victims, both rosters, delays0/10/100 pass on both OSes; both regain control after native checkpoint arrival. Final guarded-state/core+capsule/component gates pass and current standalone titles are rebuilt. DMG-010 passes; body/orb rendered fidelity and emitter colors remain LIF-013/VIS-013.

- **E24:** Original visible enemy-hit baseline loses Zero's death body in16/16 samples. The narrow fallen action0C visibility fix passes16 exact original X3 pose-pixel/placement samples per seat/OS (64 total), visible-state rollback and native retry. Composed before/after differs only398 body-region pixels. LIF-013/VIS-013 remain open for broader bodies/orb colors; no count change.

- **E25:** The framed full-team native death baseline loses Zero in31/31 visible samples. Both OSes now retain all31 extra-Zero/30 native-owner Zero source-pixel/placement samples plus the16/seat single-victim cases, actual rollback and one-life retry. Native X substitution is suppressed for the actual Zero death owner; composed team frames match across OSes. LIF-013/VIS-013 remain open, counts unchanged.

- **E26:** Full native corpse controller fixes16/16 stale X death uploads. Both X seats now17 samples/cache-correct per OS; composed frames match across OSes, Zero body regressions hold, context/controller2/2 and both-OS pit/core/capsule/fresh/reset/plugin gates pass. ABI14 has unchanged size. Broader LIF-013/VIS-013/RES-016 remain open; counts unchanged.

- **E27:** Fix actual special-lock drift (88 moving updates), P2 Heart Tank collection and ordinary-primary drift when P2 collects. Native forced collector animation remains active; ordinary controller/terrain and secondary owned actors pause while extra corpses continue. Both OSes pass32 authored Heart/Sub Tank lock cases total, active rollback and native grants/status/lives. Context/controller2/2 and both-OS core/capsule/fresh/reset/plugin gates pass. RES-016 accepted; ledger123 passed/225 open.

- **E28:** Existing native pickup check now exercises a real airborne noncollector through ordinary refill. Both OSes/collectors/rosters pass33 frozen updates, native release/landing without penetration, collector-only +8HP and actual rollback; fresh/reset/plugin tails pass. RES-015 accepted using E27 production075b06c; no additional runtime change or standalone rebuild. Ledger124 passed/224 open.

- **E29:** 03e5b4d: original native death-orb sprites retain emitter colors through queued Cx4 camera, partial-list/lag-frame OAM uploads, white native death flash and actual composed rollback. Both OSes pass all six256-frame scenes, core/capsule, sequential/overlapping pit and special-lock regressions. VIS-013 accepted; broader LIF-013 rendered sequential overlap remains open. Ledger125 passed/223 open.

- **E30:** 462d5b5: identify7B as native bike choreography and retain original Zero helmet/jump pixels through suspended intro and control release. Replace the occluding native X helmet only during scanout, restore OAM, retain configured HUD badges/columns, preserve stock691-frame end positions. Both OSes pass actual composed rollback, core/capsule and both-seat Chaser art/control regressions. ZER-015 accepted through the original vehicle presenter; eleven other sequence items remain open. Ledger126 passed/222 open.

- **E31:** 5fe1a37: split native Giga charge into each actor's existing energy window (now nine words), preserving shared inventory bits. Both OSes/rosters/recipients pass native initialized projectile absorption, exact0400 ownership and actual rollback; core/capsule/orb and context/controller gates pass. ABI16/context8 reject old disposable states; current helper offsets updated. WPN-029 accepted, broader Giga cast/input/world damage/art/audio remain open. Ledger127 passed/221 open.

- **E32:** 7e82c5b: retain the original Giga controller during its world hold and reserve the native queued request before a second player can spend charge. Windows/Linux pass24 co-op casts,4 original cost references, both cost branches, simultaneous requests, movement/fire blocking/release and actual rollback. Core/capsule/pickup-lock gates pass. WPN-030 accepted; native damage/boss response and original Zero presentation remain open. Ledger128 passed/220 open.

- **E33:** ad18395: original Giga world damage matches the native enemy and all eight normal boss references, both casters/rosters/simultaneous requests on Windows/Linux (144 casts). Found and fixed stage8 counterpart falling after return: replay only the original height-map floor lookup for that player, keeping shared floor generation/AI once and serialized native continuations valid. Core/capsule and full stage8 fight/reward/transfer regressions pass. WPN-031 accepted; original Zero Giga presentation remains open. Ledger129 passed/219 open.

- **E34:** 7f1f8f4: original Zero forward-burst30/recovery34 explicitly present native Giga graphs79/7A, following X1 adaptation precedent without changing imported records or native X2 events/timing. Both OSes pass938 visible original-body samples, all four burst poses, both seats/facings, eight captured frames and actual composed rollback; all eight cross-OS frame pairs are byte-identical. Import oracle and core/capsule/fresh/reset/plugin regressions pass. ZER-013/014 accepted; WPN-032 retains native effect/audio gap. Ledger131 passed/217 open (24I/193U).

- **E35:** d3c0b51 qualifies real-provider X3 import/reload from a UTF-8 path with Japanese and non-BMP characters, both rosters/OSes. Actual absent Start/menu guards also pass both seats/rosters/OSes; final combined core/capsule/fresh/reset/plugin gates exit0. IMP-010/LIF-009 accepted. One native Giga original/co-op audio/phase comparison remains partial, not WPN-032 acceptance. Ledger133 passed/215 open (24I/191U).

- **E36:** product4731bda fixes absent P2 enrollment on the original class45 arena height map, using the native87CC read-only surface with live support and unchanged clearance/actor/viewport guards. Correct-fortress pre-fix baseline reproduces absent P2. Test755af52 keeps original fortress variant3 for every room; seven remaining rematches pass both seats/rosters/OSes with native result bits/hub returns, plus final core/capsule and normal stage8 regressions. BOS-017/019..024 accepted; all eight rematch contracts now pass. Normal patterns/routes remain open. Ledger140 passed/208 open (24I/184U).

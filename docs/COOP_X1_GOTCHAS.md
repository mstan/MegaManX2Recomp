# X1 gotchas targeted in X2

Owner scope correction2026-11-05: this crosswalk identifies co-op mechanisms,
not an obligation to audit every native-game location or element. Historical
MAP references and OUT boss-pattern rows are provenance only, excluded from
active gates. Use representative real co-op interactions for distinct affected
handlers and expand only for observed regressions or different co-op paths.
Shared SubTank ownership/menu/fill/persistence already passes RES-009; no
fourth-location test is required.

Tracking: `beads-8wg.18.4`. Main [itemized acceptance ledger](COOP_CHECKLIST.md).
This crosswalk contains 82 reference failure classes. Its rows are references,
not 82 additional tasks or X2 passes. Each maps to stable acceptance IDs below.

## Audit scope and precedence

- Read the original plan reference 8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c and its co-op ownership/port/view notes, relevant source history and regression contracts.
- Also inspect later committed fixes through 7592a2005ff833b196807c3f7671e2467cabf5bd from the explicitly identified X1 campaign worktree. This includes later stale-DMA, overlap/weather, independent-door/pan and restored-history bugs missing from the initial reference.
- Consult central X1 issues, including the later 147/148/139/146/155 records and still-open 78/87/65/64/131/152 reports. Tracker status alone does not prove present behavior; some open entries already have a landed targeted fix.
- X1 working trees remain untouched. Addresses/classes in the source explain the bug; X2 must use its own ROM routines, pools, flags and actual authored objects.
- An X1 regression identifies an X2 target, not an automatic pass. Known-unverified applicability remains open until a native-caller/behavior decision; no X1-only mechanic is fabricated in X2.
- The approved X2 requirements take precedence over later optional X1 features and stale assertions. Native saves remain protected; old snapshot migration is unnecessary.

## Important gaps exposed by this audit

1. **VIS-012 resolved:** actual charged-shot retirement/reuse now passes on Windows/Linux for both rosters/seats (E11). X2 already updates private tiles only through the native upload routine; no production patch was needed. Charged partial-DMA fidelity remains VIS-011.
2. **SCN-010..013 resolved:** E16-E19 all four normal capsules follow X-only contact/grant and native recorded commands through their real terminators on both rosters/OSes, preserving the counterpart. Leg withdrawal/safe rejoin also passes. Broader SCN-005 story roles, secret capsule and fallen-X/native fatal interruption variants remain open. E20 resolves ordinary weapon-get recorded demos as source-backed non-applicable to X2's native password result flow.
3. **RES-015/016:** collector-only healing and memory rollback do not establish airborne refill/collision freeze or Heart/Sub Tank special-lock behavior.
4. **OBJ-014/015/016/018 resolved:** native Rabbit pilot edges, withdrawal rejection, mounted rejoin camera and original Zero helmet placement pass both rosters/OSes (E12/E13). E15 also resolves OBJ-019 authored Chaser admission and rider-only brake/dash/fire on both rosters/OSes. Rabbit authored admission, destruction/pilot death, Chaser route/terrain/exit and claw top/carry remain open.
5. **CAM-014..016 / NET-025..030:** later X1 native camera handoff, pans, visit history and raster-resource bindings must be designed into independent X2 views.

## Gotcha targets

| X1 ID | Actual failure/contract | Source | X2 acceptance targets | Interpretation |
| --- | --- | --- | --- | --- |
| G001 | Paired controller inherited returns, flags and elapsed cycles must remain balanced. | [f757107](https://github.com/mstan/MegaManXSNESRecomp/commit/f757107), [101fc27](https://github.com/mstan/MegaManXSNESRecomp/commit/101fc27), [eff6da1](https://github.com/mstan/MegaManXSNESRecomp/commit/eff6da1) | `IMP-011`, `NAT-001`, `NAT-004`, `NAT-011`, `NAT-013`, `OBJ-004`, `NET-009`, `REL-003`, `REL-011` | Original controller/loop contracts; rare suspended continuations remain open. |
| G002 | Run the world/AI/audio/allocation once; repeat only owned actor/contact effects. | [b7fe680](https://github.com/mstan/MegaManXSNESRecomp/commit/b7fe680), [ee2a626](https://github.com/mstan/MegaManXSNESRecomp/commit/ee2a626), [5198a64](https://github.com/mstan/MegaManXSNESRecomp/commit/5198a64) | `NAT-005`, `NAT-014`, `WPN-031`, `WPN-033`, `DMG-013`, `OBJ-002`, `SCN-009`, `MAP-002`, `MAP-003`, `MAP-006`, `MAP-007`, `MAP-010`, `MAP-011`, `MAP-014`, `MAP-015`, `MAP-018`, `MAP-019`, `MAP-022`, `MAP-023`, `MAP-026`, `MAP-027`, `MAP-030`, `MAP-031`, `MAP-034`, `MAP-035`, `MAP-038`, `MAP-039`, `MAP-042`, `MAP-043`, `MAP-046`, `MAP-047`, `MAP-050`, `MAP-051`, `MAP-054`, `MAP-055` | Do not fix a force by blindly updating the enemy twice. |
| G003 | Read engine-assigned seats and native configured masks; preserve previous/new action edges across NMI. | [97018c1](https://github.com/mstan/MegaManXSNESRecomp/commit/97018c1), [c906dd8](https://github.com/mstan/MegaManXSNESRecomp/commit/c906dd8), [990d4fb](https://github.com/mstan/MegaManXSNESRecomp/commit/990d4fb) | `NAT-006`, `NAT-007`, `LIF-009`, `RES-010`, `RES-011`, `RES-014`, `OBJ-014`, `NET-006`, `NET-012`, `NET-013`, `NET-014`, `NET-015`, `REL-002`, `REL-005`, `REL-006` | Debug mapping is qualified; physical/pilot/reassignment cases remain. |
| G004 | Per-seat shot command, allocator latch, charge/effect loops and weapon locks cannot leak across projection. | [63d7421](https://github.com/mstan/MegaManXSNESRecomp/commit/63d7421), [b7fe680](https://github.com/mstan/MegaManXSNESRecomp/commit/b7fe680), [docs/coop-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-port.md) | `NAT-004`, `NAT-008`, `NAT-009`, `WPN-001`, `WPN-004`, `WPN-005`, `WPN-008`, `WPN-011`, `WPN-014`, `WPN-017`, `WPN-020`, `WPN-023`, `WPN-026`, `WPN-030` | Use X2's verified windows; do not copy X1 offsets. |
| G005 | Separate personal weapon energy from adjacent shared subtanks, upgrades and max HP. | [2cbe5e4](https://github.com/mstan/MegaManXSNESRecomp/commit/2cbe5e4), [docs/coop-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-port.md) | `NAT-002`, `WPN-005`, `WPN-008`, `WPN-011`, `WPN-014`, `WPN-017`, `WPN-020`, `WPN-023`, `WPN-026`, `WPN-029` | X1's proposed18-byte energy copy would overwrite tanks; X2 eight-word window is qualified. |
| G006 | Native enemy/body contact checks both seats, with native visibility and caller result preserved. | [6d2a505](https://github.com/mstan/MegaManXSNESRecomp/commit/6d2a505), [tests/mmx_coop_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_test.inc) | `NAT-012`, `DMG-001`, `DMG-002`, `DMG-003`, `DMG-004`, `MAP-002`, `MAP-006`, `MAP-010`, `MAP-014`, `MAP-018`, `MAP-022`, `MAP-026`, `MAP-030`, `MAP-034`, `MAP-038`, `MAP-042`, `MAP-046`, `MAP-050`, `MAP-054` | Qualify actual contact, not just registered hooks. |
| G007 | Projectile scan retries only a native miss; immune/reflected hits still consume native first-contact opportunity. | [docs/coop-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-port.md) | `WPN-003`, `DMG-017` | E100 confirms partner reaction80 loses native V1 to V0 when its true A0 hit is treated as a miss; WPN-003 is deferred I. Native hit/immunity/scan priority and projectile models pass, so HP or shot pixels alone would miss this caller-result defect. |
| G008 | Two attackers share enemy HP, immunity and fractional/hit history; native reactions run once. | [tests/mmx_coop_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_test.inc), [tests/mmx_boss_rush_coop_combat_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_boss_rush_coop_combat_test.inc) | `ZER-006`, `WPN-006`, `WPN-007`, `WPN-009`, `WPN-010`, `WPN-012`, `WPN-013`, `WPN-015`, `WPN-016`, `WPN-018`, `WPN-019`, `WPN-021`, `WPN-022`, `WPN-024`, `WPN-025`, `WPN-027`, `WPN-028`, `WPN-031`, `DMG-002`, `DMG-003`, `DMG-017`, `BOS-001`, `BOS-003`, `BOS-005`, `BOS-007`, `BOS-009`, `BOS-011`, `BOS-013`, `BOS-015` | Imported X1 weapon formulas are excluded; shared native-X2 response is applicable. |
| G009 | Capture stores its actual victim through hold/escape/release, not whichever actor currently owns the world. | [3270ea3](https://github.com/mstan/MegaManXSNESRecomp/commit/3270ea3), [7c7082c](https://github.com/mstan/MegaManXSNESRecomp/commit/7c7082c), [e703b7b](https://github.com/mstan/MegaManXSNESRecomp/commit/e703b7b) | `DMG-015`, `DMG-016`, `BOS-002`, `BOS-004`, `BOS-006`, `BOS-008`, `BOS-010`, `BOS-012`, `BOS-014`, `BOS-016`, `NET-027` | E130 actual class34 child grab/pin/escape passes fixed owners; changed world projection loses victim escape input (DMG-015 I). Multiple captors DMG-016 stays U. |
| G010 | Two captures can own different victims; destroying one must not free or teleport the other. | [e703b7b](https://github.com/mstan/MegaManXSNESRecomp/commit/e703b7b), [tests/mmx_coop_octopus_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_octopus_test.inc) | `DMG-016` | Separate-victim X2 runtime test remains. |
| G011 | Wind, vortex and upward currents apply personal motion with native facing/height rules and one source timer. | [5aa16d0](https://github.com/mstan/MegaManXSNESRecomp/commit/5aa16d0), [e703b7b](https://github.com/mstan/MegaManXSNESRecomp/commit/e703b7b), [98942f1](https://github.com/mstan/MegaManXSNESRecomp/commit/98942f1) | `NAT-014`, `WPN-007`, `WPN-010`, `WPN-013`, `WPN-016`, `WPN-019`, `WPN-022`, `WPN-025`, `WPN-028`, `DMG-013`, `DMG-014`, `OBJ-011`, `BOS-002`, `BOS-004`, `BOS-006`, `BOS-008`, `BOS-010`, `BOS-012`, `BOS-014`, `BOS-016` | Use X2 equivalents rather than porting X1 enemy classes. |
| G012 | An arrived actor must clear native spawn/in-play restrictions before forces/enemies query it. | [4a30961](https://github.com/mstan/MegaManXSNESRecomp/commit/4a30961), [docs/coop-interaction-ownership.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-interaction-ownership.md) | `LIF-001`, `LIF-002`, `DMG-014`, `OBJ-012` | Derive the X2 flag's meaning; X1's byte/bit is not a portable answer. E36 adds enrollment on the original class45 height-map arena floor with native support/clearance; other negative placement cases remain open. |
| G013 | Ground shock copies the actual stun countdown to eligible grounded actors and preserves original hurt pose. | [9637633](https://github.com/mstan/MegaManXSNESRecomp/commit/9637633), [b693107](https://github.com/mstan/MegaManXSNESRecomp/commit/b693107), [4711110](https://github.com/mstan/MegaManXSNESRecomp/commit/4711110) | `DMG-012`, `BOS-002`, `BOS-004`, `BOS-006`, `BOS-008`, `BOS-010`, `BOS-012`, `BOS-014`, `BOS-016` | Airborne/hidden/dead actors retain native exceptions. |
| G014 | Platforms need per-seat rider latches, top/side contact and native support/carry results. | [3089a80](https://github.com/mstan/MegaManXSNESRecomp/commit/3089a80), [732f4eb](https://github.com/mstan/MegaManXSNESRecomp/commit/732f4eb), [088678d](https://github.com/mstan/MegaManXSNESRecomp/commit/088678d) | `NAT-003`, `OBJ-001`, `OBJ-003`, `OBJ-006`, `OBJ-008`, `OBJ-011`, `MAP-001`, `MAP-005`, `MAP-009`, `MAP-013`, `MAP-017`, `MAP-021`, `MAP-025`, `MAP-029`, `MAP-033`, `MAP-037`, `MAP-041`, `MAP-045`, `MAP-049`, `MAP-053` | One shared boolean cannot represent both riders. |
| G015 | Natural falling/landing onto a moving support is stronger evidence than teleporting onto its height. | [744b476](https://github.com/mstan/MegaManXSNESRecomp/commit/744b476), [tests/mmx_coop_followup_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_followup_test.inc) | `OBJ-003`, `OBJ-005` | E95 generic airborne landing and E118 actual late class45 Jump/landing qualify OBJ-005. The earlier claw height-only probe still does not qualify OBJ-003. |
| G016 | Second contact starts from caller entry registers, not the first seat's return registers. | [f983118](https://github.com/mstan/MegaManXSNESRecomp/commit/f983118), [eff6da1](https://github.com/mstan/MegaManXSNESRecomp/commit/eff6da1) | `NAT-003`, `NAT-012`, `OBJ-003`, `NET-009` | Preserve successful return and native stack/DP. |
| G017 | Carry the partner on the same native tick, before the shared camera reads its position. | [72a6cef](https://github.com/mstan/MegaManXSNESRecomp/commit/72a6cef), [d2d5a4f](https://github.com/mstan/MegaManXSNESRecomp/commit/d2d5a4f) | `OBJ-007`, `OBJ-020` | E95 qualifies generic type2C same-frame carry before actual native camera consumption, both rosters and either sole survivor. Distinct vehicle timing remains OBJ-020. |
| G018 | Carry only actual riders; a player left on the ledge must not move with the elevator/cart. | [3c42da1](https://github.com/mstan/MegaManXSNESRecomp/commit/3c42da1), [tests/mmx_coop_owner_wide_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_owner_wide_test.inc) | `OBJ-001`, `OBJ-007` | E95 qualifies generic native carry timing and zero motion for nearby non-riders; distinct claw/elevator/vehicle handlers retain their own rows. |
| G019 | Cover every actual support/caller class, including late classes and standable boss bodies. | [63ba29e](https://github.com/mstan/MegaManXSNESRecomp/commit/63ba29e), [98942f1](https://github.com/mstan/MegaManXSNESRecomp/commit/98942f1), [docs/coop-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-port.md) | `OBJ-005`, `OBJ-006`, `OBJ-008`, `MAP-001`, `MAP-005`, `MAP-009`, `MAP-013`, `MAP-017`, `MAP-021`, `MAP-025`, `MAP-029`, `MAP-033`, `MAP-037`, `MAP-041`, `MAP-045`, `MAP-049`, `MAP-053` | A helper hook does not establish full mechanism coverage. |
| G020 | One-frame slab/drop transitions need P2's native drop/landing flags; preserve legitimate landing-frame input rules. | [6d1f58c](https://github.com/mstan/MegaManXSNESRecomp/commit/6d1f58c), [8371f13](https://github.com/mstan/MegaManXSNESRecomp/commit/8371f13), [tests/data/coop_highway_slab_drop.replay](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/data/coop_highway_slab_drop.replay) | `OBJ-004` | E147 qualifies the native vertical-cycle first-downward carry subset. E150 actual floor removal exposes P2 landing102 versus original/P1 at106 in both rosters; OBJ-004 is I. Preserve distinct object-specific slab/carry and native input acceptance for repair. |
| G021 | Canisters, columns and scrap-like solids need each body's native side push-out as well as top contact. | [e3887fd](https://github.com/mstan/MegaManXSNESRecomp/commit/e3887fd), [4717a1a](https://github.com/mstan/MegaManXSNESRecomp/commit/4717a1a), [63a2c1e](https://github.com/mstan/MegaManXSNESRecomp/commit/63a2c1e) | `OBJ-002`, `OBJ-009` | E96 qualifies representative native solid boundaries using current authored claw01:D822 cases plus existing generic/late height-map evidence; separate support/latch/vehicle IDs remain open. |
| G022 | Delayed laser/turret response stays bound to the actual sensor tripper, even after world projection changes. | [3c42da1](https://github.com/mstan/MegaManXSNESRecomp/commit/3c42da1), [tests/mmx_coop_kuwanger_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_kuwanger_test.inc) | `OBJ-010` | Find/test X2 delayed-target mechanisms. |
| G023 | Owned friendly projectiles that act as supports retain actual rider flags/standing pose and move once. | [54deba3](https://github.com/mstan/MegaManXSNESRecomp/commit/54deba3), [e703b7b](https://github.com/mstan/MegaManXSNESRecomp/commit/e703b7b) | `WPN-007`, `WPN-010`, `WPN-013`, `WPN-016`, `WPN-019`, `WPN-022`, `WPN-025`, `WPN-028`, `WPN-033` | X1 Shotgun Ice itself is excluded; resolve applicability to native X2 projectiles. |
| G024 | P2 can board an empty vehicle and immediately own its native pilot projection/input. | [436322d](https://github.com/mstan/MegaManXSNESRecomp/commit/436322d) | `OBJ-013`, `OBJ-017`, `OBJ-019` | E12 proves seeded native Rabbit boarding/priority; authored admission, destruction and Chaser remain. Singleton vehicle state stays world-owned. |
| G025 | Pilot jump/dash/punch need correct newly pressed edges as well as held directions. | [990d4fb](https://github.com/mstan/MegaManXSNESRecomp/commit/990d4fb) | `NAT-007`, `OBJ-014`, `OBJ-019` | OBJ-014 passes actual native Rabbit motion and pilot-owned punch boxes on Windows/Linux (E12); Chaser remains. |
| G026 | A returning P1 must not steal an occupied P2 vehicle or controls. | `beads-8wg.1.97`, [tests/mmx_coop_owner_wide_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_owner_wide_test.inc) | `LIF-008`, `OBJ-015` | OBJ-015 passes E12/E13: P2 input/projection, private inventories and actual native camera follow survive P1 ground rejoin on both OSes/rosters. E80 qualifies the active doorway script gate, but LIF-008 is I: real clear ground beside the P2 Chaser is rejected by the shared mountedY+32 return lookup. Positive Chaser return remains for the final fix pass. |
| G027 | Reject voluntary departure while piloting without breaking input; handle destruction/death via original lifecycle. | [41a678b](https://github.com/mstan/MegaManXSNESRecomp/commit/41a678b), [tests/mmx_coop_death_armor_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_death_armor_test.inc) | `OBJ-016`, `OBJ-017`, `OBJ-020` | OBJ-016 passes E12. E14 also matches the original first Up+B departure with retained resources/lives and rollback on both OSes/rosters; destruction/death and Chaser remain. Ordinary airborne withdrawal is separate. |
| G028 | Pilot facing, cockpit/head placement and helmet use the actual vehicle and correct source art. | [bfd87ce](https://github.com/mstan/MegaManXSNESRecomp/commit/bfd87ce), [be2b089](https://github.com/mstan/MegaManXSNESRecomp/commit/be2b089), [7f49250](https://github.com/mstan/MegaManXSNESRecomp/commit/7f49250) | `VIS-009`, `OBJ-018` | OBJ-018 passes E13 original X3 idle helmet/shoulders crop at native Rabbit head, including X2's split8px punch frame. Both facings match actual OAM through jump/dash/punch with zero measured error. X armor acquisition/fades remain VIS-009. |
| G029 | Taller Zero must fit native dash passages and preserve wall-stop/turnaround physics without a standing overlap. | [16f36f3](https://github.com/mstan/MegaManXSNESRecomp/commit/16f36f3), [9ef56e5](https://github.com/mstan/MegaManXSNESRecomp/commit/9ef56e5), [f77a4bd](https://github.com/mstan/MegaManXSNESRecomp/commit/f77a4bd) | `LIF-002`, `ZER-002`, `ZER-011`, `ZER-013`, `ZER-014`, `ZER-015`, `ZER-016`, `ZER-017`, `ZER-018`, `ZER-019`, `ZER-020`, `ZER-021`, `ZER-022`, `ZER-023`, `ZER-024`, `ZER-026` | No actual X2 low-passage transition is qualified yet. |
| G030 | Original charge/combo and animation survive native landing recovery; preserve actual X3 timing and source graphs. | [7c3eb1e](https://github.com/mstan/MegaManXSNESRecomp/commit/7c3eb1e), [63ba29e](https://github.com/mstan/MegaManXSNESRecomp/commit/63ba29e), [39aecba](https://github.com/mstan/MegaManXSNESRecomp/commit/39aecba) | `ZER-001`, `ZER-002`, `ZER-003`, `ZER-004`, `ZER-005`, `ZER-007`, `ZER-008`, `ZER-009`, `ZER-010`, `ZER-013`, `ZER-014`, `ZER-015`, `ZER-016`, `ZER-017`, `ZER-018`, `ZER-019`, `ZER-020`, `ZER-021`, `ZER-022`, `ZER-023`, `ZER-024`, `ZER-027`, `NET-005` | Do not infer charge retention from a valid idle/landing pose. E30 identifies7B as native bike choreography and qualifies original Zero pilot art plus scripted jump/release; its vehicle presenter does not require a fabricated X3 graph. E34 explicitly adapts original Zero30/34 for Giga79/7A using X1 Hadouken precedent; native cast, original pixels and composed rollback pass both seats/facings/OSes. |
| G031 | Private body/projectile/effect art cannot borrow shared CHR after the other actor overwrites it. | [5490d78](https://github.com/mstan/MegaManXSNESRecomp/commit/5490d78), [744b476](https://github.com/mstan/MegaManXSNESRecomp/commit/744b476), [884b40b](https://github.com/mstan/MegaManXSNESRecomp/commit/884b40b) | `IMP-002`, `VIS-001`, `VIS-002`, `VIS-003`, `VIS-004`, `VIS-010`, `VIS-013`, `WPN-006`, `WPN-009`, `WPN-012`, `WPN-015`, `WPN-018`, `WPN-021`, `WPN-024`, `WPN-027`, `WPN-032` | X2 normal body/shot checkpoints pass; other effects remain. |
| G032 | All projectile kinds/full pose IDs and partial DMA inheritance matter, including retained bottom-row tiles. | [e703b7b](https://github.com/mstan/MegaManXSNESRecomp/commit/e703b7b), [6f36060](https://github.com/mstan/MegaManXSNESRecomp/commit/6f36060), [docs/coop-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-port.md) | `VIS-011`, `WPN-002`, `WPN-006`, `WPN-009`, `WPN-012`, `WPN-015`, `WPN-018`, `WPN-021`, `WPN-024`, `WPN-027` | E91/E93 qualify WPN-002 simultaneous interference, including actual class1D follow-up/Zero second beams and natural240-update family retirement, against each same-owner solo lane: both rosters/facings, native pending uploads/growth/flight/retirement and rollback. E92 confirms native X follow-up class1D/group54 bitmap corruption against original Cx4/OAM/VRAM in both seats/facings (VIS-011 deferred I). Charged special-weapon criteria remain open. |
| G033 | A reused slot's stale DMA directory is invalid while the new pose request is still pending. | [5bedf28](https://github.com/mstan/MegaManXSNESRecomp/commit/5bedf28) | `VIS-012`, `WPN-004` | Later X1 fix absent from the initial 8a180 baseline. VIS-012 now passes actual X2 native slot reuse on both OSes (E11); pool pressure WPN-004 remains open. |
| G034 | Dash/owned effects track creator position/action, retire on lifecycle exits and restore caller projection. | [884b40b](https://github.com/mstan/MegaManXSNESRecomp/commit/884b40b), [tests/mmx_coop_followup_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_followup_test.inc) | `VIS-010`, `VIS-014`, `ZER-012` | E82 confirms VIS-010: actual P2 dash flame has0 visible/draw samples in both rosters versus8 original/P1; defer native effect owner/lifetime repair. Keep native art/timing; no generated replacement sprites. |
| G035 | Character-specific geometry/head probes and tile-removal heights must match the actual body, not X's dimensions. | [11e1708](https://github.com/mstan/MegaManXSNESRecomp/commit/11e1708), [docs/zero-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/zero-port.md) | `IMP-011`, `NAT-010`, `ZER-013`, `ZER-014`, `ZER-015`, `ZER-016`, `ZER-017`, `ZER-018`, `ZER-019`, `ZER-020`, `ZER-021`, `ZER-022`, `ZER-023`, `ZER-024`, `DMG-011`, `SCN-013`, `SCN-014` | Late innate block-crush feature is excluded; collision/probe gotcha remains applicable. |
| G036 | Native live charge/body/weapon palettes stay private and preserve original colors/fades. | [bde027d](https://github.com/mstan/MegaManXSNESRecomp/commit/bde027d), [d790989](https://github.com/mstan/MegaManXSNESRecomp/commit/d790989) | `IMP-002`, `VIS-004`, `VIS-005` | X2 charge palette and normal art checkpoints pass. |
| G037 | Authored stage priority changes must propagate to a living partner in the same frame. | [f7972a9](https://github.com/mstan/MegaManXSNESRecomp/commit/f7972a9) | `VIS-016` | Copying priority only at join is insufficient. |
| G038 | Mutual X/Zero overlap must not flip with roster/projection; retain transparency and native world occlusion. | [0af7d6a](https://github.com/mstan/MegaManXSNESRecomp/commit/0af7d6a), [3f2d445](https://github.com/mstan/MegaManXSNESRecomp/commit/3f2d445), `beads-8wg.1.148` | `VIS-015` | Later X1 owner correction; X2 remains unqualified. |
| G039 | Hidden/wrapped OAM must not become visible just because an independent/wide view sees its coordinates. | [8e88f96](https://github.com/mstan/MegaManXSNESRecomp/commit/8e88f96) | `VIS-018` | Preserve native visibility, not only coordinate inclusion. |
| G040 | Weather/subscreen effects cover the selected viewport without altering native center pixels or HUD/world occlusion. | [0af7d6a](https://github.com/mstan/MegaManXSNESRecomp/commit/0af7d6a), `beads-8wg.1.148` | `CAM-011`, `MAP-003`, `MAP-007`, `MAP-011`, `MAP-015`, `MAP-019`, `MAP-023`, `MAP-027`, `MAP-031`, `MAP-035`, `MAP-039`, `MAP-043`, `MAP-047`, `MAP-051`, `MAP-055` | Target X2 weather; do not port Penguin's exact layer signature. |
| G041 | Native meter fill, caps, badges, blank ammo and layout semantics must stay readable in both roster/aspect arrangements. | [193f1ef](https://github.com/mstan/MegaManXSNESRecomp/commit/193f1ef), [864b64c](https://github.com/mstan/MegaManXSNESRecomp/commit/864b64c), [docs/compact-coop-hud-plan.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/compact-coop-hud-plan.md) | `RES-010`, `VIS-006`, `VIS-007`, `VIS-008` | Approved X2 four-column layout takes precedence over X1 compact default. |
| G042 | Pickups retain collector-only HP/ammo, shared overflow/tanks and exactly one shared life. | [2cbe5e4](https://github.com/mstan/MegaManXSNESRecomp/commit/2cbe5e4), [tests/mmx_coop_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_test.inc) | `RES-001`, `RES-002`, `RES-003`, `RES-004`, `RES-005`, `RES-006`, `RES-007`, `RES-012`, `NET-007` | X2 six basic native pickup scenarios pass; actual upgrades remain. |
| G043 | If native refill freezes terrain collision, stop both actors' physics too; otherwise airborne partners penetrate floors. | [6ce61dd](https://github.com/mstan/MegaManXSNESRecomp/commit/6ce61dd), `beads-8wg.1.78` | `RES-015`, `RES-016`, `NET-007` | E28 passes actual airborne ordinary refill, either collector and both rosters/OSes:33 frozen updates, original-floor landing without penetration and active/release rollback. E27 separately qualifies special acquisition locks. |
| G044 | Heart/Sub Tank locks differ from ordinary refill; do not misclassify them as scenes or stop death countdowns. | [5e47b5c](https://github.com/mstan/MegaManXSNESRecomp/commit/5e47b5c), [tests/mmx_coop_owner_wide_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_owner_wide_test.inc) | `RES-008`, `RES-009`, `RES-016`, `SCN-015` | E27 qualifies actual Heart/Sub Tank locks, both collector/fallen seats and rosters on both OSes: living physics pause, corpse timers continue, native grants/lives/status and rollback hold. Broader acquisitions/HUDs and ordinary refill landing remain open. |
| G045 | Keep counterpart transport through the full native script/demo terminator; return at its actual endpoint/clear support. | [6cc4c40](https://github.com/mstan/MegaManXSNESRecomp/commit/6cc4c40), [8931edd](https://github.com/mstan/MegaManXSNESRecomp/commit/8931edd), [3270ea3](https://github.com/mstan/MegaManXSNESRecomp/commit/3270ea3) | `LIF-016`, `OBJ-012`, `SCN-001`, `SCN-002`, `SCN-004`, `SCN-006`, `SCN-010`, `SCN-011`, `SCN-012`, `SCN-013`, `SCN-015`, `STY-001`, `STY-002`, `STY-003`, `STY-004`, `STY-005`, `STY-006`, `STY-007`, `STY-008` | No early cleared flag or arbitrary timeout may replace the original lifetime. |
| G046 | Symmetric Select uses independent hold/arming counters and living-visible teammate guards. | [dad817b](https://github.com/mstan/MegaManXSNESRecomp/commit/dad817b), [a5c9b2e](https://github.com/mstan/MegaManXSNESRecomp/commit/a5c9b2e) | `LIF-003`, `LIF-004`, `LIF-005`, `LIF-007`, `LIF-009` | Basic X2 timing/rejoin passes; all guards are separate. |
| G047 | Never remove the last playable actor; vehicle/dead/dying/absent cases require explicit lifecycle ownership. | [41a678b](https://github.com/mstan/MegaManXSNESRecomp/commit/41a678b), [docs/coop-interaction-ownership.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-interaction-ownership.md) | `LIF-005`, `LIF-008`, `LIF-010`, `SCN-016` | Approved X2 fallen-until-restart policy differs from later X1 paid revival. |
| G048 | Transfer world ownership at fatal contact before native boss AI latches player-dead immunity. | [1014232](https://github.com/mstan/MegaManXSNESRecomp/commit/1014232), [tests/mmx_coop_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_test.inc) | `LIF-011`, `DMG-006`, `DMG-008`, `BOS-002`, `BOS-004`, `BOS-006`, `BOS-008`, `BOS-010`, `BOS-012`, `BOS-014`, `BOS-016`, `NET-012` | X2 generic enemy survival is not a boss-immunity regression test. |
| G049 | Keep native hurt immunity/knockback/flicker for both actors; stale protection cannot make a survivor invulnerable. | [3c7e8c7](https://github.com/mstan/MegaManXSNESRecomp/commit/3c7e8c7), [71843b5](https://github.com/mstan/MegaManXSNESRecomp/commit/71843b5) | `DMG-005`, `BOS-002`, `BOS-004`, `BOS-006`, `BOS-008`, `BOS-010`, `BOS-012`, `BOS-014`, `BOS-016` | Do not clear legitimate native post-hit protection. |
| G050 | Final hits must reach real native defeat/transition semantics, including transformations and scripted recovery. | [818e299](https://github.com/mstan/MegaManXSNESRecomp/commit/818e299), [tests/mmx_boss_rush_coop_combat_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_boss_rush_coop_combat_test.inc) | `DMG-018`, `BOS-001`, `BOS-002`, `BOS-003`, `BOS-004`, `BOS-005`, `BOS-006`, `BOS-007`, `BOS-008`, `BOS-009`, `BOS-010`, `BOS-011`, `BOS-012`, `BOS-013`, `BOS-014`, `BOS-015`, `BOS-016`, `BOS-017`, `BOS-018`, `BOS-019`, `BOS-020`, `BOS-021`, `BOS-022`, `BOS-023`, `BOS-024`, `STY-009`, `STY-010`, `STY-011`, `STY-013`, `STY-014`, `MAP-004`, `MAP-008`, `MAP-012`, `MAP-016`, `MAP-020`, `MAP-024`, `MAP-028`, `MAP-032`, `MAP-036`, `MAP-040`, `MAP-044`, `MAP-048`, `MAP-052`, `MAP-056` | X2 stage1 successor and story Zero mode8 differ; do not equate removal/HP0 universally. E36 qualifies all eight native rematch encounter/result contracts, retaining actual victory bits/hub return and unchanged lives; normal all-pattern rows remain open. |
| G051 | Use actual native pit/level-bottom rules; separate a real pit from a safe lower route left below camera. | [f426fa7](https://github.com/mstan/MegaManXSNESRecomp/commit/f426fa7), [7f83bfd](https://github.com/mstan/MegaManXSNESRecomp/commit/7f83bfd), [tests/mmx_coop_views_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_views_test.inc) | `DMG-009`, `DMG-011`, `OBJ-020`, `CAM-005`, `MAP-001`, `MAP-005`, `MAP-009`, `MAP-013`, `MAP-017`, `MAP-021`, `MAP-025`, `MAP-029`, `MAP-033`, `MAP-037`, `MAP-041`, `MAP-045`, `MAP-049`, `MAP-053` | E22 qualifies actual native pit fatality/survivor ownership on both rosters/OSes. Offscreen rescue and safe lower-route recovery remain separate tests. |
| G052 | Each death keeps native sound/orbs/emitter colors; overlapping fatalities still spend one team life. | [9cf5f28](https://github.com/mstan/MegaManXSNESRecomp/commit/9cf5f28), [tests/mmx_coop_death_armor_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_death_armor_test.inc) | `LIF-012`, `LIF-013`, `VIS-013`, `DMG-009`, `DMG-010`, `MAP-003`, `MAP-007`, `MAP-011`, `MAP-015`, `MAP-019`, `MAP-023`, `MAP-027`, `MAP-031`, `MAP-035`, `MAP-039`, `MAP-043`, `MAP-047`, `MAP-051`, `MAP-055` | E23 restores each actual pit victim's native countdown/sound/all48 orb actors and one-life retry on both rosters/OSes. E24-E26 qualify original body cases; E29 qualifies native orb art/emitter colors, lag uploads, white flash and composed rollback on both OSes (VIS-013). E56 qualifies direct rendered sequential/simultaneous contact, pending charge and native Giga coexistence on both OSes (LIF-013), retaining original finite effect/OAM limits. |
| G053 | Stage adoption must be reachable after ID changes and clear stale corpse/weapon/attack/arrival state. | [01dbb86](https://github.com/mstan/MegaManXSNESRecomp/commit/01dbb86), [98744b3](https://github.com/mstan/MegaManXSNESRecomp/commit/98744b3), [fce4ff8](https://github.com/mstan/MegaManXSNESRecomp/commit/fce4ff8) | `LIF-014`, `LIF-015`, `LIF-017`, `SCN-008`, `BOS-001`, `BOS-003`, `BOS-005`, `BOS-007`, `BOS-009`, `BOS-011`, `BOS-013`, `BOS-015`, `STY-012`, `MAP-004`, `MAP-008`, `MAP-012`, `MAP-016`, `MAP-020`, `MAP-024`, `MAP-028`, `MAP-032`, `MAP-036`, `MAP-040`, `MAP-044`, `MAP-048`, `MAP-052`, `MAP-056`, `NET-010`, `REL-016` | Voluntary return preserves inventory; E81 qualifies native different-stage/retry reset with genuine pending X/Zero attacks, original initial selection, cleared private combat, fresh projectile pixels and actual rollback in both rosters. |
| G054 | Voluntary/scripted return preserves personal inventory and uses source-backed teleport presentation. | [a5c9b2e](https://github.com/mstan/MegaManXSNESRecomp/commit/a5c9b2e), [6974a04](https://github.com/mstan/MegaManXSNESRecomp/commit/6974a04) | `LIF-006`, `LIF-016`, `SCN-004` | E21 fixes native Zero-owned stage-clear departure in both seats/OSes with original X3 poses, exact pixels/placement and rollback. Voluntary and counterpart transport still remain; safe placement alone is not their beam acceptance. |
| G055 | Either door entrant needs correct world/scene ownership and its own camera limits/current/previous origin. | [6974a04](https://github.com/mstan/MegaManXSNESRecomp/commit/6974a04), [6faeb10](https://github.com/mstan/MegaManXSNESRecomp/commit/6faeb10) | `CAM-006`, `CAM-014`, `SCN-001`, `SCN-006`, `STY-001`, `STY-002`, `STY-003`, `STY-004`, `STY-005`, `STY-006`, `STY-007`, `STY-008`, `NET-019` | Critical independent-shaft regression; unified stage2 and vertical independent are different gates. |
| G056 | Project the scene owner before teleport/scene early returns; protect parked living actors and never revive fallen ones. | [7f83bfd](https://github.com/mstan/MegaManXSNESRecomp/commit/7f83bfd), [tests/mmx_coop_eagle_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_eagle_test.inc) | `LIF-016`, `RES-013`, `SCN-002`, `SCN-003`, `SCN-016`, `STY-001`, `STY-002`, `STY-003`, `STY-004`, `STY-005`, `STY-006`, `STY-007`, `STY-008`, `NET-019` | X2 mechanical story/door checkpoints are bounded. |
| G057 | Unified camera uses correct midpoint and catches up either living actor over floor without rescuing real pits. | [836f7d0](https://github.com/mstan/MegaManXSNESRecomp/commit/836f7d0), [64bd6cd](https://github.com/mstan/MegaManXSNESRecomp/commit/64bd6cd), [a07e0e3](https://github.com/mstan/MegaManXSNESRecomp/commit/a07e0e3) | `CAM-001`, `CAM-002`, `CAM-004`, `CAM-005`, `MAP-001`, `MAP-005`, `MAP-009`, `MAP-013`, `MAP-017`, `MAP-021`, `MAP-025`, `MAP-029`, `MAP-033`, `MAP-037`, `MAP-041`, `MAP-045`, `MAP-049`, `MAP-053` | X2 has horizontal224px tether; general vertical catch-up remains. |
| G058 | Dr. Light/armor interactions follow eligible X and native object timing, not merely world camera/anchor. | [5ac74b3](https://github.com/mstan/MegaManXSNESRecomp/commit/5ac74b3), [b23514a](https://github.com/mstan/MegaManXSNESRecomp/commit/b23514a), [e35486d](https://github.com/mstan/MegaManXSNESRecomp/commit/e35486d), `beads-8wg.1.87` | `NAT-015`, `SCN-005`, `SCN-010`, `SCN-011`, `SCN-012`, `SCN-013`, `SCN-014`, `SCN-016`, `STY-009`, `STY-010`, `STY-011` | Unavailable-X behavior must not revive or grant the wrong role. |
| G059 | X-specific dialogue and original story NPCs are distinct from co-op Zero and the player who leads the world. | [059e6cc](https://github.com/mstan/MegaManXSNESRecomp/commit/059e6cc), [2d949f4](https://github.com/mstan/MegaManXSNESRecomp/commit/2d949f4), [832b1bb](https://github.com/mstan/MegaManXSNESRecomp/commit/832b1bb) | `NAT-015`, `SCN-005`, `SCN-009`, `SCN-014`, `SCN-016`, `STY-001`, `STY-002`, `STY-003`, `STY-004`, `STY-005`, `STY-006`, `STY-007`, `STY-008`, `STY-009`, `STY-010`, `STY-011`, `STY-012`, `STY-013`, `STY-014`, `MAP-004`, `MAP-008`, `MAP-012`, `MAP-016`, `MAP-020`, `MAP-024`, `MAP-028`, `MAP-032`, `MAP-036`, `MAP-040`, `MAP-044`, `MAP-048`, `MAP-052`, `MAP-056` | E61/E62 qualify original Sigma/ending roles for both rosters/entrants and preserve fallen co-op Zero separately from story Zero. E107-E110 qualify all three native part awards and partial/all retry, stage and password persistence. Unavailable-X script interruptions retain SCN-016. |
| G060 | Native scene/boss/door controllers must allocate at the correct frontier and advance exactly once. | `beads-8wg.1.65`, [197fa8d](https://github.com/mstan/MegaManXSNESRecomp/commit/197fa8d), [832b1bb](https://github.com/mstan/MegaManXSNESRecomp/commit/832b1bb), [docs/netplay-independent-cameras.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/netplay-independent-cameras.md) | `CAM-008`, `CAM-009`, `CAM-010`, `SCN-007`, `SCN-008`, `BOS-017`, `BOS-018`, `BOS-019`, `BOS-020`, `BOS-021`, `BOS-022`, `BOS-023`, `BOS-024`, `STY-009`, `STY-010`, `STY-011`, `MAP-002`, `MAP-006`, `MAP-010`, `MAP-014`, `MAP-018`, `MAP-022`, `MAP-026`, `MAP-030`, `MAP-034`, `MAP-038`, `MAP-042`, `MAP-046`, `MAP-050`, `MAP-054`, `NET-026` | X2 stage2/final Zero early-stream hazards are concrete analogues. |
| G061 | Same-stage checkpoint restart resets/rearms widened spawn history, not just a different stage or load. | [4c45567](https://github.com/mstan/MegaManXSNESRecomp/commit/4c45567), [docs/coop-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-port.md) | `CAM-007`, `MAP-002`, `MAP-004`, `MAP-006`, `MAP-008`, `MAP-010`, `MAP-012`, `MAP-014`, `MAP-016`, `MAP-018`, `MAP-020`, `MAP-022`, `MAP-024`, `MAP-026`, `MAP-028`, `MAP-030`, `MAP-032`, `MAP-034`, `MAP-036`, `MAP-038`, `MAP-040`, `MAP-042`, `MAP-044`, `MAP-046`, `MAP-048`, `MAP-050`, `MAP-052`, `MAP-054`, `MAP-056` | E87 qualifies actual same-stage native/wide record clearing/reallocation and one-life retry, both rosters and reachable owners, with sixteen pre/post canonical replays. No X1 host cursor is ported and no full native route audit is added. |
| G062 | Unified stays default; independent policy must be agreed and displayed seat comes from session assignment, not device index. | [98a661e](https://github.com/mstan/MegaManXSNESRecomp/commit/98a661e), [0af77b8](https://github.com/mstan/MegaManXSNESRecomp/commit/0af77b8) | `CAM-013`, `NET-020`, `NET-022` | E89 real waiting room and rollback transport qualify supported unified roster/view adoption and stale-plan refusal before frame0, both rosters/local source paths. Independent camera agreement remains unimplemented/unqualified; NET-020 stays partial U. Offline local split remains outside scope. |
| G063 | Use unions of whole activation rectangles, never mixed X/Y or the empty gap; retain finite native pools. | [0af77b8](https://github.com/mstan/MegaManXSNESRecomp/commit/0af77b8), [docs/netplay-independent-cameras.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/netplay-independent-cameras.md) | `CAM-008`, `NET-021`, `NET-028` | Do not solve missing actors by keeping everything alive indefinitely. |
| G064 | Native AI targets an eligible living body and restores its caller; already captured/inactive actors are ineligible. | [7c7082c](https://github.com/mstan/MegaManXSNESRecomp/commit/7c7082c), [docs/netplay-independent-cameras.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/netplay-independent-cameras.md) | `NAT-014`, `NET-027` | World ownership and nearest eligible target are different concepts. |
| G065 | Rollback-owned visits stop stationary rescan respawns, preserve collected flags and rearm correctly on leave/reentry. | [0af77b8](https://github.com/mstan/MegaManXSNESRecomp/commit/0af77b8) | `CAM-008`, `NET-025`, `NET-026` | Independent X2 world implementation remains. |
| G066 | Shot/effect lifetime uses creator simulation view, never local presentation seat. | [docs/netplay-independent-cameras.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/netplay-independent-cameras.md) | `NET-022`, `NET-029` | Rendering cannot select or mutate the simulation actor. |
| G067 | Boss/scene replacement/entry cannot run in the native menu camera or admit adjacent encounters. | [8e0524d](https://github.com/mstan/MegaManXSNESRecomp/commit/8e0524d), [59c5abc](https://github.com/mstan/MegaManXSNESRecomp/commit/59c5abc) | `SCN-007`, `BOS-017`, `BOS-018`, `BOS-019`, `BOS-020`, `BOS-021`, `BOS-022`, `BOS-023`, `BOS-024` | Custom X1 endless Boss Rush is excluded; native X2 rematches need this regression class. |
| G068 | Per-seat limits, map wraps and restored pan history survive door transfers and view activation. | [955cdd6](https://github.com/mstan/MegaManXSNESRecomp/commit/955cdd6), [6faeb10](https://github.com/mstan/MegaManXSNESRecomp/commit/6faeb10), [7592a20](https://github.com/mstan/MegaManXSNESRecomp/commit/7592a20) | `CAM-003`, `CAM-006`, `CAM-012`, `CAM-014`, `CAM-016` | Never discard valid restored bounds merely when enabling presentation. |
| G069 | Native stationary-body room pans remain visible through both directions, fight/defeat/release and mid-pan restore. | [bdc843a](https://github.com/mstan/MegaManXSNESRecomp/commit/bdc843a), [5cf5a11](https://github.com/mstan/MegaManXSNESRecomp/commit/5cf5a11) | `CAM-015`, `CAM-016`, `NET-030` | X2 independent views must preserve native pan deltas, not derive everything from body position. |
| G070 | Read-only rendering/view selection must not change native future, draw count or pixels on existing backends. | [725377b](https://github.com/mstan/MegaManXSNESRecomp/commit/725377b), [tests/mmx_coop_views_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_views_test.inc) | `VIS-017`, `REL-011`, `REL-012` | E88 retains the shared render-count checksum gap; E97 adds REL-012 native heavy-scene slowdown57/54/57 world updates per64 hardware frames after priming, both rosters. Host/frame-pacing acceptance remains required. |
| G071 | Serialize player/native continuation ownership and verify actual rollback, not just snapshot storage. | [tests/mmx_coop_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_test.inc), [tests/mmx_coop_replay_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_replay_test.inc) | `NAT-011`, `NAT-013`, `WPN-032`, `SCN-003`, `NET-001`, `NET-002`, `NET-003`, `NET-004`, `NET-005`, `NET-006`, `NET-007`, `NET-009`, `NET-010`, `NET-011`, `NET-016`, `NET-017`, `NET-019` | Current-build correctness only; no old-save migration requirement. |
| G072 | Test the actual rewind modal/filmstrip/oldest history/confirm/cancel with active co-op tasks and charges. | [tests/mmx_coop_owner_wide_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_owner_wide_test.inc), `beads-8wg.1.98` | `NET-008` | A memory restore alone is insufficient. |
| G073 | Session options/assets/roster/profile and trusted imports must agree; preserve native saves/settings and record actual input identity. | [docs/netplay.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/netplay.md), [tests/mmx_netplay_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_netplay_test.inc) | `IMP-001`, `IMP-003`, `IMP-004`, `IMP-005`, `IMP-006`, `IMP-007`, `IMP-008`, `IMP-009`, `IMP-012`, `NET-002`, `NET-011`, `NET-012`, `NET-013`, `NET-014`, `NET-015`, `NET-016`, `NET-017`, `NET-018`, `NET-020`, `NET-023`, `NET-024`, `REL-001`, `REL-002`, `REL-003`, `REL-004`, `REL-010`, `REL-014`, `REL-016` | Cross-OS same-file replay does not establish active mixed-peer compatibility. |
| G074 | Real keyboard/controller ownership, Unicode install paths, portable dependencies and normal owner window/audio need runtime checks. | [97018c1](https://github.com/mstan/MegaManXSNESRecomp/commit/97018c1), `beads-8wg.1.64`, [3573d8f](https://github.com/mstan/MegaManXSNESRecomp/commit/3573d8f), [tests/mmx_coop_test.inc](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/tests/mmx_coop_test.inc) | `IMP-010`, `IMP-012`, `CAM-010`, `NET-024`, `REL-005`, `REL-006`, `REL-007`, `REL-008`, `REL-009`, `REL-010`, `REL-013`, `REL-014`, `REL-015`, `REL-016` | E94 qualifies actual cancel/disconnect plus16 fresh native offline controls; literal automatic launcher handoff, installed-package and physical-controller gates remain REL-005/006/016. Dummy inputs/local development libraries do not establish those. |
| G075 | A rejected fixture or stale retained camera bounds is not a runtime defect or gameplay pass. | [6fc091f](https://github.com/mstan/MegaManXSNESRecomp/commit/6fc091f), `beads-8wg.1.146`, `beads-8wg.1.152` | Global evidence/fixture rule; no extra gameplay count | Global qualification rule, not an extra counted gameplay task. |
| G076 | Native armor parts/state must survive transport, arrival, pause/preview/resume fades and roster changes. | [9637633](https://github.com/mstan/MegaManXSNESRecomp/commit/9637633), [fce4ff8](https://github.com/mstan/MegaManXSNESRecomp/commit/fce4ff8), [57fdc76](https://github.com/mstan/MegaManXSNESRecomp/commit/57fdc76) | `LIF-017`, `VIS-009` | E83 confirms VIS-009: actual earned leg armor remains initialized but disappears after P2 X returns under Zero ownership and after either menu. Defer the native armor draw-owner repair. Later donor-armor features stay excluded. |
| G077 | Partial raster capture must keep the stock fallback frame instead of blank/stale output. | [5edbe99](https://github.com/mstan/MegaManXSNESRecomp/commit/5edbe99) | `VIS-017` | E88 source applicability: X2DrawPpuFrame scans live PPU with SimpleHdma; X2 has no X1 MmxRendererCaptureLine/incremental prefix-capture path. Do not add one solely to port this failure case. Preserve both existing PPU implementations; their qualification remains required. |
| G078 | Background maps/CHR resources bind per source span/view through pans, not stale previous-view resources. | [7e55826](https://github.com/mstan/MegaManXSNESRecomp/commit/7e55826), [976f590](https://github.com/mstan/MegaManXSNESRecomp/commit/976f590), [5640b0d](https://github.com/mstan/MegaManXSNESRecomp/commit/5640b0d) | `NET-030` | Independent X2 raster binding remains. |
| G079 | Boss actor turnover/death must not retain stale per-player hurt protection or suppress legitimate survivor damage. | [3c7e8c7](https://github.com/mstan/MegaManXSNESRecomp/commit/3c7e8c7), [71843b5](https://github.com/mstan/MegaManXSNESRecomp/commit/71843b5), `beads-s6r3` | `DMG-005`, `DMG-008` | E54 qualifies actual survivor boss damage; E59 qualifies both native hurt directions and death-during-recoil/blink continuity. Broader boss/force/route checks remain open. |
| G080 | Weapon-get demonstrations own original actor/input/projectile pools after any previous personal weapon selection. | [63ba29e](https://github.com/mstan/MegaManXSNESRecomp/commit/63ba29e), [docs/coop-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/coop-port.md) | `SCN-015` | E20 source-backed non-applicable to ordinary X2 stage clears: common00:99E8 goes directly to password00:9A0D without a weapon-use demo. Actual native/co-op password pixels, rollback and continuation match on both rosters/OSes. Applicable normal capsule streams pass E16-E19; secret capsule remains in SCN-015. |
| G081 | Stopped-slide resume and moving/wall-stopped turnaround restore signed speed, direction and native collision behavior. | [b7e3178](https://github.com/mstan/MegaManXSNESRecomp/commit/b7e3178), [f77a4bd](https://github.com/mstan/MegaManXSNESRecomp/commit/f77a4bd), [9ef56e5](https://github.com/mstan/MegaManXSNESRecomp/commit/9ef56e5) | `ZER-025`, `ZER-026`, `ZER-027` | E63 qualifies ordinary native hurt/charge retention/cancellation against frozen X1. E148 confirms original-Zero slide applicability but rejects the fixed roof because original X/dash are obstructed too; dedicated valid X2 slide/turn tests remain. |
| G082 | Original attacks must obey native fire locks; opening pause must not erase Start during an active saber. | [f655b5e](https://github.com/mstan/MegaManXSNESRecomp/commit/f655b5e), [docs/zero-port.md](https://github.com/mstan/MegaManXSNESRecomp/blob/8a1806c1fa2ce53a9a82f22e3ff0ef1c9825579c/docs/zero-port.md) | `NAT-009`, `RES-014`, `ZER-006`, `ZER-012`, `ZER-028`, `WPN-030` | Extension-only features excluded; native lock and original-saber menu semantics still apply. |

## Scope differences: do not blindly port

| X1 feature/history | X2 disposition |
| --- | --- |
| Imported X1/X2/X3 weapon sets and their special formulas | Excluded. Use X2 native eight weapons; preserve applicable ownership/art/time-effect gotchas. |
| Optional Modern/Saber Zero extension packages and donor art/tuning | Excluded. Original X3 Zero buster/combo/saber behavior remains required. |
| Single-player character exchange | Excluded; co-op roster remains explicit. |
| Compact HUD default / alternate layout | Approved X2 four fixed columns remain. Native fill/caps/icons/overlap fidelity still apply. |
| Later paid Select revival / Learner Mode | Excluded. X2 fallen players wait for native stage/team restart. |
| Later optional offline independent side-by-side mode | Outside approved scope. Offline stays unified; experimental online independent cameras remain required. Native-pan/history bug classes still apply. |
| X1 donor armors / added innate block-crush feature | Not automatically added. Native X2 armor, original geometry and authored block interactions still require correctness. |
| Endless custom two-boss X1 Boss Rush | Not added. X2 native rematches, actor turnover, real final hits and immunity/graphics remain targets. |
| Repair/migrate historical X1 saves | Not required. Current-build snapshots/rewind/rollback and safe malformed rejection remain required. |
| X1-specific enemy/platform IDs, exact offsets and scripted scenes | Do not transplant. Resolve actual X2 callers/objects and record evidence-backed non-applicability where appropriate. |

## Reference files reviewed

Original committed reference: `docs/coop-port.md`, `docs/coop-interaction-ownership.md`,
`docs/netplay-independent-cameras.md`, `docs/compact-coop-hud-plan.md`; relevant
co-op/Zero/renderer source history; and the regression contracts in
`tests/mmx_coop_test.inc`, `mmx_coop_followup_test.inc`,
`mmx_coop_death_armor_test.inc`, `mmx_coop_owner_wide_test.inc`,
`mmx_coop_eagle_test.inc`, `mmx_coop_kuwanger_test.inc`,
`mmx_coop_octopus_test.inc`, `mmx_coop_vile_test.inc`,
`mmx_coop_bounce_test.inc`, `mmx_coop_sigma1_replay_test.inc`,
`mmx_coop_views_test.inc` and `mmx_boss_rush_coop_combat_test.inc`.
Later source history/patches include 5bedf28,6faeb10,bdc843a,5cf5a11 and7592a20.
No X1 test pass is credited as an X2 pass.

E101 resolves WPN-028 for G008/G011/G023: genuine native Mine creator steering,
simultaneous ownership, representative terrain/enemy detonation/retirement and
actual rollback qualify in both Windows rosters. Reuse the existing evidence;
charged fidelity and other projectile/support handlers retain their own rows.

E102 resolves WPN-025 for G008/G011/G023: native charged Burner movement,
wall contact, creator-only cancellation and trails match their owner controls
in both Windows rosters/facings, including one reversing while the other
continues. Independent charged fidelity WPN-024 retains its own scope.

E103 partially qualifies G001/G071 interrupted-state behavior: actual terrain
and owned-object pass1/2 save/load and rollback futures match in both rosters.
NAT-013/NET-009 remain U for the other unobserved continuation kinds.

E104 records ZER-012 as deferred I: actual tagged saber swings in both rosters
produce no sound command/SPC traffic and exactly the idle PCM, despite positive
charge/beam sound controls. Preserve original phase/ownership/spatial fidelity
for the final repair; no broader audio acceptance follows.

E105 partially qualifies G082/ZER-028: actual native4/8 departure blocks Fire
in both rosters, with unlocked positive control, no new attack geometry,
rollback and original password flow. Other lock states retain their scope;
1F36/generic1E are rejected markers for this departure decision.


E106 closes NAT-015/SCN-005 under G058/G059 by reusing accepted native capsule,
final-Zero and ending evidence on unchanged handlers. Class4D remains X-only
before generic retries; final-Zero entry accepts either living entrant on its
separate coordinate path, preserving original NPC roles. SCN-016 and
STY-009..012 retain unavailable-X death/interruption and actual Hunter awards.
NAT-015 is removed from unrelated moving-platform G015; no scope/pass credit
changes apply to OBJ-003/005.


E107 qualifies STY-009 under G050/G058/G059/G060: actual authored conditional
Violen/class36 record29:D989, native dialogue/defeat and21->C1 shared award,
original control plus both co-op rosters/either shooter, unchanged other parts/
lives and acquired-state rollback. Native floor resolution prepares real
P2 enrollment; no actor/award/status result is supplied. Serges/Agile have
distinct native writers and remain STY-010/011; broader persistence is STY-012.


E108 qualifies distinct Agile/STY-011 using the original class36 conditional
parent and actual class5A child/native award, both rosters/either shooter,
original control, unchanged other progress/lives and acquired-point rollback.
Serges/STY-010 readiness and broader STY-012 persistence remain separate.


E109 qualifies distinct Serges/STY-010: actual class36 parent/class56 child,
native1028-update intro, actual projectile kill/29:9D9A shared award, both
rosters/either shooter, original control and acquired-point rollback. Floor
clearance reuses the same accepted arena; no forced enrollment. All three
awards now pass. Broader part persistence remains STY-012.


E110 closes STY-012 under G053/G059: actual earned partial/all-parts inventories
survive native retry/stage initialization and password generation, cleared
inventory/cache, genuine16-cell button input and native validation/decoding.
The unchanged29:BBBB..BBC4 high-bit predicate reuses qualified story branches.
Password navigation/result-effect prerequisites are explicit bypasses; no
encoded/restored result is supplied. Stop further password/marker/modal setups.


E111 closes SCN-006 under G045/G055 by reusing E41/E42 representative native
door/scene ownership: both rosters/either entrant, living/withdrawn/fallen and
arrival-preemption cases, real boss streaming, retained status/resources/lives
and rollback. The relevant adapter/lifecycle paths are unchanged. Miniboss,
intro completion and during-script death/interruption retain SCN-007/009/016.


E112 closes SCN-009 under G002/G059: actual original class0E intro parent/head,
full-HP native initialization, genuine killing blow, one observed completion
transition and actual menu-selected stage7. Both rosters/both or real-Select
sole players retain status/lives through the result and actual rollback.
Original live-arena activation bypasses shaft approach; relative positioning
and1HP are prerequisites, without supplied victory/progress. Hardware lag must
not substitute for an observed neutral Select release. Separate shaft/platform
hazards and during-script deaths stay unverified; stop intro-completion setups.


E113 adds WPN-009/015/018 under G008/G031/G032: matched original world/RNG,
actual shoulder/C8 release, all9 native projectile models96/96 and paired
reserve debit agree, but Bubble overlap color, Spin growth and Slicer arc
pixels differ in actual original/private image pairs. These are three deferred
acceptance gaps; a shared art/order cause remains possible. P2 charge-particle
loss is existing VIS-014. Mine matches post-emission pictures and native active
R refusal; damage/remaining lifecycle fidelity keeps WPN-027 U. Rejected Silk
and facing1 Wheel original controls do not establish defects. Stop unchanged
art reruns and further standalone Silk clock/room/input variants.


E114 adds WPN-021 under G008/G031/G032: genuine charged class15, identical
native world/RNG, all9 models96/96 and debit0100, but42 hook pixels missing
at P1 frame12; native/private images confirm the shape loss. Defer repair,
without claiming latched ownership/damage/cancellation. Burner X7/X8-bound
samples add no isolated art defect. G037/VIS-016 remains U: rejected class59
event approaches never change priority, and a captured-body write alone does
not establish shared-stage eligibility. Unused probe removed; stop those
teleport/hook variants and retain exact history/raw rejection evidence.

E115 leaves capture G009/G010 unverified: two source-bound detached original
class34 setups never acquire a grab. Stop those placement/clock variants;
source identification alone supplies no co-op ownership result.
E116 completes charged-Mine G008/G031/G032 functional qualification: both X
seats retain original full-HP contact, hurt, lifetime, owner-counter release,
actual weapon switching, withdrawal cleanup and rollback. Reuse E113
post-emission art and active-R refusal. WPN-027 now awaits only the same
VIS-014 pre-emission charge-effect repair, so U->I adds no independent defect
or PASS. Stop unchanged Mine reruns; no production repair this batch.

E117 leaves WPN-022 U after two rejected original Chain prerequisites; stop
those stage1 wall-placement/clock variants. No co-op latch defect is claimed.
E118 closes OBJ-005 for G015/G019: unchanged E95 generic airborne landing plus
six actual original/co-op Jump/landing cases in the established late class45
arena, both seats/rosters. Native height response, floor progression, lives
and actual rollback pass. Stop unchanged generic/late landing reruns; claw
top, collapsing/drop, custom elevator, boss-body and friendly-projectile
mechanisms retain separate open rows. No new production fix or content audit.

E119 adds real fallen-role capsule evidence for G047/G056/G058/G059: native
pit-fallen X remains unavailable to Zero-only contact/Select, while living X
completes the original movie without reviving fallen Zero or changing his
reserves. E120 finds the distinct active-script fatal gap: XHP0 during actual
capsule ownership enters whole-party death despite ZeroHP5, then spends a
life and restarts/heals both. SCN-016 moves U->I; defer the repair and stop
unchanged role/fatal reruns. The native capsule is not a generic contact-retry
fixture, and the position-assisted fatality is not a route/placement audit.


E121 resolves Giga's old timing/sound ambiguity for G031/G071 with matched
post-selection original/co-op casts:230 native updates, effect state/radius/
intensity, target outcome and native sound delivery agree for either caster
in both rosters. Same-source neutral controls also emit09 (one original/two
co-op), so that difference is not attributed to Giga. Actual composed frames
still omit P2 X's alternating radial streaks while preserving the circle;
WPN-032 moves U->I and awaits the final repair phase. Four visible-sphere
rollbacks and Windows fresh/reset/plugin pass; no full visual pass or new
independent root cause is claimed. Stop unchanged Giga/audio reruns.


E122 closes G012/G045's applicable moving-floor return row OBJ-012. Both
seats/rosters really withdraw and return onto the original class45 height
field, receive native support and resume original-matched directional motion,
with private HP/reserves/lives and actual rollback retained. Windows isolated
and common fresh/reset/plugin pass. The X1 conveyor branch has no original
X2 map classes37/38 in the gameplay collision banks; the rejected fixture is
not a gameplay pass. Reuse E33/E118; no per-location or fabricated-conveyor
qualification. Generic transient/moving supports remain rejected enrollment
inputs and LIF-002's remaining hazard checks stay open.


E134/E135 update G082: actual ordinary/prepared-saber capture Fire refusal
qualifies both rosters, genuine native entry/established-pin states, native
Fire-to-escape controls, partner resources and rollback. ZER-028 nevertheless
moves U->I because prepared saber starts for1 locked sample during Zero-owned
native1F28 doorway walking (both rosters,1 tagged object/1 slash,0 offensive
geometry). Ordinary buster remains blocked. Preserve menu/death/departure/
recorded-script/capture subsets, defer the door script-entry gate repair and
stop unchanged lock reruns. Counts202PASS/37I/45U=82open;64 OUT unchanged.


E136/E137 qualify G012/G029's pit and low-clearance admission subsets: real
withdrawal/Select requests, both seats/rosters, actual safe-ground controls,
64/64 refusals with no candidate, injured resources/lives and canonical replay.
LIF-002 stays U for other hazards and generic transient/moving-support cases.
E138's arm-room damage-floor setups fail before a positive original contact;
no new gameplay defect or absence-from-X2 conclusion follows. The low roof
alone is not proof of ZER-011 dash traversal or ZER-025/026 stopped slides.

E139 leaves G029/ZER-011 U: even after real original grounded idle, the prepared
Left+A control only runs and never establishes the required dash. The entrance
bypass, roof traversal and Zero comparison are not reached. No ZER-025/026
stopped-slide contract or product defect follows; stop that source/input
candidate and retain actual low-clearance movement as unverified.


E141 leaves G040/CAM-011 U: the original stage2/checkpoint0 remains clear, so
no weather composition comparison is reached. Stop passive waits and save
searches; require actual native weather before any co-op view/owner verdict.


E142 moves G060/G074's CAM-010 to deferred I: native256 P2 entry misses story
Zero in both rosters despite passing its original X trigger. Same-build original
native/P1 co-op and448-wide P2 controls complete rescue/Sigma. Stop unchanged
entry reruns; preserve qualified wide ownership and retain distinct fortress
paths/full width acceptance for the repair.202PASS/38I/44U=82open.


E143 qualifies G035's extra-head enemy-contact subset in both seats/rosters:
native X/co-op X miss8 actual head-band opportunities; imported-shape native
Zero/co-op Zero each take2 damage at1 head-only opportunity. Peer HP/lives,
actual rollback and Windows tails pass. G051 spike/crush paths retain DMG-011 U;
this neither closes the full row nor supplies an authored terrain result.


E144 leaves G039/VIS-018 U. Three reached X-first edge controls show no changes
outside Zero opacity and preserved native world pixels after approved HUD
movement, but the west-gutter witness remains inconclusive. Stop this candidate
and retire its probe. X1 source8e88f96 specifically fixes hidden-Y reprojection
and genuine top-edge unwrapping; retain that independent-view acceptance.


E145 moves G008/G031/G032's WPN-006 to I on E72's retained charged timing
counterexample, sharing WPN-007's P2 owner hold. This is one underlying defect
and no pass; full charged fidelity remains for repair. Class3E's priority write
and immediate captured-body/script call do not prove a global broadcast rule.
Current202PASS/39I/43U=82open.


E146 qualifies G012's generic moving-support admission subset of LIF-002:
either seat/both rosters refuse32 real Select pulses while native platform
carry continues, then admit that same absent seat on recorded static ground.
HP/reserves/lives and actual blocked/arrival rollback pass with Windows tails.
Seeded descriptor/position bypass placement, not support/admission outcomes.
Spikes/other hazards and transient floors stay U; no whole-row count change.
Stop unchanged moving-support rejoin reruns.


E147 accepts G001/G020's supported vertical-reversal subset only: both rosters
retain both real top riders through8 downward pixels including the first,
resources and actual rollback, with full Windows tails. It does not establish
a one-frame slab/collapse transition, native drop/landing flags or landing-frame
input eligibility. Bounded independent review retains OBJ-004 U and original
landing rules. Stop unchanged cycle/counter variants; counts remain82open.


E148 corrects G012/G029/G081's E137 source boundary: its real requests prove
solid-obstruction join refusal, not usable low-ceiling or slide clearance.
Corrected native ceiling semantics still yield solid34 at original X, Zero
and dash heads. Neither Zero nor its standing transition is reached. Stop
this point; original-Zero slide rules remain unverified without a valid native
positive. Test bed restored to E147, no new I/pass/count change.


E149 closes WPN-016's native Wheel destruction contract for G008/G011/G023:
actual class64 records, original/solo native match, both simultaneous native
casts and source-defined once-only cell mutation, reserves/retirement/rollback
pass both rosters with full Windows tails. It does not qualify projectile rider
roles or player drop/landing; those separate contracts remain. Reuse the now-
positive mutation source rather than repeat Wheel or expand content coverage.
Current203PASS/39I/42U=81open.


E150 gives G001/G020 an actual X2 floor-loss/landing comparison and a deferred
OBJ-004 defect: identical native floor removal89, P1/original landing106, P2
landing102 in both roster assignments. Prepared placement ends before the
transition; all later drop/landing physics is native. HP/reserves/lives and11
exercised canonical rollbacks pass, but the final strict gameplay gate fails.
This is not a pass for distinct object-specific slab/carry flags or a claimed
root cause. Stop unchanged drop repetitions; retain the reproduction for repair.
Current203PASS/40I/41U=81open, without another PASS.


E151 extends G035/G051's geometry/victim-isolation evidence with actual native
spikes: class3F cell6744,4704 sets native7F at the existing terrain return;
original X/imported Zero and co-op each lose5HP at6744,4689 after5 updates in
either seat/roster. All clear-height controls, separated peerHP9, reserves/
lives2,8 canonical rollbacks and full Windows tails pass. E143 head-only
contact is reused; distinct native crush alone keeps DMG-011 U. No whole-row
PASS/count change or new defect. Stop unchanged spike/head-only and further
checkpoint/query-counter variants.


E152 qualifies generic grounded underside crush for the geometry/victim-
isolation contract in either seat/roster, with independent original X/Zero
rectangles, resources/lives and8 actual rollbacks/full Windows tails. It also
exposes a distinct native active-block lateral fatal check outside the paired
helper: original/P1 die at the same real mask03, while P2 remainsHP5/ALIVE
through8 pinch updates in both rosters. This keeps DMG-011 open as I, despite
accepted head/spike/underside components. No whole-row PASS or runtime repair.
Preserve the related source-only05:93B5 force lead; stop unchanged underside/
pinch/placement/fatal-writer work. Current203PASS/41I/40U=81open.

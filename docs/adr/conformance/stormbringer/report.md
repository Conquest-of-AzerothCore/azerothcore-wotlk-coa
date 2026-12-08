# Stormbringer (class 16) conformance report

Written 2026-12-08 from the working record in `.agents/plans/stormbringer-conformance` (P, gitignored, not in the
repository), on the class branch `feat/stormbringer-conformance` (from `origin/main` `8245ebb847`, merged with
`origin/main` `cc07575079` at `8f27e65e20`). The class-end pair P-1 ran at `3d10532463`; the focused reruns R-1 and
F-1 step 0 settled its unproven claims on the same build. Sections follow guide 9.9 and the Runemaster report's
layout. Publication (push, PR) needs the owner's go after the independent review O-g.

Source key (paths are relative to P unless they start with `docs/`, `src/`, `apps/` or `data/`):

| Tag | File |
|---|---|
| DEC | `decisions.md` (the run log: controller entries C-n, owner answers O-a to O-g) |
| P1 | `final/p1-report.md` (the class-end pair) |
| R1 | `final/r1-report.md` (the pair's unproven claims, fixed in the class file and ledger) |
| F1 | `final/f1-report.md` (this finishing step, step 0 included) |
| LF | `c1/lane-f/report.md` (server fixes, rounds 1 to 15) |
| K1 | `c1/k1/report.md` (the closing check) |
| MM | `c1/mm/report.md` (merge of `origin/main` `cc07575079`) |
| M-n | `mentor/m<n>-decisions.md` (mentor batches M-1 to M-19) |
| COST | `final/cost.json` |
| ADR n | `docs/adr/conformance/stormbringer/n-*.md` (Stormbringer) or `docs/adr/n-*.md` (shared) |

## 1. Scope

- The class: Stormbringer (class 16, constant `CLASS_STORMBRINGER`, file prefix `AscensionStormbringer`), level 60,
  418 claims in the ledger `apps/coa-gameplay-test/conformance/classes/stormbringer_clauses.json` (429 rows: 418 of
  kind `claim`, 11 `no_claim`, counted from the file).
- Base spells and weapon sets: 35 `extra_spells` and 1 `excluded_extra_spells` (560034 Resilient Constitution)
  [ADR 0001]; the War Staff 2535 for the Lightning (default), Wind and Maelstrom specializations [ADR 0002].
- `audit-extra --class 16 --strict` at P-1: `advancement=173 extra=35 excluded=1 stock=4 unchained=0 unaccounted=0
  missing_dbc=0` [P1].
- DBC set for every verdict: the server set at `/srv/coa/server-data/dbc`, Spell.dbc sha256 `4e4ed9ba...`.
- Changes against `origin/main` `cc07575079` (`git diff --name-status cc07575079...HEAD`, 181 files before the
  finishing commit): 11 files under `src/server/coa/` (seven `AscensionStormbringer*` files, two of them new, and the
  shared `AscensionCompat.cpp`, `AscensionCustomResourceData.h`, `AscensionSpellProgressionData.h`,
  `CoAScriptLoader.cpp`), two engine files under `src/server/game/` (`SpellMgr.cpp`, `Unit.cpp`), 2 pending SQL
  files, 26 changelog fragments, 35 scenario files (23 added, 12 modified), 59 files under
  `apps/coa-gameplay-test/conformance`, the Stormbringer ADR folder and the shared ADRs 1659-1684.

## 2. Coverage by final evidence

### 2.1 Count of record

**418 claims, 418 behaviour, 0 data, 0 unproven; not_measured 16; tool_gaps_pending 0** (P `final/coverage-r1.json`,
reproduced from the archived verdict set, section 8).

`conformance.py audit --build 0e302eb9361b18479c10487681c62bf4ca6a76e369d639d4be1f679a72ea18ce` merges seventeen compare
outputs in this order (a later result replaces the labels of an earlier one), all measured on that build:

| Part | Content | Runs |
|---|---|---|
| P-1 class-end pair | 3100 generated scenarios, twice, all passed; 2739 verdicts each; audit 407 / 0 / 11 | 20261208-134500, 20261208-135824 |
| R-1 focused reruns | 662 scenarios, five times, all passed: the eleven unproven claims and their siblings | 20261208-144353, -145110, -145808, -150517, -151226 |
| F-1 step 0 | 390 scenarios, five times, all passed: `705663 low_health_crit_30` resized, with its sibling `above_20_no_bonus` | 20261208-152158, -152648, -152904, -153129, -153349 |
| I-4 (O-g review) | 7 scenarios of Storm Ascendance 681110, five times, all passed: the new `magic_taken_cast` entry of claim 151 (a real cast applies 681187), with its siblings | 20261208-162951, -163046, -163128, -163211, -163253 |

The build was made at `3d10532463`; `932bd868b7` (R-1), `52382af552` (F-1 step 0) and the I-4 commit changed the class
file and the ledger only, so the build id did not change and every compare reports `judged commit 3d1053246321`. No
long rerun of the finished classes ran (owner rule O-e, section 3.3).

### 2.2 Counts by evidence

| Evidence | Claims |
|---|---|
| Behaviour (a landed-hit, rate or contrast read) | 418 |
| Data | 0 |
| Unproven | 0 |
| Total | 418 |

The guide's five final statuses have no ledger field (guide 9.4); this report counts by the audit's evidence. The
behaviour claims are status 1. No claim is a status-3 candidate and none needed an owner status ruling (owner rule
O-a). Of the 1068 labels the ledger cites, 1062 are ok and 6 tolerated (`hit_mean` of 501395, 501428, 504634, 567520,
582304 and 807259: conformant); no cited label alerts. Five labels disagree across the merged results, each a P-1
status against ok in all five R-1 reruns: 300610 `rooted_dmg`, 705675 `disorient_held`, 707796 `burst_crit_50`,
800699 `ascendance_surge`, 807884 `wrath_hit`.

### 2.3 Why P-1 alone read 407 / 0 / 11 [P1, M-19, R1]

The integration audits before the pair counted 418 / 0 / 0. Mentor M-19 re-audited them with the merged tool (still
418 / 0 / 0) and re-compared stored raw results (0 differing verdicts): none of the eleven came from `origin/main`. The
honest pre-merge count was 411 / 0 / 7.

| Claims (spell) | P-1 | Cause | R-1 change | R-1 |
|---|---|---|---|---|
| 48 (501395), 313 (501428), 316 (567520), 319 (582304), 376 (807259), 88 (532751), 345 (570141) | unproven: `coverage.py` `bonus_terms_unproven` | false passes at I-16: the audit took each spell's `effect_value` from an early base layer judged before the `spell_bonus_data` rows of F-2 existed, so the applied-hit gate stayed silent; a later value compare carried the `direct_bonus` and needs a landed hit at spell power (OBS-1 below) | seven `metric_delta` entries at 20000 spell power (`hit_arm`), `spell_damage_total`, bands from the DBC roll and the SQL coefficient, each stating what a coefficient 10% lower or higher would read | ok x5 (e.g. 501395 29331-29372, 532751 zap 15996-16039) |
| 310 (800699 `ascendance_surge`) | insufficient_trials x2 | the class file sized it below the size `prove` had piloted (prove does not write its size back, OBS-3) | 51 trials x 5 parts | ok x5, worst half-width 0.745 of its limit |
| 415 (807884 `wrath_hit`); 300610 `rooted_dmg` | flips ok / insufficient_trials | same sizing cause | 58 x 7; 58 x 6 | ok x5 (worst 0.796, 0.758) |
| 288 (707796 `burst_crit_50`); 185 (705666 `burst_crit_25`) | flip ok / measured; ok by a thin margin | crit sizing at the band edge (12800 hits per arm) | parts 64 -> 128 (25600 hits per arm); residual about 0.07% and 0.03% per run | ok x5 |
| 195 (705675 `disorient_held`) | flip ok / alert | fixture: Blind 2094 is a ranged-class spell and the harness striker has no ranged hit bonus, so about 5% of Blinds missed | phase aura 681148 (aura 185, +100) on the caster in both phases | ok x5, both Blinds landed in every run (`cast_failures` 804826 reason 26) |

Thin siblings were resized in the same lot (707220 `volt_bonus`, 806414 `brine_hit`, 807716 `sp_slope_*`, 705663
`above_20_no_bonus`, 300610 `unrooted_ctl`); all 75 verdicts of the 662 rerun scenarios were ok in each run. F-1 step 0
resized the last thin one, 705663 `low_health_crit_30` (R-1 reads up to 0.95 of its half-width limit at 125 x 200):
at 125 x 280 it reads 0.719 to 0.758 of its limit, ok 5 of 5 (+29.64 to +30.51 points against +30), with
`above_20_no_bonus` ok 5 of 5. No real defect was found and no label was dropped.

### 2.4 False passes found and fixed before the pair

- **I-14, claims 299 and 300 (Aurat Scripts 712431)** [M-17, LF r15]: the class file placed 500019 (+200% on the next
  Gale) by fixture, so the next-Gale reads passed while the real proc never applied it: 500019 targets
  `TARGET_UNIT_MASTER`, built to be cast by the pet, and the owner cast it. Fix F-38 (the Air Elemental casts it,
  ADR 0020); regressions `712431 chance` (pet casts counted, 0.1498 and 0.1500 against 0.15), `gale_real_proc` and
  `gale_next_only` (aura by the real proc in 14 of 14 scenarios). Follow-up: K-1c checked each of the 20
  fixture-placed auras that the class C++ also names for a real-path observation.
- **I-13 to I-15, claims 233 and 234 (Power Spheres)** [M-18]: `706434 redirect_dummy` alerted in 6 of 10 runs in
  the K-1 screen (a layout with two Shocks that no Stormflow cast can redirect; fixed in the class file, 0 in 10 of
  10 runs); `one_sphere` was counted on a voided read that the tool's `setup_count_max` overwrote (tool fix, ADR 1684;
  `one_sphere_pressed` redesigned, ok x2).
- **I-16, the seven applied-hit claims** of section 2.3.

### 2.5 Uncited generated verdicts

In the record audit 1331 generated labels are cited by no claim: 797 ok, 246 unmodelled, 166 measured, 49 alert,
22 ambiguous_tooltip, 16 not_measured, 13 unreadable, 13 unmeasured, 6 closed, 2 insufficient_trials, 1 tolerated.
The 49 alerts are identical in both P-1 runs and are data readbacks (`passive_delta` 19, `effect_value` 10,
`aura_amount` 8, `periodic_total` 7, `aura_duration_ms` 3, `aura_amplitude_ms` 1, `hit_mean` 1) [P1].

### 2.6 Closing check K-1 [K1, M-18]

Ran on `31145a26d0` before the merge and the pair:

- `audit-extra --strict`: PASS (`unaccounted=0`, `unchained=0`); the extra lists match C-3 (35 in, 560034 out) and
  Q-sb-1 A. ADR 0001 was brought up to date (M-18).
- Every Static generator and refund measured at its exact amount and number of gains, ok on the head: Shock +20,
  Volt +2 a tick (6 ticks +12), Electrocute +20, Forked Lightning +5 per enemy (1, 2, 4), Gale +20 once for up to 3
  targets, Brine +25, Lightning Cage +50 and +20 per damaging spell, Charge +100, Storm Ascendance +10 once a second,
  Conjuration Mastery +10, Critical Circuit +10, Eye of the Tornado +5 per crit, Storm Bond +2, Binder of Storms +10
  per orb, Thunder King +5 a second, Atmospheric Pressure +1 per hit taken; Stormcloak 804833 got its own
  `static_per_proc` read (+10, claim 372).
- Value scenarios (349) on the head: one stale data label (claim 42, `501475 effect_value e0 #0`), dropped by M-18;
  the claim keeps its two behaviour labels.
- 5x screen of 73 timing-sensitive labels: 5 flipped; each traced (M-18): `redirect_dummy` and `one_sphere` (2.4),
  `707543 dot_sp0` / `dot_sp20000` (read window cut, now 22000 / 10000 ms; 5 of 5 ok), `500042 ranged_control`
  (fixture: caster auras 270035 and 34206; 40 in 5 of 5). After I-16, 31 labels rescreened ok 5 of 5.
- K-1c, fixture against real path: 17 of the 20 fixture auras observed by the real cast or proc; 570192 High Voltage
  and 705683 Shocking have no real path in the game (no DBC trigger, no cast, no acquisition: `coa-obtainable`), so
  their two Brine labels left claim 97 and stay as mask regressions [ADR 0005, M-18-6]; 806406 Drowning is covered by
  a hand scenario.

## 3. Server fixes and their evidence

Each fix followed guide 7: a reproduced alert or probe, the four criteria, the mentor's GO or the owner's ruling, a
regression through `tools/verify_all.py`. Commits are on lane F and merged into the class branch [LF].

| Fix | Change (files, commit) | Regression |
|---|---|---|
| F-1 | Stormfury 532751 spends its 50 Static: the cost rule no longer skips a cast-while-casting spell of a class-16 player (`AscensionCompat.cpp`; `ca63f0c457`) [ADR 0022] | `stormbringer-stormfury-depletes-static`; entries `depletes_static`, `consumes_static` |
| F-2 | spell-power coefficients from the tooltips for class spells without a `spell_bonus_data` row, Gale 0.42 (SQL `rev_20261207_05`; `44b3b0f72d`; Q-sb-3 A) | `stormbringer-spell-power-coefficients`; R-1's seven `*_sp` entries |
| F-3 | Kiss of the Clouds shield adds the caster's Intellect (`AscensionStormbringerKissOfTheClouds.cpp`, new; `7dcc5f44cd`) [ADR 0023] | `stormbringer-kiss-of-the-clouds-intellect-shield` |
| F-4, F-4b | Arm of Thorim cast time 1.0 to 3.0 s and damage up to +12% with the Static held at cast start; the modifier is dropped on every prepare exit (`AscensionStormbringerLightning.cpp`; `9c6d401b5e`, `d4d443b192`; Q-sb-4 B) [ADR 0003] | `stormbringer-arm-of-thorim-static-scaling`; entries `static_1_100`, `static_1_50` |
| F-5 | Kinetic Energy 806410 keeps its first duration (`AscensionStormbringerTalents.cpp`; `1e72aca4a3`) [ADR 0024] | `stormbringer-kinetic-energy-keeps-first-duration` |
| F-6, F-6b | Crushing Pressure 803564 applies its fields 803567 and 803569 and lengthens crowd control on targets in them (`AscensionStormbringerTalents.cpp`; `1e72aca4a3`, `5e38bc07ad`) [ADR 0025, ADR 0030] | `stormbringer-crushing-pressure-field` |
| F-7 | Brine, Torrential Wrath, Deluge take the higher of Frost and Nature spell power (`AscensionStormbringerWaterSpellPower.cpp`, new; `2cd923220d`; Q-sb-5 A) [ADR 0004] | `stormbringer-water-spells-higher-school-spell-power` |
| F-8 | Brine takes the seven Shock-only talents (`AscensionStormbringerContracts.cpp`; `128f36442d`; Q-sb-6 A) [ADR 0005] | `stormbringer-brine-shock-modifier-talents` |
| F-9 | Aviana's Blessing 705720 lowers threat (aura 103 -> 10) (`AscensionStormbringerContracts.cpp`; `5e38bc07ad`) [ADR 0026] | `stormbringer-aviana-blessing-threat-multiplier` |
| F-10 | Storm Alert Rank 3 707906 chained after Rank 2 (`AscensionSpellProgressionData.h`, SQL `rev_20261207_06`; `e68a051c16`; Q-sb-1 A) | `stormbringer-storm-alert-rank-3-chain` |
| F-11 | Fast as Lightning's +20% reaches the Electrocute that uses Electrocutioner (`AscensionStormbringerTalents.cpp`; `394f9981b0`) [ADR 0027] | `stormbringer-fast-as-lightning`; entry `570057 electrocute_dmg` |
| F-12 | Critical Circuit refunds its Static after the spender's cost (`AscensionStormbringerTalents.cpp`; `e3681238b4`) [ADR 0028] | `stormbringer-fix-escalating-stack-procs-critical-circuit` |
| F-13 | Electrocutioner and Lightning Rod chances scale by Static's DBC modifier (`AscensionStormbringerTalents.cpp`; `85f2c6d1ad`; Q-sb-7 A) [ADR 0006] | `stormbringer-electrocutioner-static-chance`, `stormbringer-lightning-rod-static-chance` |
| F-14 | Shocking Aegis lowers crit taken by 5 points (`AscensionStormbringerContracts.cpp`; `dae9a88e26`; Q-sb-8 A) [ADR 0007] | `stormbringer-shocking-aegis-crit-taken`; entry `680316 taken_crit` |
| F-15 | Never Strikes Twice? strikes again after an Electrocutioner cast, identical to the first (`AscensionStormbringerTalents.cpp`; `405e17dc2f`; Q-sb-10 A) [ADR 0015] | `stormbringer-never-strikes-twice-electrocutioner` |
| F-17 | Calm the Storm 572303 spends 10 Static (`AscensionCustomResourceData.h`; `797050713d`) [ADR 0029] | `stormbringer-calm-the-storm-depletes-static` |
| F-19 | Updraft (0.0683) and Stormflow (0.2) ticks, Volt ticks 0.19 (SQL `rev_20261207_05`; `f73bec4647`, `755965331e`; Q-sb-3 A) | `stormbringer-spell-power-coefficients`; `updraft_tick_sp`, `damage_sp_total` |
| F-20 | Eye of the Storm tick and end hit, Drown's burst, Conduction take the higher-school term (`AscensionStormbringerWaterSpellPower.cpp`; `9b6241b7e3`) [ADR 0008] | `stormbringer-two-school-spell-power-eye-drown-conduction` |
| F-21 | Eye of the Storm's end hit deals its amount (`AscensionStormbringerLightning.cpp`; `180658f271`) [ADR 0009] | `stormbringer-eye-of-the-storm-end-hit-amount` |
| F-22 | Call of the Maelstrom 654545 lasts 8 s against players (**engine file** `SpellMgr.cpp`; `341843d3aa`) [ADR 0010] | `stormbringer-call-of-the-maelstrom-player-duration` |
| F-23 | Thunder Fist 800020 0.3 spell power (SQL `rev_20261207_05`; `882cb028d2`; Q-sb-11 B) | entry `thunder_fist_sp` |
| F-24 | Thunder Wave 707220 0.65 and Ride the Lightning 800099 0.5 (SQL `rev_20261207_05`; `c17ded20f6`; Q-sb-3 A) | entries `wave_sp`, `ride_sp` |
| F-25 | Thunder Wave deals +50% to the caster's Volt target, at damage time (`AscensionStormbringerLightning.cpp`; `4b4e6007e2`) [ADR 0011] | `stormbringer-thunder-wave-volt-bonus`; entry `volt_bonus` |
| F-26 | Raging Zephyr lasts its 12 s in combat too (`AscensionStormbringerZephyr.cpp`; `51cd549fe6`) [ADR 0012] | `stormbringer-raging-zephyr-lifetime-enemy`; entry `zephyr_duration_enemy` |
| F-27, F-28 | Geyser 800374 0.25, Orb Shock 801868 0.04 (SQL `rev_20261207_05`; `c6492892e1`, `b627ecdac8`; Q-sb-3 A) | entries `geyser_sp20000`, `pulse_sp20000` |
| F-29, F-31 | Skyfall strikes on the Air Elemental's next damage and adds the owner's Arcane spell power (`AscensionStormbringerPet.cpp`; `e5ab64db4b`, `949541daee`) [ADR 0013] | `stormbringer-skyfall-strike`; entries `strike_once`, `strike_sp0`, `strike_sp20000` |
| F-30 | Overload Mechanical 707365 lasts 8 s on a player (`AscensionStormbringerTalents.cpp`; `7c69b307f3`) [ADR 0014] | `stormbringer-overload-mechanical-player-duration`; entry `player_ends` |
| F-33 | the Air Elemental's Flurry and Skyfall casts count the level term once (`AscensionStormbringerPet.cpp`; `38673b02c3`) [ADR 0016] | `stormbringer-flurry-dot-level-term`; entries `dot_sp0`, `dot_sp20000` |
| F-34 | the Flurry curse 807464 raises Magic damage taken by 2% (`AscensionStormbringerPet.cpp`; `7c7b310dd7`; Q-sb-12 A) [ADR 0018] | entry `707543 debuff_damage` (+1.98%) |
| F-35 | Storm Barrier: every ranged attack misses a caged player with the talent (**engine file** `Unit.cpp`, gated on 560032 Effect[1] at -100 or less; `5fab05192f`; Q-sb-13 A) [ADR 0017] | entry `cage_ranged_taken` (0 of 48, x2) |
| F-36, F-37 | Unbound Elementalist 705702 applies once the Air Elemental exists; the upkeep backs off 1000 ms after a cast that does not stick (`AscensionStormbringerPet.cpp`; `864d573ae0`, `ddbdbf8f87`) [ADR 0019] | entries `effective_haste`, `strike_effective` |
| F-38 | the Air Elemental casts the Aurat Scripts empowerment 500019 (`AscensionStormbringerPet.cpp`; `a8ad19f6cb`) [ADR 0020] | entries `712431 chance`, `gale_real_proc`, `gale_next_only` |

Investigated without a server change: F-16 (cancelled by Q-sb-9 B), F-18 (claim 330: a binary Shadow resist of the
control Fear; fixture 823764), F-32 (Storm Barrier magic half: the entry starved of mana; `cast_power`), R-6 (Skyfall
strike flake: the pet's 4% spell miss; fixture 530414). Existing scenarios repaired as incorrect tests:
`resource-talents` (8 landed hits per arm), `stormbringer-fix-utility-passive-mods` (spell penetration),
`stormbringer-lightning-five-rank-prestige-5837` and `stormbringer-lightning-updraft-prestige-5734` (fixture level 80
for the prestige gate), `stormbringer-fix-torrential-wrath-family-kinetic-energy` (follows F-5).

### 3.1 SQL files

Two new files under `data/sql/updates/pending_db_world/`:

- `rev_20261207_05_stormbringer_spell_power_coefficients.sql`: `spell_bonus_data` rows of F-2, F-19, F-23, F-24,
  F-27 and F-28 (Q-sb-3 A, Q-sb-11 B).
- `rev_20261207_06_stormbringer_storm_alert_rank_3.sql`: the `spell_ranks` row of F-10 (Q-sb-1 A).

They need the `sql-change-authorized` label at PR time.

### 3.2 Shared and engine files

- Engine files (`ENGINE_FILES`, guide 14.5): `SpellMgr.cpp` (F-22, one `GetDiminishingReturnsLimitDuration` row for
  spell 654545) and `Unit.cpp` (F-35, a return gated on the Lightning Cage aura 560032 with an amount of -100 or less).
- Shared CoA files: `AscensionCompat.cpp` (F-1, gated on a class-16 player and `SPELL_ATTR4_ALLOW_CAST_WHILE_CASTING`),
  `AscensionCustomResourceData.h` (F-17, one class-16 row), `AscensionSpellProgressionData.h` (F-10, one class-16
  row), `CoAScriptLoader.cpp` (registrations of the two new class files).

### 3.3 Finished classes under owner rule O-e

The engine files make the source stage print the long rerun of every finished class. By owner rule O-e that long
rerun was not run. The changes are gated to class 16 spells; the finished-class mechanic next to the `Unit.cpp`
change, the Witch Doctor's Slither (500947, the same miss clamp, Witch Doctor ADR 0025), was rerun as the targeted
check: `slither_ranged_miss` and `slither_spell_miss` ok x2 on the round 13 build, and again ok x2 at I-14 [LF r13,
DEC C-87]. Short screens (`rerun --short`, read on their `SHORT:` line) ran during the pass: classes 30, 21 and 26
after lane F round 1, clean [DEC C-12]; class 30 at I-4 for the shared CoA files, 6 families, 0 flagged and confirmed
[DEC C-29]; the Ranger (class 21) at I-9 for `SpellMgr.cpp`, 0 flagged and confirmed [DEC C-50, C-53]. They are
regression screens, not counts of record. After the merge of `origin/main`, the 18 finished classes and Templar
`--stack` regenerated byte-identical [MM]. The owner runs the complete all-class rerun himself once the 21 classes
are done.

### 3.4 Merge of `origin/main` `cc07575079` [MM]

Nine conflicts, each resolved by keeping both sides (among them the two 8 s rows of `SpellMgr.cpp`, Skull Smash and
Call of the Maelstrom, and `summoned_pet.py` `phase_steps`, where main's `pet_health` steps run before this branch's
`attack_until_aura` engage; no class uses both keys, so that combined order is untested). Main had taken shared ADRs
1632-1658, so this branch's were renumbered 1659-1684.

## 4. Owner questions and rulings [ADR 0021]

| Card | Answer | Result |
|---|---|---|
| Q-sb-1 Storm Alert Rank 3 chain | A | F-10 |
| Q-sb-2 Volt 2 or 5 Static a tick | A, 2 | no change |
| Q-sb-3 SQL spell-power coefficients | A, tooltip coefficients | F-2, F-19, F-24, F-27, F-28 |
| Q-sb-4 Arm of Thorim Static scaling | B, from the logs (hypothesis) | F-4 |
| Q-sb-5 Water spells two-school term | A, text formula in class C++ | F-7, F-20 |
| Q-sb-6 Brine takes Shock talents | A, text (owner exception) | F-8 |
| Q-sb-7 Static-scaled chances | A, DBC modifier | F-13 |
| Q-sb-8 Shocking Aegis sign | A, text (owner exception) | F-14 |
| Q-sb-9 Tome of Lightning interrupts | B, -20% as now and as the text (owner exception: DBC -25%) | F-16 cancelled |
| Q-sb-10 Never Strikes Twice? above 35% | A, always, identical | F-15 |
| Q-sb-11 Thunder Fist coefficient | B, 0.3 now (log read) | F-23 |
| Q-sb-12 Flurry curse sign | A, text +2% (owner exception) | F-34 |
| Q-sb-13 Storm Barrier ranged | A, all miss | F-35 |

**Server against the DBC (owner exceptions).** Q-sb-6 A, Q-sb-8 A, Q-sb-9 B and Q-sb-12 A make the server follow the
tooltip where the installed DBC differs; they are exceptions to the DBC-before-text rule, not precedents.
**Log reads.** Q-sb-4 B and Q-sb-11 B set amounts read from archived live logs (hypotheses chosen by the owner).
Owner rules of the pass: O-a (418 behaviour, no data-only and no unproven claim), O-e (no long finished-class rerun,
one full run in the records repository), O-g (independent review before the PR).

### 4.1 Client texts to align (a later text PR)

For a later client description PR, after the owner's go; nothing of it changed here. Each line was checked against
its mentor ruling:

- Claim 190, Stormbreaker: recharge 15 s in the DBC and on live (15.08 s, one sample) against the text's 12 s (M-7).
- Claim 391, Bursting 806397: "by $s1%" is +20 points flat on Drowning's 80 per stack (ADD_FLAT_MODIFIER; measured
  1974 and 4780) (M-13).
- Claim 219, Gift of Air 804033: the heal is 88 at level 60 (49 + 1 and 1.25 per level); the `$s3` label expects 50;
  what the client renders for `$s3` is not verified (M-14).
- Comforting Winds: the hidden pet-bond passive 584238 (DO_NOT_DISPLAY) reads "1%, stacking 10 times"; the shown text
  704209 prints `$584237u` = 5 stacks of 2%, as the DBC and the server (M-14).
- Skyfall strike 807133 is Arcane in the DBC where 804830's text says Nature (LF r10).
- Aeromancy 707545: the pet's Updraft is rank 802354 (MaxLevel 16); the text says "its own Updraft" with no amount
  (M-14, observation).
- Claim 262, the Flurry curse resistance reduction reads -74 (engine truncation) against the text's rounded 75 (M-15).
- Claim 171, Flux Arc: the splash reaches marked enemies only; the text says "nearby enemies" (DEC C-82).
- Updraft ranks: the tooltip coefficient 0.0683 is applied; the client multiplier 0.07 is cleared by
  `StockCoefficientSpells` (2.4% apart) (LF r7).
- Claim 330, Crushing Pressure 803564: the text gives one figure, `$803567s2` = 20%, for movement impairing, fear and
  horrify effects; the DBC and the server give +20% for snare and root (803567) and +15% for fear (803564 Effect[2])
  and horror (803569); measured 19990 -> 22990 ms for fear and 2990 -> 3440 ms for horror (M-3-7, M-4-5).
- Claim 177, Stormy Days 705655: "tick rate +25%" (a 1600 ms period); the DBC is -25% of the period
  (SPELLMOD_ACTIVATION_TIME), 2000 -> 1500 ms, a rate of +33% (M-5-3, M-8).
- Claim 99, Lightning Cage 560030: "their range is doubled"; the DBC is a flat +35 yd (Effect[2], aura 107 on
  SPELLMOD 5, base points 34 + 1). It equals a doubling only for Shock 504634 (35 yd, so 70 by the DBC; entry
  `cage_range` shows Shock landing at 40 yd inside the cage and not outside). The same mask covers Aeroblast 501455
  and Thunder Wave 707220, both 40 yd (RangeIndex 5), so 75 yd by the DBC, not 80 (DBC read, not measured; Spell.dbc
  sha256 `4e4ed9ba...`; the mentor's first decisions file lists it as a measure-first item).
- Thunder Wave 707220: the text writes `$m1+0`; the server adds the per-level term, 16 levels x 1.65 = +26 at level 60
  (SpellLevel 44) (M-1). The same `$m1+0` form with a non-zero `EffectRealPointsPerLevel` holds for Call Lightning
  501395, Arm of Thorim 567520, Electrocute 501428, Discharge 807259, Invigorating Surge 501475, Gale 570141, Volt
  501409, Aeroblast 501455 and Shock 504634, and `$m3+0` for Ride the Lightning 800099 (DBC read); their top ranks
  sit closer to level 60, so the term is smaller. What the client renders for these tokens is not verified.
- Claim 118, Shockingly Powerful 572310: "trigger Conductive"; the DBC triggers Conduction 567560, as the server does
  (M-2-15; proven by the `crit_conduction` entries).

Not on the list: the Flurry sign (Q-sb-12 A chose the text), Tome of Lightning (Q-sb-9 B, server equals the text),
Shocking Aegis (Q-sb-8 A, text).

## 5. Tool extensions and gaps

### 5.1 Shared conformance ADRs added during the Stormbringer pass (1659-1684)

All twenty-six are `proposed`; written as 1632-1657 and renumbered after main took 1632-1658 [MM]. Guide 14.4
renumbers them again to the next free numbers just before merge if main moves.

| ADR | Title |
|---|---|
| [1659](../../1659-a-known-aura-spell-damage-modifier-can-join-the-hit-model.md) | A known aura's spell damage modifier can join the hit model |
| [1660](../../1660-knock-away-promises-a-distance-read.md) | "Knock away" promises a distance read |
| [1661](../../1661-a-grouped-ally-can-accept-a-summon.md) | A grouped ally can accept a summon |
| [1662](../../1662-mana-restored-every-period-promises-a-regeneration-read.md) | Mana restored every period promises a regeneration read |
| [1663](../../1663-effectiveness-reads-armor-haste-and-spell-crit.md) | Effectiveness reads armor, haste and spell crit |
| [1664](../../1664-a-token-can-multiply-points-by-another-spells-tick-count.md) | A token can multiply points by another spell's tick count |
| [1665](../../1665-a-per-stack-chance-can-scale-the-base-chance.md) | A per-stack chance can scale the base chance |
| [1666](../../1666-charge-and-dispel-count-scenarios-can-start-elsewhere.md) | Charge and dispel-count scenarios can start elsewhere and set auras before each cast |
| [1667](../../1667-a-phase-since-reading-can-follow-a-repeated-setup-cast.md) | A phase-since reading can follow a setup cast that repeats the trigger |
| [1668](../../1668-setup-only-after-refuses-an-expiry-read.md) | `setup_only_after` refuses an expiry read and keeps `cast_in_before` inert |
| [1669](../../1669-receive-tranform-and-knock-up-promise-state-reads.md) | "Receive", "tranform" and a knock-up promise state reads |
| [1670](../../1670-a-flat-chance-can-read-its-event-on-a-spare-creature.md) | A flat chance can read its event on a spare creature |
| [1671](../../1671-a-phase-aura-can-be-set-on-the-enemy-player.md) | A phase aura can be set on the enemy player |
| [1672](../../1672-an-offensive-dispel-gate-can-be-renewed-every-n-trials.md) | An offensive dispel gate can be renewed every N trials |
| [1673](../../1673-a-counts-arm-can-band-the-sum-over-its-trials.md) | A counts arm can band the sum over its trials |
| [1674](../../1674-effectiveness-delta-reads-mana-regeneration.md) | effectiveness_delta reads mana regeneration |
| [1675](../../1675-a-metric-delta-reads-a-creature-count-after-every-setup-cast.md) | A metric_delta reads a creature count after every setup cast |
| [1676](../../1676-a-setup-or-trigger-cast-can-target-an-area-dummy.md) | A setup or trigger cast can target an area dummy |
| [1677](../../1677-a-minion-swing-arms-entry-can-read-the-current-pet.md) | A minion swing arms entry can read the current pet |
| [1678](../../1678-an-offensive-dispel-entry-can-cast-its-own-buff.md) | An offensive dispel entry can cast its own buff |
| [1679](../../1679-a-setup-count-max-can-count-pressed-reads.md) | A setup count max can count pressed reads |
| [1680](../../1680-a-hit-ratio-arm-can-hold-an-aura-on-the-target.md) | A hit ratio arm can hold an aura on the target |
| [1681](../../1681-an-ally-can-use-an-item-after-using-a-gameobject.md) | The user of a gameobject can use an item afterwards |
| [1682](../../1682-a-taken-hit-creature-striker-can-stand-further-away.md) | A taken hit creature striker can stand further away |
| [1683](../../1683-a-summoned-pet-can-attack-until-an-aura-arrives.md) | A summoned pet can attack until an aura arrives |
| [1684](../../1684-a-refused-cast-voids-a-setup-count-max-entry.md) | A refused cast voids a `setup_count_max` entry |

### 5.2 Method and tool observations (M-19 OBS-1 to OBS-3, M-17 OP-1, M-18 OP-2 and OP-3)

- **OBS-1, layered audits after SQL changes.** A layered audit never re-judges a value label after a data change: the
  `effect_value` verdicts of the base layer were judged before the `spell_bonus_data` rows, so seven claims passed
  without a landed hit at spell power (2.3). After any `spell_bonus_data` change, add a fresh value compare to the
  audit list. Finished classes are not exposed: their counts of record are full pairs.
- **OBS-2, no ranged hit bonus in the harness.** The striker fixture sets only the spell and melee hit bonuses
  (`CoAGameplayTest.cpp`); ranged-class strike spells can miss about 5%. Blind 2094 also appears in the guardian,
  felsworn, bloodmage and primalist class files (counted by grep; whether as striker casts is not checked). This class
  used a JSON fixture (aura 681148) instead; a harness ranged hit bonus is the clean tool fix.
- **OBS-3, prove pilot sizes are not written back.** `prove` pilots hit-ratio entries at a size that nothing writes back
  to the class file, so the pair can run them smaller (2.3; Runemaster R-1 hit the same cause).
- **OP-1, the `apps/coa-tests/air_elemental` harness** compiles `AscensionStormbringerPet.cpp` against a mock. Its mock
  no longer compiled (members already missing against `main`'s pet file, more after the Skyfall rounds and F-36/F-37;
  F-38 contradicted its `CastSpell` mock for 500019). Settled by the O-g review (I-1): the mock now provides the
  missing members, asserts 500019 on the owner from the Air Elemental's GUID, and covers the Unbound Elementalist
  back-off, the Skyfall strike amount and the Flurry debuff contract. It could not be run here: `verify_all.py --stages
  harness --harness air_elemental` reports it unavailable (workspace tool `Test-LocalLoginCollections.py` missing), and
  CI does not run it. The assembled source compiles syntax-only; it was not executed.
- **OP-2, void then an overriding hook.** `void_on_cast_failure` runs before 26 option modules with a `verdict` hook;
  16 finished-class entries (Primalist 8, Felsworn 7, Witch Hunter 1) combine a void with such a hook. Whether one can
  turn a voided verdict back into ok is not known; T-G fixed only `setup_count_max` (ADR 1684). A general fix can move
  finished-class verdicts: the owner's call.
- **OP-3, `"hit": true` wording.** `dummy_casts_at_caster` `"hit": true` promises "its casts cannot miss" in the
  scenario contract and covers spell-class casts only; correcting the text changes generated scenarios of every class
  that uses it.

## 6. Cost

`conformance.py cost` over the controller's transcript folder, since 2026-12-07 00:00 UTC, to the class-end pair
preconditions (COST). R-1 and F-1 are not in it.

| Role | Agents | Agent-minutes | Output tokens |
|---|---|---|---|
| Author | 53 | 2154.9 | 5,007,153 |
| Integrator | 19 | 296.9 | 627,005 |
| Read-only | 28 | 521.1 | 1,951,476 |
| Total | 100 | 2972.9 | 7,585,634 (plus 298,562 for the controller) |

Input tokens: 1,823,714,099 for the agents, of which 1,790,788,392 cache read; 97,466,066 for the controller.
Unknown: any agent run outside the controller's transcript folder.

## 7. What could not be verified, and observations

- **Storm Barrier live read** (M-16a-1): in one live log (2026-08-30) a caged player took Brood Affliction ticks x0.60
  inside the barrier (a 40% reduction where the DBC says 25%), and 3 of 3 ranged attacks landed. The talent state of
  that player is not in the log; three events do not overrule the DBC and the text. The server follows the DBC
  (-25.02%) and Q-sb-13 A (every ranged attack misses).
- **Overload Mechanical and diminishing returns**: 707365 has no diminishing group; F-30 caps it at 8 s on players in
  class code. Whether Overload should also diminish on players is not stated by the text (M-14).
- **Stormcloak companion** (M-15): a dispel can pick the companion 805161 alone (it survived 25 and 32 of 50), and a
  Stormcloak that lost it has no resist chance left. The judged claim is the stated chance; no change.
- **Windpelt base** (M-16b): Windpelt 806016 reads a base of about 86 where BasePoints 86 + 1 and the PvE factor would
  give 88; the three entries now pin Invigoration at 10 and read 112 / 123 / 134 exactly.
- **Invigoration on the Flurry DoT snapshot** (M-16b): the proc handler casts Invigoration before the DoT, so the DoT
  snapshot carries the stack the consuming hit just gave (+3%); every stored read fits this to the point.
- **Unbound Elementalist upkeep back-off** (F-37): the 1000 ms back-off path is verified by reading only; no gameplay
  fixture makes the pet refuse the aura after the summon (the `air_elemental` harness asserts it, but could not run
  here). The older per-update pet-passive upkeep lines have no
  back-off either (repository pattern, not introduced here).
- **500019 in live logs**: 0 events in 186 archived logs; F-38 rests on the DBC targets and the tooltip (M-17).
- **Pre-existing failing scenarios**: `worldforged-prestige-reset-5738` fails on its gameobject count because main's
  `rev_20261126_11_coa_dried_corn_size.sql` deletes its spawn 6941623 (M-11); `stormbringer-atmospheric-pressure-10243`
  fails at its first step with the installed DBC set (M-4-9). Neither is changed here.
- **Arm of Thorim and Thunder Fist amounts** are owner-chosen log reads (Q-sb-4 B, Q-sb-11 B).
- **Unobtainable Shock modifiers** 570192 and 705683 (M-18-6): no game path gives them; their Brine entries stay as
  mask regressions of ADR 0005.
- **Stormflow redirect** (M-18-1): a Stormflow hit redirects an existing sphere at the cast only and never raises one.

## 8. Verdict set and finishing steps

- Verdict set: `~/coa-resources/conformance-archives/stormbringer/stormbringer-final-verdict-set.tar.zst` (1886600
  bytes, sha256 `153cba7053b3b3c36a720dac445f845440b71c8c131e6324785827492af4fc8f`); re-audit command in the
  [README](README.md). Re-audited from the unpacked archive on 2026-12-08: 418 / 0 / 0.
- The archive also holds the I-4 change of the O-g review: the `681110 magic_taken_cast` entry in `ledger-i4/`, the
  five I-4 compare outputs in `i4/`, their stamps, the full manifest of 3351 scenarios and `audit/coverage-i4.json`.
  Re-audited from the unpacked archive on 2026-12-08: the first command (without I-4) gives 418 / 0 / 0 and the
  second (with the five I-4 outputs, [README](README.md)) gives 418 / 0 / 0 with that label ok.
- Class 16 added to `FINISHED_CLASSES` and `GENERATIONS` with `snapshots/stormbringer.json`; no file owned by another
  class names class 16 (`check_source.classification_errors()` empty), so `tools/coa_file_classes.json` is unchanged.
- Records map: `stormbringer/all` in the `coa-conformance-records` repository is the P-1 run 1 compare output
  (`20261208-134500`), committed there locally; publishing it is the owner's go.

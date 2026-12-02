# Venomancer (class 29) conformance report

Written 2026-12-02 from the working record in `.agents/plans/venomancer-conformance` (P, gitignored, not in the
repository), on the class branch `feat/coa-venomancer-conformance`, head `12a4e00a4d` (after wave TX2, `Merge branch
'venom/tx2'`) plus wave FIN finalization. Stacked on Ranger PR #14395 head `cd5adf8984` (D-1); merged `origin/main`
(`a307b9c6e2`, then `8b5d27f880` at `origin/main` `538faa963f`) and PR #14551 (`ffd4d0876e`, owner go O-6, now in
`origin/main`). Main controller session: Claude Code (`claude-opus-5-5`); subagents: Claude Opus 5.5 and Sonnet 5.5 in
earlier waves (O-1, O-2), switching to Gemini 4 Neon (medium/high) from post-pair waves onward (O-19, O-24).

The class-end pair ran at `fdb123472c` on worldserver `d389b146...ade8a`; waves H1 to H4 (`5f42cda37e`, `c2bc4d80d9`,
`c0c9831f87`, `2fd549a3d0`) and the 337-scenario delta run ran on that same binary; the finished-class long rerun
relinked `GitRevision.cpp.o` only (`2fd549a3d033`) to `b374f965...574b`; wave H5 (`226399b40b`), wave TX2
(`12a4e00a4d`), and wave FIN's 147-scenario delta run (`12a4e00a4d`) ran on `b374f965...574b`. Count of record: **815
behaviour / 14 data / 0 alert / 3 open of 832** slots (strict pair intersection **814 / 14 / 0 / 4 of 832**; section
2.1). Sections follow `docs/adr/conformance/ranger/report.md` and `docs/coa/class-conformance.md` section 9.9. Owner
ruling O-26 approved pushing the branch and opening the PR once finalization checks pass.

Source key (paths are relative to P unless they start with `docs/`, `src/`, `data/`, or `apps/`):

| Tag | File |
|---|---|
| DEC | `mentor-decisions.md` (O-n owner rulings, D-n orchestrator/mentor decisions) |
| DRAFT | `class-report-draft/notes.md` and `class-report-draft/client-texts.md` |
| PAIR | `pair/report.md` (class-end pair on `fdb123472c`, flips and 5x reruns) |
| FINAL | `final/report.md` (337-scenario delta, combined tally, source stage, finished-class rerun and 5x flags) |
| FX10 | `fixes/FX10/notes.md` (O-21 to O-23 server fixes, ADRs 0031 to 0033) |
| H1 to H5 | `fixes/H1/notes.md` to `fixes/H5/notes.md` and `verdicts/H5/` (post-pair focused waves and review fixes) |
| TX2 | `fixes/TX2/notes.md` and `verdicts/TX2/` (O-25 client texts, lab client renders, ADR 0034) |
| FIN | `fin/tally-fin.json` and `fin/delta-compare/` in the verdict archive (147-scenario delta, snapshots, final tally) |
| RENUM | `adr-renumber-plan.md` (shared ADR collision audit and mapping `1441` to `1469`) |
| ADR n | `docs/adr/conformance/venomancer/n-*.md` (class) or `docs/adr/n-*.md` (shared, `1441` to `1469`) |

## 1. Scope

- The class: Venomancer (class 29; specs 54 Venom, 53 Stalking, 52 Fortitude, 101 Vizier). Ledger
  `apps/coa-gameplay-test/conformance/classes/venomancer_clauses.json`: 576 rows (554 `claim` rows and 22 `no_claim`
  rows); the class slot tally counts **832** claim slots keyed by `index.k` (`pair/tally_pair.py`, identical slot
  universe from `batch4` through `FIN`) [PAIR; FINAL; FIN].
- Base spells and weapon sets: 43 `extra_spells`, 1 excluded (552011 Resilient Constitution), 0 unaccounted [D-2;
  ADR 0001]. Reference weapon sets per owner ruling O-4 [ADR 0002]: Fortitude 2H mace 2533 (War Maul); Venom staff
  2535 (War Staff) + wand 5239 (Blackbone Wand); Stalking dual daggers 2534 (Rondel, default) and staff 2535; Vizier
  staff 2535.
- DBC set used for every verdict: the server DBC set (`Spell.dbc` sha256
  `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) [H5 `prove/summary.json`; TX2; FIN].
- Branch base against `origin/main` (`538faa963f`, which includes Ranger PR #14395, PR #14550, and PR #14551):
  - **6 pending SQL files** (all new `A` in `data/sql/updates/pending_db_world/`): `rev_20261201_29`, `_30`, `_31`,
    `_32`, `_40`, and `rev_20261202_40` (section 3.2).
  - **11 C++ files**, all under `src/server/coa/`: 10 Venomancer class files (`AscensionVenomancer.{h,cpp}`,
    `AscensionVenomancerAbilities.cpp`, `AscensionVenomancerAuras.cpp`, `AscensionVenomancerContracts.cpp`,
    `AscensionVenomancerData.h`, `AscensionVenomancerEvents.cpp`, `AscensionVenomancerSummons.cpp`,
    `AscensionVenomancerVenomPayloads.{h,cpp}`) and 2 opcode-allowlist lines in `src/server/coa/CoAGameplayTest.cpp`.
    **0 engine files under `src/server/game/`** are changed by Venomancer against `origin/main`.
  - **1 scenario file** under `apps/coa-gameplay-test/scenarios/`: `venomancer-7591-protraction-weaver-form.json`
    (learns 706940 before 804980, D-19).
  - **75 files** under `apps/coa-gameplay-test/conformance/` (class file, ledger, additive Python extensions, tests,
    docs, `snapshots.py`, `snapshots/venomancer.json`, and unfinished-class fixture update in `test_rerun.py`), plus
    `tools/test_source.py` (unfinished-class fixture updated from Venomancer 29 to Tinker 28).
  - **34 Venomancer class ADRs** (`docs/adr/conformance/venomancer/0001` to `0034`), plus `README.md` and this report.
  - **29 shared conformance ADRs** (`docs/adr/1441` to `1469`, none on `origin/main`, renumbered from provisional
    numbers before publication; section 5.1).

## 2. Coverage by final status

### 2.1 Final count (class-end pair and the focused waves)

Venomancer uses the slot tally (`pair/tally_pair.py` and `final/tally_final.py`, 832 claim slots across 554 `claim`
rows). A formal `tally.py` run with a `decisions.json` status 1 to 5 table was not executed; instead, the count of
record reports the slot categories (`behaviour`, `data`, `alert`, `open`) alongside the recorded owner rulings that
place the remaining non-behaviour slots in status 2 or status 4 (section 2.3).

| Set | Commit / Head | Behaviour | Data | Alert | Open | Total |
|---|---|---:|---:|---:|---:|---:|
| `pair/run1` (3,760 scenarios) | `fdb123472c` | 804 | 10 | 5 | 13 | 832 |
| `pair/run2` (3,760 scenarios) | `fdb123472c` | 803 | 10 | 4 | 15 | 832 |
| `pair` strict (both-run intersection) | `fdb123472c` | 802 | 10 | 5 | 15 | 832 |
| `pair` 5x-resolved (`pair` + 3 flips 5/5 `ok`) | `fdb123472c` | 805 | 10 | 4 | 13 | 832 |
| Pre-TX2 strict (`pair_strict` + H1 to H4 delta + H5) | `226399b40b` | 814 | 10 | 4 | 4 | 832 |
| Pre-TX2 5x-resolved (`pair_5x` + H1 to H4 delta + H5) | `226399b40b` | 815 | 10 | 4 | 3 | 832 |
| Final strict (`pair_strict` + H1 to H5 + TX2 + FIN) | `12a4e00a4d` | **814** | **14** | **0** | **4** | **832** |
| **Count of record (`pair_5x` + H1 to H5 + TX2 + FIN)** | **`12a4e00a4d`** | **815** | **14** | **0** | **3** | **832** |

Difference between strict (**814 behaviour / 4 open**) and 5x-resolved (**815 behaviour / 3 open**):

- Exactly **1 slot** separates the two counts: slot **`265.0`** (`706940` / `804980 behaviour_metric_delta
  pushback_game_time`). In the class-end pair on `fdb123472c`, `run1` read `ok` (`70.49%`, 99% CI `[69.75, 71.23]` vs
  expected `70.0 [66.5, 73.5]`, strikes 1010 to 1018 ms) and `run2` read `unmeasured` (strikes landed 1007 to 1018 ms
  into their casts, an 11 ms spread exceeding the 10 ms poll bracket). Its focused 5x rerun (`pair/flips-1..5`, same
  binary `d389b146...ade8a`) passed **5/5 `ok`** (`70.71%` in all 5 runs: `unhit 2504.00, hit 2999.00, reduced 2649.00`
  ms) [PAIR s5]. Because its scenario was not modified in H1 to FIN, strict both-run intersection keeps slot `265.0` as
  `open` (814 / 4 open), while admitting the 5/5 `ok` flip resolution counts it as `behaviour` (815 / 3 open).
- The other two pair flips (`424.0` and `131.0`) passed 5/5 `ok` in `flips-1..5` AND were subsequently hardened and
  re-proved 2/2 `ok` in H2 and H1 plus `ok` in the Step 1 delta run, so both are `behaviour` even under the strict
  tally.
- Slot **`57.0`** (`504339` Occultist) moved to `behaviour` in H3 using bare `server_packets` opcode `2501`, was
  flagged as review finding Critical #1 (`H-review.md`), and was replaced in wave H5 (`226399b40b`) with real
  `spell_charges` (`504342`) measurements on both triggers (`refresh_rate` Green Salve and `fang_refresh_rate` Serpent's
  Fang, 28,800 treatment trials each) plus deterministic charge-restoration castability checks (`salve_charge_back`,
  `fang_charge_back`, `cast_failure 67 -> 0`). All four labels passed 2/2 `ok` in H5's counted pair and `ok` in wave
  FIN's delta run, so `504339` is `behaviour` [H5; FIN].
- All **4** formerly standing `alert` slots (`282.0` and `282.1` `707233`, `359.0` `800910`, `543.0` `807600`) passed
  `ok` (`data`) in wave TX2's counted pair and wave FIN's delta run after TX2 streamed the five O-25 client texts (ADR
  0034), bringing `alert` to **0** and `data` to **14** [TX2; FIN].

Evidence by wave:

- **Class-end pair (`P/pair`)**: head `fdb123472c`, worldserver sha256
  `d389b14651118c7765670167dfa314b0ee68b96161338b22dc99604a601ade8a` (built in `pair/build-unit/report.json`, build
  `PASSED` 60.3 s; unit `FAILED` 0.8 s on the known pre-existing `DailyQuestRepeatTest.cpp:95` + SEGFAULT) [PAIR s1].
  - `run1` (`2026-12-02T09:35:26+01:00` to `09:48:54+01:00`, 796.5 s, 15 lanes, `--gameplay-jobs 2`): `VERIFY ALL:
    FAILED` (rc=1), `3759 passed, 1 failed, 0 not_run` (single failure: `conformance-venomancer-proc-574354-part-9`
    `"574354 SETUP: no critical landed swing after the swings"`). Compare: `ok=2256 tolerated=0 alert=73 unreadable=177
    unmodelled=599 ambiguous_tooltip=41 insufficient_trials=5 unmeasured=12 measured=132 closed=6 not_measured=106`
    (3,760 scenarios with a result, 0 refused). Audit: `554 claims, 527 behaviour, 10 data, 17 unproven, 0 disagree`.
  - `run2` (`2026-12-02T09:49:16+01:00` to `10:00:54+01:00`, 692.4 s, 15 lanes, `--gameplay-jobs 2`): `VERIFY ALL:
    INCOMPLETE` (rc=3, exploratory scenarios only), `3760 passed, 0 failed, 0 not_run` (`574354-part-9` passed). Compare:
    `ok=2255 tolerated=0 alert=72 unreadable=177 unmodelled=599 ambiguous_tooltip=41 insufficient_trials=5 unmeasured=13
    measured=133 closed=6 not_measured=106`. Audit: `554 claims, 526 behaviour, 10 data, 18 unproven, 0 disagree`.
  - **Flips between `run1` and `run2`** (exactly 3 of 3,407 labels, 1-to-1 with 3 slot flips) and their **5x focused
    reruns** (`pair/flips-1..5`, 17 scenarios each, 31.3 to 31.4 s per run, `VERIFY ALL: INCOMPLETE` rc=3, 17 passed, 0
    failed, compare `ok=3` in all 5 runs) [PAIR s5]:
    1. `573342 behaviour_metric_delta marks_3` (slot `424.0`): `run1` `alert` (`2004.0` vs `1312.0 [1268.0, 1356.0]`),
       `run2` `ok` (`1314.0`). `flips-1..5`: **5/5 `ok`** (`1350.0, 1348.0, 1316.0, 1314.0, 1303.0`).
    2. `574354 proc_rate` (slot `131.0`): `run1` `ok` (`866/8345 = 0.1038`, CI `[0.0927, 0.1160]`, 14/15 parts),
       `run2` `measured` (`972/8940 = 0.1087`, CI `[0.0978, 0.1207]` crossing `0.1200`). `flips-1..5`: **5/5 `ok`**
       (`0.0986, 0.1004, 0.1003, 0.0991, 0.0962`; all 15 parts passed 5/5).
    3. `804980 behaviour_metric_delta pushback_game_time` (slot `265.0`): `run1` `ok` (`70.49%`), `run2` `unmeasured`
       (11 ms strike spread > 10 ms bracket). `flips-1..5`: **5/5 `ok`** (`70.71%` in all 5 runs).
- **Post-pair focused waves H1 to H4** (0 C++ changes, 0 SQL changes; all ran on the same worldserver binary
  `d389b146...ade8a`, each verified by a 2-run `conformance.py prove --runs 2` pair and `ledger_guard.py` + `source`
  stage):
  - **H1** (`5f42cda37e`): fixed both `574354` pair defects (`proc_held.py` stops auto-attack during `34640` refreshes;
    `sized_attempts: 16358`, `min_detectable: 4`, 27 parts) and proved `246.0` (`706035 crit_rate`, 16,000 trials) and
    `278.0` (`707233 coil_rate`, 30,000 trials). `prove --runs 2` stamps `20261202-092759` and `20261202-093008`: 74
    scenarios/run, `ok=10`, 0 flips. Source stage `20261202-093256`: `PASSED` (68 passed, 0 failed) [H1].
  - **H2** (`c2bc4d80d9`): proved pair `run1` `573342 marks_3 = 2004` was a 1.5x spell critical hit (`int(652 * 2.05) =
    1336`, `int(1336 * 1.5) = 2004`), audited every other damage/heal `metric_delta` entry in `venomancer.json`, added
    spell-crit suppression `984954` to `573342 marks_1..5` (0% residual crit probability), and proved slot `183.1`
    (`704264 swarm_damage`, `223 -> 290`, ratio `1.30045` vs `1.3 [1.29, 1.31]`). `prove --runs 2` stamps
    `20261202-093235` and `20261202-093405`: 26 scenarios/run, `ok=19`, 0 flips. Source stage `20261202-093550`:
    `PASSED` (68 passed, 0 failed) [H2].
  - **H4** (`c0c9831f87`): proved `399.2` (`803212 water_breathing` via additive `submerge_arms.py`, `control 1` vs
    `caster 0` `SMSG_START_MIRROR_TIMER` `473` packets on dive) and `501.0` (`807675 cast_condition` `not_in_arena` via
    War Games Nagrand Arena, `allowed 0.0`, `blocked 151.0`). `prove --runs 2` stamps `20261202-095526` and
    `20261202-095625`: 6 scenarios/run, `ok=13`, 0 flips. Source stage `20261202-100125`: `PASSED` (68 passed, 0
    failed) [H4].
  - **H3** (`2fd549a3d0`): proved all 5 remaining chance slots via additive Python extensions to `flat_chance_rate.py`
    and `procs.py`: `57.0` (`504339 refresh_rate`), `77.0` (`504375 rotfang_extend_rate`), `185.0` (`704264 proc_rate`,
    38,484 melee trials), `266.0` (`804980 mana_rate`, 19,200 ticks), `397.0` (`803210 proc_rate`, 15,730 to 15,742
    trials). `prove --runs 2` stamps `20261202-101318` and `20261202-102728`: 271 scenarios/run, `ok=14`, 0 flips.
    Source stage `20261202-104130`: `PASSED` (68 passed, 0 failed) [H3].
- **Final delta run (`P/final`, head `2fd549a3d0`)**: regenerated class 29 (`4,077` scenarios, 191 entries without a
  scenario; SHA-256 diff vs `pair/gen` 3,760: **317 added, 20 changed, 0 removed, 3,740 unchanged** = 337 delta
  scenarios covering 17 labels). Ran all 337 scenarios on `d389b146...ade8a` (`final/delta-verify/report.json`):
  `VERIFY ALL: INCOMPLETE` (rc=3, exploratory scenarios only), `337 passed, 0 failed, 0 not_run`, 322.9 s; compare
  `ok=17`, 0 alert, 0 refused. All 16 added/changed slots passed the combined gate (`gated_fail = []`: 2/2 `behaviour`
  in `verdicts/H1..H4` AND `behaviour` in Step 1). Source stage (`final/source/report.json`, `--base origin/main`):
  `VERIFY ALL: PASSED` (rc=0, 131.8 s, 68 passed, 0 failed) [FINAL s1-s3].
- **Wave H5 (`226399b40b`, review findings fix pass)**: resolved all 13 findings from `H-review.md` (Python/JSON/docs
  only, 0 C++, 0 SQL), notably replacing `504339`'s bare opcode count with real `spell_charges` (`504342`) across both
  Green Salve and Serpent's Fang triggers plus deterministic charge-restoration castability checks, guarding all 960
  unlearned + 26,880 treatment cycles of `504375 rotfang_extend_rate` with `setup.verify_aura`, tightening per-segment
  checks in `flat_chance_rate.py`, guarding `None` formatting in `submerge_arms.py`, and restricting `not_in_arena`
  targets + `recast_ms` in `behaviours.py`. Counted pair (`verdicts/H5/prove/summary.json`, worldserver
  `b374f965...574b`, `server_commit 2fd549a3d033`): stamps `20261202-113831` (898.327 s) and `20261202-115345`
  (1,103.227 s), `VERIFY ALL: INCOMPLETE` (rc=3, exploratory only), `170/170` passed, `ok=30`, 0 alerts, 0 flips in
  both runs; `verdicts/H5/audit-run{1,2}.json`: `554 claims, 9 behaviour, 0 data, 545 unproven, 0 disagree` in both
  runs (all 4 `504339` labels `ok`, `504339` `claim_evidence = behaviour` 2/2). Source stage `20261202-121749`:
  `VERIFY ALL: PASSED` (68 passed, 0 failed, 140.5 s). All 11 finished classes byte-identical (`34,853 / 34,853` files)
  [H5].
- **Wave TX2 (`12a4e00a4d`, O-25 client texts & lab renders, ADR 0034)**: added
  `data/sql/updates/pending_db_world/rev_20261202_40_venomancer_client_texts_2.sql` (5 `coa_client_spell_description`
  rows: `504705`, `706000`, `707234`, `800910`, `807243`; 0 gameplay changes), verified all 10 streamed client texts
  (ADR 0026 + ADR 0034) and their `@s:` pulls in the lab client on slot 3 (`226399b40b` + draft SQL; section 4.2), and
  updated `venomancer.json` (`807243` quotes) and `venomancer_clauses.json` (5 affected clauses, preserving
  `dbc_clause`). Counted pair on the 5 value scenarios (`verdicts/TX2/value_pair/run{1,2}`, stamps `20261202-125729`
  and `20261202-125829`, 0 alerts, 0 flips): `707233`, `800910`, `807600`, `807243` `ok` 2/2 (`707233`, `800910`,
  `807600` `claim_evidence = data`); `704235` `ambiguous_tooltip` 2/2 (`+234.20` vs `-234.0`, negated sign under D-8).
  Counted pair for `807243` behaviour (`verdicts/TX2/prove_807243`, stamps `20261202-130012` and `20261202-130043`):
  `2/2 ok` (`end_damage`, `end_damage_sp`, `claim_evidence = behaviour` 2/2). Source stage `20261202-130257`: `VERIFY
  ALL: PASSED` (`73 passed, 0 failed`) [TX2].
- **Wave FIN (`12a4e00a4d`, finalization)**: regenerated class 29 (`4,140` scenarios, 191 entries without a scenario;
  SHA-256 + manifest diff vs `P/final/gen` 4,077: **63 added, 78 changed, 6 manifest-only, 0 removed, 3,993
  unchanged** = **147 delta scenarios** covering all H5, TX2, and DOC changes). Ran all 147 scenarios on
  `b374f965...574b` (`fin/delta-verify/report.json`): `VERIFY ALL: INCOMPLETE` (rc=3, exploratory scenarios only),
  **147 passed, 0 failed, 0 not_run**, 271.6 s; compare `ok=22 tolerated=0 alert=0 unreadable=2 unmodelled=2
  ambiguous_tooltip=1 insufficient_trials=0 unmeasured=2 measured=0 closed=0 not_measured=1` (`0 refused`). Every
  slot touched by H5 or TX2 passed both its wave's 2/2 counted pair and the FIN delta (`gate_fail = []`), settling the
  final tally at **815 / 14 / 0 / 3** (strict **814 / 14 / 0 / 4**) [FIN].

### 2.2 History (provisional exploratory runs, not counts of record)

| Run | Head | Scenarios | Behaviour | Data | Alert | Open | Total | Source |
|---|---|---|---:|---:|---:|---:|---:|---|
| baseline | `3de3adf1c4` | 589 (589 passed) | 4 | 369 | 14 | 446 | 833 | D-3; DRAFT |
| batch1 | cycle 5 | 1,930 | 255 | 373 | 9 | 197 | 834 | DRAFT |
| batch2 | `af4b2ef007` | 3,556 (3,554 passed, 2 known test failures) | 716 | 23 | 11 | 84 | 834 | DRAFT |
| batch3 | `ffd4d0876e` | 3,556 (3,554 passed) | 718 | 25 | 16 | 75 | 834 | DRAFT |
| batch4 | `19acea4fb5` | 3,691 (all passed) | 778 | 12 | 9 | 33 | 832 | DRAFT; PAIR |
| pair (strict / 5x) | `fdb123472c` | 3,760 (r1: 3,759/1; r2: 3,760/0) | 802 / 805 | 10 | 5 / 4 | 15 / 13 | 832 | PAIR |
| final + H5 (strict / 5x) | `226399b40b` | 4,077 (at `2fd549a3d0`; H5 focused 170) | 814 / 815 | 10 | 4 | 4 / 3 | 832 | FINAL; H5 |
| **TX2 + FIN (strict / 5x)** | **`12a4e00a4d`** | **4,140** (FIN focused delta 147) | **814 / 815** | **14** | **0** | **4 / 3** | **832** | TX2; FIN |

Slot keys changed between early batches (clause renumbering): only `batch3`, `batch4`, `pair`, `final`, and `FIN`
share directly comparable slot keys (0 slot-key changes from `batch4` onward) [DRAFT; PAIR s7; FIN].

### 2.3 Remaining non-behaviour slots and rulings

#### Data slots (14)

| Slot | Spell | Label | Reason |
|---|---|---|---|
| `96.0` | 504855 | `504855 effect_value 504543e0 #0` (`ok`) | Owner ruling O-15 (Q-v-9, ADR 0026): server keeps Mushroom coefficient `.25`; pulled text `504543` streamed with `$SP*.25` (`rev_20261201_40`). |
| `134.0` | 630868 | `630868 behaviour_metric_delta duration_remaining` (`ok`) | `no_behaviour_route` (2 attempts: B1, c5-R0A1): 7,200,000 ms duration exceeds `hits.MAX_ACCELERATED_SCENARIO_MS` (3,600,000 ms); reads remaining duration after real cast (data class). |
| `244.0` | 706030 | `706030 behaviour_metric_delta cut_assailant` (`ok`) | Ledger note (B6): needs a new kind reading `SMSG_MODIFY_COOLDOWN` delta for a random 20% remaining-cooldown cut (chance claim is behaviour-proven by `706030 proc_rate`). |
| `282.0` | 707233 | `707233 effect_value 504543e0 #4` (`ok`) | Owner rulings O-11 & O-25 (ADR 0027, ADR 0034): Suffocating Coil `707234` aligned to `$504543m1*$<scalingbp>+$spn*.125` (`rev_20261202_40`); FIN `320.17` vs `321.41 [317.20, 324.61]`. |
| `282.1` | 707233 | `707233 effect_value 504543e0 #4`, `effect_radius 504543e0 #5` (`ok`) | Same row as `282.0` (O-11 & O-25, ADR 0034); radius `5.0` vs `5.0 [4.0, 6.0]`. |
| `359.0` | 800910 | `800910 effect_value 504543e0 #1` (`ok`) | Owner rulings O-11 & O-25 (ADR 0027, ADR 0034): Decay `800910` aligned with inlined ID 182 `$pl` curve (`rev_20261202_40`); FIN `321.28` vs `321.41 [317.20, 324.61]`. |
| `459.0` | 572869 | `572869 effect_value 504543e0 #3` (`ok`) | Mushroom `504543` damage value checked via `effect_value` (`ok`, data class). |
| `497.0` | 805238 | `805238 effect_value 504543e0 #6` (`ok`) | Owner ruling O-15 (Q-v-9, ADR 0026): empty `@ext::ext@` pulls Mushroom text `@s:504543:0@` streamed with `$SP*.25`. |
| `502.0` | 805731 | `805731 behaviour_metric_delta duration_remaining` (`ok`) | `no_behaviour_route` (B1, c5-R0A1): 7,200,000 ms duration exceeds 3,600,000 ms accelerated cap; remaining duration read after real cast. |
| `506.0` | 805775 | `805775 behaviour_metric_delta duration_remaining` (`ok`) | Same 7,200,000 ms cap as `502.0`. |
| `510.0` | 805776 | `805776 behaviour_metric_delta duration_remaining` (`ok`) | Same 7,200,000 ms cap as `502.0`. |
| `513.0` | 805777 | `805777 behaviour_metric_delta duration_remaining` (`ok`) | Same 7,200,000 ms cap as `502.0`. |
| `516.0` | 805778 | `805778 behaviour_metric_delta duration_remaining` (`ok`) | Same 7,200,000 ms cap as `502.0`. |
| `543.0` | 807600 | `807600 effect_value 504705e0 #0` (`ok`) | Owner rulings O-7 & O-25 (ADR 0027, ADR 0034): Widow's Kiss `504705` aligned to `${$m1+$ppl1+$sps*.5+$AP*0.3}` (`rev_20261202_40`); FIN `442.0` vs `442.40 [440.19, 444.61]`. |

#### Alert slots (0)

None (0 slots). All 4 previously standing owner-ruled `alert` slots (`282.0`, `282.1`, `359.0`, `543.0`) passed `ok`
(`data`) after wave TX2 aligned the five client texts under O-25 (ADR 0034) [TX2; FIN].

#### Open slots (3 in count of record, 4 in strict pair)

| Slot | Spell | Strict / 5x | Label status | Disposition |
|---|---|---|---|---|
| `104.0` | 520307 | open / open | `{}` (no label) | `"While falling, you can control your direction and will slowly descend downwards."` — client-controlled falling steering; not observable on the server (status 4 candidate; `hover_order` `SMSG_MOVE_SET_HOVER` 244 and `feather_fall_order` `SMSG_MOVE_FEATHER_FALL` 242 are already proven on row `[111]`) [H2 s4; FINAL s2]. |
| `181.0` | 704235 | open / open | `704235 effect_value 706000e0 #3: ambiguous_tooltip` | Owner rulings O-7 & O-25 (ADR 0027, ADR 0034): Weakening Venom `706000` text aligned to `${-($706000ppl1+$706000m1)}` (renders `234` in lab client); value check reads `-234.0` vs `+234.20` (`ambiguous_tooltip`, negated reduction sign under D-8; conformant by O-7, status 2) [TX2; FIN]. |
| `481.0` | 805104 | open / open | `{}` (no label) | Owner ruling O-16 (Q-v-10, ADR 0027): Serpent Lord leaves Spider Form abilities instant (no ability list, 0 live cast starts); conformant by ruling (status 2) [H2 s5; FINAL s2]. |
| `265.0` | 706940 | **open / behaviour** | `804980 behaviour_metric_delta pushback_game_time`: `ok` (r1) / `unmeasured` (r2) | Unchanged since `P/pair`; `run2` strike timing spread 11 ms > 10 ms poll bracket; resolved **5/5 `ok`** (`70.71%`) in `pair/flips-1..5` [PAIR s5; FINAL s2]. |

Additional standing rules recorded in the ledger (all behaviour-proven or `no_claim`, none open): O-8 (Emerald Veil r1
`801152` engine 54 accepted), O-10 (Venoxis Rage `805431` buff text 30%), O-14 and D-28 (Green Salve `502981` and
Widowmaker `573342` server values kept, texts aligned in ADR 0026, unprinted per-level points recorded), O-17
(Hallucinogenic Venom `560188` stock five-second rule), O-18 and D-27 (Wasp Form `805141` Outland/Northrend-only zone
unreachable, no server change), O-20 (Corrosive Toxin `807243` `$807242m1` typo for `807342`), D-4 (learned tooltip
wins), D-8 (Weakening Venom `805778` sign already works), D-24 (8 ledger-guard "row missing" from TX1 text edits
accepted), D-25 (`92143` and `706023` summary intro clauses `no_claim`), D-26 (Burrow `806154` proven by
position/immunity labels) [DEC; ADR 0027].

Rulings are not balancing decisions: conformance verifies the server against the tooltip and archived live data;
balance is a later pass.

### 2.4 Claims with no final status

None awaiting an owner decision (all 15 owner cards Q-v-1 to Q-v-15 are answered). The 3 open slots in the
5x-resolved count are accounted for by owner rulings O-7 (`181.0`, status 2) and O-16 (`481.0`, status 2) and
server-unobservability (`104.0` `520307`, status 4 candidate); the 4th strict-pair open slot (`265.0`) passed 5/5 `ok`
in `pair/flips-1..5`.

## 3. Server fixes and their evidence

28 server fixes are recorded as Venomancer ADRs (`0003` to `0009`, `0011` to `0025`, and `0028` to `0033`; ADRs `0028`
and `0031` are inert-in-play roll helpers allowing conformance forcing fixtures without changing gameplay odds). Six
more ADRs carry no server fix: `0001` and `0002` (base data and weapon sets), `0010` (class opt-in reader key
`per_level_max_level`, shared ADR 1448), `0026` (client texts, 5 SQL rows), `0027` (owner rulings in the ledger), and
`0034` (O-25 client texts, 5 SQL rows, and lab render verification). Every server fix had its root cause established
first (`rootcause/c2` to `c13`) under guide section 7 and standing SQL authorization O-3.

### 3.1 Table

| ADR | Commit | Spell (id) | Defect | Fix | Basis |
|---|---|---|---|---|---|
| 0003 | `46459e3055` | class base values (807342 list; 803525) | level curve taken twice | `AscensionVenomancerContracts.cpp` list -> `{807342}` | RC1 F1, D-6 |
| 0004 | `323d3ed56c` | Spindlebind 502890-502895, 800887 | SP coefficient missing | rows sp 0.40 Nature | RC1 F2, D-6 |
| 0005 | `137d22a793` | Toxic Expulsion 803202 | per-level points on e0 (O-37) | zeroed | RC1 F3, D-6 |
| 0006 | `fcde16f391` | Death Spray 706271 | proc 1.3% vs 5% | `TriggerSpell` 706272 kept | FX1, D-9 |
| 0007 | `4a6ecec867` | Serpent's Embrace 561349 r2 | x1.30 vs x1.69 | both ranks read by id | FX1, D-9 |
| 0008 | `407cf17374` | Venoxis Rage 707224/805431 | refused on the Fungarian | requirement 807154 cleared | FX1, D-9 |
| 0009 | `504aba23b0` | 560200, 560281, 706018 | self-heal chance doubled | `TAKEN_HIT_PROC_FLAG_MASK` guard | RC2, D-11 |
| 0011 | `a2a7897da4` | Slimy 705998 / 704347 | cast failed (reason 27) | cast at the attacker | D-14, D-15 |
| 0012 | `b4050e57e9` | Lethargy 804979 | no hit-chance effect | `Effect[0]` from 503952 | RC3, D-18 |
| 0013 | `b4050e57e9` | Mycelial Ring 805238 | no end heal | heal at `IsExpired` | RC3, D-18 |
| 0014 | `b4050e57e9` | Withering Venom -> Miasma 570208 | cast refused | cast at the target | RC3, D-18 |
| 0015 | `b4050e57e9` | Miasma 570208 | 9 targets vs 8 | target check + `rev_20261201_29` | RC3, D-18 |
| 0016 | `b4050e57e9` | Rotfang 804977/807605 | pierce -10.8% | `SPELL_ATTR4_NO_CAST_LOG` | RC3, D-18 |
| 0017 | `b45ffac3ca` | Toxic Expulsion 803202 slime | refused, damage 0 vs 20 | cast at target, `Effect[1]` zeroed | RC4, D-19 |
| 0018 | `b45ffac3ca` | Beetle Slime 704347 | 11 vs 10 targets | target-cap helper + `rev_20261201_29` | RC4, D-19 |
| 0019 | `88b86f1dd6` | Brood Trap 803724 | player root ~10 s vs 6 s | 6 s cap + `rev_20261201_30` | RC5, D-21 |
| 0020 | `88b86f1dd6` | Avatar of Shadra | heal 0.5 vs 0.25 | `TAKEN` guard | RC5, D-21 |
| 0021 | `88b86f1dd6` | Chrysalis 808082 | 7 heals vs 12 | `SetUsingCharges(false)` | RC5, D-21 |
| 0022 | `88b86f1dd6` | Weakening Venom 706000, Blight Venom 805896 | SP terms ignored | rows sp `.125`, `.18` | RC5, D-21 |
| 0023 | `2f03582229` | Toxic Expulsion 803202 | 5-6 targets vs 5 | explicit target + 4, `rev_20261201_31` | RC6, D-22 |
| 0024 | `0ca8adb7b1` | Lethargy dispel (801013) | dispeller not Lethargic | dispel handler, `rev_20261201_32` | RC6, D-22 |
| 0025 | `210b367e19` | Skulk 800843 | every Fang free | Fang / Widow's Kiss ends Skulk | O-9 (Q-v-3) |
| 0028 | `fbc972b5bb` | class rolls (`Chance()`) | ignored chance-of-success mods | `Chance()` applies `SPELLMOD_CHANCE_OF_SUCCESS` (inert in play) | O-12 (Q-v-6) |
| 0029 | `2ab7207aae` | Venom Bolt + Blightcap Ingestion 560282 | Blightcaps 800868 not applied | cast at hit target | RC10 Q3 |
| 0030 | `2ab7207aae` | Miasma 570208 | Lethargy not applied | 573307 proc accepts 804982 / 570208 | RC10 Q3 |
| 0031 | `4f9f4e4573` | Deadly Neurotoxins 504375, Spider Lord 560988 | direct `roll_chance_i` unforceable | extracted `Roll(player, info)` helper (inert in play) | O-21 (Q-v-13), FX10 |
| 0032 | `4f9f4e4573`, `d995a05a2d` | Lethargy 804979 | triggered unintended Sporelord 804990 (+10% x3 raid damage) | cleared `Effect[1]` and `TriggerSpell` in 804979 contract | O-22 (Q-v-14), FX10 |
| 0033 | `4f9f4e4573`, `d995a05a2d` | Facemelter 800871, Widowmaker 804961, Rotfang 804977 (all ranks) | castable outside Spider Form despite `"Requires Spider Form"` | `OnSpellCheckCast` refuses `Spender(info)` without Spider Form (`SPELL_FAILED_ONLY_SHAPESHIFT`) | O-23 (Q-v-15), FX10 |

Evidence stamps for the final server binary:

- **FX10 counted pair (`prove2`, 118 scenarios/run, 0 flips)**: `20261202-074759` and `20261202-074930`, `ok=92`,
  `alert=0` in both runs; 17 value scenarios (`20261202-075143`, `ok=34`, `alert=0`); FX10 regression on pair binary
  `d389b146...ade8a` (`pair/fx10-verify/report.json`, 67 scenarios, 67 passed, all 13 new/changed labels `ok`) [FX10;
  PAIR s2].
- **Class-end pair (`pair/run1`, `pair/run2`)**: `3759/3760` (`part-9` setup crit race, fixed in H1) and `3760/3760`
  passed on `d389b146...ade8a` (every server-fix regression above is part of the class-end pair and the H1 to H5
  counted pairs) [PAIR; H1-H5].
- **Source stage on quiet host**: `pair/source-rerun/report.json` (`PASSED`, 68/0, 131.2 s), `final/source/report.json`
  (`PASSED`, 68/0, 131.8 s), and H5 `20261202-121749` (`PASSED`, 68/0, 140.5 s) [PAIR; FINAL; H5].
- **Unit stage**: `pair/build-unit/report.json` (`unit FAILED` 0.8 s): only `DailyQuestRepeatTest.cpp:95` (`Actual:
  true`, `Expected: false`) + SEGFAULT, reproduced identically on PR #14551 head `87d09df114` and not caused by
  Venomancer [DRAFT; PAIR s1].

### 3.2 SQL files

All 6 files are new (`A`) in `data/sql/updates/pending_db_world/` against `origin/main`; none edits an existing file.
The PR needs the maintainer's `sql-change-authorized` label. Authorization recorded: standing SQL authorization O-3
(proc/binding/link rows for fixes meeting guide section 7; new pending files only) and owner rulings O-10, O-14, O-15,
and O-25 for the two client-text files.

| File | Content | ADR |
|---|---|---|
| `rev_20261201_29_venomancer_miasma_target_cap.sql` | Miasma 570208 and Beetle Slime 704347 bindings | 0015, 0018 |
| `rev_20261201_30_venomancer_brood_trap_player_root.sql` | Brood Trap 803724 binding | 0019 |
| `rev_20261201_31_venomancer_toxic_expulsion_target_cap.sql` | Toxic Expulsion 803202 target-select binding | 0023 |
| `rev_20261201_32_venomancer_lethargy_dispel.sql` | Lethargy 804979 dispel handler binding | 0024 |
| `rev_20261201_40_venomancer_client_texts.sql` | `coa_client_spell_description` 502981, 504543, 573341, 573342, 805431 | 0026 |
| `rev_20261202_40_venomancer_client_texts_2.sql` | `coa_client_spell_description` 504705, 706000, 707234, 800910, 807243 | 0034 |

### 3.3 Shared engine change and the rerun of the finished classes

- **No engine file under `src/server/game/`** is changed by Venomancer against `origin/main`.
- The branch's only non-Venomancer C++ diff against `origin/main` is **2 opcode-allowlist lines** in
  `src/server/coa/CoAGameplayTest.cpp` (`ObserveExtensionPacket`, adding `SMSG_MOVE_SET_HOVER`,
  `SMSG_MOVE_UNSET_HOVER`, `SMSG_START_MIRROR_TIMER`, and `SMSG_FORCE_MOVE_ROOT`; owner ruling O-13, shared ADR 1461).
- Because `CoAGameplayTest.cpp` is in `shared_class_files`, the `source` stage emits an **advisory**
  `conformance_reruns` (`advisory: true, enforced: false`) naming all finished classes [FINAL s3].
- All shared conformance tool additions are opt-in: every finished class (`13, 14, 15, 19, 20, 21, 23, 25, 27, 30, 31`)
  generated byte-identical (`34,853 / 34,853` files) before and after H3, H4, and H5 [H3; H4; H5].

#### Finished-class long rerun (`conformance.py rerun`, head `2fd549a3d0`, worldserver `b374f965...574b`)

Ran inside `coa-verify-env:24.04` (`--gameplay-jobs 4 --gameplay-db-workers 4`, simulated clock) against the prior
long-rerun record map covering 10 of 11 finished generations (`control-3-quiet` on `9c0c545f54a9`, 2026-12-01;
`reaper-all` had `no_record` because PR #14528 landed after that record and no Reaper archive is on the workstation)
[FINAL s4]:

- Total wall time: **3,679.533 s** (61.3 min: generate 73.5 s, build 2.6 s — `GitRevision.cpp.o` only — gameplay
  3,466.2 s, compare 43.0 s, diff 1.5 s).
- Gameplay cases: **30,864 passed, 0 failed, 0 not_run** (1.87 min per 1,000 cases).
- Verbatim console verdict: **`RERUN: REVIEW`** (`templar-stack: clean`, `reaper-all: no_record` with 1,757 scenarios
  and 0 failed, 9 generations `review` with 0 missing).

| Generation | Scenarios | State | Unintended diffs | Missing |
|---|---:|---|---:|---:|
| `witch_doctor-all` | 2,323 | `review` | 9 | 0 |
| `felsworn-all` | 4,862 | `review` | 38 | 0 |
| `witch_hunter-all` | 4,904 | `review` | 40 | 0 |
| `templar-all` | 2,333 | `review` | 17 | 0 |
| `templar-stack` | 40 | `clean` | 0 | 0 |
| `ranger-all` | 2,240 | `review` | 19 | 0 |
| `necromancer-all` | 3,734 | `review` | 25 | 0 |
| `cultist-all` | 1,923 | `review` | 63 | 0 |
| `sun_cleric-all` | 3,988 | `review` | 50 | 0 |
| `reaper-all` | 1,757 | `no_record` | 0 | 0 |
| `primalist-all` | 2,760 | `review` | 41 | 0 |

Breakdown of the **302** listed diffs across the 10 diffed generations [FINAL s4]:

- **247** same-status numeric moves (233 `ok -> ok`, 6 `alert -> alert`, 5 `insufficient_trials -> insufficient_trials`,
  3 `measured -> measured`, 2 `ambiguous_tooltip -> ambiguous_tooltip`, 1 `tolerated -> tolerated` — normal long-vs-long
  stochastic variance).
- **32** improvements (17 `alert -> ok`, 9 `tolerated -> ok`, 4 `unmeasured -> ok`, 1 `insufficient_trials -> ok`, 1
  `alert -> measured`).
- **2** `removed` labels in `cultist-all` (`572103 presence_eternal_grasp_expiry`, `803037 proc_rate`): removed on
  `origin/main` in `63869e1163` (#14557, `1,929 -> 1,923` scenarios).
- **21** status degradations (14 `ok/tolerated -> alert/unmeasured/insufficient_trials`, 1 linked `closed -> unmodelled`,
  6 `ok -> tolerated`). All **33** unique scenarios for these 21 flags ran **5x** (`33 passed, 0 failed` in all 5 runs):
  - **16** did not reproduce (`0/5` or `1/5` stochastic/band-edge variance, plus `ranger-all 573246 hit_mean` 5/5
    `tolerated` matching the record, and linked `templar-all 504808 e0` following `504808 proc_rate` 5/5 `ok`).
  - **5 labels reproduced 5/5 `alert` — none caused by Venomancer**:
    1. `necromancer-all` `707006 e1 spell_effect_value 804112` (`26, -14, 10, 26, 14` vs `17.25 [16.25, 18.25]`):
       pre-existing single-sample random die-roll variance on `804112` (companion `707881` on `804112` flipped
       `alert -> ok`).
    2. `sun_cleric-all` `520639 behaviour_metric_delta helper_500207` (`0.0` x5): pre-existing on `origin/main`
       (`468fd051a0`, PR #14489 switched Dawn helpers to `92135/92136/707072`).
    3. `sun_cleric-all` `520639 behaviour_metric_delta helper_500209` (`0.0` x5): same `origin/main` commit `#14489`.
    4. `sun_cleric-all` `520639 behaviour_metric_delta helper_680627` (`0.0` x5): same `origin/main` commit `#14489`.
    5. `primalist-all` `802557 behaviour_metric_delta aoe_uncapped` (`5.0` x5 vs `10.0`): pre-existing on `origin/main`
       (`367847432a`, PR #14491 capped Totemic Smash area damage at 5 enemies).

**Result: 0 regressions** introduced by `feat/coa-venomancer-conformance`.

## 4. Owner questions

### 4.1 Owner rulings O-1 to O-26

No owner question remains open. All 15 cards (`Q-v-1` to `Q-v-15`) and all process/scope rulings (`O-1` to `O-26`) are
recorded in `mentor-decisions.md` [DEC]:

| Ruling | Card / Date | Subject | Outcome / Consequence |
|---|---|---|---|
| O-1 | 2026-11-30 | Executor model choice | Claude Opus/Sonnet executors (later updated by O-19, O-24) |
| O-2 | 2026-11-30 | Direction and technical reviews | Orchestrator directs; Opus high agent for reviews and hard technical questions |
| O-3 | 2026-11-30 | Standing SQL authorization | Coefficients and proc/binding/link rows in new pending files for fixes meeting guide section 7; client texts need explicit owner go |
| O-4 | 2026-11-30 | Reference weapons | Fortitude 2H mace 2533; Venom staff 2535 + wand 5239; Stalking daggers 2534 (default) + staff 2535; Vizier staff 2535 (ADR 0002) |
| O-5 | 2026-12-01 | Pass pause | Pause after batch2 returns until owner resumes |
| O-6 | 2026-12-01 | PR #14551 merge | Approved merging `perf/simulated-tick-cuts-and-lane-cleanup` (#14551, containing #14550) into class branch |
| O-7 | Q-v-1 (2026-12-01) | Widow's Kiss 807600/504705; Pinch 704235 | Keep server values (`442`, `234`); align client texts later; slots `543.0`, `181.0` status 2 (ADR 0027) |
| O-8 | Q-v-2 (2026-12-01) | Emerald Veil r1 801152 | Accept engine value `54` (`SpellInfo.cpp:496`); status 2 (ADR 0027) |
| O-9 | Q-v-3 (2026-12-01) | Skulk 800843 second free Fang | Venom Fang / Widow's Kiss ends Skulk; class fix (ADR 0025) |
| O-10 | Q-v-4 (2026-12-01) | Venoxis Rage 707224 / 805431 buff text | Align buff text to 30% now (ADR 0026, `rev_20261201_40`) |
| O-11 | Q-v-5 (2026-12-01) | Decay 800910, Suffocating Coils 707233 | Keep CoA level curve; align client texts later; slots `282.0`, `282.1`, `359.0` status 2 (ADR 0027) |
| O-12 | Q-v-6 (2026-12-01) | `Chance()` applying `SPELLMOD_CHANCE_OF_SUCCESS` | Approved; class fix, inert in play (ADR 0028) |
| O-13 | Q-v-7 (2026-12-01) | Harness packets (hover, mirror timer, force root) + flight check | Approved 2 allowlist lines in `CoAGameplayTest.cpp` (shared ADR 1461); flying is not possible in our game version — verify no Venomancer form lets a player fly |
| O-14 | Q-v-8 (2026-12-01) | Green Salve r9 502981; Widowmaker r8-9 573341/573342 | Keep server values AND align client texts now (ADR 0026); unprinted per-level points recorded (D-24, D-28) |
| O-15 | Q-v-9 (2026-12-01) | Sporelord 804989, 504855, 805238 Mushroom coefficient | Keep `.25` AND change Mushroom 504543 text now (ADR 0026); slots `96.0`, `497.0` data `ok` |
| O-16 | Q-v-10 (2026-12-01) | Serpent Lord 805104 cast time | Leave Spider Form abilities instant; slot `481.0` status 2 (ADR 0027) |
| O-17 | Q-v-11 (2026-12-01) | Hallucinogenic Venom 560188 | Stock five-second rule for all 7 spells (ADR 0027) |
| O-18 | 2026-12-01 | Wasp Form 805141 flight | Outland/Northrend-only spell is unreachable in our game (Azeroth and Kalimdor only); no server change (D-27) |
| O-19 | 2026-12-01 | Night mode and quota fallback | Owner questions to artifact page only; on Claude weekly quota >= 97 continue with Gemini 4 via Antigravity (`delegate_task`), Neon high at most |
| O-20 | Q-v-12 (2026-12-01) | Corrosive Toxin 807243 `$807242m1` | `typo_807342`: server keeps 807342 (base x level curve + 0.725 SP); align client text only after a separate go |
| O-21 | Q-v-13 (2026-12-02) | `Roll()` helper for 504375 and 560988 | `approve_roll`: extract `Roll()` from `Chance()`, used by 504375 and 560988 only (ADR 0031, FX10) |
| O-22 | Q-v-14 (2026-12-02) | Lethargy 804979 triggering Sporelord 804990 | `drop_trigger`: clear `Effect[1]` and `TriggerSpell` in 804979 contract (ADR 0032, FX10) |
| O-23 | Q-v-15 (2026-12-02) | Brood Mark spenders `"Requires Spider Form"` | `require_spider_form`: Facemelter, Widowmaker, Rotfang (all ranks) refuse outside Spider Form with `SPELL_FAILED_ONLY_SHAPESHIFT` (ADR 0033, FX10) |
| O-24 | 2026-12-02 | Post-pair subagent routing | Subagents run on Gemini 4 Neon (medium or high); controller handles commits |
| O-25 | 2026-12-02 | Remaining client texts + lab render check | Approved streaming `504705`, `706000`, `800910`, `707234`, `807243`; keep only those verified to render in the game client; Widowmaker text left as is; render check ADR 0026's 5 streamed rows too (ADR 0034, TX2) |
| O-26 | 2026-12-02 | Publication go | Push the branch and open the PR when finalization is ready |

### 4.2 Client texts

Ten `coa_client_spell_description` rows are streamed across two pending SQL files (`ToolTip` unchanged as `NULL` on all
5 rows of `rev_20261202_40`):

1. `data/sql/updates/pending_db_world/rev_20261201_40_venomancer_client_texts.sql` (ADR 0026; 5 rows):

| Spell | Change | Basis |
|---|---|---|
| 805431 Venoxis Rage (buff) | `50%` (`$s2%`) -> `30%` | O-10 (Q-v-4) |
| 502981 Green Salve (rank 9) | seek heal `$803529m1+$803529ppl1` -> rank Effect[1] value (188) | O-14 (Q-v-8) |
| 504543 Mushroom | `$SP*.35` -> `$SP*.25` (also pulled via `@s:504543:0@` by 804989, 504855, 681056, 805238) | O-15 (Q-v-9) |
| 573341 Widowmaker (rank 8) | literal `35` -> rank base `379` | O-14 (Q-v-8) |
| 573342 Widowmaker (rank 9) | literal `35` -> rank base `605` | O-14 (Q-v-8) |

2. `data/sql/updates/pending_db_world/rev_20261202_40_venomancer_client_texts_2.sql` (ADR 0034; 5 rows, O-25):

| Spell | Pulls | Old token | New token |
|---|---|---|---|
| 504705 Widow's Kiss | `807600` (`@s:504705:0@`) | `${$m1+0+$sps*.5+$AP*0.3}` | `${$m1+$ppl1+$sps*.5+$AP*0.3}` |
| 706000 Weakening Venom | `704235` (`@s:706000:0@`) | `${-($m1+0)}` | `${-($706000ppl1+$706000m1)}` |
| 707234 Suffocating Coil | `707233` (`@s:707234:0@`) | `${$504543m1+$504543ppl1+$spn*.125}` | `${$504543m1*$<scalingbp>+$spn*.125}` |
| 800910 Decay | `706020` (`@s:800910:0@`) | `${$504543m1+$504543ppl1+$spn*.25}` | `${$504543m1*(0.0267291844060354+0.0048541098014737*$pl+0.0001859597762293*$pl*$pl)+$spn*.25}` |
| 807243 Corrosive Toxin | none | `${$807242m1*$<scalingbp>+$sps*0.725}` | `${$807342m1*$<scalingbp>+$sps*0.725}` |

On Decay `800910`, an initial try with `${$504543m1*$<scalingbp>+$spn*.25}` rendered `0 Nature damage` on both `800910`
and `706020` because `800910` has `SpellDescriptionVariableID = 0` and the client resolves `$<scalingbp>` against the
outer spell; try 2 inlined `SpellDescriptionVariables.dbc` ID 182 with `$pl` (the precedent in
`rev_20261115_16_witch_hunter_lesser_shadow_hound_scaled_text.sql`) and rendered the expected values [TX2; ADR 0034].

#### Lab client render verification (TX2, 2026-12-02)

Verified on slot 3 (`226399b40b` + draft `rev_20261202_40`, level 60 Human Venomancer, naked `AP 238 / SP 0` and item
`19879` `AP 238 / SP 840 / BH 840`, without `805238`). Lab client matched `/mnt/steam/Games/CoA` (`Ascension.exe`,
`Extensions.dll`, `Data/patch-{B,I,M,S,T,ZG}.MPQ`, `0` drift in `coa-client-lab links-check`); preflight passed
`server`, `db`, and `client_dbc` (13 unrelated client DBC tables newer than `/srv/coa/server-data/dbc`, 0 Venomancer
spells among the 75 `Spell.dbc` text diffs) [TX2; ADR 0034]:

- `504705` and `807600`: `442` (SP 0, expected `442.4`), `862` (SP 840, expected `862.4`).
- `706000`, `704235`, and `805778`: `234` (expected `234.2`).
- `707234` and `707233`: `299` (SP 0, expected `299.19`; `448` with `805238`), `404` (SP 840, expected `404.19`).
- `800910` and `706020` (try 2 inline `$pl`): `299` (SP 0, expected `299.19`), `509` (SP 840, expected `509.19`).
- `807243`: `489` (SP 0, expected `488.78`), `1098` (SP 840, expected `1097.78`).
- `805431` (ADR 0026): Description rendered `30%` attack speed; buff-frame `ToolTip` was **not separately read**
  because the 6 s aura expired during the reload-path `eval`.
- `502981` (ADR 0026): `188` (BH 0), `393` (BH 840, expected `393.44`).
- `504543` and pulls `504855`, `804989`, `681056`, `805238` (ADR 0026): `299` (SP 0), `509` (SP 840, proving `.25` vs
  `.35` = `593`).
- `573341` (ADR 0026): `474 / 606 / 777 / 985 / 1327` (SP 0), `946 / 1211 / 1552 / 1968 / 2650` (SP 840).
- `573342` (ADR 0026): `756 / 968 / 1240 / 1573 / 2118` (SP 0), `1229 / 1573 / 2015 / 2556 / 3441` (SP 840).

Texts left untouched under O-25: Widowmaker `573341` / `573342` unprinted per-level points (`6.98 x 2` at rank 9) and
`1-43` die remain as is (owner ruling O-25 explicitly left Widowmaker text unchanged) [DEC O-25].

## 5. Tool gaps and shared tool changes

### 5.1 Shared conformance ADRs added during the Venomancer pass

29 shared conformance ADRs (`docs/adr/1441` to `1469`) were added on this branch (`1441` kept its number; the 28
provisional numbers `1396..1431` colliding with `origin/main` were renumbered to `1442..1469` in wave DOC against
`origin/main` `538faa963f`, whose highest shared ADR is `1440`) [RENUM]. All extensions are opt-in and keep all
finished-class generations byte-identical. Main's ADRs `1437` to `1440` arrived via merges and are not Venomancer's.

| ADR (final) | Provisional | Title | Wave / commit |
|---:|---:|---|---|
| 1441 | 1441 | A metric_delta striker can strike without a miss roll | G `807d2687cf` |
| 1442 | 1396 | A class can opt into client token reads | C-token-1 `a6dd384a99` |
| 1443 | 1397 | An aura tick period is judged from stamped events | C-amplitude `396f9e14fc` |
| 1444 | 1400 | A metric delta can start at a cited teleport site | C-state `2ef25f0e59` |
| 1445 | 1401 | A stun state read is promised by "unable to move" | C-state `2ef25f0e59` |
| 1446 | 1402 | "Forcing players to move" promises the forced-forward read | C-state `2ef25f0e59` |
| 1447 | 1404 | A spawn placement kind counts, places and aims owned summons | C-spawn `92654eb8bb` |
| 1448 | 1408 | A class can opt into the per-level MaxLevel cap | FX3 `033429010c` |
| 1449 | 1409 | A pushback reduction entry can co-learn spells | FX4 `e39e7b5b95` |
| 1450 | 1410 | A class can set its forms before the power fixture | FX5 `c85accb615` |
| 1451 | 1411 | A charge recharge can start at the cast end | C-cost `bef90ffc7d` |
| 1452 | 1412 | A cooldown cut series can judge a flat cut | C-cost `bef90ffc7d` |
| 1453 | 1413 | A cost gate can force the crit of its after casts | C-cost `bef90ffc7d` |
| 1454 | 1415 | A "chance to be hit" claim promises the taken spell hit read | C-proc `e7758140a5` |
| 1455 | 1416 | An attack proc can hold a cast condition and swing without crits | C-proc `e7758140a5` |
| 1456 | 1417 | A proc chance modifier can be cast for real | C-proc `e7758140a5` |
| 1457 | 1418 | A spawn fuse can read an owner fuse, a talent-less trigger or an anchor | C-proc `e7758140a5` |
| 1458 | 1419 | A spawn front kind places an unowned summon before its caster | C-proc `e7758140a5` |
| 1459 | 1420 | A dummy cast at the caster can be forced to hit | FX6 `f50a32ac91` |
| 1460 | 1421 | A class can count the all-spells cost sentence by its sampled arms | FX7 `4fdf4a08f4` |
| 1461 | 1422 | The harness counts hover, mirror timer and force root orders | FX8 `19984545c7` (O-13) |
| 1462 | 1423 | A monotone series can lengthen the setup wait | T1 `2e25cb27a0` |
| 1463 | 1424 | Parasite state claims read a damage probe, a refused recast and the critically-strike words | T1 `2e25cb27a0` |
| 1464 | 1425 | A ratio to metric can divide by a sum of two reads | T1 `2e25cb27a0` |
| 1465 | 1426 | A pushback reduction can cast its reducer before every repeat | T1 `2e25cb27a0` |
| 1466 | 1427 | A spawn fuse can read a creature that a kill spawns | T1 `2e25cb27a0` |
| 1467 | 1428 | An enemy shooter can follow a trigger on the caster and a moved caster | T2 `b767a4497a` |
| 1468 | 1429 | A spawn placement can judge its radius around the caster | T2 `b767a4497a` |
| 1469 | 1431 | An outgoing avoidance elimination can judge selected outcomes in a form | T2 `b767a4497a` |

### 5.2 Post-pair additive Python extensions (waves H1 to H5)

Zero C++, zero SQL, all 11 finished classes byte-identical (`34,853 / 34,853` files) [H1; H3; H4; H5]:

- `proc_held.py` (H1): emits `suppression_steps()` before `attack` and stops auto-attack around every `<= 6000 ms`
  `34640` refresh so zero swings occur during a 1-tick refresh gap.
- `kinds/flat_chance_rate.py` (H3, hardened in H5): adds `spell_energize_count`, per-cycle `aura` presence, and real
  `spell_charges` (`setup.restore_charges` + `start < charge_pool` and `end >= start` per-segment guards); optional
  `critical` on `spell_damage_count`; `setup.auras`, `setup.stop_aura`, `setup.verify_aura`; preserves `player_ratings`
  across `streams > 1`; enforces exact `READ_KEYS` / `SETUP_KEYS`.
- `procs.py` (H3): allows `ATTACK` alongside `CAST` in `checked_summon_entry`, and allows `attempt_auras` on
  `TAKEN_HIT` regardless of `event_metric`.
- `metric_delta_options/submerge_arms.py` (H4, hardened in H5): paired surface-to-submerged water-breathing proof via
  `SMSG_START_MIRROR_TIMER` (`473`).
- `behaviours.py` (H4, hardened in H5): `cast_condition` `condition: "not_in_arena"` (private War Games Nagrand Arena,
  `target` restricted to `caster` / `ally`, `dead_target`, `recast_ms`).

### 5.3 Gaps still open

Closed in waves H1 to H5: `504339` charge-restore rate, `504375` unforced extension rate, `704264` melee Scarab proc
rate and summon spell-damage boost, `706035` crit-proc rate, `706940` / `804980` periodic mana-restore rate, `707233`
periodic web-launch rate, `803210` exoskeleton shatter rate, `803212` underwater breathing, and `807675` arena refusal.

Still open:

- **Raw rolls** outside `Chance()` / `Roll()` left untouched per O-21: `AscensionVenomancerEvents.cpp:32` (Envenomed
  Weapons), `:119` (`806603` critical route), and `AscensionVenomancerAbilities.cpp:211` (`503799`).
- **Two-hour aura durations** (6 `data` slots: `134.0` `630868`, `502.0` `805731`, `506.0` `805775`, `510.0` `805776`,
  `513.0` `805777`, `516.0` `805778`): 7,200,000 ms exceeds `hits.MAX_ACCELERATED_SCENARIO_MS` (3,600,000 ms), so
  remaining duration is read after a real cast rather than waited to expiry (`no_behaviour_route`).
- **Random remaining-cooldown cut** (`244.0` `706030`): needs a conformance kind reading `SMSG_MODIFY_COOLDOWN` deltas
  for a random 20% remaining-cooldown cut.
- **Summon melee weapon-damage branch** of `704264` Spider Lord (`AscensionVenomancerSummons.cpp:193-196`):
  `owned_creature_weapon_damage_min` is unmapped in `coverage.py` and melee swings carry a 1.5x random range plus
  crits/glancing; `704264 swarm_damage` covers the summon spell-damage branch (`AscensionVenomancerContracts.cpp:435-437`)
  only [H5 Minor #12].
- **Client-controlled falling steering** (`104.0` `520307` Venomwing Form): not observable on the server (section 7).

## 6. Cost by batch

Not measured. No `conformance.py cost` file, transcript token total, or agent-duration ledger exists in
`.agents/plans/venomancer-conformance`.

Recorded scenario counts and measured run wall times:

- **Exploratory runs** (2 simulated servers): `baseline` 589 scenarios -> `batch1` 1,930 -> `batch2` 3,556 (**47 min**
  before PR #14551) -> `batch3` 3,556 (**751 s**, x3.8 speedup after merging PR #14551 `87d09df114` as `ffd4d0876e`,
  6 conformance-only conflicts resolved keeping both sides, no verdict changed) -> `batch4` 3,691 (**733 s**) [DRAFT
  s2.2, s7].
- **Class-end pair (`fdb123472c`, 3,760 scenarios, 2 simulated servers, 15 lanes)**: `run1` **796.5 s**, `run2`
  **692.4 s**; `flips-1..5` (17 scenarios each) **31.3 to 31.4 s** each; quiet `source` stage **131.2 s** [PAIR s1].
- **Post-pair waves**:
  - H1 prove (74 scenarios/run): **125.5 s** / **101.7 s**; source **137.1 s** [H1].
  - H2 prove (26 scenarios/run): duration not recorded; source **130.3 s** [H2].
  - H3 prove (271 scenarios/run): **845.0 s** / **488.3 s**; source **132.1 s** [H3].
  - H4 prove (6 scenarios/run): duration not recorded; source **138.2 s** [H4].
  - H5 prove (170 scenarios/run): **898.3 s** / **1,103.2 s**; source **140.5 s** [H5 `prove/summary.json`; H5].
- **Final delta, finished-class rerun, TX2 & FIN**: 337-scenario delta (`2fd549a3d0`) **322.9 s**; source **131.8 s**;
  finished-class long rerun (30,864 cases across 11 generations) **3,679.5 s** (61.3 min; 1.87 min per 1,000 cases);
  TX2 source stage `73/0` (`20261202-130257`); FIN 147-scenario delta (`12a4e00a4d`) **271.6 s**; FIN source stage
  `84/0` **164.3 s** [FINAL s1, s3, s4; TX2; FIN].
- **Operational constraints recorded**: MySQL tmpfs (48G) hit the 8G free stop line with 4 concurrent gameplay authors
  and held worktrees, so D-20 capped concurrent gameplay authors at 3 (tmpfs stayed at 28G to 40G free across `pair`,
  `H1` to `H5`, `final`, `TX2`, and `FIN`); no real-pace rerun was needed [DEC D-20; PAIR; FINAL; FIN].

## 7. What could not be verified

- **Client-controlled falling directional steering (`520307` Venomwing Form, slot `104.0`)**: server-side packet orders
  (`SMSG_MOVE_SET_HOVER` 244 and `SMSG_MOVE_FEATHER_FALL` 242) are proven on row `[111]`, but directional steering
  while falling is client movement physics (`MSG_MOVE_*` sent by the client) and cannot be observed by a server
  scenario (status 4 candidate) [H2 s4].
- **Rendered client text gaps**: all 10 streamed `coa_client_spell_description` rows (ADR 0026 and ADR 0034) and their
  `@s:` pulls rendered the expected numbers in the lab client (`P/fixes/TX2/notes.md`), with two explicit bounds:
  - `805431` Venoxis Rage buff-frame `ToolTip` was **not separately read** because the 6 s aura expired during the
    reload-path `eval` (its `Description` rendered `30%` attack speed) [TX2].
  - Widowmaker `573341` / `573342` unprinted per-level points and `1-43` die were left untouched under owner ruling
    O-25 [DEC O-25].
- **Count of record composed across mixed builds and stamps**: no second full 4,140-scenario class-end pair was run
  after waves H1 to FIN (following the one-full-pair-per-class rule). Specifically:
  - The full 3,760-scenario class-end pair (`pair/run1`, `pair/run2`) and `flips-1..5` ran on commit `fdb123472c`,
    worldserver sha256 `d389b14651118c7765670167dfa314b0ee68b96161338b22dc99604a601ade8a`.
  - Waves H1 to H4 (focused 2-run prove pairs) and the 337-scenario delta run (`final/delta-verify`) ran on that same
    binary `d389b146...ade8a` (0 C++ and 0 SQL gameplay changes between `fdb123472c` and `12a4e00a4d`).
  - The finished-class long rerun invoked `verify_all.py --stages build,gameplay` on `2fd549a3d0`, recompiling only
    `GitRevision.cpp.o` (2.6 s, zero source changes) to worldserver sha256
    `b374f9657b9f0163f2f627664d73dd9f8c4815f2b9700233565d5b9543af574b`; wave H5 (`20261202-113831`, `-115345`), wave TX2
    (`20261202-125729`/`-125829` and `20261202-130012`/`-130043`), and wave FIN's 147-scenario delta run then ran on
    `b374f965...574b`.
- **`reaper-all` finished-class diff**: `reaper-all` ran and compared in full (1,757 scenarios, 0 failed, 0 missing;
  `ok=1736, alert=25, closed=43, measured=86, tolerated=3, unmeasured=5, insufficient_trials=1, not_measured=30,
  ambiguous_tooltip=38, unmodelled=194, unreadable=46`), but ended `no_record` because no Reaper count-of-record
  archive exists on the workstation [FINAL s4].
- **Spider Lord `704264` summon melee damage branch**: `704264 swarm_damage` verifies the summon spell-damage branch
  (`AscensionVenomancerContracts.cpp:435-437`), not the separate melee `SetBaseWeaponDamage` branch
  (`AscensionVenomancerSummons.cpp:193-196`) [H5 Minor #12].
- **Unit stage**: `DailyQuestRepeatTest.cpp:95` fails and segfaults identically on PR #14551 head `87d09df114` (not a
  Venomancer defect, still blocks a green `unit` stage) [DRAFT s3.1; PAIR s1].
- **Live evidence**: Ascension live servers closed 2026-09-04/05; live combat logs are thin or absent for several
  owner-ruled points (e.g. Miasma `570208`, Serpent Lord `805104` cast starts) [DRAFT s8; ADR 0027; ADR 0030].

## 8. Observations recorded and not acted on

Per "fix only what the report describes", these were recorded during the pass and left unchanged:

- **Sun Cleric `MaxLevel` cap (D-13)**: applying the `$ppl` `MaxLevel` cap globally changes three Solar Invocation:
  Ascension value scenarios (`500152` `187.2 -> 37.44`, `502440` `128.92 -> 46.88`, `502441` `120.96 -> 60.48`; no
  ledger row, matching the server cap). Kept opt-in (`per_level_max_level`, shared ADR 1448) so finished-class digests
  stay byte-identical; noted for the owner [DEC D-13; DRAFT s3.3].
- **Eight other self-heal IDs (D-11)**: RC2 found eight additional IDs sharing the `spell_proc 0xFFFFF` pattern; left
  untouched because only `560200`, `560281`, and `706018` were reported [DEC D-11].
- **Brood Mark enabler mismatch**: `92143` vs contract `807600` (`AscensionCustomResourceData.h:327` vs
  `ClassContracts26To32Data.h:81`) [DRAFT s5].
- **Other Venomancer data observations**: `707594` heal copy never fires with the Vizier fixture; other `.35` Mushroom
  texts no Venomancer path casts (`504546`, `293550-293555`); Emerald Veil `SpellLevel > BaseLevel` reach (209 spells,
  46 at `id >= 500000`) [DRAFT s5].
- **Crit audit observations (H2)**: `807600 damage_over_fang` can crit, but uses a one-sided lower bound
  `after_at_least: 308` with no upper bound so a 1.5x crit cannot alert; `504344 fungarian_damage` excludes crits via
  `fields.critical: false` with a `0.05^3 = 0.0125%` residual over 3 strikes [H2 s1].
- **Conformance tool observations (H1)**: `procs.py:1427-1429` omits `control_steps` duration from `timed()`, and
  `stack_chance_rate.py:271` overwrites `forced_player` when `streams > 1` [H1 s2].
- **Pre-existing unit test failure**: `DailyQuestRepeatTest.cpp:95` (`SatisfyQuestDay`) failure and SEGFAULT, identical
  on PR #14551 head `87d09df114` [DRAFT s3.1; PAIR s1].

## 9. Verdict archive and finishing steps

### 9.1 Re-auditable verdict set

The re-auditable verdict set (guide 9.9) is archived off-repository at
`~/Projects/coa-batch-archive/venomancer-conformance/venomancer-verdict-set.tar.zst` (`8,676,489` bytes, SHA-256
`122c96c9cdb0880a8effce84292a8b4a1441bc59ce95995a68d25e70bfde61c2`, verified with its `.sha256` sidecar). It packs
`BUILD.txt`, the final class files at `12a4e00a4d`, `mentor-decisions.md`, `pair/` (both compare outputs,
`flips-{1..5}-compare`, `fx10-compare`, audits, manifests, verify_all `report.json` stamps, tally, report), `final/`
(`delta-compare`, merged audits, manifests, `rerun.json`, `flags-run-{1..5}-compare`, `flags-5x-summary.json`,
`source/report.json`, tally, report), `fin/` (`delta-compare`, `delta-verify/report.json`, manifests, audits,
`tally-fin.json`), and `verdicts/` (all wave compare/audit/prove summaries and TX2 lab-client render answers, without
raw scenario trees or DBs).

Records map candidate for `venomancer/all` (guide 9.9, step 13, ADR 1438): `venomancer-record/pair/run2-compare/`
(3,760 scenarios, 0 failed, build `d389b146`), or a full-generation single-build compare output of all 4,140 scenarios
on the merged head (owner's call; no external repository's map was edited).

Class 29 is registered in `FINISHED_CLASSES` and `GENERATIONS` of `apps/coa-gameplay-test/conformance/snapshots.py`
with its digest file committed in `apps/coa-gameplay-test/conformance/snapshots/venomancer.json` (`4,141` files:
`4,140` scenarios plus `manifest.json`; ADR 0590).

### 9.2 Completed finalization checks

- Shared conformance ADRs renumbered (`1441` to `1469`, zero collisions with `origin/main` `538faa963f`) and all
  citations updated (wave DOC).
- Class report (`report.md`) and ADR index (`README.md`, `0001` to `0034`) updated to the final count of record
  (**815 / 14 / 0 / 3 of 832**; strict **814 / 14 / 0 / 4**), TX2 lab renders, and verdict archive (wave FIN).
- Class 29 added to `FINISHED_CLASSES` / `GENERATIONS` in `apps/coa-gameplay-test/conformance/snapshots.py` and
  `apps/coa-gameplay-test/conformance/snapshots/venomancer.json` written and verified (`4,141` files; all other
  finished classes unchanged).
- Re-auditable verdict archive packed off-repository to
  `~/Projects/coa-batch-archive/venomancer-conformance/venomancer-verdict-set.tar.zst` with `.sha256` verified.
- Codestyle linters passed on all 11 changed C++ files (`apps/codestyle/codestyle-cpp.py --files`) and all 6 pending
  SQL files (`apps/codestyle/codestyle-sql.py --files`).
- Source stage passed on the finalized tree (`coa-verify --ram --stages source --base origin/main`, wave FIN):
  **`VERIFY ALL: PASSED` (`84 passed, 0 failed`, `164.3 s`)**, including `test_class_files.py` (`8/8`, zero foreign
  files naming Venomancer) and all 11 finished-class `snapshots.py check` runs (`13, 14, 15, 19, 21, 23, 25, 27, 29,
  30, 31`). Two unfinished-class test fixtures (`tools/test_source.py` and `test_rerun.py`) were switched from
  Venomancer (29) to Tinker (28).
- PR carries the `sql-change-authorized` label request for the 6 pending SQL files (`rev_20261201_29` to `_32`, `_40`,
  and `rev_20261202_40`). Owner ruling O-26 approved pushing and opening the PR.

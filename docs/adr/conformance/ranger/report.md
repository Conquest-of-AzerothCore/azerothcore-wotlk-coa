# Ranger (class 21) conformance report

Written 2026-11-29 from the working record in `.agents/plans/ranger-conformance` (P, gitignored, not in the
repository), on the class branch `feat/ranger-conformance`. The class-end pair ran at `bd589ce4f7`; the focused reruns
added the class-file commits `21f9126e7e`, `863ebbee53` and `b749006909`; the first count of record and the snapshot
digests were committed in `80b5fcac2b` (the verdict set was committed there too and left the repository afterwards,
section 9.1). The owner then answered the 13 open cards and Q-r47-1 (2026-11-29). Their lanes were merged as
`baec175315` (texts), `6f8848eb69` (class file) and `77f431a2cd` (fixes), reconciled by `e10d8ef1a9`, and run five
times on one build B2; the Barbed Quills value link is `bec881f94a`. The count of record of this round (397 / 21 / 0 /
1 / 0) and the refreshed digests are committed in `af4e06eb5b`. Sections follow guide 9.9 (the Templar list), plus the
shared-engine rerun that mentor decision M-r38 requires. Publication (push, PR) needs the owner's go.

Source key (paths are relative to P unless they start with `docs/` or `src/`):

| Tag | File |
|---|---|
| DEC | `decisions.md` (cited by date and time of the entry) |
| REM7 | `status7/remaining.md`; REM6 = `status6/remaining.md` |
| PAIR | `c2/pair/README.md`; PAIRDEC = `c2/pair/decisions.json`; PAIRCFG = `c2/pair/cycle.json` |
| M-r43 | `endgame/mentor-decision-43.md`; M-r44 = `c2/flips/mentor-decision.md` (its section 5 is the record table) |
| TALLY | `c2/retally/out/final01-status.md` and `checkpoint.md` (the archived pair re-tallied with the final `decisions.json`) |
| RR21 | `ranger-tool` worktree `.agents/plans/ranger-conformance/c2/rerun21/report.md` (claim 21 rerun) |
| M-r38 | `endgame/rerun/mentor-decision.md`; RR = `endgame/rerun/report.md` |
| M-r39 | `status7/mentor-decision.md`; M-r40 = `c2/pair/mentor-decision.md`; M-r41 = `flow/s8/mentor-decision.md`; M-r42 = `flow/s9/mentor-decision.md` |
| MD-n | `flow/fix/mentor-decision-n.md` |
| M-r45 to M-r49 | `answers/mentor-decision-45.md` to `-49.md` (the owner-answer round; M-r49 section 3.3 is its record table) |
| B2 | `answers/b2/report.md` (merges, build B2, the five focused reruns); B2-262 = `answers/b2/runs262/` |
| TALLY2 | `c2/retally2/out/final01-status.md` and `checkpoint.md` (the archived pair re-tallied with this round's decisions) |
| REC2 | `answers/record-b2.md` (the M-r49 record table as run, with the two claim 262 stamps) |
| OP | `questions/owner-page.html` (data block; source updated 2026-11-29 22:58, not republished) |
| ADR n | `docs/adr/conformance/ranger/n-*.md` (Ranger) or `docs/adr/n-*.md` (shared, numbers 1327 and up) |

## 1. Scope

- The class: Ranger (class 21), 419 claims in the ledger
  `apps/coa-gameplay-test/conformance/classes/ranger_clauses.json` (419 rows of kind `claim`, counted from the file)
  [REM7 line 3; PAIR].
- Base spells and weapon sets: 29 `extra_spells` [ADR 0001]; two weapon sets, Daggers (default) and Polearm [ADR 0002].
- Out of scope by owner ruling Q-r1-4: Weapon Craft coatings, a coverage gap [DEC 2026-11-27; ADR 0001]. Claim 259 is
  ruled status 2 on it [PAIRDEC].
- DBC set used for every verdict: the owner's `4e4ed9ba` set at `/srv/coa/server-data/dbc`, installed 2026-11-27.
  Every verdict measured on the previous set `d3dd6072` is void and was re-baselined [DEC 2026-11-27].
- Branch base `c090eb19f7` (merge base with `origin/main`, checked) [PAIR]. Changes against it: 13 pending SQL files, 12
  C++ files under `src/` (11 under `src/server/coa/`, one engine file `SpellMgr.cpp`), 96 files under
  `apps/coa-gameplay-test/conformance`, 53 under `apps/coa-gameplay-test/scenarios`, 38 under `docs/adr/conformance`,
  plus shared ADRs 1327 and 1344 to 1391 (none of them exists at the base), `tools/check_source.py`, `tools/test_source.py` and
  four `docs/coa` files (`git diff --name-only c090eb19f7..bd589ce4f7`; the same counts at `b749006909`, whose three
  commits change only `classes/ranger.json` and `ranger_clauses.json`). The finalization commit `80b5fcac2b` adds
  `snapshots/ranger.json`, the `snapshots.py` and conformance `README.md` lines, `.gitattributes` and
  `docs/adr/conformance/ranger/verdict-set/`; the last two were removed again on the answer to Q-r43-1. The
  owner-answer round adds four pending SQL files (`rev_20261129_02` to `_05`), one more engine file (`Spell.h`, one
  setter line, section 3.3) and edits to `AscensionRangerAssault.cpp`, `AscensionRangerScaling.cpp` and
  `AscensionRangerSecondary.cpp`: at `af4e06eb5b` the branch changes 17 pending SQL files and 13 C++ files under
  `src/` (11 under `src/server/coa/`, plus `SpellMgr.cpp` and `Spell.h`) against `c090eb19f7`.

## 2. Coverage by final status

### 2.1 Final count (class-end pair and the named reruns)

First pair of the class, so there is no earlier count of record: the record handed to the cycle is the empty record
(accepted by mentor M-r40 section 1). Consequences: no flips against a record, nothing can be lost, previous count 0.
Status 1 is given only to the 388 claims listed as candidates in `decisions.json`, and only on behaviour evidence in
both runs with every label ok, tolerated or closed (`tally.py` `classify`) [M-r40 section 1; PAIRDEC]. `tally.py`
cannot ingest a run made after the pair, so claims settled by focused reruns enter by the mentor's named record tables
[M-r44 section 5; M-r49 section 3.3]. The count of record is the tally of the pair plus those tables.

Count of record after the owner-answer round [TALLY2; REC2; M-r49 sections 3.5-3.6]:

| Status | Meaning (guide section 2) | Claims | Pair tally [TALLY2] / named reruns |
|---|---|---|---|
| 1 | Behaviour proven | 397 | 384 / 13 (M-r44: 5, 97, 145, 216, 21; M-r49: 128, 164, 206, 207, 262, 292, 293, 349) |
| 2 | Conformant by a recorded rule or owner ruling | 21 | 21 / 0 (the 14 below plus 18, 38, 109, 152, 309, 350, 376) |
| 3 | Data conformant, no behaviour route | 0 | 0 / 0 (claim 137 refused status 3 and then proven, see 2.3) |
| 4 | Not observable on the server | 1 | 1 / 0 (claim 315) |
| 5 | Awaiting owner | 0 | 0 / 0 (all 15 settled by the owner answers of 2026-11-29) |
| Not final | | 0 | the tally leaves 13 not final; the two record tables settle all of them |
| Total | | 419 | 419 = 397 + 21 + 0 + 1 + 0 |

Claims 275 and 390 re-ruled on 2026-11-30 (ADR 0047), status unchanged.

The first count of record (`80b5fcac2b`, M-r44) read 389 / 14 / 0 / 1 / 15 [TALLY]. The 15 status 5 claims moved:
101 to status 1 as a candidate of the pair (Q-t19-1 settled its school), 128, 164, 206, 207, 262, 292 and 349 to status
1 by M-r49 record rows, and 18, 38, 109, 152, 309, 350, 376 to status 2 by the Q-r1-2 and Q-r22-1 rulings. Claim 293
stays status 1 but moves from the pair tally to a record row: the 800260 text renamed its label, which the archived pair
does not hold.

- Owner-answer round, build B2: worldserver sha256 `bd38d6ef143539545c9b4a3c0958a645583485e0719afc1ff7a7fd4be678847d`,
  built from `e10d8ef1a9` by `coa-verify --stages build` (PASSED, `20261129-195820`) [B2 section 4]. Five focused
  reruns of 543 generated files and the five Ranger regressions of this round, stamps `20261129-201550`, `-203010`,
  `-204426`, `-205849`, `-211252`: `VERIFY ALL: PASSED` and 548 passed in each, 543 with a result and 0 refused as
  another build in each compare, no flip [B2 section 5]. Every label of the touched claims read ok (or closed) in all
  five, except `800077 effect_value #4`.
- Claim 262 value: `800077 effect_value #4` (`${$801472o1+$RAP*0.045*4}`) is unreadable. `bec881f94a` adds the
  class-file entry `800077 bleed_total_plus_1000_rap` (QA Test +1000 RaP 300114, expected 308, band 300 to 316) and
  closes the label by a value link to `bleed_total`, that entry and `spell_duration 801472 #0` (ADR 1390 safeguards,
  M-r49 section 1.2). Regeneration against B2: one new file, one manifest-only rule string, nothing else. The 12
  generated 800077 files ran twice on B2, stamps `20261129-214419` and `-214609`: 12 with a result and 0 refused in
  each; `effect_value #4` closed in both, `bleed_total_plus_1000_rap` 308 and 304, `bleed_total` 168 and 164, every
  other 800077 label as in the five B2 compares [REC2; B2-262]. These gameplay stages end `VERIFY ALL: INCOMPLETE`
  (exploratory files only, 12 passed, 0 failed), as the M-r44 reruns did.
- The 93 status-1 claims of the re-tally whose labels B2 read (every read label ok, closed or tolerated in all five
  runs) hold on B2: no status changes [REC2].
- Re-tally of the archived pair with this round's `decisions.json` (re-audit form, no server): 384 / 21 / 0 / 1 / 0
  with 13 not final (5, 21, 97, 128, 145, 164, 206, 207, 216, 262, 292, 293, 349), as M-r49 section 3.5 expected
  [TALLY2]. Spell.dbc was still `4e4ed9ba` for the re-tally and every compare.

The first record's evidence, still part of the count:

- Pair of record: build `b1a13351cd1bffee157efc4eb83c500ba404e9fb8ec17890ddb318e8060b19f0` (worldserver sha256, built
  by `coa-verify --stages build` PASSED 20261129-131440), head `bd589ce4f7` at launch [PAIRCFG; DEC 14:15], runs
  `20261129-134126` and `20261129-142334`, 2097 scenarios per run, 2097 passed and 0 failed in each [DEC 15:57; archived
  `verify-all-*/report.json`].
- Flips between the two runs: 2, claims 5 (`92117 behaviour_metric_delta crit_once`, ok / alert) and 216
  (`705068 cap behaviour_fixed_count`, alert / ok) [TALLY]. Their fixes and the focused 5x rerun: class-file commit
  `21f9126e7e` (5 counts the 561005 proc casts instead of the live flower, which the caster's own pickup could empty;
  216 counts the primary target, `count_primary` 10 and 8), 57 scenarios run 5 times on build b1a13351, stamps
  `20261129-150934`, `-151110`, `-151232`, `-151353`, `-151515`, every changed label ok in all five, 0 refused as
  another build [M-r44 sections 1 and 2; DEC 16:21]. M-r44 section 2 found no fix weakens its claim (three are
  stricter).
- Candidates that failed in the pair, not counted by the tally: 5 and 216 (the flips above), 97
  (`532261 behaviour_hit_ratio one_dragonhawk_damage`, ok / insufficient_trials) and 145
  (`572372 behaviour_hit_ratio poisoned_double`, insufficient_trials in both). 97 now reads with `control_excluded` at
  864 trials per arm and 145 at 166 trials per part (996 per arm), both in `21f9126e7e`, and both read ok in the same
  five reruns [M-r44 sections 1 and 2].
- Claim 21 (Serrated Shot 575836): its tick-damage entries (`2b09da2a28`, merged as `863ebbee53`, ledger row
  `b749006909`) were proven on another build (`4ecd5715`) and so were rerun twice on b1a13351: stamps `20261129-152904`
  and `20261129-152948`, 10 scenarios each, 10 passed, 0 refused; `tick_amount_reference_rap` 477,
  `tick_amount_high_rap` 12477 and `tick_count` 3 ok in both, the six other 575836 behaviour labels ok,
  `aura_amount e0 #0` tolerated at 159 against 156.8 as in the pair. Generation drift against the pair: only the three
  new 575836 files and the 57 rerun files [M-r44 section 4; RR21].
- Alert rows in the two compare outputs: 73 `alert` verdicts in each (434 and 435 rows in `alerts.tsv`, which also lists
  the unmodelled, ambiguous, unreadable, tolerated, unmeasured and insufficient-trials rows). Eight alerts per run fall
  on ledger labels: the value labels of claims 18, 38, 309, 350 (two) and 376 (two), now status 2 by Q-r1-2 and kept
  as evidence, plus the flip label of claim 216 in run 1 and of claim 5 in run 2. Every other alert is on a label no
  claim cites.
- Verdict archive: `ranger-final01-verdict-set.tar.zst`, `ranger-final01-reruns.tar.zst` and
  `ranger-final01-reruns2.tar.zst` (this round), kept off the repository on the owner's USB drive and in
  `~/coa-resources/conformance-archives/ranger/` (section 9.1).
- Source stage on the integrated head, run alone with `TMPDIR` on disk: `VERIFY ALL: PASSED`, stamp `20261129-131226`,
  75 passed, 0 failed, `--base c090eb19f7` [DEC 14:14]. The cycle's own source step passed at `20261129-132853`; its
  relaunch skipped the gate, digest, generate and source steps already passed [DEC 14:31]. After the rerun fixes:
  `20261129-151731` PASSED (`--base bd589ce4f7`) and, after the claim 21 merge, `20261129-153039` PASSED (75 passed,
  `--base c090eb19f7`) [DEC 16:21, 16:33].

### 2.2 History (provisional single runs, not counts of record)

Each row is one run of the whole class on the then-current merged head. Behaviour = claims judged by behaviour; data =
judged by a data check only; unproven = neither [DEC status entries].

| Run | Scenarios | Behaviour | Data | Unproven | Source |
|---|---|---|---|---|---|
| status2 | 671 | 143 | 151 | 125 | DEC 2026-11-27 status2 |
| status3 | 811 | 200 | 109 | 110 | DEC 2026-11-27 status3 |
| status4 | 941 | 255 | 72 | 92 | DEC 2026-11-27 status4 |
| status5 | 1188 | 289 | 48 | 82 | DEC 2026-11-28 status5 |
| status6 (stamp `20261128-015926`, server commit `1c76c4cbe6`) | 1793 | 340 | 32 | 47 | DEC 2026-11-28 04:05; REM6 |

- Status6 is the last full run before the pair: 1793 scenarios passed, one run, ledger pinned at `1c76c4cbe6`
  [DEC 04:05]. The HEAD ledger then read 340 / 31 / 48.
- status7 was files only, no gameplay run. Its synthetic audit (HEAD ledger over the status6 compare plus every cited
  prove run, build label `synthetic`) read 381 behaviour / 16 data / 22 unproven. It is a projection, not a count; its 8
  disagreeing labels are pre-fix or superseded runs [REM7 Method; `status7/synthetic-audit.json`].
- Generated scenarios on the merged head: 2082 at status7 [REM7 Method]. The pair generated its own set of 2097.

### 2.3 Claims at status 2, 4 and 5: the rulings

Rulings are written in `c2/pair/decisions.json` and must be repeated in every later cycle (guide 9.8) [M-r39 section 6].
Status 3 to 5 need a recorded reason; status 2 needs an owner ruling or a recorded rule named on a card [M-r39
section 6].

Status 2 (21 claims):

| Claim | Ruling and its source | Note |
|---|---|---|
| 16 | Q-rg-5 `exact_20`, Studded Arrows exactly +20%; fix merged, ADR 0008 (reads 1.2004) | |
| 29 | Q-r7-1 `ranger_only`, Searing Quiver 15% for the Ranger only; ADR 0009 | |
| 31 | Q-r7-1, named by the card | weak: the clause (Fire damage effects apply) has a behaviour route if wanted [M-r39] |
| 171, 172, 304, 305 | Q-rg-1 `adapt_free`, the Adaptations need no form; ADR 0007 (no server change) | |
| 177 | Q-rg-11 `ticks_only`, Headshots Only stacks only from periodic damage; ADR 0010 | weak: the Toxic Dart tick source is covered by the ruling and the `spell_proc` masks, not measured [M-r40 2a] |
| 259 | Q-r1-4 `out_of_scope`, Weapon Craft coatings; ADR 0001 | |
| 275, 390 | Owner ruling 2026-11-30 following main's #13237 (reversal of Q-rg-10 `existing_groups` for the Horns), "does not stack with similar effects" for Horn of War and Horn of Alacrity; ADR 0047, which supersedes 0014 | main's scenarios `class-buff-category-aura-and-cooldown-crit`, `class-buff-support-haste-one-at-a-time`, `class-buff-support-crit-banner-and-horn` (build 20261130-055955 (worldserver sha256 f06492783645c9fafd1d065459f3197b07b1d1dd711e199a495f855855a41c9d), runs 20261130-060233 and 20261130-060338: the first two passed in both runs; `class-buff-support-crit-banner-and-horn` failed in both as a main-side defect, #13237 x #13264: since #13264 the ally gets Horn of War only through the raid area aura, which the engine keeps off a target already holding an exclusive-group aura, and the scenario predates #13264; ADR 0047) |
| 316 | Mentor M-r19-3 under G-16: Skydiver stacks, damage, consumption and reset proven (ADRs 0024 to 0026); the instant part is conformant by mentor ruling; owner Q-rg-20 `keep_gate` confirms the 705034 gate (ADR 0044) | partial claim; 11 of its 15 labels read in B2, all ok [M-r49] |
| 331 | Q-rg-8 `no_object`, claim 331 without an object (Bully 705060) | ledger row 331 carries the reason |
| 410 | Q-rg-15 settled as option (a) by mentor M-r11 (ranged haste divides period and duration), shown to the owner as settled and open to override; ADR 0006 | |
| 18 | Q-r1-2 `always`: the server keeps the per-level term (ADR 0044) | `500071 effect_value e0 #0` stays an alert (58); the RAP term is behaviour, `behaviour_hit_ratio rap` ok in the five B2 runs [M-r47, M-r49] |
| 38, 309 | Q-r1-2 `always` (ADR 0044) | value alerts kept as evidence (573246 e0 #1 173 against 162; 800359 e0 #0 148 against 40) [M-r45 1.5] |
| 152 | Q-r1-2 `always`, named on the card since owner page v19 (ADR 0044) | `803505e0 #1` -74 against 74.9998 (int32 truncation, "reduce by" sign); `gut_rate` ok in both pair runs [M-r45 1.5] |
| 350 | Q-r1-2 `always` (ADR 0044) | dagger x1.75 read by behaviour (`assault_daggers`, ok x5 on B2); e2 #1 dropped (readback before the launch script); `e0 #2` alert kept [M-r47, M-r49] |
| 376 | Q-r1-2 `always` (ADR 0044) | dagger x2 read by behaviour (`rap_daggers` 45.30 to 46.05, ok x5 on B2); e1 #1 dropped; `e0 #2` alert kept [M-r47, M-r49] |
| 109 | Q-r22-1 `keep_equal`: equal damage on every enemy struck, as live (ADR 0044) | the target count is behaviour, `560344 targets_three` ok x5 on B2 [M-r47 section 3, M-r49] |

Status 4 (1 claim):

- Claim 315, Backstep 800685 "Leap backwards up to $a1 yds". The leap packet is proven on the server
  (SMSG_MOVE_KNOCK_BACK count 0 to 1, direction cos -1 sin 0, speeds 18 and -10, rooted control 0; counted pair
  `c315/prove-01` ok/ok) [DEC 04:41]. The displacement is client-simulated: `KnockbackFrom` only sends the packet
  (`Unit.cpp:17112-17130`) and the position moves on the client's `CMSG_MOVE_KNOCK_BACK_ACK`
  (`MovementHandler.cpp:819-845`), which the harness and Ghost never send. Proof of impossibility met (M-r30, confirmed
  M-r39 section 5). Same shape as the Templar status 4 example (guide section 2). Derived, not measured: the packet
  speeds predict about 18.7 yd of flat travel against 10 yd in the tooltip; if a lab-client check confirms it, it
  becomes an owner question [M-r39 section 5; MD-22].

Status 3: none. Claim 137 Befriend Beast was refused status 3 after two failed designs and then proven with two Timber
Wolves [DEC 2026-11-28 lx, m24; MD-24 M-r24].

Status 5: none. The 15 claims of the first record were settled by the owner answers of 2026-11-29: 101 (Q-t19-1),
128 and 164 (Q-r22-2, Q-r22-3), 206 and 207 (Q-t11a-1), 262 (Q-t18-1, Q-r47-1), 292 (Q-rg-21) and 349 (Q-r29-1) reach
status 1; 18, 38, 152, 309, 350, 376 (Q-r1-2) and 109 (Q-r22-1) reach status 2 (section 2.1). The rulings and their
whys are in `c2/pair/decisions.json`, written by `c2/pair/build_decisions.py` (M-r49 section 3.4).

Rulings are not balancing decisions: conformance verifies the server against the tooltip and live data; balance is a
later pass.

### 2.4 Claims with no final status

None. The two claims held before the pair are settled:

- Claim 21 (Serrated Shot 575836): status 1 by the focused rerun on the pair build (section 2.1). Before it, its ledger
  evidence was data only (`575836 aura_amount e0 #0` tolerated at 159 against 156.8, `effect_value e0 #0` linked and
  dropped, M-r35 item 3); the tick damage at two RAP values (G-21) is now read by behaviour. Its verdict does not depend
  on the Q-r1-2 answer [OP Q-r1-2; M-r44 section 4].
- Claim 152 (Gutpiercer 573059): status 2 on Q-r1-2 `always` (section 2.3) [M-r45 section 1.5].
- The 13 claims the re-tally leaves not final (section 2.1) are status 1 by the two record tables [M-r44 section 5;
  REC2].

## 3. Server fixes and their evidence

36 server fixes are recorded as Ranger ADRs (0003 to 0006, 0008, 0009, 0011 to 0013, 0015 to 0029, 0031, 0034 to 0043, 0046; the
owner-answer round added 0041 to 0043 and 0046). Two more ADRs record regressions without a server change (0007, 0010),
two record data (0001, 0002), ADR 0044 records the owner rulings of 2026-11-29 that keep the server, ADR 0045 the
client texts (section 4.3) and ADR 0047 the owner ruling of 2026-11-30 that reverses ADR 0014 (the Horns follow main's
support buff categories) [`docs/adr/conformance/ranger/README.md`]. Numbers 0030, 0032 and 0033 are not used:
0030 was the first Poison Quiver fix (commit `e3f45b3698`), reverted before publication by `4e3f858cc5` on mentor
M-r25-1 [DEC 03:50]; 0032 and 0033 were reserved for lanes s6a and s6b and have no file [DEC 04:05, 05:18].

Claim numbers are the ledger's. A dagger (+) marks a claim derived from the ledger by spell id and clause text because
neither the ADR nor `decisions.md` names it. "Stamp" is the verification run id recorded in the ADR or `decisions.md`; a
dash means none is recorded there. Final `VERIFY ALL` lines of the pair: `VERIFY ALL: INCOMPLETE` for both
`20261129-134126` and `20261129-142334`, with only the gameplay stage run (source, build, unit and harness skipped):
`gameplay UNAVAILABLE`, 2097 passed, 0 failed, 0 not run, simulated clock, 15 lanes, "only exploratory scenarios
ran; they passed natively, without combined verification". The focused reruns read the same way (57 or 10 passed,
0 failed). They are scenario passes judged by `compare`, not a `PASSED` line.

### 3.1 Table

| ADR | Spell (id) | Claim | Defect | Fix | Regression | Stamp |
|---|---|---|---|---|---|---|
| 0003 | Eight spells: 500071, 524870, 586212, 800360, 804712, 806342, 806368, 803851 | not named per claim in ADR 0003 | Tooltip gives an attack power coefficient, the server applied none | `spell_bonus_data` rows, `rev_20261127_05` | nine `ranger-<spell>-power-arms` scenarios | measurement pair 20261127-162923 / -163256; 9 catalog scenarios PASSED 20261127-175550 |
| 0004 | Assault, Flank 804940 (+805082-805088, 582530) | 376 (Flank factor) [DEC 2026-11-28 status4] | Dagger bonus only with a dagger in the main hand (Flank ratio 0.981 against 2.0) | `HasDaggerInEitherHand`, Flank binding `rev_20261127_07` | `ranger-assault-dagger-either-hand`, `ranger-flank-dagger-either-hand` | Assault PASSED 20261127-180054; Flank 1.998 / 2.008 in 20261127-212236 |
| 0005 | Hunting Quiver 800262 | 301 [`flow/fix` note N15] | No crit chance against Beasts and Dragonkin (control 0 of 200) | Ranger contract converts the aura | `ranger-hunting-quiver-creature-crit` | PASSED 20261127-190656: 25 of 200 crits, control 0 |
| 0006 | Toxic Dart 807237, 807324-807330 | 410 | Ranged haste not applied to period or duration | Ranger script, `rev_20261127_08` | `ranger-toxic-dart-ranged-haste` | PASSED 20261127-212236: 2597 ms period, 20379 ms duration |
| 0008 | Studded Arrows 300706, 301359 | 16 | Quick Shot bonus not exactly the stated percent (owner Q-rg-5) | Aura 107 converted to a damage spellmod | `ranger-studded-arrows-quick-shot-exact-percent` | 20261127-212635: 1.2004 and 1.0997 |
| 0009 | Searing Quiver 500103 | 29 | Fire share counted the class tuning twice (12% against 15%) | Share divided by the tuning once | `ranger-searing-quiver-fire-share-of-the-tuned-shot` | 20261127-211959: 0.1497 |
| 0011 | Lethal Cunning 704321, 524860 | 187+ | First Advantage stack only after 5 s (owner Q-rg-17) | Stack granted on entering Elude | `ranger-lethal-cunning-advantage-on-elude-entry` | 20261127-211959 |
| 0012 | Rapid Strikes 560341 | 107, 108 [`flow/fix` note N23] | Never fired: 0 of 18660 against 25% | Aura script, `spell_proc` row, `rev_20261127_06` | `ranger-rapid-strikes-strike-and-cap` | PASSED 20261127-212236: 25.0% and 25.5% |
| 0013 | Skirmisher 92115 | 0 (tick half) [`flow/fix` note N14] | Did not give its Toxic Dart aura 500022 (2992 ms against 2100) | `spell_linked_spell`, `rev_20261127_09` | `ranger-skirmisher-toxic-dart-tick-rate` | PASSED 20261127-212236: 2100 ms, x1.3043 |
| 0014 | Horn of War 800086, Horn of Alacrity 806360 | 275, 390 | Both stacked with similar raid effects | superseded by 0047 (owner 2026-11-30); fix removed: rows, `SpellMgr` hook and regression are gone, main's #13237 rule applies | - | the original run `ranger-horns-similar-effects-no-stack` PASSED 20261127-212236, scenario since deleted |
| 0015 | Snatch 803123 | 357 | Disarm lasted 4000 ms, data and ruling Q-rg-3 say 3000 | Ranger contracts no longer set the duration | `ranger-snatch-disarm-lasts-3-sec` | - ; 3000 ms proven [DEC 2026-11-27] |
| 0016 | Neurotoxin Arrow silence 500616 | 19, 20 | Silence read 1000 ms at every stack count | Stack bonus captured at cast, applied on duration calculation | `ranger-neurotoxin-silence-keeps-spent-advantage` | 20261127-220726: 1990, 3990, 990 ms |
| 0017 | Elven Enchantments 705054 | 208 | 18.75% truncated to 18 | Float percent through `ApplyEffectModifiers` | `ranger-elven-enchantments-searing-quiver-25-percent` | 20261127-220726: 0.1497 and 0.1872 |
| 0018 | Marked for Death 806973 | 398 | No "below 35%" gate | `conditions` row, `rev_20261127_12` | `ranger-marked-for-death-below-35-percent-health` | 20261127-220726 |
| 0019 | Falconstrike (eight ranks) | 158 | Read the main-hand dagger (+78.9% against +128% on a bow) | Ranged-slot mask 262148 | `ranger-falconstrike-ranged-weapon-arms` | 20261127-224103: slope 0.19392, melee AP control 0 |
| 0020 | Serrations 705050, 707850 | 205, 257 | Poison bonus reached Skullpiercer only (owner Q-rg-19) | Contract converts the effect and clears its mask | `ranger-serrations-poisoned-every-ability` | 20261127-230100: Quick Shot 1.05 / 1.10 |
| 0021 | Skirmisher's Quiver 317 (801069) | 317 | Critical damage bonus Nature only (owner Q-inv9-1) | MiscValue set to all schools | `ranger-skirmishers-quiver-critical-damage-every-school` | 20261127-230100 |
| 0022 | Horn of Perseverance 800088 | 279, 280 | Aura chained through holders to 150 yd | TargetA caster, area raid effect | `ranger-horn-of-perseverance-no-relay` | 20261127-232300 |
| 0023 | Petals 521220 | 73, 74, 77 | Cast refused (code 27) on the red Dream Flower | Two `SPELL_ATTR6` bits | `ranger-petalkeeper-petals-reach-red-flower` | 20261127-232300 |
| 0024 | Skydiver 800684 | 316 | DurationIndex 0: removed at the next update | Duration from Backstep, gated on Woodland Stalker 705034 | class-file entries `skydiver_stacks*`, `skydiver_damage` | - ; merge `1a956a243c` [DEC 2026-11-28] |
| 0025 | Skydiver | 316 | Not consumed by the next Skullpiercer | `ProcCharges` 1 | class-file entries `skydiver_consumed*` | - ; merged with 0026 |
| 0026 | Backstep 800685 | 316 | Cooldown not reset after a Skullpiercer at full Advantage and 10 stacks | Stacks stored before the effects, reset on the condition | class-file entries `backstep_reset*` | - ; merged with 0025 |
| 0027 | Beatdown 705047 (helper 706586) | 203 | Polearm +15% applied without a polearm (20% against 5%) | `spell_script_names` row, `rev_20261127_13` | class-file entries `chance_*` | - ; claim 203 proven: daggers 0.047/0.054, polearm 0.198/0.199 [DEC 2026-11-28] |
| 0028 | Incendiary Shot 524870, Fire Arrows 681109 | 92, 30 | Target cap counted the primary target | Script removes the primary before the cap, `rev_20261128_01` | `ranger-area-extra-targets-three-enemies`, `-twelve-enemies` | 20261128-014018 / -014055 at `e2d12609ba` |
| 0029 | Blackjack 520568 | 44 | Sap against players lasted 10 s against the tooltip's 8 s | One `SpellMgr` diminishing-returns row | `ranger-blackjack-eight-seconds-versus-players` | 20261128-014018 / -014055 |
| 0031 | Freedom 520628 | 60 | 10-ally cap not enforced (12 of 12) | Recipient script, `rev_20261128_02` | `ranger-freedom-ten-nearest-recipients` | PASSED 20261128-023118 / -023321; 20261128-024412. Live conflict: Q-rg-22 |
| 0034 | Corrosive Shot 572372 (extra shot 572419) | 145 | Doubling against Poisoned targets absent | Script on 572419 only, `rev_20261128_03` | `ranger-corrosive-shot-doubled-against-poisoned` | PASSED 20261128-033022: 2.006 and 1.000 |
| 0035 | Whipvine Arrow 806342 | 380 | Root against players lasted 10 s against the tooltip's 8 s | One `SpellMgr` diminishing-returns row | `ranger-whipvine-eight-seconds-versus-players` | PASSED 20261128-033538 / -033622 |
| 0036 | Falconstrike ranks 806437-806443 | 160 | "Redirects all active summons" not done: falcon 12.96 and 14.25 yd from the target (limit 5 yd) | `AfterCast` handler on the existing SpellScript, no SQL | `ranger-falconstrike-redirects-summons` | VERIFY ALL PASSED 20261129-095303; counted pair summon_redirect 2.77 / 2.76 yd, control 12.96 / 12.79 yd [DEC 10:58] |
| 0037 | Marked for Death 806973 | 398 | Proc without a dagger (aura 806974 read 1 on a polearm) | Aura script requiring a dagger in either hand, `rev_20261128_04` | `ranger-marked-for-death-needs-a-dagger` | PASSED 20261128-042731 / -042906 |
| 0038 | Dust Toss 807820 | 416 | "Reduce their chance to hit by 100%" read 57.1% and 63.7% (stock 60% clamp) | `UnitScript` `ranger_dust_toss_miss`, no SQL | class-file entry `807820 attacker_miss` | counted pair 100% of 207 / 206 swings missed [DEC 11:12]; no VERIFY ALL stamp recorded |
| 0039 | Barbed Quills 800077 | 262 | Wild Strike and Flank applied no bleed: the later file `rev_20260921_40` overrides the `spell_proc` row of `rev_1790862132324374664` | New pending file copying the intended row, `rev_20261129_01` | `ranger-barbed-quills-wild-strike-and-flank-apply-the-bleed`, entries `bleed_wild_strike`, `bleed_flank`, `bleed_duration` | prove-01 9/9 ok both runs; scenarios PASSED via `coa-verify --ram` [DEC 11:35] |
| 0040 | Falconstrike 573060 | 154, 156 | Readied after the 4th Quick Shot; live readies after the 5th (865 of 868 runs) | Test in `AscensionRangerFalconstrike.cpp:93` reads the stack after this cast's dose, no SQL | `ranger-falconstrike-ready-after-five-quick-shots` | n156 prove-02 9 ok / 0 alert both runs; VERIFY ALL PASSED (stamp not recorded) [DEC 13:53] |
| 0041 | Viper's Bite 803104 (strike 803105) | 349 | Strikes stayed Physical on a poisoned target: -0.25% and -0.53% against +100.5% behind 5528 armor | `Spell::SetSpellSchoolMask` setter (section 3.3) and `spell_ascension_ranger_vipers_bite_strike` in `BeforeCast`, `rev_20261129_02` | `ranger-vipers-bite-poisoned-strikes-nature`, entry `803104 poisoned_nature` | B2 x5 PASSED `20261129-201550` to `-211252`: poisoned_nature 96.64 to 98.42 [B2] |
| 0042 | Sharpshooter 582855 | 164, 128 | Added 25 points to every Advantage effect: Precision Shot +65% per stack, Quills +26 targets (owner Q-r22-2, Q-r22-3) | Contract turns the flat modifier into a dummy; `UnitScript` scales the percent effects by 25%, durations +25 ms, Quills unchanged; no SQL | `ranger-sharpshooter-adds-a-quarter-of-each-advantage-bonus`, entries `precision_relative`, `incendiary_relative`, `quills_advantage_sharpshooter`, `targets_3_stack_sharpshooter` | B2 x5 PASSED (same five stamps) [B2] |
| 0043 | Poison Quiver 800260 (poison 500104) | 292 | No power term: 35 per tick per stack at level 60 (28 after tuning) against live 97 to 176 (owner Q-rg-21) | `spell_bonus_data` 500104 `ap_dot_bonus` 0.03 and the ranged attack power flag, `rev_20261129_03` | `ranger-poison-quiver-scales-with-ranged-attack-power`, entries `tick_one_stack_reference_rap`, `tick_one_stack_plus_1000_rap` | B2 x5 PASSED: 33 and 57 per tick [B2] |
| 0046 | Barbed Quills 800077 (bleed 801472) | 262 | No power term: 32 to 34 per tick per stack against a live median of 194 (owner Q-r47-1) | `spell_bonus_data` 801472 `ap_dot_bonus` 0.045 and the ranged attack power flag, `rev_20261129_05` | `ranger-barbed-quills-scales-with-ranged-attack-power`, entries `bleed_total`, `bleed_total_plus_1000_rap` | B2 x5 PASSED: bleed_total 160 to 168; B2-262 x2: 308 and 304 [REC2] |

Notes:

- ADR 0040 corrects the proof of claim 154: its earlier `counter_transform` entry with `transforms: "itself"` read the
  replacement after 4 casts and measured the defect as the expected behaviour [ADR 0040; M-r39 section 2]. The entry
  was replaced by a `metric_delta` entry (variant `counter_transform`) [`flow/fix/n156/report.md:13`].
- ADR 0038: the scenario geometry of ADR 0036 changed beyond mentor decision 25 (control dummies at dy -16) [DEC 10:58].
- ADR 0039 observes the same file-order override for Reaper 301193 and does not touch it (section 8).
- The mock harness stage was UNAVAILABLE when N156 merged, so `cases.cpp` was checked by codestyle only [DEC 13:53].
- ADRs 0043 and 0046 put the calibration uncertainty in the ADR, never in the band: the regressions and entries prove
  the implemented coefficients (0.03, 0.045), not the live match. The live servers are closed, so the bounds stay as
  the ADRs state them.
- The B2 stamps are `VERIFY ALL: PASSED` lines: those five runs held the five regular Ranger scenarios of this round
  beside the generated files, so the combined verification ran. The two B2-262 runs held generated files only and read
  `INCOMPLETE` (section 2.1).

### 3.2 SQL files

All 16 files are new (`A`) in `data/sql/updates/pending_db_world/` against `c090eb19f7`; none edits an existing file.
The PR needs the maintainer's `sql-change-authorized` label (guide and `AGENTS.md`; the label does not replace the
task's SQL authorization). Authorization recorded: owner Q-r1-1 (coefficient fixes), owner Q-sql-1 `yes_all` (20
binding, proc and link rows) and the owner goal of 2026-11-27 "SQL allowed for mentor-approved Ranger fixes" [DEC
2026-11-27]. The four files of the owner-answer round rest on the answers their ADRs name: Q-r29-1 `engine_hook` (a
Ranger script on 803105), Q-rg-21 and Q-r47-1 `live_calib` (coefficient rows, Q-r1-1), Q-t18-1 and Q-t19-1
`nature_fix_text` (client texts).

| File | ADR |
|---|---|
| `rev_20261127_05_ranger_power_coefficients.sql` | 0003 |
| `rev_20261127_06_ranger_rapid_strikes.sql` | 0012 |
| `rev_20261127_07_ranger_flank_dagger_script.sql` | 0004 |
| `rev_20261127_08_ranger_toxic_dart_ranged_haste.sql` | 0006 |
| `rev_20261127_09_ranger_skirmisher_toxic_dart.sql` | 0013 |
| `rev_20261127_12_ranger_marked_for_death_health_gate.sql` | 0018 |
| `rev_20261127_13_ranger_beatdown_polearm_gate.sql` | 0027 |
| `rev_20261128_01_ranger_area_extra_targets.sql` | 0028 |
| `rev_20261128_02_ranger_freedom_recipients.sql` | 0031 |
| `rev_20261128_03_ranger_corrosive_shot_poisoned.sql` | 0034 |
| `rev_20261128_04_ranger_marked_for_death_dagger_gate.sql` | 0037 |
| `rev_20261129_01_ranger_barbed_quills_proc_row.sql` | 0039 |
| `rev_20261129_02_ranger_vipers_bite_nature_strike.sql` (`spell_script_names` 803105) | 0041 |
| `rev_20261129_03_ranger_poison_quiver_coefficient.sql` (`spell_bonus_data` 500104, 0.03) | 0043 |
| `rev_20261129_04_ranger_client_texts.sql` (`coa_client_spell_description` 800077, 800260, 557325, 557328) | 0045 |
| `rev_20261129_05_ranger_barbed_quills_coefficient.sql` (`spell_bonus_data` 801472, 0.045) | 0046 |

There is no `rev_20261127_11`. The Bloodmage files `rev_20261127_01` to `_04` in the same folder are not part of this
branch's diff. `rev_20261129_04` is the branch's only client-text SQL; the client text items are in section 4.3.

### 3.3 Shared engine change and the rerun of the finished classes

Two engine files are touched outside `src/server/coa/`: `src/server/game/Spells/SpellMgr.cpp`, two commits since
`c090eb19f7` after ADR 0047 removed the third (`92c13242c3`, the Horn guard) [M-r38 Inputs for the three commits], and `src/server/game/Spells/Spell.h`, one line in
the owner-answer round (`5a206f2b0c`, ADR 0041):

| Commit | ADR | Change |
|---|---|---|
| `e2d12609ba` | Ranger 0029 (Blackjack) | `GetDiminishingReturnsLimitDuration`: family 27 id 520568 returns 8 s |
| `377fcc877a` | Ranger 0035 (Whipvine) | same function: family 27 id 806342 returns 8 s |
| `5a206f2b0c` | Ranger 0041 (Viper's Bite), Spell.h setter | `Spell.h:677`: `void SetSpellSchoolMask(SpellSchoolMask mask) { m_spellSchoolMask = mask; }`, public, beside the getter |

Mentor M-r12-1 found the Horns change meets the owner's no-global-risk rule (86 group members, higher ranks and Reborn
twins checked); the owner reversed that change on 2026-11-30 (ADR 0047) and the file `rev_20261127_10` is gone. Guide 14.5 requires the finished classes to be rerun; M-r38 reviewed what was run and replaced the rest
by a static reach proof.

#### Spell.h setter: static proof (owner Q-r29-1 `engine_hook`; M-r45 section 4, M-r46 1.2, M-r48 section 6)

`Spell.h` is in `ENGINE_FILES` (`tools/check_source.py`), so the source stage lists the finished classes for a rerun.
The owner's chosen option names a source check as the proof ("vérification source qu'aucun autre appelant ne
l'utilise"); M-r45 section 4 and M-r46 replace the finished-class gameplay rerun by this five-point proof:

1. Diff: one added inline member function after the getter, in the public section; no data member, no virtual, no
   existing line changed, so `sizeof(Spell)`, member offsets and the vtable are unchanged.
2. Callers: `grep -rn SetSpellSchoolMask src/ modules/ apps/` (re-run at `af4e06eb5b`) prints the definition
   `src/server/game/Spells/Spell.h:677` and one call, `src/server/coa/AscensionRangerAssault.cpp:155`
   (`GetSpell()->SetSpellSchoolMask(SPELL_SCHOOL_MASK_NATURE);`).
3. Binding: one `spell_script_names` row (803105, `rev_20261129_02`); `Validate` accepts only 803105 (family 27,
   Physical, weapon-percent Effect[0]), `Load` only a Ranger caster, and `BeforeCast` acts only for strikes triggered
   by 803104 on a target with `AURA_STATE_ASCENSION_POISONED` (Hydra's Bite stays Physical).
4. Reach: 803104, 803105 and 803106 appear as ids only in `classes/ranger.json` and `ranger_clauses.json` (word grep of
   every class file at `af4e06eb5b`), in no other class's snapshot and in no shared class file spell.
5. `Spell.h` is unchanged on `origin/main` (`fd0fe7e57a`) since the merge base `c090eb19f7`. The source stage with the
   eight snapshot checks is still owed on the final head (section 9.3); `snapshots.py check` passed for the eight
   finished classes at `af4e06eb5b`.

The other C++ of the round is id- and class-gated: the Sharpshooter `UnitScript` returns first on the three Advantage
spell ids and then on a Ranger caster holding 582855 (ADR 0042); the ranged attack power flag is added for 500104 and
801472 by id in `ranger_secondary_contracts` (ADRs 0043, 0046).

#### Rerun results (worktree `ranger-fix`, commit `601362f216`, worldserver sha256 `b0f18e3dba45...`)

All three runs report `VERIFY ALL: INCOMPLETE`: the gameplay stage reads `UNAVAILABLE`, "simulated clock, 15 lanes;
only exploratory scenarios ran; they passed natively, without combined verification" [`endgame/rerun/rest-status.txt`;
`run-*.log`]. They are scenario passes, not a `PASSED` line, and are reported as such.

| Class | Generation | Scenarios run | Passed / failed | Compare totals | Ledger-label check [M-r38 section 1] |
|---|---|---|---|---|---|
| Necromancer 23 | all | 3734 (record 3731 at cycle 17) | 3734 / 0; the two catalog scenarios `necromancer-audit-1519-dead-man-walking` and `necromancer-entomb-physical-immunity-10071` passed; a first attempt was interrupted externally and discarded | ok 1823, tolerated 3, alert 49, unreadable 165, unmodelled 361, ambiguous_tooltip 28, insufficient_trials 2 [RR] | 1123 ledger labels: ok 1101, tolerated 3, closed 4, alert 14, insufficient_trials 1 |
| Cultist 25 | all | 1679 | 1679 / 0 | ok 1998, tolerated 0, alert 81, unreadable 50, unmodelled 304, ambiguous_tooltip 13, insufficient_trials 0 [RR] | 934 ledger labels: 933 ok, 1 unmeasured (`300304 behaviour_hit_ratio eldritch_shock_sp`, row 46) |
| Felsworn 14 | all | 3650 | 3650 / 0 | ok 1599, tolerated 0, alert 49, unreadable 11, unmodelled 189, ambiguous_tooltip 4, insufficient_trials 1 [RR] | 902 ledger labels: 898 ok, 4 shown as `#1` to `#6` variants, all ok |

`conformance.py diff` was not run for any class: the per-label verdict sets of record are not on this machine
(section 9.2). The compare outputs are kept in `endgame/rerun/rerun-{necromancer,cultist,felsworn}-cmp/`.

Necromancer ledger labels that alert (14) and the one with insufficient trials, by the ledger reasons [M-r38 section 1]:

- Accepted at the record (status 2 engine rounding, status 5, tolerated by ruling, or a hit-count flip): `300748` and
  `301326` summon_health (rows 17, 36), `500985` armor (row 333), `500971` command_damage / effect_value (row 69),
  `707283` Chomp damage (row 220), `704723` channel 1698 against 1702 (row 194), `805032` Bonestorm pulses 13 against 11
  (row 268).
- Status 1 at the record, alerting now on one run, cause unknown: `705752` periodic_mana 0 against 168 and
  periodic_not_direct 12 against 0 (row 205), `801739` haste 1.8 against 5.0 (row 234), `560595`
  protect_threat_generated (row 118), `504316` hook_to_abomination (row 84), and `503640` spell_power with
  insufficient_trials (row 239).
- None of these spells is 520568 or 806342, nor a member of spell groups 2000180 to 2000184 (SELECT in M-r38; `500985`
  is in group 1137 only). Main carries Necromancer and shared-engine changes since the record
  (`git log 86d9ec0f27..c090eb19f7`), so the record was already stale against the branch base. They are observations for
  the Necromancer owner, not a Ranger finding, and not investigated.
- Two Necromancer alerts on ids the change could be thought to reach, `302923 e0 spell_modifier 800706` and `803744` (+0
  against +250) and `803741 cooldown_ms` (37491 against 40000), are not reachable: the first is pre-existing by
  construction (`AscensionNecromancerContracts.cpp:198-199`, `AscensionNecromancerAbilities.cpp:231-232`), neither is a
  ledger label, and 803741 is no DR id nor a group member [M-r38 section 3]. The 37491 reading is not explained (a
  read-timing artefact of a cast-time spell is a hypothesis, not verified).

#### Static reach proof (M-r38 section 2)

For all seven finished classes the SpellMgr edits change an output only for the Ranger spells 520568 and 806342:

1. DR rows (`SpellMgr.cpp:372-378`): `SpellFamilyName == 27 && Id == 520568` or `806342`, return 8 s. A pure id gate;
   both ids appear only in `classes/ranger.json` and `ranger_clauses.json`.
2. The stack group guard is main's text again (ADR 0047). The branch's only SpellMgr difference from main is the two
   id-gated DR rows (item 1); `git diff fd0fe7e57a -- src/server/game/Spells/SpellMgr.cpp` shows nothing else
   (M-r50). The earlier proof of the Horn guard (M-r38 section 2: 88 group members, two Horns on target 20 or 56) no
   longer applies.
3. Other C++ the branch adds is class- or id-gated where it is global: the `CoAGameplayTest.cpp` periodic-damage
   recording is read only by a filter on `event.periodic == step.periodic` (default false), so existing reads are
   unchanged; `ranger_petalkeeper_contracts` acts only on 521220; `ranger_dust_toss_miss` only when the attacker has
   807820; the `AscensionClassMechanics.cpp` changes sit under `CLASS_RANGER` or family 27 checks. M-r38 did not audit
   every Ranger per-spell script line by line; they are bound to Ranger spell ids.

Per finished class, as M-r38 condition 1 requires the PR to state it:

| Class | Statement |
|---|---|
| Necromancer 23 | diff against the count of record not possible (verdict archive not on this machine); static reach: unreachable (M-r38); gameplay rerun at `601362f216`: 3734 / 3734 passed; ledger-label check as above |
| Cultist 25 | same; 1679 / 1679 passed |
| Felsworn 14 | same; 3650 / 3650 passed |
| Sun Cleric 27 | diff not possible (no archive); static reach: unreachable (M-r38); gameplay rerun at `9d6186d49d`: 3693 / 3693 passed, ledger labels 1428 ok / 0 alert / 1 unmeasured (`572848 effect_value #1`, not a Ranger spell) |
| Templar 19, all and stack generations | diff not possible (no archive); static reach: unreachable (M-r38); gameplay rerun not run, by owner decision; the M-r38 static reach waiver stands |
| Witch Doctor 13 | same as Templar |
| Witch Hunter 15 | same as Templar |

M-r38 conditions that still bind:

1. The class-end source stage (snapshot digests) runs before the PR [section 9].
2. Any later branch commit that touches an `ENGINE_FILES` file, adds a member to groups 2000180 to 2000184, or adds a
   finished-class reference to the ids 520568 and 806342 voids the reduction: redo the scan or rerun. Checked on 2026-11-29: since
   the rerun commit `601362f216`, `git diff --name-only 601362f216..bd589ce4f7 -- src` lists only
   `AscensionRangerAssault.cpp`, `AscensionRangerFalconstrike.cpp` and `AscensionRangerSecondary.cpp`; the two SQL files
   added since (`rev_20261128_04`, `rev_20261129_01`) touch only `spell_script_names` for 806973 and `spell_proc` for
   800077. The reduction still holds at `bd589ce4f7`. Re-checked at `b749006909`:
   `git diff --name-only bd589ce4f7..b749006909 -- src data` is empty (the three commits change only the Ranger
   class file and ledger), so it still holds. Re-checked at `af4e06eb5b`: `git diff --name-only b749006909..af4e06eb5b
   -- src data` lists the engine file `Spell.h`, answered by its own static proof above, three Ranger C++ files and the
   four SQL files of section 3.2; none of them adds a `spell_group` row, and the two SpellMgr ids (520568, 806342)
   still appear only in the two Ranger class files. Re-run this check if the head moves before the PR.

## 4. Owner questions

### 4.1 Cards answered on 2026-11-29

No question is open. The owner answered the 13 cards of owner page v20 and, in the conversation, the card Q-r47-1
(Barbed Quills bleed amount, written by mentor M-r47 section 6, never published); every answer is in the page
database (`questions/owner-answers-2026-11-29.txt`; DEC 20:24 for Q-r47-1) [M-r45 section 0; M-r47]. The page source
moves the 14 cards to `settled` with the answer and one consequence line each; it is not republished (section 9.3).

| Id | Question | Answer (option text) | Consequence |
|---|---|---|---|
| Q-t11a-1 | Ambuscade 705053 with a polearm: x1.55 additive or x1.62 multiplicative | `accept_multiplicative`, "Accepter x1,62 : les deux bonus se multiplient" | no server change (ADR 0044); 206, 207 status 1 by record rows |
| Q-rg-20 | Skydiver only for Rangers who know Woodland Stalker 705034 | `keep_gate`, "Garder la condition" | no change (ADR 0044); 316 stays status 2, why extended |
| Q-r22-2 | Sharpshooter: +25 points or +25% of each Advantage bonus | `pct_relative`, "+25 % de chaque bonus (40 % à 50 %, 20 % à 25 %)", against the recommendation | fix ADR 0042; 164 status 1 |
| Q-r22-3 | Sharpshooter on Quills: +1 target per stack or +26 | `quills_one`, "garder +1 cible par charge" | fix ADR 0042 (same change); 128 status 1 |
| Q-r22-1 | Wild Man 560344: 10% less per enemy struck, or equal damage | `keep_equal`, "dégâts égaux ... comme en live" | no change (ADR 0044); 109 status 2 |
| Q-rg-21 | Poison Quiver per tick: stock 35, live calibration, or the displayed 6 | `live_calib`, against the recommendation, with the comment "vu que ce sont des degats de nature, je verrais plutot le spell power ou les degats nature affecter ce sort ?"; confirmed as ranged attack power (Rangers have no spell power, Nature bonuses apply) | fix ADR 0043, client text ADR 0045; 292 status 1 |
| N-r1-1 | Refresh the server DBC set from the 2026-11-27 client | `refresh_between`, with its own fallback clause | no claim; the refresh follows the Ranger record (M-r45 section 7) |
| Q-r1-2 | Hidden per-level term on weapon spells: always, never or by weapon | `always`, "Toujours (serveur actuel) ... Claims conformes par décision", against the recommendation | no change (ADR 0044); 18, 38, 152, 309, 350, 376 status 2; 21 stays 1 |
| Q-rg-22 | Freedom: keep the 10-ally cap | `keep_cap`, "Garder le plafond de 10" | no change (ADR 0044); 60 stays status 1 |
| Q-r29-1 | Viper's Bite: shared engine hook so strikes become Nature on a Poisoned target | `engine_hook`, "Ajouter le hook moteur (setter additif) et un script Ranger sur 803105" | fix ADR 0041 with the `Spell.h` setter (section 3.3); 349 status 1 |
| Q-t18-1 | Barbed Quills bleed school | `nature_fix_text`, "corriger « Physical » en « Nature » dans le texte du talent" | client text ADR 0045; school part of 262 settled |
| Q-t19-1 | Decoy Strike school | `nature_fix_text`, "corriger ... dans les deux textes" | client texts ADR 0045; 101 status 1 (candidate of the pair) |
| Q-r43-1 | Where the Ranger verdict set lives | `usb`, "La garder uniquement sur ta clé USB" | archives off the repository (section 9.1) |
| Q-r47-1 | Barbed Quills bleed amount: server, live calibration or display | `live_calib` (recommended) | fix ADR 0046, client text ADR 0045, value link `bec881f94a`; 262 status 1 |

### 4.2 Answered questions that shaped the count

The owner answered on 2026-11-27 (Q-sql-1 yes_all, Q-rg-1 adapt_free, Q-rg-2 keep_one, Q-rg-3 follow_3s, Q-rg-4
positive_only, Q-rg-5 exact_20, Q-rg-6 viper_no, Q-rg-7 real_poison, Q-r3-1 per_command_240, Q-rg-8 no_object, Q-rg-9
whole_crit, Q-rg-10 existing_groups (Horns part reversed 2026-11-30, ADR 0047), Q-rg-11 ticks_only, Q-rg-12 keep_points, Q-r7-1 ranger_only, Q-r7-3 melee, Q-rg-16
intended, Q-rg-17 at_entry, Q-rg-18 intended; confirmed Q-r1-1, Q-r1-3, Q-r1-4, D-rg-1 keep_set) and later answered
Q-rg-19 `all_abilities` and Q-inv9-1 `all_schools`, both against the mentor's recommendation [DEC 2026-11-27 OWNER
ANSWERS 1 and 2].

### 4.3 Client texts

Done in `rev_20261129_04_ranger_client_texts.sql` (ADR 0045), each Description the Spell.dbc string with only the named
change:

| Spell | Change | Basis |
|---|---|---|
| 800077 Barbed Quills | "Physical" to "Nature"; `$801472o1` to `${$801472o1+$RAP*0.045*4}` | Q-t18-1, Q-r47-1 (ADR 0046) |
| 800260 Poison Quiver | `$500104o1` to `${$500104o1+$RAP*0.03*5}` | Q-rg-21 (ADR 0043) |
| 557325 Outmaneuver | "Physical" to "Nature" | Q-t19-1 |
| 557328 Decoy Strike! | "Physical" to "Nature" | Q-t19-1 |

Not rendered in the lab client: the client probably still under-displays the `$801472o1` and `$500104o1` parts (their
per-level term), as accepted for 292 and the Q-r1-2 spells [M-r49 section 1.2 (c)]. Still not done, because no recorded
owner ruling authorizes the text change: Snatch 4 s, Dust Toss 4 s, Pilfering +10%, Woodland Arrow 2 s, Falconstrike
rank 1 [DEC 2026-11-27; M-r45 section 11].

## 5. Tool gaps and shared tool changes

### 5.1 Shared conformance ADRs added during the Ranger pass

ADR files `docs/adr/1344` to `1391` (renumbered at the merges of `origin/main` fd0fe7e57a, which uses 1328 to 1335,
and 356b60a15b, which uses 1336 to 1343; the branch numbers 1328 to 1342 and 1344 to 1376 map in order onto 1344 to
1391), all with status "proposed
(provisional number, renumbered at merge)". ADR 1327 reached the branch from PR #14008 and is already on `origin/main`; it is not part of the Ranger
diff [M-r43-1]. Every extension was checked against the finished classes with generated scenarios byte-identical
(`diff -rq`), or with only the stdout logs differing [DEC tool passes; M-r39 section 7]. Approval is the owner's
delegation O-12 (a shared conformance tool change with no in-game effect and green finished-class guards is approved by
the mentor) unless noted.

| ADRs | Subject | Approval record |
|---|---|---|
| 1327 | `extra_spells` audit before the ledger | already on `origin/main` as #14008 (`f2b8382283`), merged 2026-11-27; not part of the Ranger diff [M-r43-1] |
| 1344-1349 | ranks above the class level skipped; missile wait at melee distance; cooldown on event read after aura removal; cost gate on a rooted dummy; act-anchored expiry for triggered instant auras; bonus data on fixed effect values | M-r3-1 to M-r3-6 (`flow/tool/mentor-decision.md`); M-r3-5 conditional, met by `d35fa4c97f` |
| 1350-1355 | `cast_applies_aura` dummy entry; `prove` judges promise rows with their source; per-level `group_stack_cap`; `cast_state` kept form; `hit_period` dummy distance; `summon_lifetime` spawn at cast | M-r6-1 to M-r6-7 (`flow/tool3/mentor-decision.md`); the 1355 condition met by M-r8-1 |
| 1356, 1357 | `owned_spawn_pickup`, `counter_transform` kinds | M-r8-3, M-r8-4 (`flow/tool4/mentor-decision.md`); minors closed by M-r9-1, M-r9-2 |
| 1358, 1359, 1360 | `crit_rate` arm refresh; `summon_lifetime` setup; `hit_period` first tick at apply | M-r9-3, M-r9-5, M-r9-6 (`flow/tool5/mentor-decision.md`) |
| 1361 | required-aura step keeps the entry's stacks (updated by tool8) | M-r43-2 (`endgame/mentor-decision-43.md`) |
| 1362-1364 | pickup bracket from placement; `counter_transform` target-health precondition; cost-gate cooldown on event aura removal | M-r43-2 (`endgame/mentor-decision-43.md`) |
| 1365 | heavy source commands get a 240 s timeout and a job limit | owner answer Q-r3-1 `per_command_240`; the mentor confirmed it sound (M-r14-5), not an O-12 approval |
| 1366-1369 | entry-level weapon set; P5 labels for `crit_rate` and `stat_gain`; `mount_block` stated refusal code; `ally_offsets` past 100 yd | M-r14-1 to M-r14-4 (`flow/tool11/mentor-decision.md`) |
| 1370-1374 | `crit_rate` target-state precondition; weapon flat per-level term and percent-first order; pooled pilot and treatment reads; `flat_chance_rate` attempt aura amounts; `mean_ratio` judge across two entries | M-r21-1, M-r21-4 to M-r21-7 (`flow/tool13/mentor-decision.md`); counts only after the source stage passes on the merged head (met, see 2.1) |
| 1375-1380 | anchored-expiry after-point; ten percent judging of a two-second act-anchored end; eleven allies across three raid subgroups; `loot_count` evidence; out-of-combat control for flat-chance; creature melee count trials | M-r39 section 7, approved under O-12 |
| 1381-1383, 1385 | kill-triggered ICD gate; `debuff_resist_rate`; item cooldown gate on the caster's own item; `bounce_amounts` jump-multiplier talent | M-r32 (`flow/tool16/mentor-decision.md`) |
| 1384 | server packet float read as an event | M-r30 (`flow/fix/mentor-decision-22.md`) |
| 1386-1388 | attacker miss share; after-trigger cast moves the caster and allows a named refusal; periodic damage judged with the known aura modifiers | M-r35 (`flow/tool17/mentor-decision.md`) |
| 1389, 1390 | metric-delta reading timed from a setup cast; unreadable value token follows its measuring label | M-r36 (`flow/tool18/mentor-decision.md`); 1390 needs its safeguard doc commit |
| 1391 | metric-delta sets an aura stack count after a setup cast | M-r37 (`flow/tool19/mentor-decision.md`) |

Every row now has an approval record; M-r43-2 closed the gap for 1361 to 1364.

Other shared files changed and their approval:

- `tools/check_source.py`, `tools/test_source.py` (ADR 1365): owner Q-r3-1.
- Harness C++ in `src/server/coa/CoAGameplayTest.cpp` (21 lines): read-only additions, commit `444b4c938f` plus the
  periodic-damage recording flag: tick resist and absorb reads, `weapon_damage_max`, a `periodic` filter defaulting to
  false [DEC 2026-11-27; M-r38 section 2; note `flow/fix/impl2/g39-note.md`]. Standing owner delegation O-35 covers
  read-only harness C++ additions [DEC 2026-11-27 standing owner rulings recovered from memory].
- `docs/coa/README.md`, `class-conformance.md`, `conformance-start-a-class.md`, `verification.md`: documentation of the
  above.

Unit tests of tool2 and tool3 carry unit tests below `__main__` that run only in the final source stage [DEC tool2,
tool13]. Last source stage before finalization: 20261129-153039, 75 passed, `--base c090eb19f7` [DEC 16:33].

### 5.2 Gaps still open

Closed since the draft: the tool17 to tool19 lanes (ADRs 1386 to 1391), s7b (claims 58, 98, 132, 160), the claim 414,
141, 23, 142, 165, 178 and 408 lanes [DEC 10:41 to 14:12] and claim 21 (s10, section 2.1). Still open:

- Harness C++ `duration_forced` recording flag and owned-creature aura stack reads (G-39): the mentor approved it as a
  recording flag [DEC M-r21]; no entry records that it was built. Status unknown.
- Claim 350: the dagger x1.75 readback (100 against 175) has no cause yet [PAIRDEC].
- Tool observation: `prove` refused `flank_crit_share` at 1200 trials per part although its pilot stated a limit of 1328
  (`trial_limit`); the mentor recommended raising `flank_crit_mean` to 166x110 with `min_trials` [DEC 04:20, 04:27].
- Tool observation: Flank rank 1 with a fist displayed 76, uncapped, where ADR 0682 caps the rank at the spell's own
  MaxLevel; if a conclusive client render confirms it, a note on `tooltip.py` and a superseding ADR follow [MD-18].
- The source stage under load: `test_kinds`, `test_coverage` and the snapshot checks time out when other gameplay
  runs, so the pre-PR source stage runs alone with `TMPDIR` on disk (ADR 1365) [DEC 2026-11-27].
- Re-audit of finished classes' verdict archives with the new compare path (T6) is impossible: no finished-class archive
  exists here (section 9.2) [DEC tool2 merge].
- Claim 4's `owned_creature_count` read can read 0 when the caster picks the flower up before the 500 ms read (about
  3.7% false fails); a read that survives pickup would remove it. Not a condition of the count [M-r44 section 3].
- `tally.py` cannot ingest focused reruns made after the pair, so they enter by a named table (M-r44 section 5). Its
  form follows the Felsworn summary and is unverified against the Felsworn D-114 to D-117 wording, whose plan folder is
  gone [M-r44 section 5].

## 6. Cost by batch

Not measured. No `conformance.py cost` file, transcript total or agent-duration record exists in the Ranger plan folder,
and `cycle.json` has no `cost` key (optional, [PAIR "Before launch" 6]). Only the size of each run is recorded:
671, 811, 941, 1188 and 1793 scenarios for status2 to status6 [DEC]; 2082 generated scenarios at status7 [REM7].
Elapsed span: first decision entry 2026-11-27, pair launch 2026-11-29 14:15, last M-r44 rerun 2026-11-29 16:33
[DEC]; the owner-answer round ran its B2 reruns from 20:15 and the last claim 262 rerun at 21:46 (stamps).
Cost file: not recorded. Compare guide section 10 for the Templar figures; none is carried over to the Ranger.

## 7. What could not be verified

- Claim 315 Backstep displacement and "up to 10 yds": client-simulated knockback, status 4 (section 2.3). A lab-client
  check would read the position before and about 1.5 s after a cast on flat ground [M-r39 section 5].
- Client renders (claims 18, 376 value, 38, 309; status 2 by Q-r1-2 `always`, so the count no longer waits on them):
  the lab render of 2026-11-28 is formally inconclusive because
  `coa-client-lab preflight 2` is red; the client updated on 2026-11-27 differs from the server set on 13 tables, 75 of
  them Spell.dbc text records, none on the spells read [`flow/lab/report.md`; OP N-r1-1]. Diagnostic only: bow and
  dagger display the base value, crossbow and fist the per-level term (Cutthroat 40 and 148, Neurotoxin 112 and 145,
  Flank R9 135 and 139) [DEC 2026-11-28 lab render]. The reference install `/mnt/steam/Games/CoA` was absent.
- Live evidence that conflicts with the tooltip or the server:
  - Freedom, Q-rg-22: one log (2026-08-23, 17-player raid) shows 3 casts with 11, 16 and 10 simultaneous holders; the
    fix caps at 10 in all, the tooltip says 10. The log does not block under G-11 but is contrary [MD-19].
  - Poison Quiver, Q-rg-21: 6545 live ticks in 18 logs; each tick is stacks times a per-stack amount that follows ranged
    power (97 to 176 at BRD, UBRS, MC, about 5 to 8 at low level). The logs carry no attack power, so the coefficient is
    not derivable from Poison Quiver alone [MD-17; DEC 03:40]; ADR 0043 derives it from the same players' Toxic Dart
    ticks (0.03, 95% interval of the mean 0.027 to 0.036). The Barbed Quills bleed (ADR 0046) rests mostly on one
    player (98.6% of the ticks; 0.045).
  - Cutthroat and Deadshot per-level term (Q-r1-2): the live estimate is inconclusive (30 Cutthroat hits, 393 Deadshot
    hits) [DEC 03:56; `flow/fix/cutthroat-live/report.md`].
  - Quills: never more than 8 targets in 5462 live volleys, bears on Q-r22-3 [OP].
  - Wild Man (Q-r22-1): live damage equal across 3 targets (ratios 0.980 and 0.998) [OP].
  - Ambuscade (Q-t11a-1): no live evidence, 0 events in 186 logs, no Ranger video [OP].
  - Decoy Strike (Q-t19-1): no live event; the coabuildhub snapshot text reads "20% for each stack" and "1 + 55% AP",
    fan data lowest in the trust order, the installed DBC reads 30% [MD for tool19, section 2.3].
- Verdant Quiver 803747: the reported defect was not fixed because the spell is not acquirable on the full grant-path
  table (Hunting Quiver as positive control); reopen only on a grant path or a live sighting [MD-5].
- Poison Quiver: the earlier no-fix (DEC 03:40) is superseded by ADR 0043 after owner Q-rg-21 `live_calib`.
- Indications only, not passes: the c315 author's scoped source stage ran while three gameplay runs were active
  [DEC 04:36]; the harness check `ranger_passives` was unverified on 2026-11-27 because `Test-WitchDoctorCompletion.py`
  was missing [DEC 2026-11-27]; the finished-class reruns are `INCOMPLETE` (section 3.3).
- Flaky or load-sensitive: the quick-witted searing fire arrows scenario setup failed once in four [DEC 2026-11-27];
  the `test_kinds` timeout under load; test fixture noise of +/-50 gave a 3.5-point half-width over a 1.13 power limit
  since `b45fdcbd33`, fixed by `76796bba78` [DEC 04:46].

## 8. Observations recorded and not acted on

Per "fix only what the report describes", these were noted by the mentor or the controller and no change was made. They
are not defects of this PR.

Shared tools and harness:

- `tooltip.py` `period_reading` reads `MIXED` for `AttributesEx5 0x200` (`SPELL_ATTR5_EXTRA_INITIAL_PERIOD`, ticks = D /
  P + 1); it should model it before classifying a total as MIXED. Low priority, any fix keeps the finished-class guards
  green [M-r42 section 4].
- `counter_transform`'s `transforms: "itself"` is unused in every class file after claim 154's entry was replaced: a
  scan of `apps/coa-gameplay-test/conformance/classes/*.json` finds `transforms` only on Ranger Dirty Fighter 806978,
  set to `"next"` (read 2026-11-29; replacement in `flow/fix/n156/report.md:13`).
- The War Falcon attacks the last placed dummy when `area_dummies` are combined with `setup_target dummy` (list order,
  not distance; cause unread). Pecking 570749 damage is logged under the owner player, `caster_entry 50393` reads 0;
  this matters to any future owned-creature proc entry that filters by `caster_entry` [M-r41 section 3].
- In the s7b designs the Falcon's Call falcon settled on the 25 yd dummy instead of the cast dummy; cause not looked for
  [MD-25].
- Harness `set_aura` keeps an existing aura's old duration, so a scenario re-sets poison before each shot [DEC 04:47;
  ADR 0034]; it also forces 60 s and hid the Skydiver DurationIndex 0 [DEC inv10].
- Two agents shared the scratchpad file `ranger.json.orig` at 19:41 on 2026-11-27, so lot diffs were checked at merge
  [DEC tool4].
- ADR 1388 changes the judged `aura_amount` of unlabelled Cultist `800432 aura_amount e0 #0` (known modifier 887013,
  +12%); it is not a ledger label, so no count moves [`flow/tool17/mentor-decision.md` section 1].
- `README.md:826-827` states a harness limit as a fact about periodic damage while the server sends the tick resist; the
  Sword + Sword and Mixed residuals may be a weapon-damage defect lead outside the lane [MD-2].

Server data and code outside the lane:

- Reaper `301193` has the same file-order override as Barbed Quills: `rev_1790304941011984869.sql` is overridden by
  `rev_20260920_17_*` and `rev_20260926_16_*` (`UpdateFetcher.cpp:521-524` orders by file name) [ADR 0039;
  `flow/tool18/mentor-decision.md` M-r36].
- Whipvine's base hit sits below its model (60.1 against 69.6, partial resists not filtered); Quel'dorei Poison's
  per-cast tick spread 87 to 112; the Mixed-arm weapon model residual; 582754 stays unused; Neurotoxin Arrow shares
  family word2 0x2000 with Woodland Arrow and so also applies Quel'dorei Poison [MD-2, M-r2-10].
- The 886 PvE Power marker's source is not in the repo's world SQL; the slot database carries it [MD-3].
- `Player.cpp:13578-13594` keeps any non-passive weapon-gated aura spell cast and kept without its weapon, for every
  class; the up-to-11 s linger after unequip is an accepted residual; the live 14.8% for 706586 holders is read as a
  time mixture [MD-14]. `rev_20260928_81_ranger_trueshot_lodge_polearm.sql:3-4` states an inaccurate cause [MD-14].
- `rev_20260921_40_ranger_dead_procs.sql:613` states 572372 Effect[0]'s mask is (0, 0, 0) while the DBC says (0, 0,
  131072); the Corrosive Shot proc description "Proc chance doubled against poisoned targets" is not implemented; Quills
  share SpellFamilyFlags[2] 131072 with Corrosive Shot [MD-21; ADR 0034]. The 806974 effect 1 DUMMY stays a separate
  observation of `rev_20260921_40` [MD-24].
- Horn of Coordination 800087 has the same TargetA 56 party shape as Horn of Perseverance and needs its own claim
  measurement; the green flowers cast on themselves only [MD-10]. A single named predicate for "CoA raid group" would
  remove a triple literal, and raid damage reduction group 2000185 sits outside the group range [MD-7].
- Skullpiercer 501720 does not consume Instinctual Combatant charges: off-rank for a level-60 player (501721 is the
  rank), not a defect lead [MD-10]. Accelerated Toxins 707700 has no code or SQL reference [MD-6]. Verdant Quiver 803747
  (section 7) [MD-4, MD-5].
- `HandleAscensionPercentEventProc` reads an integer amount as a percent for every aura-354 user, so a percent spellmod
  truncates the same way for them [MD-8].
- Witch Hunter O-17 rested on a weapon branch of the tooltip model that may not hold on this client; if the Ranger
  render confirms per-level terms on every arm, tell the owner. 172 other uncapped area-aura spells are an observation
  for the owner [MD-16].
- Freedom: target-count modifiers (`SPELL_AURA_MOD_MAX_AFFECTED_TARGETS`, `SPELLMOD_MAX_TARGETS`) are ignored by the
  recipient hook; mask-based modifiers were not scanned [MD-19].
- Poison Quiver: live applications often tick about every 2.4 s, up to 7 ticks in one 15 s application; Toxishot 681293
  has 0 events in 186 logs [MD-17].
- Dust Toss: melee and ranged special attacks of a holder still meet the 60% clamp (`Unit.cpp:3784`) and spells keep the
  1% hit floor (`Unit.cpp:4039-4041`); both unmeasured. If a later entry measures special attacks at about 60%, that is
  a second fix note [`flow/tool17/mentor-decision.md`; ADR 0038].
- Claim 288 (Dreamflower trigger set): live shows a flower after the opening Quick Shot, which the trigger set leaves
  out [MD-20; DEC 04:03]. Claim 315: 18.7 yd derived against 10 yd (section 2.3).
- Claims 136, 202, 316: "(8 sec vs players)" on 136 was never labelled; claim 202 "Auto attacks" was measured on Auto
  Shot only; claim 316 is a partial claim held at status 2 [`flow/mentor-label-drops.md`]. Claim 398 had the same
  missing non-dagger arm as claim 405 and was fixed under ADR 0037 [MD-23, MD-24].
- First Incendiary Shot of a scenario damages no enemy (pre-existing, cause not looked for) [DEC 2026-11-28
  N38/N39/N41].
- Backstep's cast-time read: ADR 0024's count of 0 Skullpiercers within 3 s of 16 Backsteps is a reach observation, not
  a cast-time one [MD-13].
- Claim 22 may take the `575836 stack_lasts_one` and `stack_ends_one` labels at no extra run cost; not done [M-r39
  section 4].

## 9. Verdict archive and finishing steps

### 9.1 This class

Guide 9.9 requires an archive of the `compare` outputs of both runs of the final merged pair (`verdicts.json`,
`report.md`, `alerts.tsv`, the manifests) with the build id passed to `compare --build`, and the two verify_all stamps,
committed under the class's ADR folder when the size allows or kept at a stable path. The class ADR folder's `README.md`
names the location. The cycle wrote it to `c2/archive` (PAIRCFG key `archive`), inside the gitignored P; mentor M-r43-3
ordered it packed and committed if 5 MB or less. The owner then answered Q-r43-1 with usb (2026-11-29): the archives
stay off the repository, and `git rm` removed the six files and the `.gitattributes` rule in a later commit (the blobs
stay in this branch's history, so a squash merge is what keeps them out of `main`).

- Archive: `ranger-final01-verdict-set.tar.zst` (658314 bytes, sha256
  `ac1839c72ba76a759dc2edf5465b665017e0993ef04ef91a8c15c25592abfcc9`), build
  `b1a13351cd1bffee157efc4eb83c500ba404e9fb8ec17890ddb318e8060b19f0`, stamps `20261129-134126` and `20261129-142334`,
  generation commit `bd589ce4f7`. It holds both compare outputs, both coverage audits, the status files, both verify_all
  `report.json`, the manifest, the ledger and class file at `bd589ce4f7` and `BUILD.txt`. Packed with
  `tar --sort=name --owner=0 --group=0 --numeric-owner` and `zstd -19`.
- Reruns: `ranger-final01-reruns.tar.zst` (469280 bytes, sha256
  `4bd63236ba70e86195d679683454171ad6eeea97062beb847a06633ce333f656`, `zstd -19 --long=27`, read by plain `zstd -d`),
  the separate "reruns" folder M-r44 section 5 asks for: the five 57-scenario rerun compares and the two claim 21
  compares, their verify_all `report.json`, run and compare logs, selected scenario lists, both generation manifests,
  the ledgers at `21f9126e7e` and `b749006909`, and `BUILD-reruns.txt`.
- Owner-answer round: `ranger-final01-reruns2.tar.zst` (990950 bytes, sha256
  `d7da6eb7e8ca81e8dac7e390198133d38a003a7b0f6c139816fac5f1da458a39`; `tar --sort=name --mtime='2026-11-29 00:00:00Z'
  --owner=0 --group=0 --numeric-owner | zstd -19`). Folder `reruns2/`: `b2/` (the five B2 compares, their verify_all
  `report.json`, run and compare logs, `selected.txt`, `selection.json`, the generation manifest at `e10d8ef1a9`, the
  per-label judge table and the B2 report), `runs262/` (the two claim 262 compares, same layout, manifest at
  `bec881f94a`), the ledgers and class files at `e10d8ef1a9` and `bec881f94a`, `retally2/` (status files, checkpoint,
  `cycle.json`, `decisions.json`), `record-b2.md` and `BUILD.txt` with build B2
  `bd38d6ef143539545c9b4a3c0958a645583485e0719afc1ff7a7fd4be678847d`. The raw gameplay results stay out (503 MB per
  run); the single-run re-audit command in `BUILD.txt` was run on one B2 and one claim 262 compare, exit 0.
- Location (Q-r43-1, usb): the owner's USB coa-resources drive, folder `conformance-archives/ranger/` (path relative
  to the drive root; the owner copies it himself and the mount path is his). The comfort copy is
  `~/coa-resources/conformance-archives/ranger/` on the workstation: the three archives and their `.sha256` files (the
  first two checked with `sha256sum -c`, both OK, and byte-identical to the files removed from the repository; the
  third written there directly). The `.sha256` files hold
  the archive digests. A re-audit needs the server DBC set whose Spell.dbc sha256 starts `4e4ed9ba`
  (`profile.require_server_sha` refuses verdicts of another set).
- Re-audit command for a later rule change (guide 9.9), from `apps/coa-gameplay-test/conformance/` after
  `zstd -dc <file> | tar -x` of both archives in one directory `<dir>`:

  ```
  python -B conformance.py audit --class 21 --clauses <dir>/archive/ledger/ranger_clauses.json \
      --results <dir>/archive/final01-cmp-<stamp> --manifest <dir>/archive/manifest.json \
      --build b1a13351cd1bffee157efc4eb83c500ba404e9fb8ec17890ddb318e8060b19f0 --out <file>
  python -B conformance.py audit --class 21 --clauses <dir>/reruns/ledger-b749006909/ranger_clauses.json \
      --base-results <dir>/archive/final01-cmp-<stamp> \
      --results <dir>/reruns/flips/cmp-<stamp> <dir>/reruns/claim21/cmp-<stamp> \
      --manifest <dir>/reruns/claim21/manifest.json \
      --build b1a13351cd1bffee157efc4eb83c500ba404e9fb8ec17890ddb318e8060b19f0 --out <file>
  ```

  The first re-audits one pair run, the second the whole record. Both were run once on the unpacked archives, exit 0:
  one pair run read 419 claims, 389 behaviour, 12 data, 18 unproven; the pair run with one run of each rerun on top
  (`cmp-20261129-150934`, `cmp-20261129-152904`) read 392 behaviour, 11 data, 16 unproven, 0 labels disagreeing. Those
  are audit evidence counts, not statuses; the statuses come from the tally and the rulings.
- Class 21 is in `FINISHED_CLASSES` and `GENERATIONS` (`all`) of `CONF/snapshots.py`, and its digest file
  `snapshots/ranger.json` is committed with the count of record (ADR 0590): `80b5fcac2b` (2137 files), refreshed in
  `af4e06eb5b` (2241 files: 2240 scenario files and the manifest). `snapshots.py check` passed for classes 13, 14, 15,
  19, 21, 23, 25 and 27 on both trees.

### 9.2 Lost verdict archives of the finished classes (notice to the owner, non-blocking)

The re-auditable verdict sets of the finished classes are no longer on this machine [M-r38 sections 1 and 4]:

- `docs/adr/conformance/necromancer/README.md:67-82` places the Necromancer set (cycle 17, runs `20261114-071744` and
  `-074148`, commit `05eaf69df6`) in `.agents/plans/class-conformance-necromancer/archive/necromancer-final15/` and in
  the `coa-batch-archive` tarballs. Neither path exists on this machine (a search of `~`, `/srv` and `/mnt` for
  `necromancer-final*` and `*batch-archive*` found only memory notes). `05eaf69df6` is not a Git object here
  (squash-merged as `86d9ec0f27`, #12319).
- The ADR folders of the other finished classes carry no verdict-set pointer: Cultist and Felsworn have no README; Sun
  Cleric and Witch Doctor have an ADR index only; Witch Hunter has `rulings.md` only.
- `CONF/snapshots/<class>.json` hold digests of generated files only. They prove a generation is unchanged and say
  nothing about verdicts.

Effects: `conformance.py diff` against a count of record could not be run for any finished class (section 3.3); the T6
re-audit of finished classes with the new compare path was not possible; no shared engine change can be diffed against a
record until the owner restores the sets. M-r38 used the ledgers of the finished classes as the only in-repo record.
Asked of the owner: restore the archives, or declare the Ranger archive of 9.1 the first set the guide's rule can rely
on. The Ranger set is kept on the owner's USB drive and the workstation comfort copy (section 9.1), so it is the first
set the 9.9 re-audit can rely on; the question about the lost sets stays open.

### 9.3 Checklist before publication

- Class-end pair finished, flips settled by focused reruns, owner answers applied and rerun five times on build B2:
  count of record 397 / 21 / 0 / 1 / 0 (statuses 1 to 5), 419 of 419, no claim without a final status (section 2.1).
- Source stage: last `VERIFY ALL: PASSED` on 7ae7e494dd, `--stages source --base c090eb19f7`, 76 passed, 0 failed
  (verify-all 20261129-154846). **Owed on the final head**, alone with `TMPDIR` on disk: `--stages source --base
  origin/main`, with the eight snapshot checks and the `Spell.h` `conformance_reruns` lines answered by section 3.3.
- Codestyle owed: `codestyle-cpp.py` on `Spell.h` and the three Ranger C++ files of the round
  (`AscensionRangerAssault.cpp`, `AscensionRangerScaling.cpp`, `AscensionRangerSecondary.cpp`), `codestyle-sql.py
  --files` on `rev_20261129_02` to `_05`. At 7ae7e494dd both reported "Everything looks good" on the 13 C++ and 13 SQL
  files changed since c090eb19f7.
- `VERIFY ALL` lines and the stages that ran: section 3 (pair and M-r44 reruns `INCOMPLETE`, gameplay only, every
  scenario passed; the five B2 reruns `PASSED`; the two claim 262 reruns `INCOMPLETE`, 12 passed). Only `PASSED` is a
  pass, and only for what ran.
- M-r38 condition 2 re-checked at `af4e06eb5b` (section 3.3); re-check if the head moves.
- Verdict archives are not in the diff: the owner copies `~/coa-resources/conformance-archives/ranger/` (now three
  archives) to his USB drive (Q-r43-1); the PR body notes that the blobs added by `80b5fcac2b` stay in this branch's
  history (squash merge keeps them out of `main`).
- PR carries the `sql-change-authorized` label request for the 17 SQL files; the PR description follows
  `.agents/skills/coa-development/references/pr-description.md` and quotes the `Spell.h` diff and the
  `SetSpellSchoolMask` grep (section 3.3).
- Owner page: the source moves the 14 answered cards to `settled` and shows the count of record; republish only after
  asking the owner and checking the database answer count (a republish loses answers kept only in page memory).
- After the Ranger record: the N-r1-1 DBC refresh (M-r45 section 7).
- Publication (push, PR) needs the owner's go.

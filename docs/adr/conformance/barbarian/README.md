# Barbarian conformance ADRs

The Barbarian's (class 12) own conformance decisions: its fixes, its ledger corrections and its class-scoped method
choices. They are numbered inside this folder from 0001, cited as "Barbarian ADR 00NN" (in JSON strings without a
link), and never renumbered once published. Numbers 0022 to 0024 are unused: they were reserved for lane F9, which
needed only 0020 and 0021. Decisions that bind every class stay in `docs/adr/` with the shared numbers
([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)); this branch adds shared tool ADRs 1632
to 1652, renumbered from their provisional numbers just before merge (section 14.4 of the guide).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-barbarian-base-spells-in-extra-spells.md) | Barbarian base spells in extra_spells | accepted; data |
| [0002](0002-barbarian-weapon-sets.md) | Barbarian weapon sets | accepted; data |
| [0003](0003-barbarian-outrage-extension-budget.md) | Barbarian Outrage extension budget | accepted; server fix F-bb-2 (Q-bb-1 A) |
| [0004](0004-barbarian-body-builder-size.md) | Barbarian Body Builder size | accepted; server fix F-bb-3 (Q-bb-2 B) |
| [0005](0005-barbarian-born-in-blood-heal-follows-its-tooltip.md) | Barbarian Born in Blood heal follows its tooltip | accepted; server fix F-bb-4 (Q-bb-4 A) |
| [0006](0006-barbarian-unified-rage-and-raging-spirit-carriers.md) | Barbarian Unified Rage and Raging Spirit carriers | accepted; server fix F-bb-5 |
| [0007](0007-barbarian-skull-smash-player-duration.md) | Barbarian Skull Smash lasts 8 seconds against players | accepted; server fix F-bb-6, shared engine file |
| [0008](0008-barbarian-savage-and-hunting-for-sport-carriers.md) | Barbarian Savage and Hunting for Sport carriers | accepted; server fixes F-bb-7, F-bb-8 |
| [0009](0009-barbarian-skull-smash-bleed-removal-needs-plugging-the-hole.md) | Skull Smash removes bleeds only with Plugging the Hole | accepted; server fix F-bb-9 |
| [0010](0010-barbarian-ancestral-keg-drink-ends-on-entering-combat.md) | The Ancestral Keg drink ends when the drinker enters combat | accepted; server fix F-bb-10 |
| [0011](0011-barbarian-ancestral-roar-grants-a-fill-level-stack.md) | Ancestral Roar grants a Fill Level stack to a Barbarian with Fill Level | accepted; server fix F-bb-11 |
| [0012](0012-barbarian-born-in-blood-keeps-its-tick-rhythm-on-a-re-grant.md) | Born in Blood keeps its tick rhythm when it is re-granted | accepted; server fix F-bb-12 |
| [0013](0013-barbarian-ancestors-fury-gives-its-frost-critical-strike-chance.md) | Ancestor's Fury gives Unbridled Rage its Frost critical strike chance | accepted; server fix F-bb-13 (Q-bb-8 A) |
| [0014](0014-barbarian-to-the-bone-raises-magic-damage-taken.md) | To The Bone raises the Magic damage its target takes by 2% | accepted; server fix F-bb-14 (Q-bb-9 A) |
| [0015](0015-barbarian-weapon-strikes-add-flat-damage-after-weapon-percent.md) | Barbarian weapon strikes add their flat damage after the weapon percent | accepted; server fix F-bb-15 (Q-bb-10 A) |
| [0016](0016-barbarian-frozen-tankard-stun-makes-its-target-frozen.md) | Frozen Tankard's stun makes its target Frozen | accepted; server fix F-bb-16 |
| [0017](0017-barbarian-utter-devastation-removes-movement-impairing-effects.md) | Utter Devastation removes snares and roots when it is granted | accepted; server fix F-bb-17 |
| [0018](0018-barbarian-fill-level-takes-its-talents-per-stack-modifiers.md) | Fill Level takes its talents' per-stack modifiers | accepted; server fix F-bb-18 |
| [0019](0019-barbarian-no-survivors-lengthens-barbed-spears-healing-debuff.md) | No Survivors lengthens Barbed Spear's healing debuff | accepted; server fix F-bb-19 |
| [0020](0020-barbarian-senjins-guidance-raises-javelin-toss-critical-strike-chance.md) | Sen'jin's Guidance raises Javelin Toss's critical strike chance | accepted; server fix F-bb-20 |
| [0021](0021-barbarian-honor-the-ancestors-heals-the-honored-ancestor.md) | Honor the Ancestors heals the Honored Ancestor | accepted; server fix F-bb-21 |
| [0025](0025-barbarian-brutal-form-lets-born-in-blood-heal-critically.md) | Brutal Form lets Born in Blood heal critically | accepted; server fix F-bb-22 |
| [0026](0026-barbarian-makgora-reads-fresh-health-states.md) | Mak'Gora challenges by the target's current health states | accepted; server fix F-bb-23 |
| [0027](0027-barbarian-ledger-corrections-before-the-class-end-count.md) | Barbarian ledger corrections and splits before the class-end count | accepted; ledger corrections, no server change |
| [0028](0028-barbarian-live-parity-fixes.md) | Barbarian live-parity fixes for Honored Ancestor, Ale of The God-King, Clanlord's Totem, Frozen Tankard, and Decapitate | accepted; server fixes, shared `Unit.cpp` and pending world SQL |

## Count of record

379 clauses in the ledger, 384 claims after the split of row 180 (Brutal Spirit 706653) into six declared claims:
**384 final, status 1 = 384**, status 2 to 5 = 0, none left without a final status. The final audit of both pair runs
with every layer reads 379 claims, 379 behaviour, 0 data, 0 unproven, 0 tool gaps pending, no label disagreeing
across runs, and 10 `not_measured` labels that belong to no claim (below).

Source of the count. The class-end pair was generated at `37409a60d8` on base `8c9f01a522` and run on one worldserver
build, sha256 `21b6612b5773b3ca184544d0cc112086d445e6509b4ab3dd5e4919adeabb25d8` (`21b6612b`, server commit
`b332246f46`): runs 20261208-021309 and 20261208-022039, both `VERIFY ALL: FAILED` with 2,845 of 2,846 scenarios
passed (the failed one in each run is a 573228 Decapitate entry, "set_health_pct cannot raise health"; both rows were
re-timed and proven 5 of 5 in lot Z). The pair was not run a second time ("one full pair per class"). The count is the
pair audited with `compare --build 21b6612b` and layered focused proves, last layer winning:

| Step | Result |
|---|---|
| Pair, 2 runs, `37409a60d8` | 370 of 379 final; 9 not final: 89, 93, 95, 180, 226, 292, 296, 298, 375 |
| Lot Z, proves on the pair build | 376 of 379; 93 and 95 wait for F-bb-23, 180 for an audit rule |
| I-10, F-bb-23 merged, proves on the final build `c982b645` | 378 of 379; the Mak'Gora family 45 of 45 and its regression 5 of 5 |
| Lot Y, row 180 as six declared claims, proves on `c982b645` | **384 of 384** (7 labels ok in 2 runs) |
| Class end, two labels resized, proves x5 on `7cbb81d7` | 384 of 384, no label disagreeing |

The resize: `707760 behaviour_hit_ratio brutal_swing_crit` and `712468 behaviour_hit_ratio bloodshed_low` read
`insufficient_trials` in 1 of 5 runs of the pair-build proves, so they take the largest `sized_trials` of those runs
(211 parts of 50 swings, 4 parts of 88 casts;
[ADR 0027](0027-barbarian-ledger-corrections-before-the-class-end-count.md)). At those sizes both are ok 5 of 5.

Builds. `c982b645` is the final build of head `7880bbe8e9`, which holds the last server change (F-bb-23). `7cbb81d7` was
built by the finished-class long rerun at head `049bb348af`; every commit after `7880bbe8e9` changes the class file or
the ledger only, so it is the same code under a new binary hash.

Class 12 is registered in `FINISHED_CLASSES` and `GENERATIONS` of `apps/coa-gameplay-test/conformance/snapshots.py`
with its digest file `snapshots/barbarian.json` (2,938 generated files: 2,937 scenarios plus `manifest.json`;
ADR 0590).

## Re-auditable verdict set

The set (guide 9.9) is not in the repository (312 MB, 275 files). It is archived on the workstation in
`~/Projects/coa-conformance-records/barbarian-20261208-37409a60d8/` (`SHA256SUMS`, `MANIFEST.md` lists every file,
`BUILD.txt` the builds). It holds both pair `compare` outputs (`barbarian-all/` run 1, `barbarian-run2/`), the same runs
re-judged with the lot Z class file (`lot-z/cmp2-<stamp>`), every layer of focused proves (`layers/`, `layers-i10/`,
`layers-y/`, `layers-final/`), the layered verdicts, the audits and tallies of each step (`audit*/`, `status*/`), the
manifests, the verify-all stamps of the pair and of every prove, the class file and ledger at each step, the tally
inputs, `status/cost.json` and three re-audit scripts. Nothing in its `records.json` names it yet.

A re-audit needs the server DBC set whose `Spell.dbc` sha256 starts `4e4ed9ba` and a checkout of this branch at or
after `36afa8a0c7`:

```
python3 -B ~/Projects/coa-conformance-records/barbarian-20261208-37409a60d8/reaudit-final.py \
    <repository checkout> <output directory> [y|final]
```

Stage `final` (the default) prints `384 {'1': 384} final 384` and both audits at 379 behaviour with no label
disagreeing; stage `y` reproduces the lot Y count, where the two resized labels still disagree. Checked on 2026-12-08
from the archive: stage `y` equals the lot Y audit and all 384 of its tally rows.

Records map: no `barbarian/all` entry exists yet. Which compare output is the count of record is the owner's call
(ADR 1438, owner question O-4); `barbarian-all/` is the single-run compare output of the pair.

## Server fixes

Each fix has its ADR in the table above and a regression in the class file or a gameplay scenario.

- F-bb-2 (ADR 0003, owner Q-bb-1 A, `Fixes #13547`): Outrage's critical extensions draw on a 10 s budget (20 s with
  Bloodthirsty) added to its base duration, as live logs show (75 applications: 20 s, 30 s with Bloodthirsty).
- F-bb-3 (ADR 0004, owner Q-bb-2 B): Body Builder increases size by 7%, its text and DBC value.
- F-bb-4 (ADR 0005, owner Q-bb-4 A, `Refs #14478`): Born in Blood heals the displayed 5 plus 5% of attack power per
  tick.
- F-bb-5 (ADR 0006): Unified Rage raises Ancestral Combat's chance.
- F-bb-6 (ADR 0007): Skull Smash 560532 disorients players for 8 seconds. `GetDiminishingReturnsLimitDuration` in
  `SpellMgr.cpp` names the spell (family 18): a shared engine file, so the finished-class rerun below applies.
- F-bb-7 and F-bb-8 (ADR 0008, `Fixes #14185` on F-bb-8): Savage raises critical damage and Hunting for Sport ignores
  20% armor during Unbridled Rage.
- F-bb-9 (ADR 0009): Skull Smash removes bleeds only with Plugging the Hole.
- F-bb-10 (ADR 0010): the Ancestral Keg drink ends when the drinker enters combat.
- F-bb-11 (ADR 0011): Ancestral Roar grants a Fill Level stack with Fill Level.
- F-bb-12 (ADR 0012): Born in Blood keeps its tick rhythm when it is re-granted.
- F-bb-13 to F-bb-15 (ADRs 0013 to 0015, owner Q-bb-8 A, Q-bb-9 A, Q-bb-10 A): Ancestor's Fury Frost critical strike
  chance, To The Bone +2% Magic damage taken, weapon strikes add their flat damage after the weapon percent (8
  families).
- F-bb-16 to F-bb-19 (ADRs 0016 to 0019): Frozen Tankard's stun makes its target Frozen, Utter Devastation removes
  snares and roots, Fill Level takes its talents' per-stack modifiers, No Survivors lengthens Barbed Spear's healing
  debuff.
- F-bb-20 (ADR 0020): Sen'jin's Guidance raises Javelin Toss's critical strike chance.
- F-bb-21 (ADR 0021): Honor the Ancestors heals the Honored Ancestor and shares 30% of the full heal taken.
- F-bb-22 (ADR 0025): Brutal Form lets Born in Blood heal critically.
- F-bb-23 (ADR 0026): Mak'Gora refreshes the target's health states before its challenge cast.
- Client texts (SQL `rev_20261207_02_barbarian_client_texts.sql`, 14 rows): "Agilty" corrected to "Agility" in seven
  texts (300857, 300882 to 300887; Q-bb-5 A), 30% Strength written in Ancestral Trauma 560446 (Q-bb-6 B), and the rank
  1 sentence for Maiming Spear ranks 2 to 7 (807976, 806888 to 806892; Q-bb-11 A). The SQL needs the maintainer's
  `sql-change-authorized` PR label.
- Test action: `clear_diminishing` in `CoAGameplayTest.cpp` (ADR 1647), read only by the harness.

## Owner rulings applied

From the owner's answers of 2026-12-07 (questionnaire page): Q-bb-1 A (Outrage follows live: the 10 s are the added
extension), Q-bb-2 B (Body Builder 7%), Q-bb-3 A (Relentless keeps 10 Energy, no change), Q-bb-4 A (Born in Blood
follows its tooltip), Q-bb-5 A (Agility text), Q-bb-6 B (Ancestral Trauma keeps 0.3 x Strength, its text says 30%),
Q-bb-7 A (the flat -500 ms global cooldown reduction stays), Q-bb-8 A, Q-bb-9 A, Q-bb-10 A, Q-bb-11 A (Maiming Spear
ranks 2 to 7 text, no damage change). Q-bb-1 to Q-bb-11 are all answered.

## Tool extensions

The class needed 21 shared tool ADRs; every finished class regenerates byte-identical (the snapshot digests of the
source stage):

- 1632 to 1637: aura amounts only on aura effects and the Energy fill for percent costs, dummy distance on trigger
  entries, the next-swing cast in `hit_ratio` and `metric_delta`, percent Energy costs from base Energy alone, caster
  health on swing phases.
- 1638 to 1643 (tool lane TL-A): untokened weapon flat effect points, ranged attack power stat slope, gameobject use by
  an ally player, the heal sample of `power_term_direction`, the `regen_tick_ratio` kind, an enemy cast before the
  trigger.
- 1644 to 1648: a loot count promised by smashing something open, enemy power in `metric_delta`, prime casts of
  `cooldown_reset_rate`, `debuff_resist_rate` clearing diminishing returns (the `clear_diminishing` action), an enemy
  kill in `metric_delta`.
- 1649 to 1652: summoned pet health, dummy distance in `power_term_direction`, `hit_ratio` clearing the target's
  diminishing returns, the `attack_power_arms` recast.

No tool gap is pending: the audit's `tool_gaps_pending` is 0.

## Rerun of the finished classes

Because the branch touches an engine file (`SpellMgr.cpp`, F-bb-6), the long rerun ran on head `049bb348af` inside
`coa-verify-env`: `conformance.py rerun --records records.json` (a copy of the workstation records map), the 16
generations of the 15 finished classes, 44,107 cases, 0 failed, 9,149 s (2 h 32 min, started 2026-12-08 05:03 CET).
`rerun.json` states `review`: `clean` for `templar-stack`, `no_record` for knight_of_xoroth, starcaller and
venomancer (the map has no entry for them), `review` for the twelve other generations, with 476 unintended labels in
all.

The review (working record `rerun/report.md`, `labels.tsv`) found no regression lead from this branch. The branch's
server diff touches only Barbarian files, the Skull Smash line of `SpellMgr.cpp` (gated on 560532, family 18), the test
action and one SQL file; no label's spell id appears in it, and 560532 appears in no label. The records were taken at
`538faa963f`, 90 `origin/main` commits before the branch base, and the drift comes from main:

- 47 critical-damage labels follow #14653 (`499fccabff`, the critical damage bonus scaling).
- 16 labels are in the records' own noisy list (flags x5 summary).
- Flaky in a focused 5x rerun: reaper 500434 `below_35`, primalist 805919 `next_attack_consumes`, and felsworn 552213
  `drain_1` / `up_front`.
- Stable 5 of 5, so real drift against the record, none reaching this branch: ranger 301066, 301249, 520621; reaper
  500483, 567532, 573053, 573071; primalist 806583; witch_hunter 92093, 520277, 503681; witch_doctor 501136; templar
  572769 `cast_condition` (allowed 0 to 22, alert 5 of 5); sun_cleric 804057 `shooter_ranged` (unmeasured 5 of 5).
  Leads on main, not proven here: #14940 (ranged casts and haste), #14972 and #15029 (Witch Hunter), `a08b4ecde5`
  (`Unit.cpp`).
- The other 384 labels are mostly single-roll moves of 0.5 to 10% that keep their status; they were not rerun.
  Deterministic spell-data changes (cultist 704885 e0, necromancer 707881 e1 and 704528 e0, felsworn 707844 e2) are
  not in this branch's diff.

Two Pyromancer builds (06:32 and 06:39, separate build directories) overlapped the run. The flaky and stable labels
above were rerun 5 times before they were classified; the 384 others were not.

## Observations not fixed

- Row 107, Drunken Frenzy 572799: `ancestor_physical` reads +13.25% against the stated +15%, inside the band, ok in 2
  runs.
- Row 180, Brutal Spirit 706653: its SpellClassMask also reaches 705387 (Spirit of Savagery, a twin of 707775 with no
  ledger entry; the #4757 scenarios barbarian-audit-2542 and 3084 test it while players get 707775) and 782801 (Spear
  Shards, not a Spirit spell). Neither is measured.
- Ale of The God-King: the server casts 805785 God-King's Might at every rank, while live logged a rank helper (for
  example 573065); the DBC helpers' 0.571 bonus multiplier is unused (mentor M-14).
- `power_term_direction` ignores unknown entry keys silently (O-m11-3; `dummy_distance` was ignored before ADR 1650).
  A refusal of unknown keys would have caught it.
- F-bb-22: the tooltip of Brutal Form names no statistic for the critical heal; the melee critical strike chance is
  the mentor's reading (aura 286 on a non-ranged spell uses the melee attack type).
- F-bb-23: a critical strike that takes an enemy from above to below 20% now challenges it, as the proc gate already
  decided; before, the stale health state refused that cast. No scenario covers this crossing.
- Mak'Gora history: `makgora_absorb` read 0 in both runs of one author batch and 1,623 in five later runs (cause then
  unknown); the class-end pair lost the challenge after a forced critical Smash in 25 of 48 copies under load. Lane
  F11 traced it to `SPELL_FAILED_TARGET_AURASTATE` from a stale health state (ADR 0026); after the fix: 240 of 240
  under load, the diagnostic 48 of 48, and the Mak'Gora family 45 of 45 on the final build.
- Row 375, Crusher 807875: the reset is read on the Crush chain head 500915 (precedent 803817), because the kind cannot
  recast Crush 501009: 20.77% and 19.89% in the 18% to 22% band.
- Ten `not_measured` labels, all on no claim: the `effect_value e0 #0` readbacks of Ancestral Roar 500918 and its
  ranks 501057 to 501065 have a manifest entry and no scenario.
- The record base of the finished-class rerun predates the branch base by 90 main commits, so its drifts mix main
  changes with noise; the stable ones listed above belong in the PR as main-side observations.

## Cost

`conformance.py cost`, window from 2026-12-07 08:00 UTC, written at the class-end pair launch (2026-12-08 02:39 CET):
91 agents, 2,618.0 agent-minutes, 1,481.6 M input tokens of which 1,455.2 M cache reads, 6.34 M output tokens.

| Role | Agents | Input (M) | Cache read (M) | Output (M) | Agent-minutes |
|---|---:|---:|---:|---:|---:|
| author | 54 | 944.6 | 927.1 | 3.72 | 1,904.1 |
| integrator | 13 | 79.2 | 77.4 | 0.43 | 130.7 |
| read-only | 15 | 282.4 | 277.4 | 1.57 | 335.1 |
| fix | 9 | 175.4 | 173.3 | 0.62 | 248.1 |
| controller session | 0 | 110.3 | 109.4 | 0.33 | not applicable |

Not recorded: the agents launched after the pair (lane F11, lots Z and Y, the integrations, the finished-class rerun,
this class-end commit) and the Gemini children of the Antigravity provider (outside Claude transcripts). Dollar cost
is not computed.

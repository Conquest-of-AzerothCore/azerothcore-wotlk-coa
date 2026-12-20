# Tinker conformance ADRs

The Tinker's (class 28) own conformance decisions: its fixes, its ledger corrections and its class-scoped method
choices. They are numbered inside this folder from 0001, cited as "Tinker ADR 00NN" (in JSON strings without a link),
and never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared numbers
([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)); this branch adds shared tool ADRs
1560 to 1587 and 1590 to 1610 with provisional numbers (section 14.4 of the guide renumbers them just before merge).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-tinker-base-spells-in-extra-spells.md) | Tinker base spells in extra_spells | accepted; data |
| [0002](0002-tinker-weapon-sets.md) | Tinker weapon sets | accepted; data |
| [0003](0003-tinker-molten-grenade-tick-coefficient.md) | Tinker Molten Grenade coefficients over three ticks | accepted; server fix F-tk-1 |
| [0004](0004-tinker-invention-heal-range.md) | Tinker My Greatest Invention heal without a minimum range | accepted; server fix F-tk-2 |
| [0005](0005-tinker-shield-beacon-field-reach.md) | Tinker beacon force fields reach their stated radius | accepted; server fix F-tk-3 |
| [0006](0006-tinker-innate-brilliance-drain-level-points.md) | Tinker Innate Brilliance drain counts its per-level points once | accepted; server fix F-tk-4 |
| [0007](0007-tinker-heavy-spider-bomb-slow-instant.md) | Tinker Heavy Spider Bomb slow is instant like its explosion | accepted; server fix F-tk-5 |
| [0008](0008-tinker-tracer-explosion-single-level-scaling.md) | Tinker Tracer explosion applies the level curve once | accepted; server fix F-tk-6 |
| [0009](0009-tinker-deathball-line-from-the-caster.md) | Tinker Deathball line starts at the caster | accepted; server fix F-tk-7 |
| [0010](0010-tinker-module-one-per-ally.md) | Tinker Modules: one Module of a Tinker per ally, kinds may coexist on different allies | accepted; server fix F-tk-8 (Q-tk-4 B) |
| [0011](0011-tinker-aether-tracer-proc-per-gatling-round.md) | Tinker Aether and Tracer Augmentations proc on each Gatling Gun round | accepted; server fix F-tk-9, SQL (Q-tk-5 B) |
| [0012](0012-tinker-overclocked-smash-cast-by-pet.md) | Tinker Overclocked Smash is cast by the pet, like Hardwired Haymaker | accepted; server fix F-tk-10, SQL (Q-tk-6 B) |
| [0013](0013-tinker-defibrillate-dead-allies-only.md) | Tinker Defibrillate fills its 5 slots with dead allies only | accepted; server fix F-tk-11 (Q-tk-7 A) |
| [0014](0014-tinker-pick-lock-level-bonus.md) | Tinker Pick Lock keeps its level bonus like Smash Lock and Melt Lock | accepted; server fix F-tk-12 (Q-tk-10 A), shared engine file |
| [0015](0015-tinker-client-texts-owner-rulings-1.md) | Tinker client texts aligned to the owner rulings of 2026-12-06 | accepted; client text only, SQL (X1) |
| [0016](0016-tinker-ledger-corrections.md) | Tinker ledger corrections and splits before the class-end count | accepted; ledger corrections, no server change |
| [0017](0017-tinker-mechanics-demolition-live-parity.md) | Tinker Mechanics and Demolition live parity fixes | accepted; server fixes, `Unit.cpp` Tier 1 |

## Count of record

442 claims in 457 ledger rows, 444 claim parts after the splits of claims 66 and 437: **444 final: status 1 = 441,
status 2 = 2 (66.1, 92.0), status 3 = 1 (437.1)**, status 4 = 0, status 5 = 0, none left without a final status. Status
2 is carried by owner rulings Q-tk-12 (66.1, the turret's health pool) and Q-tk-9 A (92.0, Strength Bionics follows
the cast time); status 3 by proven impossibility M-9-1 (437.1, "8 sec vs players",
[ADR 0016](0016-tinker-ledger-corrections.md)).
The text mismatch of claim 63 (Q-tk-13b, Engine Augmentation 503569 against the 504749 description) is a note in
`decisions.json`, not a ruling; claim 63 is status 1 on its behaviour reads.

Source of the count: one worldserver build holds it, sha256
`d5a8e40bd7d135a3cc4366100e6eeec346fcd6ad84199c03460fa2d219f5e1f4` (`d5a8e40b`), each part judged with `compare
--build` on it. The class-end pair was generated at `3346ee7f4d` on base `716054a1a1` (the `origin/main` revision
merged into the branch): run 20261206-170917 ended `VERIFY ALL: INCOMPLETE` (exit 3, 2,821 scenarios passed) and run
20261206-172523 ended `VERIFY ALL: FAILED` (2,820 passed, 1 failed: claim 43, `500249` event-delay-bomb-delay, the
bomb debuff resisted without spell penetration 823764). The pair was not run a second time ("one full pair per
class"); the count is the pair re-audited with the class file and ledger at `12b87936af` plus focused proves on the
same build: flips x5 (`500249`, `803074`, `704449`, 18 scenarios), new entries x2 (L-END7), and `803074 mine_targets`
x5 after ADR 1610. The layered audit (`conformance.py audit --base-results <pair compare> --results <proves>`) gives
442 claims, 439 behaviour, 1 data, 2 unproven (66 and 437, ruled), 0 labels disagreeing, and the tally (`tally.py`,
rulings applied) gives 444 of 444.

| Step | Result |
|---|---|
| Pair, 2 runs, `3346ee7f4d` | tally 433 of 444 final, 11 not final: flips 43, 365, 212; unproven in both runs 129, 184, 426; data in both runs 166, 179, 366, 373, 375 |
| I-25, merges and proves on the pair build | 443 of 444 final; claim 366 (`803074 mine_targets`, 2 of 5) not final |
| I-26, ADR 1610 and `mine_targets` x5 | **444 of 444 final** |

Class 28 is registered in `FINISHED_CLASSES` and `GENERATIONS` of `apps/coa-gameplay-test/conformance/snapshots.py`
with its digest file `snapshots/tinker.json` (2,826 generated files: 2,825 scenarios plus `manifest.json`; ADR 0590).

## Re-auditable verdict set

The set (guide 9.9) is not in the repository: its manifests are 12 to 14 MB each. It is archived on the workstation in
`~/Projects/coa-conformance-records/tinker-20261206-3346ee7f4d/` (79 MB, 90 files, `SHA256SUMS`, `MANIFEST.md` lists
every file). It holds both pair `compare` outputs (`tinker-all/` run 1, `tinker-run2/`; `verdicts.json`, `report.md`,
`alerts.tsv`, `questions.md`), the same runs re-judged with the final class file (`recompare/`), the focused proves
(`layers/`), the layered outputs, the audits, the three manifests, both verify_all stamps and the stamp of every prove
run, the ledger and class file at `12b87936af`, the tally inputs and result, `status/cost.json`, and `reaudit.py`.
Nothing in `records.json` names it yet.

A re-audit needs the server DBC set whose `Spell.dbc` sha256 starts `4e4ed9ba` (`profile.require_server_sha` refuses
verdicts from another set) and a checkout at or after `12b87936af`:

```
python3 -B ~/Projects/coa-conformance-records/tinker-20261206-3346ee7f4d/reaudit.py \
    <repository checkout> <output directory>
```

It reruns the audit of both runs and the tally and prints `444 {'1': 441, '2': 2, '3': 1} record 0 final 444`. Checked
on 2026-12-06 from the archive: the audits' figures and all 444 rows equal the archived ones.

Records map: `tinker/all` is added to `records.json` only after the PR merges and the owner has chosen which compare
output is the count of record (ADR 1438, owner question O-4); `tinker-all/` is the single-run compare output of the
pair.

## Server fixes

Each fix has its ADR in the table above, a regression in the class file and, for C++ changes, a code review
(`review/r1-report.md` of the working record: approve, no Critical or Important finding, six Minor, three applied
in lane F9).

- F-tk-1 to F-tk-5 (ADR 0003 to 0007): Molten Grenade coefficients over three ticks, My Greatest Invention heal range,
  beacon force fields, Innate Brilliance drain per-level points, Heavy Spider Bomb slow.
- F-tk-6 (ADR 0008): the Tracer explosion applied the level curve twice (`AscensionScalingBaseData.h` lists 653247).
- F-tk-7 (ADR 0009): Deathball's line starts at the caster.
- F-tk-8 (ADR 0010, owner Q-tk-4 B): one Module of a Tinker per ally.
- F-tk-9 (ADR 0011, owner Q-tk-5 B, SQL `rev_20261206_10`): Aether and Tracer Augmentations proc on each Gatling Gun
  round.
- F-tk-10 (ADR 0012, owner Q-tk-6 B, SQL `rev_20261206_11`): Overclocked Smash cast by the pet.
- F-tk-11 (ADR 0013, owner Q-tk-7 A, SQL `rev_20261206_12`): Defibrillate fills its slots with dead allies only.
- F-tk-12 (ADR 0014, owner Q-tk-10 A): `Spell::CanOpenLock` names Pick Lock 804154 (shared engine file; the owner
  replaced the finished-class rerun by the two targeted #6808 scenarios for this change).
- F-tk-13 (Engine Augmentation, claim 63): not applied; owner Q-tk-13b kept the +3 Scrap.
- X1 (ADR 0015, SQL `rev_20261206_20_tinker_client_texts.sql`, 7 rows): client texts of 806762, 503534 and 803799 to
  803803, lab-rendered before and after. Mechsuit 801384/803451 already render 800: no row.
- Tool hook (ADR 1605, owner Q-tk-11 yes, G-39): `OnAuraStackAmountChange` from `Aura::SetStackAmount` and
  `ModStackAmount`, read only by the harness; no gameplay effect. It touches `SpellAuras.cpp`, an engine file.
- The SQL changes need the maintainer's `sql-change-authorized` PR label.

## Owner rulings applied

From the owner's answers of 2026-12-06 (`questions/rulings-1.md` of the working record): Q-tk-1 A (Crash Site keeps
0.10 AP, text fixed), Q-tk-2 A (I'm The Creator Now keeps 20, text aligned), Q-tk-3 then Q-tk-3b A (Overload keeps
30/30, no change), Q-tk-4 B, Q-tk-5 B, Q-tk-6 B, Q-tk-7 A, Q-tk-8 A (Armor Mechsuit 800 and Shield Beacon 760 kept,
texts fixed now), Q-tk-9 A, Q-tk-10 A, Q-tk-11 yes, Q-tk-12 (keep the server, text unchanged, status 2), Q-tk-13b
(keep +3 Scrap).

## Rerun of the finished classes

Because the branch touches engine files (`SpellAuras.cpp`, `Spell.cpp`), the long rerun ran on the final head
`12b87936af` inside `coa-verify-env`: `conformance.py rerun --records records.json`, 15 generations (the 14 finished
classes and `templar-stack`), 41,282 cases passed, 0 failed, 8,516 s. `rerun.json` states `review` for ten classes
(witch_doctor, felsworn, witch_hunter, templar, ranger, necromancer, cultist, sun_cleric, reaper, primalist), `clean`
for `templar-stack` and `no_record` for four (knight_of_xoroth 17, guardian 18, starcaller 26, venomancer 29: the map
has no entry for them; the map is the owner's call).

The review of the 457 listed labels (`rerun-review/report.md`) found no regression traced to the Tinker branch or to an
`origin/main` server change: 105 intended main changes, 3 main test drifts, 31 known noise, 17 statistical flips, 8
uncertain, 293 unchanged in status. The 8 uncertain labels went to a focused 5x rerun: 7 are stable `ok` 5 of 5;
felsworn `300483` `held` read `ok` 3 of 5. The diagnosis (`rerun-felsworn/report.md`) is bench randomness: Cripple
704371 is a binary shadow debuff, the dummy resists it 12% of the time (10 of 60 casts, 16.7%, none with spell
penetration 823764), and when it lands the read passed 55 of 55. The fix is proposed, not applied (finished class,
outside this change): add `[823764, 1, "caster", "caster"]` to the `phase_auras` of the `held` entry, and the same for
`gone`, where a resisted Cripple reads 0 and passes falsely. Both targeted #6808 scenarios passed on the final head
(`VERIFY ALL PASSED`, 2 of 2).

## Observations not fixed

- Claim 197, design D1: the Fire `hit_ratio` read of the penetration against a dummy holding a Fire resistance aura
  shows +3.9 and +4.4% against +6.36% expected; the server resist chance moves 12 to 6.4 at 14 stacks. The claim is
  carried by `titan_resist`, the gap is unexplained.
- `707277` and `707259 synergy_damage` are flip candidates (the turret is stunned before the casts, so reads fall
  between shots; +4.37 to +4.51% against 5%, band 3 to 7); neither flipped in the pair.
- Main-side, not this branch: Primalist `704099` expected 0.4 was overwritten to 0.375 by #14940 (the tooltip says 40%,
  the read is 0.399); Sun Cleric `804057` `shooter_ranged` is voided since #14940 changed the shooter's attack time
  (fixture `attack_time_ms` 2434.78, run reads 2105.26).

## Fixed after the class end

- Pending SQL file name order: the Piercing and Explosive `rev_179...` files run before `rev_20260907_20`, which
  resets their `PROC_ATTR_TRIGGERED_CAN_PROC` flag on a from-scratch database. `rev_20261207_00` sorts after every
  Tinker file and sets the flag on 653235 and 653237 again.
- The five value links that resolved to no label and no ledger label (`560787 effect_value #0`,
  `705846 effect_value #0`, `705846 effect_value #2`, `705846 effect_radius 705847e0 #1`, `803802 effect_value
  801256e0 #1`) are removed from the class file; the class snapshot is rewritten.
- The tooltip of the Build: Mechsuit aura 803451 read "draining -1 Scrap every 0 sec": its text prints
  `$707474q1` (the MiscValue -1 of 707474) and `$t3` (803451 Effect[2] has no amplitude). `rev_20261207_01` streams
  the Spell.dbc string with "draining 5 Scrap every sec", the drain of the suit 801384 (1 Scrap per 200 ms tick of
  its Effect[2]) and the words of the 801384 text.

## Cost

`conformance.py cost --transcripts ~/.claude/projects/<controller project> --since 2026-12-05T20:30:00+00:00` on
2026-12-06 before the finishing commits: 110 agents, 3,062.7 agent-minutes, 2,122.4 M input tokens of which
2,092.0 M cache reads, 8.46 M output tokens.

| Role | Agents | Input (M) | Cache read (M) | Output (M) | Agent-minutes |
|---|---:|---:|---:|---:|---:|
| author | 72 | 1,769.9 | 1,746.5 | 6.92 | 2,481.0 |
| integrator | 28 | 211.4 | 206.7 | 0.94 | 378.3 |
| read-only | 3 | 54.7 | 53.8 | 0.21 | 40.5 |
| fix | 7 | 86.4 | 85.0 | 0.39 | 162.9 |
| controller session | 0 | 147.5 | 146.1 | 0.34 | not applicable |

Not recorded: the Gemini children of the Antigravity provider (outside Claude transcripts), and the transcripts of
the lane worktrees `tinker-lane-f5` and `tinker-lane-t4` (their project directories hold no transcript file). The
costs of agents launched after this file was written, including the one that wrote this README, are not in it.
Dollar cost is not computed.

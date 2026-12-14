# CoA class tooltip conformance

Python 3.11+ standard library only. Tools that check, per class, that spells behave as their client tooltip says.
Expected values come from the effective client DBC set (`/srv/coa/server-data/dbc`), never from server code.

## Quick start

```sh
cd apps/coa-gameplay-test/conformance
python3 -B conformance.py generate --class 19 --out DIR [--spell ID ...] [--passive ID ...] [--proc AURA ...] \
  [--trigger AURA ...] [--behaviour SPELL ...] [--target-gate SPELL ...] [--learned-hit SPELL ...] \
  [--stack [--passes N]] [--controls]
python -B ../../../tools/verify_all.py --stages gameplay --scenario DIR/scenarios/*.json
python3 -B conformance.py compare --manifest DIR/manifest.json --results .cache/verify-all/STAMP [--out OUT] \
  [--build BUILD]
```

`generate` writes the scenarios and a manifest for one class (or a `--spell`/`--passive`/`--proc`/`--trigger`
subset); the gameplay stage of `verify_all.py` runs them; `compare` judges the results against the manifest and
writes `alerts.tsv`, `report.md`, `verdicts.json` and `questions.md`. Full command reference, output files and
flags: [Generate and compare](docs/generate-and-compare.md).

## A full class run

`--stack` selects only the talent stack, so a class takes two manifests. From this directory, with `W` the
worktree:

```sh
python3 -B conformance.py generate --class 19 --out $W/.cache/conformance/templar
python3 -B conformance.py generate --class 19 --stack --out $W/.cache/conformance/templar/stack
python -B $W/tools/verify_all.py --stages gameplay --scenario $W/.cache/conformance/templar/scenarios/*.json
python -B $W/tools/verify_all.py --stages gameplay --scenario $W/.cache/conformance/templar/stack/scenarios/*.json
python3 -B conformance.py compare --manifest $W/.cache/conformance/templar/manifest.json \
  --results $W/.cache/verify-all/STAMP --out OUT
python3 -B conformance.py compare --manifest $W/.cache/conformance/templar/stack/manifest.json \
  --results $W/.cache/verify-all/STACK_STAMP --out OUT/stack
```

The runs end `INCOMPLETE` (exploratory scenarios leave the gameplay stage `unavailable` even when every scenario
passes); the gameplay line of the run gives the passed/failed counts. Keep the outputs outside Git
(`.agents/plans/class-conformance/<class>/`). Past run sizes, timings and fix-round history:
[Generate and compare § A full class run](docs/generate-and-compare.md#a-full-class-run).

## Rerun of the finished classes

One command reruns every finished class of `snapshots.py` (`FINISHED_CLASSES`, every generation of `GENERATIONS`)
in one `verify_all.py` invocation and judges each generation against its count of record (ADR 1437):

```sh
python3 -B conformance.py rerun [--class N]... [--records FILE] [--out DIR] [--gameplay-jobs N] \
  [--gameplay-db-workers N] [--settings FILE] [--tool-jobs N] [--short [--generated DIR]]
```

`--class` narrows the selection (an unfinished class is refused); `--short` and `--generated` are described under
[Short rerun](#short-rerun). `--out` must be new or empty; it defaults to
`<worktree>/.cache/conformance/rerun/<UTC YYYYmmdd-HHMMSS>`. `--gameplay-jobs` defaults to 2; `--gameplay-db-workers`
and `--settings` are passed to `verify_all.py`. The command always passes `--gameplay-cpu-spread`, which starts each
simulated worldserver pinned to one L3 cache group and pins nothing on a CPU with a single L3 (see
`docs/coa/verification.md`, Several simulated servers); `rerun.json` `gameplay` records `cpu_spread` and each
server's `cpu_affinity`. `--tool-jobs` runs that many `generate` commands at once, then that many `compare` commands
(default: the number of selected generations, at most half the CPU count; `1` runs them one after the other). Each
writes only under its own `--out` directory and log; `rerun.json` keeps the entries in selection order, the
`generate` and `compare` phases are the wall time of the whole stage, and a failing `generate` starts no new one and
stops the run naming the first failing generation in selection order.

The records map is a JSON object from `<class_name>/<generation>` to the compare output directory of its count of
record, relative paths resolved against the map's folder:

```json
{"templar/all": "records/templar-all", "templar/stack": "records/templar-stack"}
```

The shared map for every finished class is `records.json` of
[coa-conformance-records](https://github.com/Conquest-of-AzerothCore/coa-conformance-records) (ADR 1632); clone it,
pull it before a rerun and pass `--records <clone>/records.json`.

The map and the checkout can list different finished generations. A key the checkout does not list yet (a class
finished after the checkout's base) makes every rerun refuse with `records name no finished generation`, even with
`--class`: merge `origin/main` into the branch, or use the records commit from before that generation was added
(`git -C <clone> log --oneline -- records.json` shows the commit that added each one; `git -C <clone> worktree add
<dir> <commit>^` checks out its parent) and pass that `records.json`. A finished generation the map lacks reports
`no_record` in a long rerun, and `--short` refuses it unless `--class` leaves it out.

Every key must name a finished generation and every directory must hold `verdicts.json`; otherwise the command
refuses before generating anything.

The command generates every selected generation, refuses two generations sharing a scenario key, runs
`verify_all.py --stages build,gameplay` once on all their scenarios, then runs `compare` per generation with the
run's worldserver sha256 and diffs it against the record (no intended spells). Output tree under `--out`:

| Path | Content |
|---|---|
| `generated/<class_name>-<generation>/` | the manifest and scenarios |
| `scenarios.txt` | the `@` list file given to `verify_all.py` |
| `verify-all/` | the `verify_all.py` output (`report.json`, `gameplay/`) |
| `compare/<class_name>-<generation>/` | the compare output and, with a record, `impact.md` |
| `logs/` | `generate-<name>.log`, `verify.log`, `compare-<name>.log` |
| `rerun.json` | wall time per phase, cases, minutes per 1,000 cases, gameplay settings, machine load, entries |

Each generation ends in one state, the first that applies: `error` (compare failed, scenario drift, or a record the
diff refuses), `incomplete` (failed or missing cases), `no_record` (no entry in the map), `review` (unintended listed
changes against the record), `clean`. The run ends `failed` (exit 2) on a generate or verify stop, an `error`
generation or an interrupt; `review` (exit 1) when a generation is not `clean`; else `clean` (exit 0). Batch
failures (`failures` in `gameplay.json`, such as a worldserver that failed to start or stop, or a failed database
cleanup) make every otherwise clean generation `incomplete`; the usual `VERIFY ALL: INCOMPLETE` of an
exploratory-only run does not. A `verify_all.py` run without a gameplay result stops before `compare`. `rerun.json`
is written on a stop or an interrupt once generation starts; a refusal before that (bad selection, records or
`--out`) exits 2 without it.

## Short rerun

A short rerun runs the same generated scenarios with about 1,500 trials per screened rate family, more for proc
families stating less than 15%, instead of the long form's thousands (ADR 1438). `rerun --short` is the per-PR
regression screen for Tier 2 cross-class changes under Rule 14.5 (`docs/coa/class-conformance.md`, ADR 1705), but is
never a count of record (class-end runs still use the long form for that class). `--class N --short` screens one class.
`short.py` plans it from a generated manifest, `screen.py` judges it, and `rerun --short` runs it:

```sh
python3 -B conformance.py rerun --short --records FILE [--class N]... [--generated DIR] [--out DIR] \
  [--gameplay-jobs N] [--gameplay-db-workers N] [--settings FILE] [--tool-jobs N]
```

`--records` must name a count of record for every selected generation; otherwise the command runs nothing, writes no
`rerun.json` and exits 2 with one line on stderr, the generations without a record sorted: `rerun: --short needs a
count of record for every selected generation; none for felsworn/all, primalist/all: add each to the --records map as
a compare/<class_name>-<generation> directory of a long rerun (rerun without --short), or select only generations
that have one with --class`.

`--generated DIR` (only with `--short`) runs the scenarios of `DIR/<class_name>-<generation>/manifest.json`, for
example the `generated/` folder of an earlier rerun, instead of generating; a selected generation without its manifest
there is refused before anything runs. Every compare directory of a short rerun and of its confirmation receives a
`.short-rerun` marker before its compare starts. A record directory holding that marker or `screen.md` (written by
short reruns before the marker), or under `confirm/compare/`, is refused as a record, with or without `--short`.

- **Rate family**: the entries with a scenario file that carry one rate label (`proc_rate`, or `behaviour_hit_ratio`
  with a model `rate`), in manifest order. One part's trials are `part_attempts` x `procs.attempt_trials` (strikers of
  an avoided proc, else `trials_per_attempt`) for a proc, or `trials` (casts per arm) for a hit ratio. A proc family
  finds its class-file entry by label: the one non-delta, non-status entry whose `procs.entry_proc_label` equals the
  family's label.
- **Budget** `SHORT_BUDGET` = 1500: kept parts = round-half-up(1500 / part trials), at least 1, at least 2 for a pooled
  hit ratio with two parts or more, at most the parts. Whole parts, the first ones: part 1 holds the baseline and
  control arms.
- **Budget by chance** (owner decision, 2026-12-01, sized by detection power): a proc family stating a chance p
  below 15% (`chance_pct` / 100, the rate the judge compares against, modifiers included) has a scaled target
  `short.chance_target` = ceil(1500 x ((1 - p) / p) / (0.85 / 0.15)) trials (2,383 at 10%, 3,045 at 8%, 5,030 at
  5%), the count at which an unbanded 20% relative drop keeps the power it has at 15%. `short.family_target` computes
  with `short.drop_detection`, the judge's own rule (Wilson 99%, then `compare.banded_rate` for a banded model; a
  `most_procs_per_trigger` model is judged without the band), the chance that one short run flags a 20% relative
  drop on the kept parts of the 1,500 budget (the rounding above) and on those of the scaled target (the fewest whole
  parts reaching it, ceil(target / part trials)). The family takes the scaled target when it flags the drop more
  often there (`scaled_by_chance`) and keeps 1,500 otherwise (`no_power_gain`: at 5% the band absorbs the drop at the
  scaled target, 27.5% at 1,892 trials against 5.4% at 5,676). A banded family keeping 10 parts or more at either
  budget is judged by the between-part t interval (`compare.between_part_judgement`), which the power function does
  not model: it keeps 1,500 (`power_not_modelled`) and no figure is recorded for that budget. A chosen scaled target
  reaching the family's long trial count keeps the family long (`chance_budget`). Families at 15% or more and rate
  hit ratios keep 1,500 and the rounding above.
- **Families that stay long**, first match: `no_proc_entry` and `ambiguous_trials` (no or several class-file entries
  carry the label), `missing_parts` (fewer entries than `parts`), `shared_entries` (an entry holds a check other than
  the rate's and `proc_energize_amount`), `miss_exclusion` (proc model with `miss_exclusion`), `small_delta` (hit
  ratio with 0 < |`expected_delta`| <= 2.0), `chance_budget` (the chosen chance target reaches the long trial count),
  `within_budget` (the kept parts are all the parts).
- **Block**: `short.short_manifest` drops the later parts of the screened families and adds `short_rerun` =
  {`budget`, `families` (label: `check`, `parts`, `kept`, `part_trials`, `target` (the chosen trials),
  `target_reason` (`null`, `scaled_by_chance`, `no_power_gain` or `power_not_modelled`), `scaled_target`,
  `power_at_budget`, `power_at_scaled` (4 decimals; `null` at 15% or more, for a hit ratio, or where the power is not
  modelled), `kept_trials`, `keys` of the kept parts), `unchanged` (label: reason)}; the kept entries are unchanged.
  `short.confirm_manifest` keeps every part of named families.
- **Judge**: `compare` passes the manifest through `short.scaled_manifest`. Without the block it is judged as before;
  with it, a screened family's models read `parts` = kept and its proc `minimum_trials` = max(1, minimum x kept //
  parts), without the `residual` key (banded 99% intervals, not the long form's residual z).
- **Screen**: `screen.screen_verdicts` matches record and short verdicts of each screened family on (label, check)
  and flags it, first match: `cases` (a kept part failed or is missing), `one_side`, `alert` (short `alert`, record
  not), `void` (short status outside `screen.SHORT_QUIET`, {`ok`, `measured`} for a proc, {`ok`,
  `insufficient_trials`} for a hit ratio, and different from the record's), `shift` or `shift_not_judged`
  (`screen.shifted`: a hit ratio always, against the hypot of the two `detail.bonus.half` half-widths; a proc only
  when its record is outside the quiet set, through `diff.significance`); otherwise `quiet`. Other labels are diffed
  as in the long rerun; a linked label referencing a screened label is compared on its own status.
  `screen.write_screen` writes `screen.md`, which is updated with the final confirmation results.
- **Confirmation**: a flagged family's long form runs once from fresh data. `screen.confirmation` returns
  `not_judged` when a part failed or is missing, `confirmed` when one of the family's labels is on one side only,
  changes status or moved (`shifted` for a hit ratio, `diff.significance` otherwise), else `not_confirmed`. A
  confirmation without a verdict of the family's labels is `not_judged`, never `not_confirmed`. Each family falls in
  one category (`screen.category`): `nothing_flagged` or its confirmation; nothing reads as cleared.

The command generates (unless `--generated`), writes each short manifest, runs `verify_all.py` once on every
generation's short scenarios, compares each generation on its short manifest and screens it against its record. When
families are flagged, it writes their long-form manifests and runs one more `verify_all.py` on every part of every
flagged family, from the same generated files, then compares each generation with flags and judges each flagged
family on that fresh run against the record. A confirmation run on another worldserver build stops the command.
Output tree under `--out`, in addition to the long rerun's:

| Path | Content |
|---|---|
| `short/<class_name>-<generation>/manifest.json` | the short manifest run and compared |
| `compare/<class_name>-<generation>/screen.md` | each screened family: parts, trials, statuses, reason, confirmation |
| `compare/<class_name>-<generation>/impact.md` | the other labels, diffed against the record |
| `confirm/scenarios.txt`, `confirm/<class_name>-<generation>/manifest.json` | the confirmation list and manifests |
| `confirm/verify-all/`, `confirm/compare/<class_name>-<generation>/` | the confirmation run and its compare outputs |
| `logs/confirm-verify.log`, `logs/compare-confirm-<name>.log` | the confirmation logs |

Every rate family of the selected generations falls in exactly one category: `nothing flagged`, `flagged and
confirmed`, `flagged and not confirmed` (split into statistical flags, case failures and void checks), `could not be
judged` (the confirmation's parts failed or are missing, the confirmation stopped or found no verdict of the family,
or a compare failed; a generation whose short compare ended in `error` counts every screened family here), or `not
screened (long form run instead)`. A generation's state, first match: `error`; `incomplete` (failed or missing cases
outside the screened families, a family flagged for `cases` whatever its confirmation, a family that could not be
judged, or batch failures of the short run, or of the confirmation run for a generation it confirmed); `review` (an
unintended listed change of another label, or a confirmed family); `clean`. Its `failed_cases` and `missing` count
keys outside the screened families. Exits are the long rerun's: 0 `CLEAN` when every generation is clean,
statistical flags and void checks not confirmed included; 1 `REVIEW`; 2 `FAILED` on an `error` generation or a stop.
Printed, in this order, each on one console line (wrapped here). Measured, run W (Necromancer, unchanged code,
`--class 23 --short`, 2026-12-01), copied from its console log, the output directory shortened to `<out>`:

```text
necromancer-all: review (2176 scenarios, 22 unintended, 0 missing; 26 screened, 1 flagged: 0 confirmed,
  1 not confirmed, 0 could not be judged; 1 not screened)
note: necromancer-all 300958 behaviour_hit_ratio frozen_crit_rate: void check not reproduced in the long form
SHORT: 27 rate families: 25 nothing flagged, 0 flagged and confirmed, 1 flagged and not confirmed (0 case failures,
  1 void checks), 0 could not be judged, 1 not screened (long form run instead); confirmation 260 cases
reason: necromancer-all review
RERUN: REVIEW <out>/rerun.json 237.078 s, 2176 cases, 0.94 min per 1000 cases
```

On unchanged code the command currently ends `RERUN: REVIEW`, exit 1, as in run W above: labels outside the screen
differ from the record as they do between two long runs. Measured: run W 22 unintended listed changes; the nine-class
run S9-1 13 to 63 per generation, plus 4 generations `incomplete` from failed cases (a lane leak of the Cultist
ritual case `804777` that predates the short rerun); the long rerun `C3` against its own records 11 to 59 per
generation it diffed (ADR 1438, Measured runs). Read the `SHORT:` line for the screen: `flagged and confirmed` is its
regression signal; then the `incomplete` generations with their `note:` lines, and `impact.md` set against the
long-vs-long noise. Exit 0 does not prove the absence of a regression (What the short rerun cannot see, item 1, below).

The time printed on the `RERUN:` line is `rerun.json` `seconds`, the whole command including the confirmation run;
`minutes_per_1000_cases` divides the main gameplay stage only by the main run's cases.

A `note:` line names each family whose flag the long form did not settle: `case failure not reproduced in the long form,
generation incomplete`, `void check not reproduced in the long form`, or `could not be judged (<why>)` with `<why>` one
of `confirmation parts failed or missing`, `confirmation stopped`, `compare error` (a compare exited non-zero or its
confirmation verdicts could not be paired), `short judgement error` (the short compare exited 0 but its verdicts could
not be judged: another class in the record, two verdicts for one pair, scenario drift), `no verdict of the family in the
confirmation run`. An `error` generation's line ends `; N screened families could not be judged (<why>); L not screened`
instead of the flag counts. The `SHORT:` line ends with `confirmation <n> cases`, or `no confirmation run` when nothing
was flagged. `rerun.json` keeps schema 1 and its keys and adds `short` (`budget`, `families`, `nothing_flagged`,
`confirmed`, `not_confirmed`, `case_failures_not_reproduced`, `void_checks_not_reproduced`, `not_judged`,
`not_screened`, and `confirm`: `null` or the confirmation run's `cases`, `seconds`, `phases`, `verify`, `gameplay`,
`machine`) and, per generation, `screen` (`screened`, `not_screened`, `families`, and `not_judged`: label to why).

What the short rerun cannot see (a weekly long rerun is planned as the net for all of them; it is not installed, so
today nothing catches them):

1. Small rate shifts. Chance that one short run flags a 20% relative drop of a proc chance (derived:
   `short.drop_detection`, exact binomial through `compare.rate_judgement` and `compare.banded_rate`, Wilson 99%, a
   record reading `ok`; it does not model the between-part t interval of a banded family keeping 10 parts or more):

   | stated chance | 1,500 trials | scaled target, no band | scaled target, banded |
   |---|---|---|---|
   | 15% | 77.6% | 77.6% (1,500) | 77.6% (1,500) |
   | 10% | 52.4% | 77.3% (2,383) | 77.3% (2,383) |
   | 8% | 36.1% | 78.5% (3,045) | 78.5% (3,045) |
   | 5% | 19.7% | 77.2% (5,030) | 8.8% (5,030): the family keeps 1,500 |
   | 5% halved to 2.5%, banded | 99.4% | | |

   About 1% of healthy families flag (1.0% at 15%, derived). 30% to 27% is flagged in about 1 run of 2 (49.0%) and
   40% to 35% in about 9 of 10 (92.4%) at 1,500 trials (derived).

   The long form is judged on every part: a banded family with a `residual` key at its residual z (3.481 in `C1`, a
   full long rerun of this tree kept outside the repository, ADR 1438),
   another banded family with 10 parts or more by the between-part t interval (not modelled), the others like the
   short run. For the 31 screened proc families of `C1` stating less than 15%, all banded, at their own trial counts
   (derived; a range covers the families whose figure the function computes):

   | chance | families (`target_reason`) | long form flags the drop | one short run, 1,500 (before) | after this rule |
   |---|---|---|---|---|
   | 10% | 7 (`scaled_by_chance`) | 99.5% to 100.0% (5 of 7) | 41.5% to 66.8% | 77.9% to 88.0% |
   | 10% | 8 (`power_not_modelled`) | 99.9% to 100.0% (3 of 8) | 52.8% to 53.7% (7 of 8) | unchanged |
   | 10% | 3, one part of 8,960 trials (`no_power_gain`) | 100.0% | 99.4% | unchanged |
   | 8% | 3 (`power_not_modelled`) | 93.3% and 96.8% (2 of 3) | 34.7% and 35.2% (2 of 3) | unchanged |
   | 6% | 1 (`power_not_modelled`) | 27.3% | 26.4% | unchanged |
   | 5% | 5 (`no_power_gain`) | 4.2% (1 of 5) | 27.2% to 27.5% | unchanged (5.2% to 5.4% at the scaled target) |
   | 5% | 4 (`power_not_modelled`) | 4.0% and 31.9% (2 of 4) | 19.1% to 20.5% (3 of 4) | unchanged |

   So at 8% and 10% the long form flags a 20% drop that one short run can miss: after this rule a scaled 10% family
   misses it in 12.0% to 22.1% of short runs, a 10% family left at 1,500 in 46.3% to 47.2%, an 8% family in 64.8% to
   65.3% (where computed). At 5% and 6% the band absorbs most of the drop in the long form too (4.0% to 31.9% where
   computed), and a short flag the long form does not repeat reads `flagged and not confirmed`. The 16
   `power_not_modelled` families (3 keep 10 parts or more at 1,500, 13 would at the scaled target) keep 1,500 until
   the between-part path is modelled. Only a long rerun catches the drifts one short run misses; the weekly one is not
   installed.
2. Rate hit ratios keep the 1,500 budget. A family stating +3.0 or +5.0 crit or hit points that breaks completely is
   caught by one short run in 66% to 99% of runs, a halved +3.0 bonus in only about 16% to 23% (review-derived,
   normal approximation); families stating +2.0 or less are not screened.
3. Anything after the kept parts: late power exhaustion, stack or charge wraparound, rare failures in later parts.
4. A proc record at the edge of its band: a conformant record is compared with the tooltip, not with itself, so a move
   from one edge of the band to the other is not flagged.
5. Crit shifts were never injected in a measurement; the crit rule's power is computed, not measured.
6. A borderline real shift that flags by chance and stays under the long form's own detection reads `flagged and not
   confirmed`, as a single long rerun would miss it.
7. Void checks and case failures that do not repeat read `not confirmed` and are named on a `note:` line; a case
   failure still leaves its generation `incomplete` (exit 1).
8. No generation without a record can be screened: refused, exit 2.
9. Families not screened (`flat_chance_rate`, `cooldown_reset_rate`, and the families that stay long) cost their full
   time.
10. It is never a count of record; its compare outputs are refused as records.
11. A linked derivative label is compared on its own status, so its flip that only mirrors a rate label reading
    `measured` is not listed; the rate label itself is screened.
12. Families with zero-hit parts can void by chance; each void costs its long form as confirmation (Necromancer
    `300958 frozen_crit_rate` in runs W and M, not in S9-1; measured).

## Method rule

No server change whose only evidence is our own check: a server fix cites the tooltip text, the Ascension logs or an
owner ruling (owner, 2026-11-11; ADR 0128). A conformance alert is a lead, not evidence. Every server-fix item of a
round uses the [server-fix brief](docs/fix-brief.md).

## Where to find what

Each topic lives in its own page under `docs/`, so an agent reads only the page it needs:

- [Class conformance guide](../../../docs/coa/class-conformance.md) — the contributor workflow for taking one class
  through tooltip → behaviour proof, and its [rulings](../../../docs/coa/class-conformance-rulings.md).
- [Class map](docs/class-map.md) — `class_map.py`, the per-spell risk map of all 21 classes that starts a class's
  work.
- [Conformance modules](docs/modules.md) — one-line responsibility of every `.py` module.
- [Class spell sets](docs/spell-sets.md) — `class_spells`, ranks, and extra (non-progression) class spells.
- [Tooltip reading](docs/tooltip-reading.md) — `$`-token parsing, level-scaled and per-level points, `$<name>`
  references.
- [Reference character](docs/reference-character.md) — the fixed character a class file measures against.
- [Value scenarios (no-combat)](docs/value-scenarios.md) — the no-combat scenario of one rank.
- [Passive effects](docs/passive-effects.md) — effect classification, overrides, conditional tooltips, modifier
  targets, phrase checks, the passive with/without scenario.
- [Max-rank hit scenarios](docs/hit-scenarios.md) — the hit/melee scenario of a spell's highest rank.
- [Proc rates](docs/proc-rates.md) — proc entries, procs per trigger (ADR 0130), the two-reading/Ascension-log fallback,
  nested proc rates, `residual_target` sizing (ADR 0781; its Wilson coverage is nominal, not exact).
- [Trigger entries](docs/trigger-entries.md) — always-on triggers, taken-hit, cooldown-delta, duration-delta
  entries.
- [Behaviour scenarios](docs/behaviour-scenarios.md) — prose-only behaviours: target count, healing ratio, aura
  spread, shield break, metric delta, health-threshold ratio, leech ratio, duration, duration ratio, duration
  refresh, amount delta, expiry pairs, Templar entries; the kinds that live in their own `kinds/<kind>.py` module and
  page (`docs/kinds/<kind>.md`, ADR 0581) and the `metric_delta` options in `metric_delta_options/<field>.py` (ADR
  0582) are indexed at its end.
- [Player observations and readings](docs/player-observations.md) — a class file's `player_observations` and
  `player_tooltip_readings` arrays.
- [Talent stack (lever map)](docs/talent-stack.md) — cumulative talent configurations, DPS levers, the owner
  fallback for an ambiguous tooltip.
- [Scaffolding a class file](docs/scaffolding.md) — `conformance.py scaffold`, what it fills in and what it
  leaves for a human.
- [Generate and compare](docs/generate-and-compare.md) — `generate`/`compare` CLI, a full class run, the impact
  report, coverage comparison, behaviour sheets, the `prove` runner, the coverage audit, bucket file, aura-354
  check and extra-spells audit (`audit`, `buckets`, `aura354`, `audit-extra`), batch samples, per-spell packets, the
  `cycle` runner of a merged pair (ADR 0655), verdict statuses, open conformance checks.
- [Server-fix brief](docs/fix-brief.md) — the method rule for server fixes and the brief template round workflows
  copy into each fix item.
- [Clause ledger and clause coverage](docs/clause-ledger.md) — `classes/<name>_clauses.json` format,
  `conformance.py ledger` (a class's first ledger), how a workstream contributes labels,
  `conformance.py coverage --clauses`, the behaviour-proven and data-conformant statuses, tool gaps and the
  `Spell.dbc` sha256 of fragments.

## Run

Tests run through `verify_all` only; the `conformance` suite of `tools/check_source.py` lists them.

```sh
python -B tools/verify_all.py --stages source --base origin/main
```

The tests that read the client DBC set are skipped when `/srv/coa/server-data/dbc` does not exist; the fixture tests
always run.

Tool tests read frozen class files from `fixtures/classes/` (`profile.load_fixture_class_file`,
`test_compare.fixture_generate`), not the live files under `classes/`, so a class author's edit does not change a
tool test (ADR 0580). Only the tests named `test_cross_class_guard_*` read every live class file on purpose. The
Necromancer fixtures (`necromancer.json`, `necromancer_clauses.json`) were frozen after the ADR citation rewrite
(ADR 0583). When a pending SQL file streams a new text for a spell of a fixture class, that spell's fixture rows
follow it in the same commit (ADR 1706).

The finished classes (Witch Doctor, Felsworn, Witch Hunter, Knight of Xoroth, Templar, Ranger, Necromancer, Cultist,
Starcaller, Sun Cleric, Primalist, Reaper, Runemaster, Stormbringer) keep the SHA-256 of every generated file in
`snapshots/<class>.json`
(ADR 0590). The `conformance` suite runs `snapshots.py check --class N` for each: it regenerates the class and names
the files that differ. It needs the DBC set, so GitHub CI skips it and the local source stage is the guard; run it
before every PR. When a difference is intended, `python -B snapshots.py write --class N` and commit the digest file
with the change. A change to a shared engine file (`Unit.cpp`, `Spell.cpp`, ...) or a shared CoA file does not change
the digests; the source stage then prints `conformance.py rerun --short` for strict-necessity triage, where Tier 2
combat changes affecting more than four finished classes require the cross-class short screen (ADR 0591, ADR 1437,
ADR 1439, ADR 1705). A changed file owned by a finished class prints an advisory `--class N --short` rerun (ADR 1439,
ADR 1705).

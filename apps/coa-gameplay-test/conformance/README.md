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
in one `verify_all.py` invocation and judges each generation against its count of record (ADR 1392):

```sh
python3 -B conformance.py rerun [--class N]... [--records FILE] [--out DIR] [--gameplay-jobs N] \
  [--gameplay-db-workers N] [--settings FILE] [--tool-jobs N]
```

`--class` narrows the selection (an unfinished class is refused). `--out` must be new or empty; it defaults to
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
generation or an interrupt; `review` (exit 1) when a generation is not `clean`; else `clean` (exit 0). A
`verify_all.py` run without a gameplay result stops before `compare`. `rerun.json` is written even on a stop or an
interrupt; a refusal before generation (bad selection, records or `--out`) exits 2 without it.

## Short rerun

A short rerun runs the same generated scenarios with about 1,500 trials per screened rate family instead of the
long form's thousands (ADR 1396). It is a regression screen, never a count of record. `short.py` plans it from a
generated manifest; the option of `rerun` that runs it comes in a later change.

- **Rate family**: the entries with a scenario file that carry one rate label (`proc_rate`, or `behaviour_hit_ratio`
  with a model `rate`), in manifest order. One part's trials are `part_attempts` x `procs.attempt_trials` (strikers of
  an avoided proc, else `trials_per_attempt`) for a proc, or `trials` (casts per arm) for a hit ratio. A proc family
  finds its class-file entry by label: the one non-delta, non-status entry whose `procs.entry_proc_label` equals the
  family's label.
- **Budget** `SHORT_BUDGET` = 1500: kept parts = round-half-up(1500 / part trials), at least 1, at least 2 for a pooled
  hit ratio with two parts or more, at most the parts. Whole parts, the first ones: part 1 holds the baseline and
  control arms.
- **Families that stay long**, first match: `no_proc_entry` and `ambiguous_trials` (no or several class-file entries
  carry the label), `missing_parts` (fewer entries than `parts`), `shared_entries` (an entry holds a check other than
  the rate's and `proc_energize_amount`), `miss_exclusion` (proc model with `miss_exclusion`), `small_delta` (hit
  ratio with 0 < |`expected_delta`| <= 2.0), `within_budget` (the kept parts are all the parts).
- **Block**: `short.short_manifest` drops the later parts of the screened families and adds `short_rerun` =
  {`budget`, `families` (label: `check`, `parts`, `kept`, `part_trials`, `keys` of the kept parts), `unchanged`
  (label: reason)}; the kept entries are unchanged. `short.confirm_manifest` keeps every part of named families.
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
  `screen.write_screen` writes `screen.md`.
- **Confirmation**: a flagged family's long form runs once from fresh data. `screen.confirmation` returns
  `not_judged` when a part failed or is missing, `confirmed` when one of the family's labels is on one side only,
  changes status or moved (`shifted` for a hit ratio, `diff.significance` otherwise), else `not_confirmed`. Each
  family falls in one category (`screen.category`): `nothing_flagged` or its confirmation; nothing reads as cleared.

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
(ADR 0583).

The finished classes (Witch Doctor, Felsworn, Witch Hunter, Templar, Ranger, Necromancer, Cultist, Sun Cleric) keep
the SHA-256 of every generated file in `snapshots/<class>.json`
(ADR 0590). The `conformance` suite runs `snapshots.py check --class N` for each: it regenerates the class and names
the files that differ. It needs the DBC set, so GitHub CI skips it and the local source stage is the guard; run it
before every PR. When a difference is intended, `python -B snapshots.py write --class N` and commit the digest file
with the change. A change to a shared engine file (`Unit.cpp`, `Spell.cpp`, ...) does not change the digests; the
source stage then prints the one `conformance.py rerun` command for every finished class (ADR 0591, ADR 1392).

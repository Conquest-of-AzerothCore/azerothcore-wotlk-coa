# ADR 1668 — `setup_only_after` refuses an expiry read and keeps `cast_in_before` inert

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-C item 1 (T-8, mentor M-9-1); shared tool change under O-12
- **Extends:** ADR 0058 (`setup_only_after`)

## Context

- The `setup_only_after` layout of `metric_delta` casts the trigger in the before phase whatever `cast_in_before`
  says and never adds the expiry steps. The validation refused neither combination.
- With `expiry_wait_ms` the expectation still names an `expired` reading, so the verdict came back with a missing
  measurement. No class file uses that combination (scan of every class file: 0 entries).
- `cast_in_before: false` with `setup_only_after` and no trigger item: 60 entries, 58 of them in other classes'
  files. Lot C met the trap on claim 249.

## Considered options

1. Honour `cast_in_before: false` under `setup_only_after`: changes 58 scenarios of other classes.
2. Refuse `cast_in_before: false` there: breaks the same 58 entries.
3. Refuse only `expiry_wait_ms` (no entry uses it); keep `cast_in_before` inert and document the shape for "no cast
   before". Chosen.

## Decision

- `setup_only_after` with `expiry_wait_ms` raises a ValueError at generation.
- `cast_in_before` stays inert under `setup_only_after`. "No cast before, setup and trigger after" is
  `gate_timing: start` + `trigger_only_after` + `setup_casts`.

## Consequences

- No scenario changes: Runemaster, Starcaller and Knight of Xoroth regenerate byte-identical.
- Tests: `test_behaviours.py` (`test_metric_delta_setup_only_after_with_an_expiry_read_is_rejected`,
  `test_metric_delta_setup_only_after_keeps_the_before_cast_when_cast_in_before_is_false`).
  Doc: `docs/behaviour-scenarios.md`, metric-delta section.

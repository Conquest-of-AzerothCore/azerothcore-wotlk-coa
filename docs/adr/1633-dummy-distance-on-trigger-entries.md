# ADR 1633 — `dummy_distance` on trigger entries

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 1, lane T-2 item 1 (mentor batch M-2, gap G-H2-1); shared tool change
  under O-12
- **Extends:** `dummy_distance` of `procs` entries (ADR 0700), trigger entries
  (`apps/coa-gameplay-test/conformance/docs/trigger-entries.md`)

## Context

- Every scenario builder of `triggers.py` placed the dummy with `creature_fixture(class_file)`, the 3 yd default of
  `values.DUMMY_DISTANCE`. A ranged trigger rank is refused there: Barbed Spear 560558 (RangeIndex 113) answered
  SPELL_FAILED_TOO_CLOSE on 293 casts of the Furious Berserker 707389 `trigger_count` prove of lot H2, which left no
  usable trial. Lot H2 worked around it with a `metric_delta` behaviour (`dummy_distance` 15).
- `procs` entries already state `dummy_distance` (`procs.proc_dummy_distance`): a number in (0, 100] yd.

## Options

1. An optional `dummy_distance` on `triggers` entries of every kind, validated as the `procs` field, passed to the
   dummy fixture of each builder and of the `duration_delta` expiry companion; refused where the scenario places a
   striker, a minion, an ally or an `away_yd` relocation beside the dummy, or no dummy at all.
2. A class-file key moving the dummy of every trigger scenario of a class: it would move melee triggers too.
3. Keep `metric_delta` workarounds for ranged triggers: no `trigger_count`, `magnitude_ratio` or `cooldown_delta`
   form for them.

## Decision

Option 1. `triggers.trigger_dummy_fixture` places the dummy at the stated distance, `triggers.with_dummy_distance`
adds "The dummy stands N yd from the caster." to the contract, and `triggers.checked_entry` refuses a distance outside
(0, 100] yd, a non-number, and the layouts it does not model (`taken_hit`, `avoided`, `minion`, `target` or
`observe_target` `ally`, `away_yd`). A builder whose scenario has no dummy refuses the field. Without the field the
builders call `creature_fixture(class_file)` as before.

## Consequences

- Measured with `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after:
  every scenario file and manifest is byte-identical (no class file states the field yet).
- The 707389 `trigger_count` entry of lot H2 with `dummy_distance` 15 generates the same scenario as its `trig1`
  prove except the dummy distance and the contract sentence.
- Unit tests: `test_trigger_dummy_distance.py`.

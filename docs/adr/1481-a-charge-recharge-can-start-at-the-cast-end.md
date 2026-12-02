# 1481. A charge recharge can start at the cast end

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01

## Context

`charge_recharge` brackets the recharge window from the first cast step: it waits `(max_charges + 1)` cast intervals,
then reads 0 charges at `recharge_ms * 0.95` and 1 charge at `recharge_ms * 1.05`. A spell with a cast time spends
its charge when the cast ends. Venomancer Alkahest 578310 ("2 Charges, 12 sec recharge", 2000 ms cast) read 0
charges at 12600 ms from the cast start in wave c5-B10, the recharge being due about 14000 ms: the kind could not
judge it, although the server is right.

## Options

- Shift every charge spell by its cast time. Rejected: every finished class's charge scenarios would move (mentor
  decision D-13 requires byte-identical regeneration), and an instant spell needs no shift.
- An opt-in key. Chosen.

## Decision

- A `charge_recharge` entry may set `charge_at_cast_end: true`. The elapsed time since the first charge was spent is
  then `(max_charges + 1) * interval - cast_time`, `cast_time` being the spell's `CastingTimeIndex` time
  (SpellCastTimes.dbc, `facts.cast_time_ms`), and the two waits before the reads shift by that time. The judge and the
  labels are unchanged; the model carries `consumed_after_ms` and the contract names the shift.
- Refused for an instant spell and for a non-boolean value.

## Consequences

- Without the key the scenario and the model are unchanged: the finished classes regenerate byte-identically.
- Venomancer: Alkahest 578310 (`578310 behaviour_charge_recharge`).
- Tests: `test_behaviours.MetricDeltaScenarioTests.test_a_charge_spent_at_cast_end_*` and
  `test_charge_at_cast_end_is_a_boolean_on_a_cast_time_spell`.

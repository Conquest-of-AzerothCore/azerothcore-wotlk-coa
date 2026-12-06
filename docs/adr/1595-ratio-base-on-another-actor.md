# ADR 1595 — The ratio_to_metric base read on another actor

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m7, lane T5 item T5-i (claim 438); shared tool change under O-12
- **Extends:** ADR 1494 and earlier `ratio_to_metric` decisions

## Context

- Claim 438: Control Mechanical 807846 "will short-circuit over time, taking $s3% of its maximum health as Nature damage
  every $t3 sec." Effect[2] is PERIODIC_DAMAGE_PERCENT (aura 89, BasePoints 1 + 1 = 2), so the stated amount is a share
  of the Mechanical's maximum health, whatever that health is.
- The harness counts damage events on the unit that cast them (the caster reads `spell_damage_total` of 807846 on the
  dummy), while `max_health` is the dummy's own read; `ratio_to_metric` read its base on the measured unit only
  (lot L-RB gaps.md).

## Considered options

1. Judge the damage against the fixture's dummy health: a constant in the entry, not a read of the unit's maximum.
2. `ratio_to_metric.actor`: read the base on a named unit right after each judged reading. Chosen.

## Decision

- `ratio_to_metric` takes `actor`, a unit id other than the measured actor, without `sum_fields` or `before_trigger`.
  The base read goes to that unit; the judged value is unchanged in form (reading over base).

## Consequences

- Claim 438 gets `807846 behaviour_metric_delta short_circuit_share` (prove i1, ok in both runs): one tick read 7500 ms
  after the cast (the 3000 ms cast, the first tick about 3000 ms later, the next at 9000 ms) over the dummy's maximum
  health is 0.02; 0 uncast.
- Entries without `actor` generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_ratio_to_metric.py` (`BaseActorTests`).

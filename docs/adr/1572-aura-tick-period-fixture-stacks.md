# ADR 1572 — `aura_tick_period` fixtures with stacks and a dummy distance

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-4-6 and designs-m4 (lane T2 item T2-h, conversion R-1); shared tool change
  under O-12
- **Extends:** the `aura_tick_period` kind

## Context

- Tinker claim 68, Flame Jets 504523: Living Flame "Deals ... Fire Damage every $504521t1 sec" is proven by data (the
  aura's amplitude read). R-1 converts it to the measured spacing of its ticks. Living Flame is applied only inside
  the Mechsuit 801384, which ejects its wearer at 0 Scrap 801816, and by Makeshift Dynamite 572888 (Hunter range;
  lot D4 saw the same range refused TOO_CLOSE at 5 yd).
- `aura_tick_period` fixtures set one stack, and its dummy always stands at 3 yd.

## Considered options

1. `metric_delta` with `phase_auras`: it reads the amplitude, not tick times.
2. A new kind: it would repeat the poll windows and the judge.
3. Optional fixture stacks and `dummy_distance` in `aura_tick_period`. Chosen.

## Decision

- A fixture is `[aura, unit]` (one stack) or `[aura, unit, stacks]` with stacks at least 1. `dummy_distance` is over
  0 and at most 40 yd. The contract names both when given.

## Consequences

- Claim 68 gets a `tick_spacing` entry.
- Entries without them generate unchanged; finished classes regenerate byte-identical.
- Tests: `kinds/test_aura_tick_period.py` `AuraTickPeriodStacksTests`.

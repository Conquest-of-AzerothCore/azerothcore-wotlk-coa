# ADR 1675 — A metric_delta reads a creature count after every setup cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-D item 5 (mentor M-13-2, claim 233); shared tool change under O-12
- **Extends:** ADR 1227 (`after_setup_reads`), the `ring_sum` option shape (an option that replaces the verdict)

## Context

- Spheres of Power 706434, claim 233 "Can only have 1 Power Sphere up at a time": a damaging hit rolls ProcChance to
  summon a Power Sphere (creature 503201) unless an unspent one exists (`FindSphere`,
  `AscensionStormbringerSphere.cpp`). The harness read `owned_creature_count` only at set times, never its maximum over
  a chain of casts, and a summon-rate comparison needs about a thousand trials per arm (lot M gap G-m-1).

## Considered options

1. A harness `max_owned_creature_count` metric: harness C++, and a second place that knows the creature.
2. A summon-rate comparison against the rate without the cap: about 1000 trials per arm.
3. An option reading the count after every setup cast and judging the maximum. Chosen (mentor M-13-2, "T-D 5").

## Decision

- `setup_count_max: {"entry", "max", "at_cap"}` reads `owned_creature_count` of `entry` on the caster after each setup
  cast of the after phase (and its `setup_wait_ms`). The verdict is `ok` when the largest read is `max` and at least
  `at_cap` reads reach it, `alert` when a read is above `max`, `unmeasured` when a read is missing or the cap was
  pressed fewer than `at_cap` times. The option replaces the verdict, so the entry states no expected value.
- The author sizes the setup casts so that an absent cap would be exceeded with a negligible residual.

## Consequences

- Absent key: unchanged scenario, model and verdict. Runemaster and Starcaller regenerate byte-identical.
- Test: `metric_delta_options/test_setup_count_max.py`. Doc: `docs/metric_delta_options/setup_count_max.md`.
- Spheres of Power `one_sphere` (60 Shocks 504634 at a dummy 28 yd away, `refill_power_after_setup_casts` so the pool
  lasts): largest read 1, 14 and 22 reads at the cap, none above: ok in both runs. Without the refill the first run read
  0 after the tenth Shock (the pool was spent), so the entry names it.

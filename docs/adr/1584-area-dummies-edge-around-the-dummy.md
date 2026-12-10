# ADR 1584 — An area_dummies edge centred on the dummy

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 item T4-e (claim 318, radius half); shared tool change under O-12
- **Extends:** ADR 1224 addendum (the `area_dummies` edge form)

## Context

- Claim 318: Upgrade! 800349 "... in an $706694a1 yd radius" (the quote is in Molten Grenade Turret 706692's
  tooltip). The Sentry Turret 50046 with 706692 casts Molten Grenade 706694 at its focus's position
  (`AscensionTinkerSummons.cpp:496-498`); 706694 is TARGET_UNIT_DEST_AREA_ENEMY with SpellRadius 14 (8 yd).
- The turret is player-controlled (`AscensionTinkerSummons.cpp:321-324`), so a target that is not player-controlled
  counts within 8 yd plus its combat reach of the cast position (`Spell.cpp:9497-9506`): 9.275 yd for a dummy of
  entry 36 (creature_model_info CombatReach 1.275).
- The edge form measured from the caster, read hits without a creature caster and required every setup cast to
  target the dummy; the grenade needs a turret summoned at the caster.

## Considered options

1. The placed form: per-dummy expected values; the grenade's hit count varies from run to run.
2. An optional edge `center: "dummy"`. Chosen.

## Decision

- `area_dummies` edge takes an optional `center` (`caster`, the default, or `dummy`). With `dummy`, `area1` and
  `area2` stand at the dummy's distance plus their planned distance, the dummy's position is read, and the verdict
  measures the distances from it.
- A centred edge needs `fields.caster_entry`, which the hits read on `area1` and `area2` then carry; it refuses
  `leeway` and does not require the setup casts to target the dummy.

## Consequences

- Claim 318 (radius) gets `706692 behaviour_metric_delta grenade_radius` (prove e1: area1 at 8.348 yd from the dummy
  struck 11 times, area2 at 10.202 yd never; ok in both runs).
- Entries without `center` generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_area_dummies_edge.py` (`AreaDummiesEdgeOnTheDummyTests`).

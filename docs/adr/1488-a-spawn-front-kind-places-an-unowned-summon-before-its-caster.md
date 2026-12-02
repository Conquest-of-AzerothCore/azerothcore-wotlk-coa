# 1488. A spawn front kind places an unowned summon before its caster

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: G-39 (no harness change needed)

## Context

Brood Trap 803525 (Venomancer, claim 402.1): "Lay a clutch of eggs in front of you". The egg 52121 is a summoner-only
TempSummon (AscensionVenomancerSummons.cpp:54-72), so `owned_creature_distance_2d` and the owned copy positions refuse
it (wave c5-B14), and `spawn_placement` judges the distance to a target, not to the caster's facing.

## Decision

A new pure-Python kind `spawn_front` (`kinds/spawn_front.py`, page `docs/kinds/spawn_front.md`) uses existing harness
reads only: `nearby_creature_count` of the entry before the cast (0, the control) and after it (exactly 1), the
caster's `position_x`, `position_y` and `position_o` before the cast, then `relocate_to_creature` onto the creature and
the position again. The judge computes the distance and the bearing from the facing: front is under 90 degrees at
`min_distance` yd or more. The evidence metric is the kind's `spawn_front_bearing`, an event row.

## Consequences

- No shared module changes; finished classes regenerate byte-identically.
- Tests: `kinds/test_spawn_front.py` (layout, front passes, behind, beside or at the feet alert, a control or second
  creature alerts, none is unmeasured, unknown fields refused).

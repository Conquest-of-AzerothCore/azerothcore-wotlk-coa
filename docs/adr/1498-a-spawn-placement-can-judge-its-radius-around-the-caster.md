# 1498. A spawn placement can judge its radius around the caster

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 1477 (spawn placement), guide 9.7

## Context

Mycelial Ring 681056 (taught by 805238): "and immediately grows 12 Mushrooms in a circle around you".
AscensionVenomancerAbilities.cpp:354-358 summons 12 Mushrooms 506018 at random points within Radius(680764) (4 yd) of
the caster. `spawn_placement` judges the radius around the dummy the trigger is cast at only (wave c5-B3).

## Decision

Opt-in `centre: "caster"` (with a radius, no kill or victim arm): the treatment reads the caster's position and every
copy must lie within the radius of it; the dummy still stands beyond the radius plus 3 yd, so a spawn at the dummy
alerts.

## Consequences

- An entry without `centre` generates byte-identically; finished classes do not move.
- Venomancer `ring_mushrooms`.
- Tests: `kinds/test_spawn_placement.py`.

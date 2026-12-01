# 0015. Miasma strikes at most eight enemies

- Status: accepted (mentor decision D-18, 2026-12-01)
- Date: 2026-12-01

## Context

Miasma 570208: "causing ... Nature Damage to $i enemies within it". `$i` is MaxAffectedTargets 8. The c5-B4 pair cast
Miasma at a dummy with eight more dummies inside its 8 yd radius: all nine held the cloud on every cast, both runs.

Cause: `DynObjAura::FillTargetMap` applies no MaxAffectedTargets, so every enemy inside a ground aura holds it.

## Options

- A Venomancer AuraScript `DoCheckAreaTarget` that admits a new target only while fewer than MaxAffectedTargets hold
  the aura (a target that already holds it stays). Chosen: class code, the pattern of Primalist Sacred Grove and the
  Necromancer Transfer Life check; the application map grows within one target pass, so the count is live.
- Apply MaxAffectedTargets in `DynObjAura::FillTargetMap`. Rejected: a shared engine rule that would move every
  class's ground auras.

## Decision

- `aura_ascension_venomancer_miasma` (`AscensionVenomancerAuras.cpp`) checks the area target as above.
- `rev_20261201_29_venomancer_miasma_target_cap.sql` binds it to 570208 in `spell_script_names` (standing SQL
  authorization O-3 for binding rows).

## Consequences

- Regression: `570208 cloud_targets behaviour_fixed_count` (7 extra dummies besides the primary, 8 extra offered).
- Which eight hold the cloud follows the order of the engine's target map (by unit address), not the distance to the
  cloud's centre; the regression counts the extra dummies of each cast that struck the primary.

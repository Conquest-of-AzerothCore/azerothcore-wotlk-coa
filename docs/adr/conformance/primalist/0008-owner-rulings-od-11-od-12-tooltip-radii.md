# 0008. Owner rulings OD-11 and OD-12: Elemental Cascade and Seismic Wave radii follow the tooltips

- Status: accepted (owner rulings OD-11 A and OD-12 A, 2026-11-29; provisional number, numbered at merge)
- Date: 2026-11-29

## Context

- Elemental Cascade 570051, "Restores ... health to allies in a $a1 yd radius around you": effect 0 targets
  `TARGET_SRC_CASTER` / `TARGET_UNIT_DEST_AREA_ALLY` (22 / 31), `RadiusIndex` 32 (12 yd), so the area centres on the
  destination instead of the caster (alert `504196 radius_12yd`).
- Seismic Wave (805462, 572873-572878), "healing ... and dealing ... Nature damage to enemies in a $a1 yd radius":
  `$a1` is effect 0's radius (`RadiusIndex` 20 = 25 yd), while the damage effect 1 uses `RadiusIndex` 13 (10 yd)
  (alert `572878 damage_radius_25yd`).

## Options

- Follow the tooltips. Chosen by the owner for both.
- Keep the DBC geometry and change the texts. Rejected by the owner.

## Decision

`primalist_secondary_metadata`: 570051 effect 0 `TargetB = TARGET_UNIT_SRC_AREA_ALLY` (30); the seven Seismic Wave
ranks' effect 1 `RadiusEntry` = effect 0's, as the Bloodmage Red Thirst metadata does.

## Consequences

Elemental Cascade heals allies within 12 yd of the Primalist; Seismic Wave damages enemies within 25 yd.

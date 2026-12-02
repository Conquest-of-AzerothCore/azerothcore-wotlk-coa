# 0012. Moonflow under Lunar Eclipse consumes Scattered Stars within its DBC radius

- Status: accepted (mentor M12-2, 2026-12-02)
- Date: 2026-12-02

## Context

Moonflow `575038` (rank of `575030`): "consumes Scattered Stars from enemies you are in combat with within
$680803a1 yds". Its Effect[1] triggers Moonflow Trigger `680803`, whose Effect[0] (TRIGGER_SPELL `572315` at
TARGET_SRC_CASTER / TARGET_UNIT_SRC_AREA_ENEMY) has radius index 23: 40 yd in SpellRadius.dbc, the value the tooltip
renders. The Starcaller script prevents the effects of `680803` and re-implements the consume in
`AscensionStarcallerAbilities.cpp` as `Nearby(player, 30)`, a literal with no data source. Combat logs carry no
positions, so live cannot measure the radius, and no live evidence contradicts 40.

A lane F pair on the pre-fix build (runs 20261202-065806 and -065843) read the `575038 radius_inside` entry (dummy
35 yd away, in combat through Light of the Naaru) at 0 damage of Scattered Star `804995` in both runs, against 73.5;
`radius_outside` (46 yd) read 0 and `star_damage` (20 yd) 74, as expected.

## Options

- Keep the literal and align the text to 30 yd.
- Read the radius from `680803` Effect[0], as other CoA scripts read their DBC radii
  (`AscensionBarbarianAbilities.cpp`, and Starcaller's own `707725` read).

## Decision

The consume radius is `sSpellMgr->AssertSpellInfo(680803)->Effects[EFFECT_0].CalcRadius(player)`. The
`IsInCombatWith` filter, which the tooltip states, stays.

## Consequences

- Moonflow under Lunar Eclipse consumes the stars of enemies in combat within 40 yd (less the combat reaches,
  through `IsWithinDistInMap`).
- Regression: class-file behaviours `575038 behaviour_metric_delta radius_inside` (35 yd, 73.5) and
  `radius_outside` (46 yd, 0), with `star_damage` (20 yd, 73.5) as the in-range control.

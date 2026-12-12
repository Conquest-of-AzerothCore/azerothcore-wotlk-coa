# 0006. Avatar of Vengeance keeps its unit target

- Status: accepted (mentor M4-2, 2026-12-02)
- Date: 2026-12-02

## Context

Avatar of Vengeance `680822`: "Transform into an Avatar of Vengeance, teleporting to your target ... If your target is
an enemy, you strike them dealing ... per $531757t2 sec for $531757d". `AscensionStarcallerAbilities.cpp` (OnSpellCast)
reads `spell->m_targets.GetUnitTarget()` to cast the teleport `531756` and, at an enemy, the strike DoT `531757`.

In Spell.dbc `680822` has `Targets` 0; Effects 0 and 1 target the caster and Effect[2] (TRIGGER_SPELL `531756`,
TargetA 25 TARGET_UNIT_TARGET_ANY) is its only unit-target effect. `AscensionStarcallerContracts.cpp` zeroes Effect[2]
(the script casts `531756` itself), so the explicit target mask rebuilt by `_InitializeExplicitTargetMask` loses
TARGET_FLAG_UNIT and `Spell::InitExplicitTargets` removes the unit target of every cast. The script then sees no
target: neither the teleport nor the strike happens.

A lane F run on the pre-fix build, dummy 20 yd away: the caster stayed 20 yd from the dummy after a real cast and
`531757` was absent from the dummy. No live log holds `531756` or `531757`.

## Options

- Restore the DBC Effect[2] (the trigger would cast `531756` a second time).
- Turn Effect[2] into an enemy-hitting dummy effect (adds hit rolls and changes effect positivity).
- Keep Effect[2] disabled and add TARGET_FLAG_UNIT to `Targets`, the mask the DBC effect produced.

## Decision

The `680822` contract adds `TARGET_FLAG_UNIT` to `Targets`. The cast keeps its unit target and the script casts the
teleport and the strike.

## Consequences

- Avatar of Vengeance teleports the caster behind its target (2 yd plus the target's bounding radius, `531756`
  TARGET_DEST_TARGET_BACK) and, at an enemy, applies `531757` (1 sec ticks, 8 sec).
- The cast now carries a unit target, so the 40 yd range of `680822` applies to it.
- Regression: class-file behaviours `680822 behaviour_metric_delta teleport` (distance to the dummy 20 before, 2.8
  after), `strike_dot` (aura 0 before, 1 after), `strike_tick` (amplitude 1000 ms) and `strike_duration` (7700 ms
  remaining 300 ms after the cast).

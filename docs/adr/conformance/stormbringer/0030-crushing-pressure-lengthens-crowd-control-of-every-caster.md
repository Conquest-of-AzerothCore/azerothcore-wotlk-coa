# 0030. Crushing Pressure lengthens the crowd control of every caster on a target in its field

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-4-4 (F-6, second half), in scope, class decision, no owner card; this is the class-end ADR M-4-4
  asked for

## Context

[ADR 0025](0025-crushing-pressure-applies-its-fields.md) puts the Crushing Pressure fields on enemies: positive
`SPELL_AURA_MECHANIC_DURATION_MOD` (aura 232) effects of family 22. With the fields alone a Net still read 19990 ms
(expected 24000), because `Unit::ModSpellDuration` keeps only negative `MECHANIC_DURATION_MOD` totals. The engine
raises durations for positive ones only for family 19, the Witch Doctor's fields (`durationMod_raised`, `Unit.cpp`).
The DBC scan of family 22 for positive aura 232 effects finds exactly 803564 (fear +15), 803567 (snare and root +20)
and 803569 (horror +15). Every carrier sits on the enemy, none on the caster.

## Options

- Add family 22 to the family-19 branch of `Unit::ModSpellDuration`: a shared engine file, which makes the long rerun
  of every finished class mandatory and links two classes through one rule.
- A class `AllSpellScript` on `ALLSPELLHOOK_ON_CALC_MAX_DURATION` that applies the same rule to family 22.

## Decision

The second option: `stormbringer_pressure_crowd_control_duration` (`AscensionStormbringerTalents.cpp`). For a negative
aura without `SPELL_ATTR7_NO_TARGET_DURATION_MOD`, on a unit holding positive family-22 `MECHANIC_DURATION_MOD`
effects for one of the aura's mechanics (1 to `MECHANIC_ENRAGED`; snare skipped when the aura also disorients), the
maximum duration is raised by the strongest such effect.

## Consequences

- Reach: the hook runs for every aura of every unit, on every caster. Any caster's negative root, snare, fear or
  horror on a target standing in a Stormbringer's field is lengthened, not only the Stormbringer's own; this is the
  family-19 rule copied into class code. It changes nothing on a unit without a positive family-22 aura-232 effect.
- Two differences from the family-19 rule, both accepted by M-4-4: the hook runs in `Aura::CalcMaxDuration`, so it also
  applies on a refresh and to auras added without a spell hit; and the raise sits inside the maximum that
  `Spell::DoSpellHitOnUnit` hands to `ApplyDiminishingToDuration`, so the PvP duration limit applies after it, whereas
  the family-19 raise applies after the limit. By reading, not measured: no PvP arm exists.
- The caster's own `SPELLMOD_DURATION` applies after the hook (`Aura::CalcMaxDuration`). The hook is registered after
  the Overload Mechanical player cap ([ADR 0014](0014-overload-mechanical-player-duration.md)), so its raise applies
  on top of that cap.
- Cost: one call per `CalcMaxDuration`, ending at the first test for a positive aura or at an empty aura-232 list.
- Scenario `stormbringer-crushing-pressure-field` (root, fear, horror, snare and a recast that keeps the bonus,
  23990 ms) and the class file's `803564` entries prove it. Commit `1e72aca4a3`.

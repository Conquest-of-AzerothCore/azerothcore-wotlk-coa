# 0008. Umbral Blade takes its attack power coefficient per rank

- Status: accepted (mentor M9-1, 2026-12-02)
- Date: 2026-12-02

## Context

Umbral Blade has five ranks: `680704` (level 15) states `$AP*0.2`, `681546`, `681547`, `681548` and `681565` (levels
25, 35, 45 and 54) state `$AP*0.22`; every rank states `$spa*0.635`. Each rank is a carrier: Effect[0]
`SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE` hands its computed value to the shared damage spell `574165` as
`SPELLVALUE_BASE_POINT0` (`SpellEffects.cpp`). The coefficients have no DBC field, so the tooltip decides (G-44); the
live logs carry no attack power.

`StarcallerCoefficients` (`AscensionStarcallerData.h`) held one row for `574165` with attack power 0.20, added in
`starcaller_scaling::ModifySpellEffectBaseValue` whatever rank triggered the hit, so ranks 2 to 5 used the rank 1
coefficient. A lane F counted pair on the pre-fix build (Scattered Star on the dummy, spell penetration 823764 and no
critical strike, +20000 attack power, spell power 0) read the rank 5 hit at 4570 and 4553 against 4938.54, and the
rank 1 hit at 4177 and 4197 against 4147.9.

## Options

- Keep the `574165` row and choose 0.20 or 0.22 from the highest learned Umbral Blade rank (a lower rank cast by a
  higher-rank player would take the wrong coefficient).
- Key the coefficients on the carriers' Effect[0] and drop the `574165` row (the carriers have no family flags, so no
  class spell modifier applies to their value).

## Decision

The `574165` row is removed. `680704` gets spell power 0.635 and attack power 0.20; `681546`, `681547`, `681548` and
`681565` get spell power 0.635 and attack power 0.22. The terms reach the hit through the base point hand-off.

## Consequences

- Ranks 2 to 5 of Umbral Blade deal 0.22 per attack power, rank 1 keeps 0.20; the spell power term stays 0.635.
- Regression: class-file behaviours `681565 behaviour_metric_delta damage_ap` (4938.54) with `680704
  behaviour_metric_delta damage_ap` (4147.9) as the rank control, and the unchanged `681565 damage_sp` (13238.5).
- The stock hand-off excess (CalcBaseValue -1, then `574165`'s own per-level term and roll, mean +29.5) is engine
  arithmetic shared by every rank and is not changed here (G-31).
- Text-align candidate: the `574165` Description repeats the rank 1 `$AP*0.2`.

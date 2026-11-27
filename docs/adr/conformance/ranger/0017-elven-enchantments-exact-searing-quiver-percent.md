# 0017. Elven Enchantments raises Searing Quiver's percent by exactly 25%

- Status: accepted (fix note N30, mentor decision M-r13-2; derived from owner rulings Q-r7-1 and Q-rg-10)
- Date: 2026-11-27

## Context

Elven Enchantments `705054` (server Spell.dbc): "Increases the damage dealt by your Searing and Poison Quivers by
$s2%." Effect[1] is aura 108 `SPELLMOD_EFFECT1` +25% on Searing Quiver `500103` (Effect[0] aura 354, 15).
`SpellEffectInfo::CalcValue` computes 15 x 1.25 = 18.75 as a float and returns `int32(value)`, so the aura stores 18.
`HandleRangerQuiverHit` (`AscensionClassMechanics.cpp`) passed that amount to `RangerSearingQuiverBasePoints` as the
percent of the shot: 18 / 15 = +20% (diag-02: +19.93% and +20.04%).

Aura 354 is a CoA type, and Searing Quiver's percent has one consumer, this Ranger function. Q-r7-1 placed the
Searing Quiver share in this function for the Ranger only (Ranger ADR 0009); Q-rg-10 keeps an engine change for
cases without global risk. Turning aura amounts into floats in the core is a global risk.

## Options

- Compute the percent as a float in the Ranger function with `Unit::ApplyEffectModifiers` on `500103`'s base, so the
  modifier set and order stay the engine's, minus the truncation.
- `ApplySpellMod(..., SPELLMOD_EFFECT1, ...)` alone: misses `SPELLMOD_ALL_EFFECTS`. Rejected (M-r13-2).
- Float aura amounts in `CalcValue`: shared engine change (G-31). Rejected.

## Decision

`HandleRangerQuiverHit` computes the percent as
`ApplyEffectModifiers(500103, EFFECT_0, float(Effects[0].CalcValue()))` (15 without a caster, 18.75 with the
talent) and `RangerSearingQuiverBasePoints` takes it as a float. The share truncation and the tuning ceil of Ranger
ADR 0009 stay in the same order. The stored `500103` amount (18) is unchanged for every other reader. No shared file
changes. The Poison Quiver half (`SPELLMOD_DOT`) is not touched.

## Consequences

- With Elven Enchantments, Fire Arrows deal 18.75% of the shot the Ranger dealt; without it, 15% as before.
- Regression `apps/coa-gameplay-test/scenarios/ranger-elven-enchantments-searing-quiver-25-percent.json`: the stored
  `500103` amount reads 15 and 18; Fire Arrows over Quick Shot lies in [0.147, 0.1505] without the talent and in
  [0.1838, 0.1882] with it (run `20261127-220726`: 0.1497 and 0.1872). The ADR 0009 regression still reads
  0.1496 and 0.1497 in the same run.
- `HandleAscensionPercentEventProc` (`SpellAuraEffects.cpp`) reads the same integer amount for the other aura-354
  users; that shared arithmetic is an owner observation, not changed here.

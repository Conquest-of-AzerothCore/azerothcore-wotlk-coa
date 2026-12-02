# 0011. Aspect of the Moonwell multiplies by its DBC amounts

- Status: accepted (mentor M10-3, 2026-12-02)
- Date: 2026-12-02

## Context

Aspect of the Moonwell `574360`: "While active, doubles the damage dealt and mana gained from consuming Scattered
Stars." Its doubling is two DBC spell modifiers: Effect[0] aura 108 `SPELLMOD_DAMAGE` +100 on Scattered Star `804995`
and Effect[1] aura 108 `SPELLMOD_EFFECT2` +100 on `804994`, whose Effect[1] is the 8% mana energize. The Starcaller
contracts turn both effects into dummies, and the code multiplied by a literal 2 instead
(`AscensionStarcallerAbilities.cpp` `factor *= 2`, `AscensionStarcaller.cpp` `HasAura(574360) ? 2 : 1`).

Moonblessed Aspects `706232`: "Increases the effectiveness of Aspects by $s1%." Effect[0] aura 108
`SPELLMOD_ALL_EFFECTS` +15% on class mask word 2 0x800, which `574360` carries (SpellFamilyFlags[2] 2048), as Aspect of
the Huntress and Aspect of the Warden do. By the DBC both +100 become +115 (owner rule: live, then DBC, then tooltip;
no live event of `706232`). The literal ignored it: a lane F pair on the pre-fix build read 148 / 146 star damage and
410 mana with the passive (expected 157.5 and 441) and a hit ratio of 1.0000 against 1.075.

## Options

- Remove the dummies and let the DBC modifiers act (the two effects would also reach `804995`/`804994` through the
  engine, alongside the script factors, and need every other script factor re-checked).
- Keep the dummies and read the factors from the effect amounts with `Amount()`, which applies `SPELLMOD_ALL_EFFECTS`
  through `SpellEffectInfo::CalcValue`.

## Decision

The dummies stay. The star damage factor is `1 + Amount(574360, EFFECT_0, player) / 100` and the mana factor
`1 + Amount(574360, EFFECT_1, player) / 100`: 2 without Moonblessed Aspects, 2.15 with it.

## Consequences

- With Moonblessed Aspects the consumed star deals 2.15 times its hit and restores 2.15 times the 8% mana.
- Regression: class-file behaviours `706232 behaviour_metric_delta moonwell_damage` (157.5: int32(73 x 2.15) = 156 or
  int32(74 x 2.15) = 159), `moonwell_mana` (441), `706232 behaviour_hit_ratio moonwell_star` (1.075), with
  `574360 aspect_damage` (147) and `aspect_mana` (410) as the controls without the passive.
- `Consume()` still hard-codes the 8% that `804994` Effect[1] carries; it reads the same value and is not changed here.

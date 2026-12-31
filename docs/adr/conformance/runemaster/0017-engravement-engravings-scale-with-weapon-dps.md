# 0017. Engravement weapon engravings scale with weapon DPS

- Status: proposed (contributor ruling of 2026-12-30, for owner review)
- Date: 2026-12-30
- Decided by: IvanU (contributor), pending the owner's confirmation in review

## Context

Players reported that Engravement Runemasters top world boss meters with 1.00-speed, one-damage cosmetic weapons.
Every direct hit, white swings included, rolls each engraving at a flat chance (Runemaster ADR 0015 and 0016), and the
engraving damage reads spell power and attack power but never the weapon. More swings therefore always win.

A simulation at item level 61-64 (Ice and Fire, one target, no raid buffs) gives the cosmetics +16% over real 2.67 and
2.33 speed weapons. On coac-logs.org, week of 2026-12-24, all content, read on 2026-12-30, Engravement has a median of
4,796 DPS (fourth of 44 specializations) from 1,178 parses, against 3,849 (sixteenth) from 272 parses the week before.

## Options

- A: scale the proc chance of white swings with weapon speed. Removes the speed advantage; not chosen.
- B: scale the engraving damage with weapon DPS: chosen, with normal weapons slightly below the current damage.

## Decision

- In Engravement (`ChrSpecs` 61) the damage of `653210` (Fire), `653217` (Ice), `653263` (Arcane) and `653272`
  (Earth) is multiplied by `0.5 + 0.5 x weapon DPS / character level`. Weapon DPS is the average of the equipped melee
  weapons, from their base damage and unhasted speed.
- The share of one half and the reference of one weapon DPS per level are balance values, not DBC values.
- Air copies a share of the triggering hit and Water follows drained mana, so both stay unchanged. Glyphic and
  Riftblade stay unchanged.
- The server departs from the tooltip formulas in Engravement. Client texts are not changed here.

## Consequences

Simulated change for Ice and Fire on one target, against the current damage with normal-speed weapons:

| Weapons | Item level 61-64 | 75-78 | 88-95 |
|---|---|---|---|
| Normal speed | -6% | 0% | +6% |
| Both 1.3 speed | +7% (was +14%) | +14% | +20% |
| Real main hand, cosmetic off hand | -12% (was +8%) | -9% | -6% |
| Two cosmetics | -21% (was +16%) | -23% | -24% |

- Fast real weapons keep their advantage at equal DPS.
- Low-level characters with weapons under one DPS per level deal less engraving damage than before.
- Regression: `RunemasterEngravingPolicyTest` (formula) and
  `apps/coa-gameplay-test/scenarios/runemaster-engraving-weapon-dps.json` (Engravement scales, Glyphic does not).

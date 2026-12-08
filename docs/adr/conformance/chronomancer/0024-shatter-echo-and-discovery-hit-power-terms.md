# 0024. Shatter Echo and the Discovery hit add their tooltip power terms in class code

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-5 (lane F28, no card), lot A2 fix note fn-a2-5
- Claims: 14 and 303 (audit rows)
- Number: provisional (cycle 2 lane LB); the integrator renumbers on a collision

## Context

Shatter Echo (six ranks, chain `804503`: `804503`, `807950`-`807953`, `572417`) reads "dealing $s2% Ranged Weapon
damage plus ${$cond($gt($spa, $sph), $m1+0+$spa*0.3, $m1+0+$sph*0.3)} Arcane damage" on every rank. The Discovery
bonus hit `806201` reads (Discovery `704197`) "${$806201m1+$spa*0.212+$spi*0.25+$RAP*0.1} Arcane Damage". Both are
`SPELL_EFFECT_NORMALIZED_WEAPON_DMG` spells: `spell_bonus_data` is read only by the spell damage and healing bonus
functions, so a row cannot carry these terms, and no class code added them. Lot A2 measured a spell power slope of
about 0 on both (alerts `572417 slope_se`, `704197 slope_discovery`).

Shatter Echo has a second effect, `SPELL_EFFECT_WEAPON_PERCENT_DAMAGE` 90, and `Spell::EffectWeaponDmg` applied that
percent to the weapon damage plus the flat bonus, so the flat part (and a power term added to it) was dealt at 90 %
while the text puts it after the weapon percent.

## Options

- A: `spell_bonus_data` rows: rejected, not read for weapon damage effects.
- B: the shape of Singularity Core damage `804437` (`AscensionChronomancerTime.cpp`): a `UnitScript` on
  `ModifySpellEffectBaseValue` adds the terms to effect 0 through `AscensionBattlegroundCombat::StatTermReader`,
  and `AscensionFlatAfterWeaponPercent` keeps the flat part out of the weapon percent. Chosen.

## Decision

- `chronomancer_weapon_power_terms`: for a Chronomancer caster, effect 0 of a Shatter Echo rank gains
  0.3 x the higher of Arcane and Holy spell power; effect 0 of `806201` gains 0.212 x Arcane spell power + 0.25 x
  Spirit + 0.1 x ranged attack power (each read at least 0).
- `chronomancer_weapon_term_contracts`: the six Shatter Echo ranks set `AscensionFlatAfterWeaponPercent`, so the
  hit is 90 % of the weapon damage plus `$m1` plus the power term, as the text says. `806201` has no weapon percent
  effect and needs no flag.

## Consequences

- Class file: `572417 slope_se` sets one Echo Fragment `804455` in both arms before its damage-done read. Every
  Shatter Echo needs and consumes one fragment, and the text raises the whole hit by `$804455s3`% (40) per fragment
  consumed (`804455` Effect[2] SPELLMOD_DAMAGE on family 28 word 2 `0x4`); the read without it gave factor 1 and an
  expectation of 600 against a measured 839.5 (coefficient 0.42 = 0.3 x 1.4). With it the factor reads 1.4.
- Measured, twice each: `572417 slope_se` +837.8 and +845.0 per hit against +840 (spell power 1000 -> 3000);
  `704197 slope_discovery` +422.7 and +421.9 against +424.
- The Shatter Echo `$m1` is now dealt in full instead of at 90 %: a damage change at power 0, as the text reads.
- The Discovery Spirit and ranged attack power terms are in the code but not measured (tool item T8).
- Reversible by removing the two scripts.

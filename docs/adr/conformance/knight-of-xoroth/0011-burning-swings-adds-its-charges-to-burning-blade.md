# 0011. Burning Swings adds its charges to Burning Blade

- Status: accepted (mentor M-8-A, 2026-12-03)
- Date: 2026-12-03

## Context

Burning Swings `707632`, claim 209: "Your Burning Blade now affects $s1 additional attacks." Spell.dbc
(`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Effect[0] aura 107 `SPELL_AURA_ADD_FLAT_MODIFIER`, MiscValue 4
(`SPELLMOD_CHARGES`), BasePoints 3 + DieSides 1 = 4, class mask word 0 = 256. Burning Blade `524920` carries
SpellFamilyFlags[0] 256 and ProcCharges 6: "Lasts for $n attacks. Lasts for 1 additional attack per Demonfire
consumed." The DBC therefore gives 6 + 4 = 10 uses, plus one per Demonfire consumed.

`aura_ascension_xoroth_lifecycle::Apply` set the uses to the constant `6 + fire` and so discarded the caster's
`SPELLMOD_CHARGES`. Lot W's prove r02 read 7 Burning Blade lines with 1 Demonfire and 9 with 3, the same with and
without Burning Swings, both runs. No live read.

A first attempt (mentor M-7-A1) used the aura's own maximum, `CalcMaxCharges() + fire`, and was reverted: the class
contract zeroes `ProcCharges` of every `XorothEvents` aura, 524920 included, so `Aura::CalcMaxCharges` starts from 0
and the arms read 1 / 3 without Burning Swings and 5 / 7 with it (lane F5 prove f5b, both runs). The 4 from Burning
Swings did apply at the engine level.

## Options

- Use the aura's own maximum (`CalcMaxCharges() + fire`): wrong while the contract zeroes `ProcCharges`.
- Keep the constant and add the maximum on top (`6 + CalcMaxCharges() + fire`): counts the base twice if the
  contract ever stops zeroing `ProcCharges`.
- Keep the constant 6 (the DBC ProcCharges the contract erases) and apply the caster's `SPELLMOD_CHARGES` to it with
  `Player::ApplySpellMod`, the call `CalcMaxCharges` itself makes.

## Decision

Start from `6 + fire`, apply `SPELLMOD_CHARGES` for 524920 through `ApplySpellMod`, and set the remaining uses to the
result (floored at 0). Without a charge modifier the value is unchanged. Only the class code changes.

## Consequences

- Burning Blade lasts 11 attacks with 1 Demonfire consumed and 13 with 3 when Burning Swings is known; 7 and 9
  without it.
- Regression: the class-file behaviours `707632 hits_df1_extra` (7 -> 11) and `hits_df3_extra` (9 -> 13), with the
  passive learned between the phases, are the treatment arms; `524920 charges_df1`, `charges_df3`, `hits_df1` and
  `hits_df3` (7 / 9) are the unchanged control arms.
- Observation, not changed: Burning Blade's siblings `681184` (2) and `524913` (5) use the same constant pattern.

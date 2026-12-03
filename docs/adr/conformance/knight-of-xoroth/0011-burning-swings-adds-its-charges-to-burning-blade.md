# 0011. Burning Swings adds its charges to Burning Blade

- Status: accepted (mentor M-7-A1, 2026-12-03)
- Date: 2026-12-03

## Context

Burning Swings `707632`, claim 209: "Your Burning Blade now affects $s1 additional attacks." Spell.dbc
(`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Effect[0] aura 107 `SPELL_AURA_ADD_FLAT_MODIFIER`, MiscValue 4
(`SPELLMOD_CHARGES`), BasePoints 3 + DieSides 1 = 4, class mask word 0 = 256. Burning Blade `524920` carries
SpellFamilyFlags[0] 256 and ProcCharges 6: "Lasts for $n attacks. Lasts for 1 additional attack per Demonfire
consumed." Its `spell_proc` row leaves Charges at 0, so `SpellMgr` loads ProcCharges (6). The DBC therefore gives
6 + 4 = 10 uses, plus one per Demonfire consumed.

`aura_ascension_xoroth_lifecycle::Apply` set the uses to the constant `6 + fire`, which discards the maximum the
aura computes itself (`Aura::CalcMaxCharges`: `spell_proc` Charges plus the caster's `SPELLMOD_CHARGES`). Lot W's
prove r02 read 7 Burning Blade lines with 1 Demonfire and 9 with 3, the same with and without Burning Swings, both
runs. No live read.

## Options

- Keep the constant and add the Burning Swings amount by id in the class code.
- Replace the constant with the aura's own maximum, so every `SPELLMOD_CHARGES` source on Burning Blade counts.

## Decision

Set the remaining uses to `CalcMaxCharges() + fire`. Without a charge modifier the maximum is 6, so the uses stay
`6 + fire`. Only the class code changes.

## Consequences

- Burning Blade lasts 11 attacks with 1 Demonfire consumed and 13 with 3 when Burning Swings is known; 7 and 9
  without it.
- Regression: the class-file behaviours `707632 hits_df1_extra` (11) and `hits_df3_extra` (13) are the treatment
  arms; `524920 charges_df1`, `charges_df3`, `hits_df1` and `hits_df3` (7 / 9) are the unchanged control arms.
- Observation, not changed: Burning Blade's siblings `681184` (2) and `524913` (5) use the same constant pattern.

# 0035. Orderly Protector resets Fabric of Time through its shipped reset spell

- Status: accepted
- Date: 2026-12-08
- Mentor ruling: M-3-2 (confirmed defect, item F35, class code)
- Claim: row 314, behaviour entries `806162 reset_forced`, `reset_zero_stacks`, `reset_charge`,
  `reset_charge_zero_stacks`, `fabric_reset_rate`

## Context

Orderly Protector `806162`: "Each stack gives you a $704482s2% chance when you cast Fabric of Time to reset its own
cooldown." (server `Spell.dbc`, sha256 `4e4ed9ba...`). The data ships the chain: `704482` effect 1 aura 107 misc 18
(`SPELLMOD_CHANCE_OF_SUCCESS`) +2 per stack on class mask word 1 `0x800`, the flags of `707602` "Orderly Protector"
(aura 42 -> `712444`, ProcChance 1, ProcFlags 0) and `712444` (effect 0 `SPELL_EFFECT_ASCENSION_RESET_COOLDOWN` of
`806299`, MiscValueB 1; effect 1 restores 1 charge of category 328). Nothing in `src/server` named `707602` or
`712444`, and `806162` only gives `704482` stacks (`AscensionChronomancerTime.cpp` `OnSpellHitResult`): the reset never
happened. Live logs hold no event of either spell (a reset is not logged).

Stack consumption: `704482` has no ProcCharges and no code or SQL removes it on a Fabric of Time cast, so the stacks
held at the cast are still there after the cast completes.

## Options

- Apply `707602` as a passive with a `spell_proc` row. Rejected: SQL is out of the lane, and its ProcChance 1 would
  add 1% at 0 stacks (the text gives 0).
- Roll in the class code on the completed cast and cast the shipped `712444`. Chosen (M-3-2).

## Decision

- `RollOrderlyReset`, called from the `chronomancer_time_casts` cast hook for a non-triggered cast of a spell that
  `704482` effect 0 names (class mask word 2 `0x100`: Fabric of Time and Timeblender's `572378`) by a caster who
  knows `806162`: the chance is the `704482` effect 1 amount (2 x the stacks held at the cast), passed through the
  talent's `SPELLMOD_CHANCE_OF_SUCCESS` (`Player::ApplySpellMod` on `806162`); on success the caster casts `712444`.
  The hook runs after `SendSpellCooldown`, so the cooldown and the spent charge exist when `712444` lands.

## Consequences

- Prove `lf-b` runs 1 and 2 (roll forced by a `+5000%` `SPELLMOD_CHANCE_OF_SUCCESS` mutant on `806162`):
  `reset_forced` 572361 cooldown 14494 ms without the talent, 0 with it at one stack, ok; `reset_zero_stacks` 14494 /
  14494 (a percent modifier leaves a 0 chance at 0), ok; `reset_charge` Timeblender's `572378` charges 1 / 1 (the
  second charge is given back) against `reset_charge_zero_stacks` 1 / 0, ok.
- The rate at 10 stacks (`806162 fabric_reset_rate`, 20 %, tool T9 `cast_target: "caster"`, ADR 1695) read 0.4016
  and 0.3962 in the I-10 pair. Cause: two `SMSG_CLEAR_COOLDOWN` of `806299` per reset, not two chances. `712444`
  has MiscValueB 1, so `ResetAscensionCooldown` (`SpellEffects.cpp`) sends one packet from
  `Player::RemoveSpellCooldown(806299, true)` and one more from `Player::RemoveCategoryCooldown(19)`, which sends one
  for every spell of category 19, `806299` included; the kind counted one reset per packet. Every one of the 24
  I-10 parts held an even packet count beyond the fixture resets (2^-24 with one packet per reset); halved, the pair
  reads 4096 and 4041 resets in 20,400 casts (0.2008, 0.1981). The chance is applied once: `806162` has
  SpellFamilyFlags 0, so `SpellInfo::IsAffected` gives the `704482` effect 1 modifier (mask word 1 `0x800`) no hold
  on it and `ApplySpellMod` leaves the 2 x stacks amount unchanged. No server change; the entry sets
  `clear_packets_per_reset` 2 (ADR 1699).
- Prove `lh-a` runs 1 and 2: `fabric_reset_rate` 3954 and 4086 resets in 20,400 casts (0.1938, 0.2003, Wilson 0.9995
  inside [0.18, 0.22]), ok; `reset_forced`, `reset_zero_stacks`, `reset_charge`, `reset_charge_zero_stacks` ok in
  both runs.

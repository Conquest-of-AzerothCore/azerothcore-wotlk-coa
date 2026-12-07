# 0008. Barbarian Savage crit damage carrier

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-4-1 (fix F-bb-7, 2026-12-07)

## Context

Savage `560441`: "Unbridled Rage now also increases your critical damage by `$s1`%." In the server Spell.dbc,
`560441` Effect[0] is a flat `SPELLMOD_EFFECT1` +10 (BasePoints 9 + 1) on class mask word 0 `8`. The only family 18
spell with that flag is the hidden aura `804338` "Unbridled Rage" (Effect[0] dummy, value 0). The last live build
applied `804338` with every cast of Unbridled Rage `801761` (combat log 2026-08-30: 168 of 168 casts); this server never
applies it, so Savage's modifier raised nothing. Conformance lot B2 measured Smash crit ratios of 0.99986 and 1.0009
against 1.05.

## Options

- A: apply `804338` with `801761` and turn its dummy Effect[0] into the crit damage aura (the DBC's own wiring). It
  would also switch on `804338` as the `ExcludeCasterAuraSpell` of Anger Issues `705188` and of `707895`, the
  `CasterAuraSpell` of nine Rancor ranks, and the class masks of `560457`, `807862` and `807968`, none of which a
  tooltip describes. Live's `804338` also lasted 10.0 s while `801761` was extended up to 15 s.
- B: let `560441` carry the crit damage itself while `801761` is active, as ADR 0006 did for Raging Spirit `707410`.

## Decision

B. `ApplyContracts` turns `560441` Effect[0] into `SPELL_AURA_MOD_CRIT_DAMAGE_BONUS` on the caster with MiscValue
`SPELL_SCHOOL_MASK_ALL` (the tooltip names no school) and no class mask; BasePoints, DieSides and MiscValueB (0) stay
the DBC's. `barbarian_scaling` sets the applied aura amount to 0 while the player lacks `801761`
(`OnAfterAuraEffectCalculateAmount`, the hook Barbaric Rage `804337` uses in the same file), and
`aura_ascension_barbarian_lifecycle` recalculates it when `801761` is applied and removed. `804338` stays unapplied and
`801761`'s three effects are untouched.

The gate sits on the applied amount, not on `SpellEffectInfo::CalcValue` (`ModifySpellEffectBaseValue`, the hook ADR
0006 used for `707410`): gating CalcValue made the spell's own value read 0 outside Unbridled Rage, against the
tooltip's `$s1` of 10 that the class conformance value check reads (measured on the first build of this fix).

## Consequences

- With Savage known and Unbridled Rage active, the crit bonus of every school grows by 10%: a melee-class crit goes from
  2.0 to 2.1 times the hit (ratio 1.05), a magic-class crit from 1.5 to 1.55. Nothing changes in any other state.
- The gain lasts as long as `801761` (tooltip), not live's fixed 10 s companion aura.
- Scenario `barbarian-savage-unbridled-rage-crit-damage` reads Smash's crit in the four states with real Unbridled
  Rage casts; the two `560441` hit-ratio behaviour entries of `classes/barbarian.json` prove the real melee crit path.
- With Spiked Weapons `705186` (SPELLMOD_CRIT_DAMAGE_BONUS +20% on Crush) also known, the engine applies the aura first
  and the spell modifier on the result: Crush `501009`'s crit reads 2320 on the 1000 base (1000 + 1000 x 1.10 x 1.20),
  recorded by the same scenario and left as the engine computes it.

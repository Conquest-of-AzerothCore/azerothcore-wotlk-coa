# 0006. Barbarian Unified Rage and Raging Spirit carriers

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-3-1 (fix F-bb-5, 2026-12-07)

## Context

Unified Rage `705212`: "Your Unbridled Rage now increases your chance to trigger Ancestral Combat by `$s1`%." In the
server Spell.dbc, `705212` Effect[0] is a flat `SPELLMOD_EFFECT2` +25 on Unbridled Rage `801761`, and `801761`
Effect[1] is a flat `SPELLMOD_CHANCE_OF_SUCCESS` +0 on Ancestral Combat `801782` (class mask word 1 `33554432`,
ProcChance 25). `Aura::CalcProcChance` applies that modifier to the proc chance, so the DBC chain gives 50% with the
talent while Unbridled Rage is active.

`ApplyContracts` rewrote `801761` Effect[1] into Raging Spirit `707410`'s cost modifier (`SPELL_AURA_ADD_PCT_MODIFIER`,
`SPELLMOD_COST`, mask `65536`, the Spirit spells), forced its value to 0 or -100 in `barbarian_scaling`, and turned
`707410` Effect[0] into a dummy. Unified Rage's +25 then had no chance modifier to raise; conformance lot A2 measured
+0.15 and +2.26 points against +25. The rewrite implements `docs/coa/barbarian-completion.md`: Raging Spirit's free
Spirit costs exist only while both Unbridled Rage and the talent are active. No document names Unified Rage.

## Options

- A: use the DBC's own Raging Spirit wiring: apply hidden aura `804889` (Effect[1] `SPELLMOD_COST` on mask `65536`)
  with `801761`, so `707410`'s native `SPELLMOD_EFFECT2` -100 reaches it. `804889` carries Dispel 9 and Mechanic 31
  (enrage) and no DBC spell links to it, so every enrage count would see a second aura.
- B: give `801761` Effect[1] back to the DBC and make `707410` Effect[0] the cost modifier itself.

## Decision

B. `ApplyContracts` keeps the DBC aura, MiscValue and class mask of `801761` Effect[1]; only its target becomes
`TARGET_UNIT_CASTER` (the DBC target 22 is not a unit target). `707410` Effect[0] becomes `SPELL_AURA_ADD_PCT_MODIFIER`,
`SPELLMOD_COST`, mask `65536`, on the caster. `barbarian_scaling` sets its value to -100 while the player has `801761`
and 0 otherwise, and `aura_ascension_barbarian_lifecycle` recalculates it when `801761` is applied and removed.
`707410` has no SpellFamilyFlags, so no class-masked modifier, Unified Rage included, reaches it.

## Consequences

- With Unified Rage known and Unbridled Rage active, `801782`'s chance modifier is +25; +0 in every other state.
- Raging Spirit's contract is unchanged: Spirit spells cost nothing only while Unbridled Rage is active and the talent
  is known, and the +30 Energy (`521240`) on the Unbridled Rage cast is untouched. Unified Rage no longer raises the
  Spirit cost by 25%.
- Learning or forgetting `707410` creates or removes the modifier, so respeccing needs no recalculation.
- Scenario `barbarian-unified-rage-ancestral-combat-chance-2567` reads both modifiers in every state with real
  Unbridled Rage casts. The 25% to 50% rate itself is claim 157's entry in the class conformance pair.

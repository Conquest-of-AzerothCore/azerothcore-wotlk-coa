# 0010. The Ancestral Keg drink ends when the drinker enters combat

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-5-4 (conditional fix F-bb-10, applied after its step 0 read, 2026-12-07)

## Context

Ancestral Keg `804748`: "Entering combat or moving while drinking from the keg will end the effect." The placed keg
(gameobject `9000118`, `Data0` `570762`, #5949) casts `570762` "Ancestral Keg" on the player who uses it. In the server
Spell.dbc, `570762` has AuraInterruptFlags 8 (`AURA_INTERRUPT_FLAG_MOVE`) and Attributes
`SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL`, which only forbids casting it in combat (`SpellInfo.cpp`); it is
SpellFamilyName 24, so the drinker can be an ally of any class. No server code named `570762`, and the engine does
nothing to auras when a unit enters combat (`Unit::AtEnterCombat` is empty).

Step 0 (build of the previous commit, scenario `barbarian-ancestral-keg-ends-on-entering-combat`): a standing drinker
holding `570762` was engaged by a creature; `combat` read 1 and the aura read 1 one second later. Confirmed defect.

Live logs (`coa-history spell 570762`): 7 applications in 4 logs; three ended at the full 30 s, the four early removals
are not preceded by any logged combat event of the drinker (movement is not logged). No live line shows a drinker
entering combat while drinking, so the expectation is the tooltip's.

## Options

- A: keep it (the drink survives combat, against the tooltip).
- B: remove `570762` when a player enters combat, through `PlayerScript::OnPlayerEnterCombat`
  (`PLAYERHOOK_ON_PLAYER_ENTER_COMBAT`), which `CombatManager` calls when a player's combat state turns on.
- C: `AURA_INTERRUPT_FLAG_TAKE_DAMAGE` on `570762`: rejected, the tooltip names combat, not damage, and a damage
  interrupt would miss combat entered without damage.

## Decision

B. `barbarian_ancestral_keg_combat` in `AscensionBarbarianCompletion.cpp` removes `570762` from the player entering
combat, with no class gate. `UnitScript::OnUnitEnterCombat` is not used: the engine calls it for creatures only, and
only players use the keg. The MOVE interrupt and the keg itself are unchanged. No SQL.

## Consequences

- A drinker who enters combat loses the keg's heal and mana aura at once; out of combat, standing still, it runs its
  30 s as before.
- Scenario `barbarian-ancestral-keg-ends-on-entering-combat` reads both: the aura stays out of combat, and is gone once
  the drinker is in combat (a creature engages and stops swinging, so no damage is involved). It is the combat half of
  claim 322 (design D-m5-7).

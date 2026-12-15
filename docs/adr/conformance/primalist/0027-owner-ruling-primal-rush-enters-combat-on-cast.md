# 0027. Owner ruling: casting Primal Rush puts the caster in combat

- Status: accepted (owner ruling 2026-12-14; provisional number, numbered at merge)
- Date: 2026-12-14

## Context

The engine starts combat only between two units: `Spell::DoSpellHitOnUnit` engages the caster with a hostile unit
it hits, and `CombatManager` keeps one reference per enemy. Primal Rush 500696-502724 cast into an empty line hits
no unit, so the caster stayed out of combat. Issue #14993 reports that on Ascension the cast always started combat;
in its video (0:30-0:45 at 1 fps) the combat icon shows from about 0:35 to 0:40.

## Options

- Flag the caster in combat after the cast and end it with the engine's combat timer. Chosen. `Unit::Update` already
  keeps a player whose `UNIT_FLAG_IN_COMBAT` is set without a combat reference in combat while `m_CombatTimer` runs.
- A CombatManager reference with no enemy. Rejected: a reference always links two units, and adding a third kind is a
  shared engine change for one spell.

## Decision

Owner ruling, 2026-12-14: casting Primal Rush puts the caster in combat even with no target hit.
`spell_ascension_primal_rush_pet` (500696 chain, Primalist players) runs `AfterCast`: when the caster has no combat
reference it sets `UNIT_FLAG_IN_COMBAT`, sets `m_CombatTimer` 1 s past the hold, and ends the hold after
`PvPCombatReference::PVP_COMBAT_TIMEOUT` (5000 ms) through `ClearInCombat` and `AtExitCombat`, so leave-combat auras,
the potion cooldown and exit hooks run as for a normal exit. A recast restarts the 5 s; an enemy hit hands combat to
the normal references.

## Consequences

- An empty Primal Rush keeps the Primalist in combat for 5 s: every `Unit::IsInCombat` check sees it in combat.
- If a real fight starts inside the hold, the enter-combat hooks (`OnPlayerEnterCombat`) do not run for it, since
  the caster is already flagged; the exit runs normally when its references end.
- Scenario `primalist-primal-rush-combat-on-cast-14993` (new). No class 31 conformance entry asserted combat state.
- The 5 s window is the engine timer; the video only bounds it at about 5 to 6 s.

## Amendment (2026-12-14, review 2)

The decision stands; its mechanics are corrected and completed.

- The hold arms only for a cast that selected no enemy. Primal Rush is a delayed spell (Speed 100), but
  `Spell::HandleLaunchPhase` runs in `Spell::_cast` before `AfterCast` and calls `SetInCombatWith` for every selected
  non-friendly target (Primal Rush has neither `SPELL_ATTR1_NO_THREAT` nor `SPELL_ATTR3_SUPPRESS_TARGET_PROCS`), so a
  rush at an enemy already holds a combat reference, entered through the normal path, when the script checks.
- A fight that starts inside the hold now enters combat normally. `CombatManager::UpdateOwnerCombatState` also runs
  its enter path (`AtEnterCombat`, `AtEngage`, `OnPlayerEnterCombat`) when the owner is flagged in combat only by
  `m_CombatTimer`, and clears that timer. Only this hold sets a non-zero `m_CombatTimer` in the tree, so no other
  unit's combat changes. The second consequence above no longer holds.
- The hold cannot outlive its causes: a same-map teleport (`Player::TeleportTo` -> `CombatStop` ->
  `SuppressPvPCombat` -> `UpdateOwnerCombatState`) and death (`Unit::setDeathState` -> `CombatStop`) end it at once.
- The hold's own end runs `ClearInCombat` and `AtExitCombat` (leave-combat auras, `OnUnitExitCombat`), but not
  `OnPlayerLeaveCombat`, which only `UpdateOwnerCombatState` fires.
- The scenario adds a rush that hits an enemy (Corpse Runner 84015 is removed on entering combat) and a golem that
  engages the caster inside an empty rush's hold (the Ancestral Keg drink 570762 is removed, combat outlasts the 5 s).

## Amendment (2026-12-14, review 3)

The hold is the caster's combat, so it enters and leaves once, like a fight. This replaces the second bullet of the
review 2 amendment.

- Arming the hold on a caster out of combat runs the engine's enter sequence once: `AtEnterCombat`,
  `AtEngage(nullptr)` and `OnPlayerEnterCombat(player, nullptr)`. A recast inside the hold runs none of them. The
  three consumers of `OnPlayerEnterCombat` in the tree (Corpse Runner 84015 in `AscensionDungeonRelease.cpp`, the
  Ancestral Keg drink in `AscensionBarbarianCompletion.cpp`, `RefreshPowers` in `CoALegendaryItems.cpp`) ignore the
  enemy argument.
- The hold's own end also runs `OnPlayerLeaveCombat`, so a power `RefreshPowers` turned on at the hold's start is
  turned off at its end.
- A fight that starts inside the hold does not enter combat a second time. `CombatManager::UpdateOwnerCombatState`
  is the engine's again (the review 2 branch is removed): the caster is already flagged, so it returns early, and
  the fight's references keep the caster in combat after the hold's event; `Unit::Update` leaves `m_CombatTimer`
  alone while references exist, and the fight's end runs the normal exit.
- The scenario sets Corpse Runner before an empty rush (removed by the rush) and checks that the keg drink set inside
  the hold stays when the golem engages.

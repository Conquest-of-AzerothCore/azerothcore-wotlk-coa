# ADR 1706 — Open-world SmartAI casters go to melee during a school lockout

- **Status:** accepted
- **Date:** 2026-12-13
- **Decided by:** owner card G7 = B (2026-12-13): change the engine so a creature goes to melee when its school is
  locked, limited to open-world creatures without special mechanics ("be careful with the scope")
- **Related:** #12746; open owner question G12 (open-world elites)

## Context

- `Spell::EffectInterruptCast` locks the interrupted spell's school (`Creature::ProhibitSpellSchool`) before
  `Unit::InterruptSpell` calls `SmartAI::OnSpellFailed`.
- `SmartAI::OnSpellFailed` leaves range mode only when `IsMainSpellPrevented` holds, and that tested a spell cooldown,
  silence and pacify, not the school lockout. A SmartAI caster in range mode therefore stood at range after an
  interrupt until its next timed cast, which usually lands after the lockout and succeeds.
- No merged upstream revision tests the lockout there (`git log -S IsMainSpellPrevented`).

## Options

- Add the lockout to `IsMainSpellPrevented` for every SmartAI creature. Not chosen: the owner limited the scope.
- Add it behind a scope predicate in `SmartAI` (chosen).
- Keep the predicate in a CoA file through a hook. Not chosen: it reads private SmartAI state and adds a hook for one
  term.

## Decision

`SmartAI::IsMainSpellPrevented` also returns true when `MeleesThroughSchoolLockout()` holds and the main spell's
school is prohibited. `MeleesThroughSchoolLockout()` requires all of:

- the AI controls the creature (not charmed);
- the map is a continent (`MapEntry::IsContinent`: maps 0, 1, 530, 571), so no instance, battleground, arena or CoA
  custom open map;
- no C++ script id (template or spawn);
- no player charmer or owner;
- not rooted by its movement template;
- not rank 3 and not flagged `CREATURE_TYPE_FLAG_BOSS_MOB`;
- its SmartAI script has no action that steers combat movement or phases (`ALLOW_COMBAT_MOVEMENT`,
  `SET_EVENT_PHASE`, `INC_EVENT_PHASE`, `MOVE_TO_POS`, `SET_COMBAT_DISTANCE`), computed in `InitializeAI`;
- `SmartAI::SchoolLockoutMeleeIncludesElites || !isElite()`. The constant is `true`: open-world elites are
  included until the owner answers G12. Excluding them is a change of that constant alone.

## Consequences

- Up to about 490 SmartAI caster templates spawned on continents (in-RAM test database count, an upper bound) now
  close to melee during a lockout. Once in melee they stay there, as after a silence or running out of mana.
- Instances, bosses, C++-scripted creatures and scripts that steer their own movement keep the stock behaviour.
- The guard term is coarse: a few ordinary mobs that only use a phase keep the old behaviour.
- Regressions: harness `smart_ai_school_lockout_melee` (truth table of the predicate and the action classification),
  gameplay scenarios `smart-caster-school-lockout-melee-12746` (Drywhisker Surveyor 2573 in Arathi interrupted by
  Shield of Denial reaches melee and swings inside the lockout) and `smart-caster-school-lockout-instance-control-12746`
  (the same creature in The Deadmines keeps its range).

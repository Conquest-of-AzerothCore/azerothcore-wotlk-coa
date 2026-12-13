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

`SmartAI::IsMainSpellPrevented` also returns true when the main spell's school is prohibited and
`MeleesThroughSchoolLockout()` holds. `MeleesThroughSchoolLockout()` requires all of:

- the AI controls the creature (not charmed);
- no SmartAI escort is running (`SmartEscortState` is `SMART_ESCORT_NONE`);
- the map is a continent (`MapEntry::IsContinent`: maps 0, 1, 530, 571), so no instance, battleground, arena or CoA
  custom open map;
- no C++ script id (template or spawn);
- not a summon (`Unit::IsSummon`: every `TempSummon`, so creatures spawned by quest, event, gameobject or creature
  scripts, by spells or by `Map::SummonCreature`, and every pet or guardian);
- no player charmer or owner;
- not rooted by its movement template;
- not rank 3 and not flagged `CREATURE_TYPE_FLAG_BOSS_MOB`;
- `SmartAI::SchoolLockoutMeleeIncludesElites || !isElite()`. The constant is `true`: open-world elites are
  included until the owner answers G12. Excluding them is a change of that constant alone;
- no SmartAI action that steers movement or phases: `ALLOW_COMBAT_MOVEMENT`, `SET_EVENT_PHASE`, `INC_EVENT_PHASE`,
  `FOLLOW`, `RANDOM_PHASE`, `RANDOM_PHASE_RANGE`, `ESCORT_START`, `MOVE_TO_POS`, `SET_RANGED_MOVEMENT`,
  `START_CLOSEST_WAYPOINT`, `MOVE_TO_POS_TARGET`, `SET_COMBAT_DISTANCE`, `WAYPOINT_START` or `WAYPOINT_DATA_RANDOM`.
  `FOLLOW` is there because the melee switch would replace an active follow movement with a chase. The scan covers the creature's loaded events
  (including events installed later by an AI template), the timed action list it is running (even one started by
  another creature's script), and every timed action list its events call (`CALL_TIMED_ACTIONLIST`,
  `CALL_RANDOM_TIMED_ACTIONLIST`, `CALL_RANDOM_RANGE_TIMED_ACTIONLIST`), followed through nested calls. A random range
  of more than `SmartAI::MaxScannedTimedActionListRange` (64) lists counts as steering.

The predicate is evaluated when the main spell fails while its school is locked, not cached at AI initialisation:
it reads the events the creature runs at that moment (an AI template installed after initialisation included) and
the timed action lists as the SmartAI manager holds them then.

## Consequences

- Up to about 472 SmartAI caster templates spawned on continents (in-RAM test database count, an upper bound:
  490 before the follow, random-phase, escort, waypoint, ranged-movement and timed-action-list terms, which remove 18
  counting one level of list calls) now close to melee during a lockout. Once in melee they stay there, as after a silence or running out of mana.
- Instances, bosses, summons, escorts, C++-scripted creatures and scripts that steer their own movement or phases
  keep the stock behaviour.
- The guard terms are coarse: a few ordinary mobs that only use a phase, and summons that are ordinary monsters, keep
  the old behaviour.
- Regressions: harness `smart_ai_school_lockout_melee` (truth table of the predicate, the action classification and
  the timed-action-list scan), gameplay scenarios `smart-caster-school-lockout-melee-12746` (Drywhisker Surveyor
  world spawn 11957 in Arathi interrupted by Shield of Denial reaches melee and swings inside the lockout),
  `smart-caster-school-lockout-summon-control-12746` (the same creature summoned in Arathi keeps its range) and
  `smart-caster-school-lockout-instance-control-12746` (the same creature summoned in The Deadmines keeps its range).

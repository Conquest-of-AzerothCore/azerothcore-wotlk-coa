# 0010. Phase Out drops combat inside dungeons

- Status: accepted (owner rulings of 2026-12-15, card Q-rm-4 B, and of 2026-12-16, card Q2-rm-3 A; a Runemaster
  exception to the stock sanctuary rule), raids and boss encounters included
- Date: 2026-12-15
- Decided by: the owner

## Context

Phase Out (`500671`, "Disappear from sight, entering an improved stealth for $560269d and applying Runeshroud.")
triggers the stealth `560269` (Effect[0]), carries `SPELL_EFFECT_SANCTUARY` (Effect[1]) and `FORCE_DESELECT`
(Effect[2]). Stock `Spell::EffectSanctuary` (`src/server/game/Spells/SpellEffects.cpp`) stops a player's PvE combat
and suppresses PvP combat outside dungeons (`Unit::CombatStop(false, false)`), but inside a dungeon only scales the
player's threat to zero on every enemy and keeps combat, for every class (Rogue Vanish too). A creature that still
sees the player keeps fighting it. #15818 reports a Runemaster staying in combat and being hit in Zul'Farrak.

On 2026-12-15 the owner ruled (card Q-rm-4, option B): "Phase Out also drops the player out of combat inside a
dungeon." The card listed what this implies (mounting, regeneration, boss fights) and that it departs from the engine
and from Vanish.

## Options

- A: keep the engine rule and only fix creatures that keep hitting: rejected by the owner.
- B: Phase Out leaves combat inside dungeons too: chosen.
- Change `Spell::EffectSanctuary` for everyone: outside the ruling (Vanish and other sanctuary spells unchanged).

## Decision

- `spell_ascension_runemaster_phase_out_dungeon_combat` (`src/server/coa/AscensionRunemasterDisappearance.cpp`,
  bound to `500671` in `rev_20261215_02_runemaster_phase_out_dungeon_combat.sql`), after the hit of a Runemaster's
  Phase Out, calls the same `Unit::CombatStop(false, false)` the stock effect uses outside dungeons when the target is
  a player on a dungeon map (`Map::IsDungeon`, which also covers raids). Battlegrounds and the open world already took
  the stock path.
- `CombatStop` removes the player from every threat list, ends each PvE combat reference on both sides (a creature
  left with no other reference leaves combat and evades on its next victim selection) and suppresses PvP combat. It
  does not stop the player's pets, as the stock path does not.
- Scope: the code covers every `Map::IsDungeon` map, raids included, with no exception for an encounter in
  progress (Feign Death keeps combat then, `SpellAuraEffects.cpp:3193-3200`). On 2026-12-16 the owner confirmed
  this scope (card Q2-rm-3, option A: "everywhere, raids and bosses included") over narrowing the rule to non-raid
  dungeons (`IsNonRaidDungeon`) or skipping it while an encounter is in progress.
- After that, creatures find the player again by the normal rules: stealth detection, being attacked, or another
  creature's assistance. In dungeons two further paths ignore stealth: a boss's zone-wide combat call
  (`CreatureAI::DoZoneInCombat`) and the dungeon combat pulse of creatures (`m_combatPulseDelay`, `Creature.cpp`)
  put every valid player in range back into combat; `IsValidCombatTarget` checks GM status, world presence, alive
  state, phase and flight, but not stealth or detection. In many boss fights Phase Out therefore drops combat only
  until the next pulse.

## Consequences

- Inside a dungeon a Runemaster leaves combat with Phase Out like in the open world. This includes raids and boss
  fights, with these consequences, accepted by the owner:
  - A Runemaster can leave a boss fight on each cooldown (500671 RecoveryTime 120000) and then drink or eat, regenerate
    out of combat and cast out-of-combat-only spells; mounting still needs an outdoor area.
  - A boss resets (evades) instead of finishing the fight when the Runemaster was its last threat entry, solo or as
    the last player alive.
- Vanish and every other sanctuary spell keep the stock dungeon rule.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-phase-out-dungeon-combat-15818.json`.

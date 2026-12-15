# 0030. Owner ruling: monsters ignore a Dreamway traveller for 20 seconds

- Status: accepted (owner ruling 2026-12-14; provisional number, numbered at merge)
- Date: 2026-12-14

## Context

Issue #15374 reports that the Dreamways (merged PR #11543) give nothing on arrival, and that the Seradane exit lands
next to hostile creatures. The teleports Dreamway: Seradane 804741, The Twilight Grove 804742, Dream Bough 804743 and
Bough Shadow 804744 each carry, in the installed `Spell.dbc`, Effect2 `APPLY_AURA` `SPELL_AURA_MOD_FACTION`
(MiscValue 14, faction template 14 "Monster") on the caster, with DurationIndex 0 and AuraInterruptFlags 0x80000
(`AURA_INTERRUPT_FLAG_CHANGE_MAP`). With no duration the aura expires at once, and the far teleport would remove it
anyway. Applied natively, `AuraEffect::HandleAuraModFaction` also removes `UNIT_FLAG_PLAYER_CONTROLLED` from a player,
and `Unit::_IsValidAttackTarget` then skips the sanctuary and PvP-flag checks and treats the player as an NPC in the
immunity checks.

## Decision

Owner ruling, 2026-12-14: on leaving a Dreamway the player is ignored by monsters for 20 seconds, done by a CoA
script that keeps the player's status as a player, so that nothing changes for PvP (players of the other side can
attack or be attacked exactly as without the buff), for guards, for NPC interaction and for the player's own faction.
The landing points do not change. 20 s is the owner's value.

- `AscensionPrimalistDreamway.cpp` rewrites Effect2 of the four teleports at load: a `SPELL_AURA_DUMMY` aura instead of
  the faction change, `SpellDuration` 18 (20000 ms), without the CHANGE_MAP interrupt and not saved at logout. Every
  unit the teleport moves casts it on itself (the caster, and each party member through the portal object), so each
  carries its own aura. It ends on expiry, death, logout, cancellation or dispel; a second teleport refreshes it.
- `Creature::CanStartAttack` refuses proximity aggro (the non-forced path that `MoveInLineOfSight` and
  `NearestHostileUnitInAttackDistanceCheck` use) when `AscensionDreamwayExit::IgnoredByMonster` holds: the target is a
  player carrying one of the four auras, and the creature is not player-controlled, not a guard and not already in
  combat with that player. The guard reads the aura only for player targets; no other unit reaches it.
- An attack by the player starts combat normally: the creature it hits fights back, and creatures it calls for help
  join through the normal assistance path. Creatures already fighting the player keep fighting; a teleport normally
  ends combat first (`Player::TeleportTo` calls `CombatStop`).
- Reactions, faction, unit flags, attack validity and spell targeting are unchanged, so PvP, guards and NPC
  interaction are as without the aura.

## Consequences

- The aura carries `SPELL_ATTR0_DO_NOT_DISPLAY` in the client `Spell.dbc` ("Not visible in spellbook or aura bar",
  `SharedDefines.h`), so the client most likely shows no icon. No other DBC spell is tied to the Dreamway, and a new
  spell id would be invented, so the buff stays server-side unless the client data change.
- Engine: `Creature.cpp` (one guarded call) and the header `AscensionDreamwayExit.h` beside it.
- Scenario: `primalist-dreamway-exit-ignored-by-monsters-15374` (a control player arriving by an ordinary teleport is
  attacked by a Verdantine Boughguard at once; the Primalist arriving by 804741 keeps faction and player-controlled
  flag, carries the aura with at most 20000 ms left, is not attacked while it lasts, and is attacked once it ends).
  `primalist-dreamway-portal-teleports-party-11514` is unchanged.
- Class file: no class 31 conformance entry asserts the teleports' aura or quotes a text about it; none changes.

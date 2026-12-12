# ADR 1604 — Metric delta: an open-lock cast at a summoned locked gameobject

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9, lane T6 item T6-g (claim 377, doors half); shared tool change under O-12
- **Extends:** `metric_delta` options (ADR 1590 `locked_item`)

## Context

- 'Pick Lock' 804154 "Allows opening of locked chests and doors." (claim 377): Effect[0] 33 SPELL_EFFECT_OPEN_LOCK,
  MiscValue 1 (LOCKTYPE_PICKLOCK). Route 377 proved the item half with `locked_item` (a lockbox opened through
  `open_item`); doors and world chests were not exercised.
- `EffectOpenLock` on a gameobject calls `SendLoot`: a door runs `UseDoorOrButton` (GO_STATE_READY 1 to
  GO_STATE_ACTIVE 0), a chest opens its loot for the caster.
- The harness already has `summon_gameobject` (`run.py`, `CoAGameplayTest.cpp`), `cast` with `target_gameobject` and
  the `nearby_gameobject_state` and `loot_count` reads; no harness change is needed.
- A diagnostic run 2026-12-06 (verify-all 20261206-120503) with Lockpicking 633 at 300: Door 150137 (lock 84, skill
  225) and Armory Door 101851 (lock 299, skill 175) read state 1 before and 0 at 2500 and 4000 ms after the cast;
  Large Iron Bound Chest 75297 (lock 60, skill 125) read loot_count 0 before and 5 after.

## Options

1. A new `metric_delta` option that summons the object in the before phase and retargets the one treatment cast.
2. Extend `locked_item` with a gameobject form: one option with two target kinds and two read shapes (the item needs
   `open_item` before each read, the object does not).
3. A placed world object: depends on the map and spawn of the test bench and on other players' use.

## Decision

Option 1: `locked_gameobject` `{"entry", "distance"}` (positive entry, distance in (0, 10] yards; other keys
refused). It needs `trigger_only_after`, the caster target, no `trigger_item`, `attack_swings` or `locked_item`, and
reads `nearby_gameobject_state` with `fields` `{"entry": entry}` or `loot_count`. The before phase summons the object
and waits 500 ms; the single treatment cast takes `target_gameobject` instead of `target`. The option adds the
coverage rows for `nearby_gameobject_state`: evidence class `state`, promised by "door(s)" or "open ... locked". The Tinker class file gains
`pick_lock_door` (150137, state 1 then 0) and `pick_lock_chest` (75297, loot_count 0 then at least 1).

## Consequences

- No finished class uses the option, so their scenarios regenerate unchanged.
- Seeded tests and mutants in `metric_delta_options/test_locked_gameobject.py`.
- The uncast control shows the object stays closed without the cast. It does not try a plain use: the
  `CMSG_GAMEOBJ_USE` handler checks only distance before `GameObject::Use` (SpellHandler.cpp:328-346), and a door's
  `Use` runs `UseDoorOrButton` with no lock check (GameObject.cpp:1562-1565), so the lock is the client's to enforce
  and a harness `use_gameobject` control would open the door.

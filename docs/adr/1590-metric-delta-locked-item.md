# ADR 1590 — `metric_delta` `locked_item`: open a locked container after an item-target open-lock cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** designs-m6 D-377 (Tinker claim 377, second attempt); shared tool change under O-12
- **Extends:** the `metric_delta` kind (option registry, ADR 0880); [ADR 1378](1378-a-loot-count-is-a-state-read-promised-by-a-pocket-or-loot.md)
  (the `loot_count` promise)

## Context

- Tinker 'Pick Lock' 804154 ("Allows opening of locked chests and doors.") has Effect[0] SPELL_EFFECT_OPEN_LOCK
  (MiscValue 1, lock type pick lock) at TargetA 26 TARGET_GAMEOBJECT_ITEM_TARGET, so a locked item is a valid target.
  The first attempt found no route because `loot_gameobject` skips locks.
- The harness already has every step: `cast` with `target_item`, `add_item`, `open_item` (the native
  `CMSG_OPEN_ITEM` handler, which refuses an item that is still locked) and the `loot_count` read. No `metric_delta`
  entry could put them together.
- `loot_count` is a state read promised only by "pocket" or "loot" (ADR 1378); the clause says "opening of locked".

## Considered options

1. `loot_gameobject` on a chest: it skips the lock, key and skill checks, so it cannot show the spell's effect.
2. A new harness step or read of `ITEM_FIELD_FLAG_UNLOCKED`: a C++ change, refused (G-39).
3. A `metric_delta` option that grants the locked item, aims the treatment cast at it and opens it right before each
   judged `loot_count` read. Chosen.

## Decision

- `locked_item: {"item": id}` needs `metric: "loot_count"`, `trigger_only_after`, the caster as target and no
  `trigger_item` or `attack_swings`. It adds `add_item` at the start of the before phase, replaces the trigger
  cast's unit `target` with `target_item`, and adds `open_item` right before the before and after reads.
- `coverage.STATE_PROMISES['loot_count']` also accepts `open\w*(?: \w+){0,2} locked` ("opening of locked chests").

## Consequences

- An uncast control reads 0 (the open is refused while the item is locked); after a cast that unlocks it the open
  handler fills the loot window. Tinker 804154 `pick_lock` (Eternium Lockbox 5760, lock 62 needing pick-lock skill
  225, Lockpicking 633 fixed at 300 of 300 with `skill_line`) read 0 then 2 in both runs.
- Only Ranger and Reaper read `loot_count` among the other classes, and both clauses say "pocket": their evidence is
  unchanged. Entries without the option generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_locked_item.py`; `test_coverage.py` (the locked-opening promise, with a portal
  and a "locked" clause without an opening as mutants).

# ADR 1515 — A cast gets its totem items with its reagents

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-7-D item 3 (tool item T6); shared tool change under O-12
- **Extends:** ADR 0361 (`reagent_steps`)

## Context

- Drag Through Hell 804773 (claim 338) names `Totem[0]` 5565 in Spell.dbc. `Spell::CheckCast` (`Spell.cpp:7640-7656`)
  returns `SPELL_FAILED_TOTEMS` when a `Totem[i]` item is not in the caster's bags. `behaviours.reagent_steps` granted
  only the `Reagent[]` items, so lot M's c1 `summon_pending` entry was refused at the cast.

## Considered options

1. A per-entry `items` field: the merged branch has none, and every entry casting such a spell would need it.
2. `reagent_steps` grants one of each non-zero `Totem[0..1]` item with the reagents. Chosen: the cast's own record
   says what it needs, as for the reagents.

## Decision

- `behaviours.reagent_steps` appends `add_item` count 1 for each `Totem[0..1]` item after the reagents. Its callers
  (behaviour trigger and setup casts, proc auras) are unchanged.

## Consequences

- The c1 Drag Through Hell entry can cast 804773 (run by lot M4).
- No spell id in a finished class file names a `Totem[]` item (scan of every id in their files against Spell.dbc), so
  finished classes regenerate byte-identical (snapshot suites).
- Test: `test_behaviours.py` `TotemItemTests` (804773 gets 5565; a reagent-only cast gets only its reagent).

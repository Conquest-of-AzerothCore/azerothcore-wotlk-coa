# ADR 1681 — The user of a gameobject can use an item afterwards

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-E item 5 (mentor M-14-4, claim 359 ally half); shared tool change under
  O-12
- **Extends:** ADR 1139 / 1174 (`use_gameobject_after`)

## Context

- Conjure Thunder Ale 808073 "providing the Stormbringer and its allies with something to drink": the caster drinking a
  conjured tankard was measured, an ally drinking was not. The harness `use_item` step already takes any actor, and the
  grouped ally already receives the tankards from the Thunderkeg.

## Decision

- `use_gameobject_after.use_item` (`{"item": id, "spell": id}`): after the last use of the object (and its optional
  `destroy_item`), `gap_ms` later, the `user` (caster or ally) uses that item with that spell. The item may not be the
  `destroy_item`. No harness change.

## Consequences

- Absent key: unchanged scenario and contract. Test: `metric_delta_options/test_use_gameobject_after.py`. Docs:
  `docs/metric_delta_options/use_gameobject_after.md`.
- Entry `808073 ally_tankard_drink` (Thunderkeg 807849, ally uses it, then uses 2000405 with 808081; aura 808081 read on
  the ally): ok x2 (verdicts/te05).

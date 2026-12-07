# ADR 1576 — `metric_delta` `bind_owned`: unit reads on an owned creature

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-5-3 and designs-m5 (lane T3 item T3-d, owner focus: auras on summons);
  shared tool change under O-12
- **Extends:** the `metric_delta` kind (option registry, ADR 0880)

## Context

- Tinker claims 112 113 114 193 218 307 317 state an aura on a summon: its presence for a duration (F-life) or a stack
  cap (F-stack). Auras on owned creatures had only readbacks (`owned_aura`, `owned_creature_aura_max_duration_ms`,
  `pet_aura_duration_ms`, `pet_aura_amount`), and `pet_aura_stacks` only for the tamed pet (lot N3 gap).
- The harness unit metrics (`aura`, `aura_stacks`, ...) read any unit the scenario names, and its `bind_nearby` step
  names the nearest living creature of an entry. No harness change is needed.

## Considered options

1. New harness metrics (`owned_creature_aura`, `owned_creature_aura_stacks`): a C++ change (G-39 owner go).
2. A new kind for summon auras: it would repeat the phases, gates and expiry reads of `metric_delta`.
3. A `metric_delta` option that binds the creature right before its first read, optionally after one real summon
   cast. Chosen.

## Decision

- `bind_owned` `{"entry", "as": "owned_<name>", "radius"?, "summon"?, "summon_wait_ms"?}`; the bind is inserted right
  before the first step that reads or targets the id; with `summon` the caster learns, resets and casts it at itself
  and waits first. The id must be `measure_actor` or `fields.target`.

## Consequences

- Claims 307 (805519 on the pet, 6 s), 218 (705787 cap 2 on the pet), 317 (706692 on a turret, 60 s) and 193
  (505161 on the pet, 8 s) get event entries. Claims 112, 113, 114 (573269 on the turret) stay open: the aura is
  applied only by a 30% roll on turret hits, so neither its application time nor N+1 applications can be forced.
- Entries without the option generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_bind_owned.py`.

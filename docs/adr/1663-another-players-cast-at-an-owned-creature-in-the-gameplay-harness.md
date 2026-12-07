# ADR 1663 — Another player's cast at an owned creature in the gameplay harness

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Pyromancer mentor ruling M-2g-12 (tool item T-g1); shared tool change under O-12
- **Amends:** ADR 0530 (`target_owner`), ADR 1409 (`ally_setup_casts`), ADR 1576 (`bind_owned`)

## Context

- Pyromancer talent 806747 says "Allied Pyromancers can also fuel the fire with your Roaring Pyre and Phoenix."
  Measuring it needs one player to cast at another player's summon.
- `run.py` accepted `target_owner` on a creature cast only. The player `cast` step of `CoAGameplayTest.cpp` resolved
  `target_owned_entry` among the casting player's creatures and did not read `target_owner`.
- No `metric_delta` option aimed an ally's cast at a creature of the caster.

## Decision

- A player `cast` step may carry `target_owner` with `target_owned_entry`: the target is that player's living creature
  of the entry. Without `target_owner` the casting player's creature is chosen, as before. `target_owner` still needs
  `target_owned_entry`, a player id and no `target`.
- `ally_setup_casts` may carry `target`, the entry's `bind_owned` id: the ally casts at the caster's creature of that
  entry. Without the key the generated scenario and model are unchanged.

- `ally_setup_casts` may carry `auras` (`[spell, stacks]`), set on the ally before its casts. Ember Touch needs an Ember
  on its caster, and `phase_auras` on the ally stay reserved to `ally_arm` entries.

## Consequences

- The change is test-only: the harness runs in the gameplay test server, with no in-game effect.
- The ally's setup casts stay in the after phase only.

# ADR 1627 — A radius edge can hold caster auras for each cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor ruling M-11-7 item 2 (lane T item T-17); shared tool change under O-12
- **Extends:** ADR 0592 (`radius_edge`)

## Context

- Claim 415, Whisperwind 807823: "Create a gust of wind at target location, shifting the wind in a $a1 yd radius,".
  Whisperwind needs the Runeshroud form 500288 on the caster; without it the cast fails SPELL_FAILED_ONLY_SHAPESHIFT
  (94).
- The closing pass tried `radius_edge` twice (prove d16-d18): the kind has no caster aura key and applies no class
  `cast_auras`. A `setup_casts` [500288] puts the form on in the control arm, and the same setup cast in the treatment
  arm switches it off again (`cast_failures`: 807823, reason 94, cast 4).

## Considered options

1. Apply the class-file `cast_auras` inside `radius_edge`: an implicit change for any class file that holds both,
   where the guide asks for opt-in keys (14.5).
2. A `setup_casts` variant that skips a toggle already on: the form state is not known at generation time.
3. An opt-in `caster_auras` list, each aura set (one stack) on the caster right before every cast of `cast_spell` in
   both arms, as `attacker_miss_share`, `bounce_amounts` and `aura_fed_effect` already do. Chosen (M-11-7).

## Decision

- `radius_edge` takes `caster_auras`, a list of distinct spell ids (default empty). Before each cast of `cast_spell`,
  after the target health steps, each aura is set on the caster with one stack. The contract names the auras as a
  precondition fixture of the cast. Any other shape is refused at generation.

## Consequences

- Claim 415 can be read with `caster_auras` [500288, 823764]: the form stays on through both arms. The closing author
  writes and proves the entry.
- Finished classes: byte-identical; without the key the steps and the contract are unchanged (`snapshots` check).
- Test: `kinds/test_radius_edge.py` `test_caster_auras_are_set_before_every_cast_of_both_arms`.

# ADR 1612 — A proc chance modifier can read its points from the DBC

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor ruling M-16-3g (lane T item T-D1); shared tool change under O-12
- **Extends:** ADR 0586 (`chance_modifiers`), ADR 0715 (borrowed reference token)

## Context

- Claims 44 (Burned Etching 500476: "your chance to trigger Weapon Engraving: Fire is increased by $500...") and 373
  (Earthen Fists 806982 on the Earth engraving roll) raise an engraving's proc chance through a flat
  SPELLMOD_CHANCE_OF_SUCCESS effect: 500475 Effect[1] (+5) and 806982 Effect[1] (+10 per stack).
- `chance_modifiers` takes `[spell, tooltip token]` pairs and learns the spell. The points of 44 are on another spell
  than the one learned, and 806982 is an aura held per attempt, not a learned passive; no tooltip token states them.
- Owner rule 2026-11-30: live > DBC > tooltip text, so the DBC value is the expectation here.

## Considered options

1. A tooltip token on another spell (ADR 0715 form): neither spell shows one.
2. A triple `[held_or_learned_spell, points_spell, effect_index]` whose points come from the DBC. Chosen (M-16-3g).

## Decision

- `chance_modifiers` items are pairs (unchanged) or triples. A triple's points are Effect[`effect`] of `points_spell`
  (BasePoints + DieSides; per-level points or dice are refused), which must be aura 107 MiscValue 18.
- The first spell is held when a caster `attempt_auras` fixture sets it: no learn step, points x its stacks (1 to its
  StackAmount). Otherwise it is learned with the aura, like a pair.
- The model gains `chance_modifier_points` (spell, points spell, effect, stacks, held, points); `chance_modifiers` in
  the model lists the pairs only. `compare` re-reads the effect from the DBC and alerts when it is no longer a flat
  chance modifier.

## Consequences

- Entries 653211 30 -> 35 (44) and 653219 15 -> 25 (373) can join the second proc run.
- Finished classes: byte-identical; entries with pairs produce the same steps and model (`snapshots` check).
- Test: `test_chance_modifier_points.py`.

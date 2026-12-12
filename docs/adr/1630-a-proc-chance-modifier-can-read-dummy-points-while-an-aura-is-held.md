# ADR 1630 — A proc chance modifier can read dummy points while an aura is held

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor ruling M-17-3b (lane T item T-D2); shared tool change under O-12
- **Extends:** ADR 1612 (DBC points triple)

## Context

- Claim 403, Expansive Engraver 807496: "While Air Engraving is active, Fire Engraving's trigger chance is increased by
  $s1 percentage points". Effect[0] is aura 4 (SPELL_AURA_DUMMY), BasePoints 29 (30 points); the server handles it
  in a script (lane F), not through a spell modifier.
- The token form needs a percent token, and the triple form (ADR 1612) requires a flat SPELLMOD_CHANCE_OF_SUCCESS
  (aura 107, MiscValue 18), so neither accepts it. The clause also holds only while another aura (Air Engraving
  653223) is on the caster.

## Considered options

1. Loosen the triple to accept any aura: an unrelated effect would be read as chance points without its condition.
2. An explicit object `{spell, points_spell, effect, while_held}` that reads a dummy effect's points and requires the
  condition aura as a caster `attempt_auras` fixture. Chosen (M-17-3b).

## Decision

- A `chance_modifiers` item may be `{"spell", "points_spell", "effect", "while_held"}` (positive spell ids, effect
  0-2). Its points are Effect[`effect`] of `points_spell` (BasePoints + DieSides; per-level points or dice refused),
  which must be aura 4. `while_held` must be held by a caster `attempt_auras` fixture. `spell` is held or learned as
  in the triple form.
- The model's `chance_modifier_points` item gains `while_held`; `compare` re-reads the effect and alerts when it is no
  longer aura 4. Label and scenario keys are those of the triple (` with <spell>`).

## Consequences

- Entry Fire Engraving 653211 with Air Engraving 653223 held and the 807496 item: 30 -> 60 (claim 403); the plain
  arm without 807496 is a separate entry.
- Pairs and triples are unchanged; finished classes byte-identical (`snapshots` check).
- Test: `test_chance_modifier_dummy_points.py`.

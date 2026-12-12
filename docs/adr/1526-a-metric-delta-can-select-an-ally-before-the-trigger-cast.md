# ADR 1526 — A metric delta can select an ally before the trigger cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-9-A3 / M-9-E1 item 3 (tool item T8); shared tool change under O-12

## Context

- Drag Through Hell 804773 (claim 338, `SPELL_EFFECT_SUMMON_PLAYER`) reads the caster's selection, not the cast's
  explicit target (`Spell.cpp`, lot W4). The saved `summon_pending` entry casts it at the grouped ally, but the caster's
  selection is the dummy or nothing, so the summon never reaches the ally.
- The harness `select` step sends `CMSG_SET_SELECTION` for any unit and requires the selection to take effect.

## Considered options

1. A harness change that sets the selection on every targeted cast: harness C++, and it would change every class.
2. An opt-in `metric_delta` option that selects a named ally player right before each trigger cast. Chosen.

## Decision

- `select_ally: "<ally id>"` (an `ally_arm` player id) inserts `{"action": "select", "actor": "caster", "target":
  <id>}` right before every cast of `trigger_spell` by the caster, in every phase that casts it, and records the id in
  the model. It adds no check.
- Refused: an id outside the ally fixture ids, an ally the scenario does not create, no trigger cast, attack swings.

## Consequences

- Lot E6c runs the saved 338 entry with the option and the ADR 1515 Totem grant; a refusal there is returned, not
  worked around.
- Entries without the option are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_select_ally.py` (parse and refusals, the select step before every trigger cast, an
  unchanged scenario without it, a missing ally refused; a summon request after the cast is ok and a mutant without one
  alerts).

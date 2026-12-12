# ADR 1507 — A creature type read is a state read

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-5-B (tool item T4, claim 317); shared tool change under O-12
- **Amends:** ADR 0584 (a distance read is a state read: the state-read rule and its promise table)

## Context

- Demon's Blood 804345, claim 317: "You are a demon." The server returns `CREATURE_TYPE_DEMON` (3) from
  `Unit::GetCreatureType` for a class 17 player with the 804345 aura (`Unit.cpp:13496-13497`), otherwise
  `CREATURE_TYPE_HUMANOID` (7) without a shapeshift form.
- The harness reads it (`creature_type`, `CoAGameplayTest.cpp`), but `coverage.METRIC_EVIDENCE` had no class for it,
  so `generate` refused an entry reading it (lot K gaps, `c1/lot-k/gaps.md`).
- A live unit property changed by a learned spell is a state read (G-21 point 2), like `display_id` or `reaction_to`.
- No finished class has an entry reading `creature_type` (generation refused it).

## Decision

- `METRIC_EVIDENCE['creature_type'] = STATE`; `STATE_PROMISES['creature_type'] = demons?|creature type`. A bare
  `demon\w*` would also promise the type to "Demonfire" and "Demonic" clauses; other types (undead, beast) get their
  words when a class needs them.
- `classes/knight_of_xoroth.json`: `804345 behaviour_metric_delta demon_type` (804345 unlearned at the start of the
  before phase, `unlearn_before`, learned between the phases; caster `creature_type` 7 before, 3 after).

## Consequences

- Claim 317 is proven by `demon_type` (prove `t4-2`).
- Finished classes regenerate byte-identical and audit unchanged (no entry reads the metric).
- Test: `test_coverage.CreatureTypeEvidenceTest` (a learned read proves the demon clause; Demonfire, Demonic and a
  read without a learned contrast stay data; the metric without its class is refused).

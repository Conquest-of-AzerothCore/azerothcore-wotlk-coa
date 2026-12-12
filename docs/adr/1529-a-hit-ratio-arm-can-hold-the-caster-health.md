# ADR 1529 — A hit-ratio arm can hold the caster's health

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-10-C3 item 2 (tool item T9-2); shared tool change under O-12
- **Extends:** ADR 0362 (`hit_ratio` arm `target_health_pct`)

## Context

- Annihilation 504581 promises "$712402s1% increased damage if you are above 75% health or below 35% health". Each
  cast needs the aura 712294 (`AscensionXorothAbilities.cpp:271`), which a `hit_ratio` arm already re-applies before
  every trial.
- A `hit_ratio` arm could hold the dummy's health (ADR 0362) but not the caster's, so lot E6a read the damage
  modifier at three held healths with `metric_delta` instead of real hits (E6a f1).

## Considered options

1. A scenario-level caster health: both arms would hold the same health, so it cannot contrast 80% with 50%.
2. An arm key `caster_health_pct`. Chosen.

## Decision

- A `hit_ratio` arm's `caster_health_pct` (a whole percent strictly between 0 and 100) adds the fixture health step of
  the casting player (`set_health`, that percent of the 10000 fixture maximum, `values.fixture_health_step`) at the
  start of every trial of that arm, before the arm's auras, casts and the observed cast.
- Both arms set it, so both run at the same fixture maximum. It is refused with swings, with a casting unit other than
  the player, with a target health on the caster (the scenario's own caster health fixture), and with an entry-level
  `caster_health` or `caster_health_pct` key.
- The contract names both percentages. The judge is the unchanged per-hit mean ratio.

## Consequences

- Lot E7b can write 179's `hit_ratio` entries (80% against 50% and 30% against 50%, 712294 in the arm auras,
  expected 1.20 each) once lane F7 has merged.
- Entries without the key are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `test_hit_ratio_caster_health.py` (the health step at the start of every trial before the arm aura and the
  cast, an unchanged scenario without the key, the refusals; a seeded +20% verdict is ok and a mutant server that
  ignores the caster health alerts).

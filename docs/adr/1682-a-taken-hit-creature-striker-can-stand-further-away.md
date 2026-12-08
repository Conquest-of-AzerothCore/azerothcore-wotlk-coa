# ADR 1682 — A taken hit creature striker can stand further away

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-E item 6 (mentor M-14-8, claim 252 ranged half); shared tool change under
  O-12
- **Extends:** `taken_hit` (`judge: "counts"`, ADR 1262)

## Context

- Storm Barrier 707204 "you are unable to be hit by ranged attacks" (560032 Effect[1] aura 185
  MOD_ATTACKER_RANGED_HIT_CHANCE
  -100). The outcome of a ranged attack is readable with the existing counts judge: `spell_go_count` of the strike
  (`caster: striker`) is the casts, `spell_log_count` (`caster: striker`, `target: caster`) the hits that landed. The
  creature striker stands 3 yd away and Shoot 6660 is refused at that range (`SPELL_FAILED_TOO_CLOSE`, cast failed 128).

## Decision

- `striker_distance` (3 to 40 yd, creature striker only): the striker's distance from the caster. Absent, 3 yd.

## Consequences

- Absent key: unchanged scenario and contract. Test: `test_taken_hit_counts.py`. Docs: `docs/behaviour-scenarios.md`.
- Entry `707204 cage_ranged_taken` (Shoot 6660 from 12 yd, 6 strikes x 8 trials, casts read exactly 6, landed read per
  trial; control `sum_bands` 36..48, treatment landed 0): alert x2, landed 4..6 of 6 in the treatment arm with the
  passive learned (verdicts/te04): the ranged half shows the same unreduced real hits as fix note 07 (F-32).

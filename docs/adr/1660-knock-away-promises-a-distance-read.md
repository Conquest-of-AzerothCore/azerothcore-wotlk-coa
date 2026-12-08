# ADR 1660 — "Knock away" promises a distance read

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Stormbringer mentor ruling M-2-11 (lane T item T-2); shared tool change under O-12
- **Extends:** ADR 1469 (knock back as a `distance_2d` promise)

## Context

- Cloudburst 801838 (claim 311): "Create a mighty gust of wind that knocks away all nearby enemies." The entry
  `801838 knockback` measured the dummy pushed from 3.0 yd to 21.8 yd (lot U prove p05, ok in both runs), but the row
  audits as data: the `distance_2d` promise words name "knock ... back" and "knockback", not "knock ... away".

## Considered options

1. Accept `point_distance_2d` for the clause: the spell moves a unit, which is what `distance_2d` reads.
2. Add "away" to the knock pattern: `knock(?:s|ed|ing)?(?: \w+){0,3} (?:back|away)`. Chosen.

## Decision

- `coverage.STATE_PROMISES['distance_2d']` accepts "knock away", "knocks away", "knocking them away" and the like.
  "away" without a knock word promises nothing.

## Consequences

- A promise word cannot be opt-in. Guard: every clause and declared claim text of the 16 finished-class ledgers
  (`snapshots.FINISHED_CLASSES`) and of Bloodmage was matched against the old and the new words: none matches only
  the new ones, so no finished row can change its evidence class. The one row reached is Stormbringer 801838 (data
  to behaviour).
- Test: `test_coverage.py` `test_a_distance_is_a_state_read_where_the_clause_promises_a_knock_away`.

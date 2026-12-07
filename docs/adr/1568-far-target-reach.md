# ADR 1568 — `far_target` can end a ranged trigger farther than 5 yd from the far creature

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-4-6 and designs-m4 (lane T2 item T2-c); shared tool change under O-12
- **Extends:** ADR 1428 (`far_target`)

## Context

- Tinker claims 46 (Build: Spider Bomb 500535) and 359 (Build: Spider Bomb Factory 802052) read "Using Scrap Shot will
  redirect the Spider Bombs to your new target." The redirect needs a second creature that Scrap Shot (500549) hits.
- `far_target` requires the caster's relocate moves to end within 5 yd of the far creature, the reach of the melee
  trigger it was built for (Reaper Soul Strike). Lot D4 cast Scrap Shot at exactly 5 yd and the server refused it
  `TOO_CLOSE` (128).

## Considered options

1. An `area_dummy` as the trigger target of a ranged cast: a second kind of creature and its own retargeting.
2. A larger fixed limit: a melee trigger would no longer be checked against its reach.
3. An optional `reach` in `far_target`, over 5 and at most 40 yd, that replaces the 5 yd end check. Chosen.

## Decision

- `far_target` accepts `reach` (yards, finite, over 5, at most 40, the common longest spell range). The moves must
  end within `reach` of the far creature's offset instead of 5 yd. The contract already states the end distance; the
  model gains `reach` only when it is given.

## Consequences

- Claims 46 and 359 get `metric_delta` entries whose Scrap Shot is cast from 10 yd.
- Without `reach` the checks, steps, contract and model are unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_far_target.py` (`reach` route and refusals).

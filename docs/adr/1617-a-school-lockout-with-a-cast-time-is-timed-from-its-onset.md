# ADR 1617 — A school lockout with a cast time is timed from its onset

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor rulings M-2-8 and M-4-10 (lane T item T-4); shared tool change under O-12
- **Extends:** ADR 0171 (`school_lockout`), ADR 1376 (`ten_percent_shift`)

## Context

- `school_lockout` times its expiry pair from the interrupting cast (an act-anchored arm, ADR 0143) and refuses a
  `cast_spell` with a cast time: the interrupt lands when the cast ends, not within the cast step.
- Ley Lock 800995 (claim 286, "preventing any spell in that school from being cast for $d") has a 500 ms cast and a
  2500 ms lockout (lot S gap 1: `NotModelled: 800995 has a cast time`).

## Considered options

1. Add the cast time to the act-anchored end (3000 ms from the command). It depends on when the server finishes the
   cast, which the arm cannot see; a cast that ends one world tick late reads as a late lockout end.
2. Poll the lockout's start after the cast command and time the pair from that poll (the applied anchor of
   `cast_applies_aura`). Chosen: the pair measures `$d` itself, whatever the cast's real length.

## Decision

- A `school_lockout` entry takes `lockout_from_cast_end: true`. After the cast, an assert polls `school_prohibited`
  for the channel's school until it reads 1, within the cast time plus 2000 ms (`APPLY_WITHIN_MS`); the expiry arm
  is anchored on that poll (`expiry.expiry_arm`, margins from `expiry.margins_of`).
- With `ten_percent_shift: true` the arm is retried at 10% when 5% has no pair, as ADR 1376 does for act-anchored
  arms (`expiry.lockout_cast_end_arm`). A 2500 ms lockout needs it: from a poll, 5% (125 ms) leaves no pair at 25 ms
  per step; 10% reads 101 ms before and 74 ms after the end.
- The key is refused unless `true` or `false`, and on an instant `cast_spell`. Without the key a cast-time spell
  stays `NotModelled`. The contract states the anchor.

## Consequences

- Ley Lock 800995 (claim 286) is judged: p10 locked 2399-2474 ms and free 2574-2699 ms after the lockout began
  (499 ms after the cast command), stated 2500 ms, `ok` in both runs.
- Instant lockouts and entries without the key generate unchanged; finished classes regenerate byte-identical
  (`snapshots.py check`).
- Tests: `test_school_lockout_cast_end.py` (the onset assert and its anchor, the refusals, the 10% requirement, `ok`
  at the stated end and `alert` 10% off).

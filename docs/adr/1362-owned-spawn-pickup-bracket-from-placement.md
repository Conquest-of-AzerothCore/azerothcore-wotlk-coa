# 1362. owned_spawn_pickup brackets a pickup before the first poll from the inside placement

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-19; amends ADR 1356 (`owned_spawn_pickup`)

## Context

The pickup lands on the creature's next periodic search after the ally is placed inside the radius, anywhere in one
300 ms period. ADR 1356 polled the creature count from after the inside placement and its two position reads, and
judged a count already at zero on the first poll as unmeasured ("the pickup edge is not bracketed"). Ranger author
`rp`, prove-01 (build cf9e64c7509b): the pickup speed and heal scenarios of Dream Flowers 92117 (claims 6 and 7) read
ok in one run and unmeasured in the other with that explanation in both run-2 verdicts. The kind never gave a false
pass, but the pair flipped.

## Decision

- The game time is read on the caster just before the inside placement (`<label_suffix> placed at`).
- The poll series is judged as before (one, then none, each poll once), and a creature already gone at the first poll
  is consumed in (placement, first poll]. A later edge keeps its poll bracket. The explanation states the bracket from
  the placement.
- The speed measure keeps its rule: the remaining aura duration at the first poll that sees the creature gone, and the
  bracket width added to its upper bound; a pickup before the first poll widens the bracket to the placement and the
  position reads, which the G-19 band judges as before (ok inside, alert outside, measured across an edge).

## Consequences

- The four Ranger owned_spawn_pickup scenarios gain one read and one contract sentence; no other class uses the kind,
  and the finished classes regenerate byte-identical (`snapshots.py check`, classes 13, 14, 15, 19, 23, 25, 27).
- A broken series (counts not one then none) is still unmeasured, and no pickup inside the radius still alerts.
- Tests: `kinds/test_owned_spawn_pickup.py` (the read sits just before the placement; a pickup before the first poll
  reads ok with its bracket from the placement; a wrong heal, speed or a missing aura with that early pickup alerts).

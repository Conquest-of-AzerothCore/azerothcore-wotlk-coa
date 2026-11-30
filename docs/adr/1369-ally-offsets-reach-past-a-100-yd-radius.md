# 1369. ally_offsets reach past a 100 yd radius

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Amends: [ADR 1196](1196-a-metric-delta-can-place-grouped-allies-away-from-the-caster.md) (the 100 yd bound)

## Context

`ally_offsets` bounded each distance to 100 yd. Ranger Horn of Perseverance 800088 reaches "party and raid members
within $a1 yds", EffectRadiusIndex 12 = 100 yd (SpellRadius.dbc, set 4e4ed9ba), so the ally outside the edge cannot be
placed (claim 280; Ranger status3 list A report). The bound was a choice of ADR 1196, not a runner or harness limit:
the moves stay `relocate` steps of at most 20 yd.

## Decision

- The bound becomes 150 yd (`MAX_OFFSET_YD`); nothing else changes.

## Consequences

- Validation only: every scenario that generated before generates byte-identical; the finished classes match their
  digests (`snapshots.py check`).
- An entry beyond 100 yd keeps the dz 0 premise of ADR 1196 over a longer line and states it, with `distance_2d` arms
  on the moved allies.
- Tests in `test_ally_offsets.py`: allies at 95 and 105 yd move in 20 yd steps (4 x 20 + 15, 5 x 20 + 5), 150 is
  accepted and 151 refused.

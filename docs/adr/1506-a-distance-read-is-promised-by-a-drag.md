# ADR 1506 — A distance read is promised by a drag

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-5-B (tool item T4, claim 289); shared tool change under O-12
- **Amends:** ADR 0584 (a distance read is a state read), ADR 1469 (a distance read is promised by a knock back)

## Context

- Chains of Malice 803185, claim 289: "Enemies that cannot be stunned or rooted cannot be dragged." Lot K reads
  `distance_2d` from the dummy to the caster around a real cast (own-cast contrast): a stunnable dummy placed 8 yd away
  reads 3 yd after the cast (`drag_control`), Claw Tentacle 15725 (stun, root and grip immunity) stays at 8 yd
  (`drag_immune`). Both ok in prove p21.
- `STATE_PROMISES['distance_2d']` is `location|hook\w*|pull\w*|knock... back|knockback\w*`, so the row counts as data.
- A bare `drag\w*` also matches "Dragonkin" and "Dragonhawk" (Ranger 532261, 573043, 800262 and others), which move
  nobody.
- No finished class's clause says "drag", "drags", "dragged" or "dragging".

## Decision

- `STATE_PROMISES['distance_2d']` gains `drag(?:s|ged|ging)?`.
- No opt-in: the promise only counts a `distance_2d` read already judged ok in a learned or own-cast contrast, and no
  finished class's audit changes.

## Consequences

- Claim 289 counts as behaviour on its `drag_control` and `drag_immune` reads (prove `t4-1`).
- Finished classes regenerate and audit unchanged (source stage).
- Tests: `test_coverage` `test_a_distance_is_a_state_read_where_the_clause_promises_a_drag` (drag words promised,
  Dragonkin and Dragonhawk not, a condition contrast stays data, the promise without the words is data) and the updated
  `test_the_point_distance_rows_leave_the_unit_distance_rows_alone`.

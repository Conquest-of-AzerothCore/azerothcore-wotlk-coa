# ADR 1469 — A distance read is promised by a knock back

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Starcaller tool lane T8 (T8-2, row 320); shared tool change under O-12
- **Amends:** ADR 0584 (a distance read is a state read)

## Context

- Stellar Drift 800501, row 320: "After $d, you knock back all nearby enemies a great distance." Lot X pass 3 reads
  `distance_2d` from the dummy to the caster in a learned contrast: 4 yd at 2500 ms (`knock_early`) and 18.5 yd at
  3600 ms (`knock_late`, at least 8 yd), against 4 yd without the cast; both ok in pair k1.
- `STATE_PROMISES['distance_2d']` is `location|hook\w*|pull\w*` (ADR 0584), so the row counts as data.
- A bare `knock\w*` also matches "Knockout", "Knock an enemy over the head" and "knocking them off their mounts"
  (Ranger 801435, 520568, 804725), which move nobody.
- No finished class links a `distance_2d` read to a clause that says "knock": the Primalist knockback entries
  (803829, 806415) read `spell_damage_count` and `server_packets`.

## Decision

- `STATE_PROMISES['distance_2d']` gains `knock(?:s|ed|ing)?(?: \w+){0,3} back|knockback\w*`: "knock back", "Knocks
  enemies back", "knocking them back", "knock your enemy back", "knockback".
- No opt-in: the promise only counts a `distance_2d` read already judged ok in a learned or own-cast contrast, and no
  finished class's audit changes.

## Consequences

- Row 320 counts as behaviour on the k1 verdicts without a new run.
- "Knocks all enemies to the side" (Primalist 803829) is not promised a distance; a sideways knock needs its own words.
- Finished classes regenerate and audit unchanged (source stage).
- Tests: `test_coverage` `test_a_distance_is_a_state_read_where_the_clause_promises_a_knock_back` and the updated
  `test_the_point_distance_rows_leave_the_unit_distance_rows_alone`.

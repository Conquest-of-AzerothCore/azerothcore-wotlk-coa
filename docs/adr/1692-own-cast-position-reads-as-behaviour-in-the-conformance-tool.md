# 1692. Own-cast position reads as behaviour in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 2 tool lane T6-T8 (mentor batch M-2-21, item T6)
- Builds on: ADR 0707, ADR 1283

## Context

Chronomancer (class 22) claims whose words promise a place ("teleport", "swap places", "back to") were read by
`metric_delta` entries on `position_x` or `map_id` after the caster's own cast, with an uncast before phase. In
`coverage.METRIC_EVIDENCE`, `position_x` is a state without a promise of its own (its only row comes from the
`displacement` option, for a unit moved by an enemy hit) and `map_id` a readback, so these verdicts stayed data:
Return 583403 (row 134), Swap 802790 (row 264) and the caverns teleport 804753 (row 306).

## Options

1. Add `position_x`, `position_y`, `map_id` and `distance_2d` rows to `coverage.py` directly: every finished class's
   verdicts on these metrics would change evidence without a review of their contrast.
2. An opt-in `metric_delta` option that names its own evidence metric for one shape only: the caster's own cast as the
   only difference between the phases, with two expected readings apart by more than twice the tolerance.

## Decision

Option 2: `metric_delta_options/own_cast_position.py`, `own_cast_position: true`. The scenario is unchanged; the model
sets `evidence_metric` to `own_cast_position`, a state declared by the module with the promise words
`teleport\w*|swap\w* places|back to|rewind\w*|yank\w*|pull\w*|location|position`. Refused outside the shape (a trigger
other than the entry's spell, a cast in the before phase, `setup_only_after`, gate timing other than `between`, swings,
a trigger item, a forced chance, an `evidence_metric` already set, `displacement`, expectations closer than twice the
tolerance).

## Consequences

- Opt-in: no finished class file sets the key; the 18 finished classes regenerate byte-identically.
- Chronomancer: four keyed entries (583403 `return_x`, 802790 `swap_caster`, 804753 `caverns_map` and `caverns_x`)
  keep their scenarios byte for byte; proved ok in two runs (lane T6-T8 plans folder, prove t6a).
- With `binder_activate` (ADR 1696) the key is accepted on an entry whose both phases cast (`cast_in_before` true):
  the bind is then the only difference between the phases and the two readings are the old and the new home.
  Chronomancer: 583403 `inn_return` (row 135). Without `binder_activate` a cast in the before phase stays refused.
- Not covered: Backtrack (row 206) needs a moved target after the cast; Displacement (row 372) waits for lane LC.

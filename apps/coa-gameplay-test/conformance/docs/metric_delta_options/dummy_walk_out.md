# Dummy walk out (`metric_delta` `dummy_walk_out`, ADR 1408, provisional)

`dummy_walk_out` is `{"dx": yards, "dy"?: yards, "walk_ms": ms from 1}` (each offset within 100 yd, not both 0). The
dummy is spawned movable (not `stationary`; still passive). In the before phase, which must cast no trigger
(`cast_in_before` false or `trigger_only_after`), the dummy runs by (dx, dy) from where it stands (harness
`move_point`, `MotionMaster::MovePoint` at run speed) and `walk_ms` pass before the reading. The after phase first runs
it back by (-dx, -dy) and waits `walk_ms`, casts the trigger, then runs it out by (dx, dy) again and waits `walk_ms`
before the entry's `wait_ms`. The reading is `distance_2d` from the caster to the dummy (`fields` `{"target":
"dummy"}`). Refused with `setup_only_after` or `attack_swings`. Absent, the scenario is unchanged.

Named points: `phase_steps` (out in the before phase, back in the after phase), `after_trigger_steps` (out after the
trigger), `fixtures` (movable dummy, contract sentence), `model`.

Reaper: Harvesting Grounds 705413 "enemies that try to exit the harvesting ground will be pulled back to its center"
(claim 197, G-39 note g39-197): the control reads the dummy at its walked-out distance, the treatment inside the area's
radius (Effect radius index 18). The pull's own implementation (aura or script) and its timing are not traced, so the
entry states `walk_ms` and `wait_ms` from a look-only run.

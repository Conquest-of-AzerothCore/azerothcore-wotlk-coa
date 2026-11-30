# 1408. A metric delta can walk a movable dummy out

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 3 item 2 (G-39 note g39-197, claim 197); shared tool change under O-12
- Extends: ADR 0582 (`metric_delta` option modules)

## Context

Harvesting Grounds 705413: "enemies that try to exit the harvesting ground will be pulled back to its center" (Effect[0]
27 persistent area aura, radius index 18). `metric_delta` dummies are `stationary` (UNIT_FLAG_DISABLE_MOVE), and the
harness `move_point` (MotionMaster::MovePoint, CoAGameplayTest.cpp:8541-8554) refuses such a creature; no option moved
the dummy out of an area and read where it ended. No C++ change is needed.

## Options

- A `radius_edge` variant: it places dummies, it does not move one.
- Opt-in `dummy_walk_out` on `metric_delta` with a movable dummy and `move_point` steps.

## Decision

`metric_delta` takes `dummy_walk_out` (`{"dx", "dy"?, "walk_ms"}`, offsets within 100 yd, not both 0). The dummy is
spawned movable. The before phase, which must cast no trigger, runs it out by the offset and waits `walk_ms`; the after
phase runs it back and waits, casts the trigger, then runs it out again and waits before `wait_ms`. The reading is
`distance_2d` from the caster to the dummy. Refused with a cast before phase, `setup_only_after` or `attack_swings`.
The judge is unchanged.

## Consequences

- Tests (`metric_delta_options/test_dummy_walk_out.py`, `DummyWalkOutTests`): out in the control, back before and out
  after the trigger, a movable dummy, no move without the field, refusals.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Not runtime-confirmed: the pull's implementation and timing are not traced and no exploratory run was made (no build).
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/dummy_walk_out.md`.

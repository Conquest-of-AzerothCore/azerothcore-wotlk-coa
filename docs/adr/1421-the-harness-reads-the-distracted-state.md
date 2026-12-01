# 1421. The harness reads the distracted state

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 6 (claim 83, mentor M-r10-5, lot B gap G-10, G-39 note
  `.agents/plans/reaper-conformance/flow/tool1/g39-83.md`); shared tool change under O-12

## Context

Whisper of the Lost 520047 ("Distract enemies in target area ... for $s1 s") has Effect[0] 69 DISTRACT:
Spell::EffectDistract turns the target and calls MotionMaster::MoveDistract($s1 x 1000 ms) (SpellEffects.cpp:3775-3789)
and applies no aura. DistractMovementGenerator::Initialize adds UNIT_STATE_DISTRACTED and Finalize clears it
(IdleMovementGenerator.cpp:79-90). The harness read only the root and stun unit states, so neither the distraction nor
its duration could be observed.

## Options

- Read the creature's motion generator type in the controlled slot (needs a slot and enum mapping in the metric).
- Read UNIT_STATE_DISTRACTED, which the generator itself sets and clears.

## Decision

The gameplay harness metric `distracted` returns `HasUnitState(UNIT_STATE_DISTRACTED)` of the step's actor, beside
`rooted` and `stunned` (CoAGameplayTest.cpp). It writes nothing. `run.py` lists it; conformance classes it as a STATE
read promised by `distract\w*`.

## Consequences

- Tests: `test_coverage.py` (`test_a_distracted_state_is_promised_by_a_distraction`); the C++ compiles in the build
  stage.
- No existing scenario reads it; finished-class digests do not move.
- An entry needs a movable creature (MoveDistract returns early under UNIT_FLAG_DISABLE_MOVE, the `stationary` flag;
  `dummy_walk_out` precedent, ADR 1408) that is not engaged when the spell lands (EffectDistract skips an engaged
  target). AssistanceDistractMovementGenerator also holds the state, so the control arm without the cast must read 0.
- Documented in `apps/coa-gameplay-test/README.md`.

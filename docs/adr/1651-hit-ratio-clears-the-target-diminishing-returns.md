# ADR 1651 — `hit_ratio`: the cast target's diminishing returns cleared before each trial

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-D (row 353, lane F8 gap "Row 353"); shared tool change
  under O-12
- **Extends:** the `hit_ratio` behaviour and the harness `clear_diminishing` step (ADR 1647)

## Context

- Frozen Tankard 807809: "Stunned enemies are considered Frozen." (row 353; server fix F-bb-16 merged). The entry
  `stun_frozen` casts 807809 at the dummy before every observed Smash 501034 with Icebound Ancestry 705216 learned
  (Frozen targets lose their armor), expected +100.509%.
- It read +28.69% and +28.61% (lane F8). A diagnostic run showed why: the stun's group
  DIMINISHING_CONTROLLED_STUN is DRTYPE_ALL, so the dummy's diminishing returns grow with each stun (Spell.cpp,
  Unit.cpp `GetDiminishing`, reset 15 s after the last stun ends). At the 3.2 s trial cadence the stun lasted 3625,
  1625 and 625 ms 600 ms after the cast, then the dummy was immune for four casts: Frozen at the Smash for 2 trials
  in 7 (2/7 x 100.509 = 28.7%). Not a server defect: the trial cadence.
- The harness step `clear_diminishing` (ADR 1647) cleared only its player actor's list.

## Options

1. An opt-in `hit_ratio` field `clear_target_diminishing`: a `clear_diminishing` step with a `target` (the cast
   target) at the start of every trial of both arms, before the arm's casts. The harness step gains an optional
   `target`.
2. Wait out the diminishing returns between trials (about 15.5 s after each stun ends, lane F8's estimate): every
   trial grows by that wait, costly at 100 trials and 5 parts.
3. An evidence class for the `has_aura_state` metric so a `metric_delta` reads the Frozen state after one
   undiminished stun per phase: it would prove the state, not the armor effect the text names through Icebound
   Ancestry.

## Decision

Option 1. `CoAGameplayTest.cpp`: the `clear_diminishing` branch of the scenario step dispatcher clears the unit named
by `target` (`GetUnit`, a scenario creature or player) or, without it, the player actor as before. `run.py` `ACTIONS`
accepts the optional `target` (checked as a scenario unit). It is test harness code reached only from a gameplay-test
scenario step: the game server's behaviour is unchanged.
`behaviours.py`: `HitRatioSpec.clear_target_diminishing` (default false), parsed as a boolean, adds the step after
the arm's target auras and before `hit_arm_cast_steps` in every trial of both arms (the non-swing path), and states it
in the contract. Refused with swings, with a cast target that is the casting unit, and on `crit_rate`.

## Consequences

- Absent field: `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31) and 19 with `--stack` is
  byte-identical before and after (`diff -r`).
- Tests: `test_hit_ratio_clear_target_diminishing.py` (registered in `tools/check_source.py`), `test_runner.py` (the
  step's optional target).
- Barbarian entries `807809 behaviour_hit_ratio stun_frozen` and `stun_no_talent` set the field. The worldserver
  must be rebuilt for the step's target.

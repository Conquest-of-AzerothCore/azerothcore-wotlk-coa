# ADR 1593 — An airborne fixture before the judged readings

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m7, lane T5 item T5-f (claim 327); shared tool change under O-12
- **Extends:** ADR 0731 (`moving_before_trigger`, the same harness `set_moving` step)

## Context

- Claim 327: Mechsuit: Activate Jets 801389 "When you hit the ground you blast nearby enemies for
  ${$801390m1+$801390ppl1} Fire damage based on time in the air." The aura's Effect[2] ticks every 250 ms; the tick
  marks it airborne while the player has MOVEMENTFLAG_FALLING or FALLING_FAR, and on the first tick after that without
  the flag casts Jet Exhaust 801390 and removes the aura (`AscensionTinkerAuras.cpp:166-176`).
- Movement flags come from the client. The socketless harness session never falls, so the landing never happens
  (status 4 candidate in M-7-1 if no fixture). The harness already has `set_moving` with `flag: "falling"`
  (`CoAGameplayTest.cpp:8981-9006`), used only for the forward and strafe flags by `moving_before_trigger`.

## Considered options

1. `moving_before_trigger` with `falling`: it holds the flag from before the cast to the reading, so the caster never
   lands before the reading.
2. The harness `fall` action: it runs `HandleFall` for fall damage and never leaves the flag set across an aura tick.
3. A new option that sets the falling flag, waits, clears it and waits before each judged reading, in both phases.
   Chosen; G-21 point 6 allows it as a precondition fixture, since the subject is the 801390 blast, an applied hit.

## Decision

- `airborne_before_reading {"airborne_ms", "landed_ms"}` frames the before and after readings with
  `set_moving falling true`, a wait, `set_moving falling false` and a wait; it measures the caster, without attack swings
  or an expiry reading, and recomputes the scenario timeout.

## Consequences

- Claim 327 gets `801389 behaviour_metric_delta landing_blast` (0 uncast, 1 hit of 801390 on a dummy 5 yd away after
  the cast) and `landing_no_fall` (cast without the fixture, 0), prove f2, ok in both runs.
- Observation, not judged: the script casts 801390 with its own DBC value whatever the time in the air; "based on time
  in the air" has no scaling in the code (lead for the mentor, lane T5 report).
- Entries without the option generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_airborne_before_reading.py`.

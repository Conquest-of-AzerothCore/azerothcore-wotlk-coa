# 1414. A metric delta can read an aura state before its trigger

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 4 item 1 (gap G-8, claims 233 and 328, mentor M-r7-6); shared tool change
  under O-12
- Extends: ADR 0582 (`metric_delta` option modules), ADR 1233 (`before_trigger_reads`)

## Context

Chasing Death 707455: "Deathchaser used against a target below 20% health will now reapply itself at the end of its
duration until they die or until $807418d passes." Its proc 807418 has `TargetAuraState` 2
(`AURA_STATE_HEALTHLESS_20_PERCENT`) in the server DBC set. `metric_delta` places `target_health_pct`'s
`set_health_pct` right before the trigger cast with no wait, while the health aura states are refreshed in
`Unit::Update` (Unit.cpp:843-844). Lot B's prove-13 logged 807418 refused with reason 27 (`SPELL_FAILED_DONT_REPORT`)
on a dummy set to 15%. Mentor M-r7-6 classed it an incorrect test: wait at least 100 ms after `set_health_pct` and read
`has_aura_state` 2 on the dummy just before the cast. The harness metric exists (CoAGameplayTest.cpp:4449); no option
read it. No C++ change is needed.

## Options

- A fixed wait after every `target_health_pct`: moves the scenario, and so the digest, of every finished entry that
  sets it.
- An opt-in option that waits and reads the state immediately before each trigger cast, a precondition only.

## Decision

`metric_delta` takes `aura_state_before_trigger` `{"unit", "state", "expected", "wait_ms"}` (unit caster or dummy,
state 1-32, expected 0 or 1, wait 100-5000 ms). Immediately before the trigger cast of every phase that casts it, the
scenario waits `wait_ms` and reads `has_aura_state`; a read off `expected`, or no read, makes the verdict unmeasured.
The judged value is unchanged. Refused with `attack_swings`.

## Consequences

- Tests (`metric_delta_options/test_aura_state_before_trigger.py`, `AuraStateBeforeTriggerTests`; the option registry
  test requires one file per option): wait and read between the health fixture and the cast, both phases when the
  before phase casts, unchanged scenario without the option, refusals, unmeasured on a mismatch or missing read.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Chasing Death arms: 15% with the state expected present (807418 applied every trial, no reason 27); 50% control with
  it expected absent. Not runtime-confirmed: no exploratory run (the tool worktree has no build).
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/aura_state_before_trigger.md`.

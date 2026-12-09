# 1698. A before-reading floor for metric_delta in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 2 tool lane T9 (controller item T-F2, planner PL-F)
- Builds on: ADR 0174

## Context

Resynchronization 561310: "Upon removal, they are resynced, preventing them from regenerating their health for
$561388d." A `metric_delta` entry reads the caster's health 5000 ms after a neutral cast, without 561388 (before) and
with it (after). The after reading is exact (no regeneration: 5000). The before reading is a regeneration amount the
tooltip does not state, so only a floor is known (above 5000). `after_at_least` (ADR 0174) judges the after reading as
a floor; nothing did so for the before reading.

## Decision

An opt-in `metric_delta` option `before_at_least` (a number): the before reading is judged as at least that value
instead of equal to `before_expected`. Refused above `before_expected` and with `expected_gain` or `expected_ratio`,
which already judge the before reading as a floor. The contract and the verdict explanation state the floor. No
harness change. Absent, the scenario and the judge are unchanged.

## Consequences

- Row 95: entry `561310 resync_no_regen`, ok in both runs of prove `t9c` (before 5294 against the floor 5001, after
  5000).

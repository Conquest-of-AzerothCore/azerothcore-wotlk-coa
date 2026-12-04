# 1555. A hit-ratio arm lead wait may follow auras alone

- Status: proposed (provisional number, renumbered at merge); amends ADR 1025
- Date: 2026-12-04

## Context

ADR 1025 admits an arm `casts_wait_ms` only with arm `casts`. Guardian's Footman's Call 705376 adds 707662, whose
Pulverize bonus the class script recomputes every 1000 ms from the block value. The flat part ("increased by
${$707662m1}") is read at zero block value: every trial sets QA Test +100 Block Value 10037 with its amount at
-100000, and that `set_aura` briefly restores the aura's own amount. In a prove (p10, 166 trials per arm) 162 treatment
hits read 415 against a constant 401 in the control arm, but trial 1 read 434 and trials 49, 55 and 61 read 461: the
bonus was computed while the block value was not yet 0. The four stale hits widened the interval past the judge's
power limit (`insufficient_trials`), with no cast to attach a lead wait to.

## Considered options

1. Add a learn or cast step only to carry the wait. Rejected: it makes a fixture part of the trial's subject.
2. Add a new arm field for a wait after the auras. Rejected: `casts_wait_ms` already sits after the auras and the arm
   casts of every trial, so only its refusal stands in the way.
3. Admit `casts_wait_ms` without arm `casts`. Chosen.

## Decision

- An arm's `casts_wait_ms` (0 to 30000) no longer needs arm `casts`: without them the wait follows the arm's auras and
  aura amounts, before the observed cast of every trial, in both `hit_ratio` and `crit_rate`.
- The contract names the wait "after its auras" when the arm has no casts, and "after its casts [...]" otherwise.
- The refusal before a swing, the range and the trial-limit accounting are unchanged.

## Consequences

- The field was refused in this shape before, so no existing entry changes: every finished class regenerates
  byte-identical.
- Guardian entry 705376 `flat_at_zero_block` (claim 242) waits 1100 ms in both arms, one 707662 refresh after the
  block value reaches 0.
- Tests: `test_behaviours.HitRatioArmLeadTests.test_a_lead_wait_without_arm_casts_follows_the_auras_of_every_trial`;
  `test_bad_leads_are_refused` no longer lists a lead without casts.

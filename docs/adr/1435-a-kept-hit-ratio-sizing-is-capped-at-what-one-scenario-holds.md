# 1435. A kept hit_ratio sizing is capped at what one scenario holds

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, under mentor batch M-r3 (tool task T1, claims 304 and 381); shared tool change under
  O-12
- Extends: [ADR 1372](1372-hit-ratio-pooled-pilot-and-treatment-amount-reads.md) (the pooled pilot)

## Context

Ghostly Magic 803998 and 807889 (Reaper claims 304 and 381), Reliquary of the Lost arm: each trial casts Reliquary
500631 and waits `cast_wait_ms` 5500 for its Soul Bolt 500627 hits, so one scenario holds at most 37 trials per arm
(`hit_ratio_trial_limit`). The prove pilot sizes a label from its verdict's `sized_trials`, capped at the verdict's
`trial_limit`; a label without a pilot verdict or interval keeps its class-file trials, 60 by default. Those 60 trials
do not fit, so the sized generation stopped with `NotModelled` ("waits 858000 ms over 60 trials ... at most 37 trials
fit", reproduced by generating the held entry, lot B gap G-3) and the whole prove ended before its judged runs.

## Options

- A `max_trials` field on the entry: every long-wait entry would need it by hand.
- Pool the kept trials over parts: changes how many scenarios and parts a label is judged on.
- Cap the kept trials at the label's own one-trial `trial_limit`, as a pilot-sized label already is.

## Decision

`conformance.generated_trial_ceilings` gives, for each `hit_ratio` entry whose trials exceed the `trial_limit` of its
one-trial scenario (`behaviours.generated_trial_ceiling`, the limit `pooled_pilot_size` already reads), that limit.
`pilot.hit_ratio_pilot(..., ceilings=)` sizes a label without a pilot verdict or interval at its ceiling when it has
one (`capped: true`, `trial_limit` and the reason in the sizing record); without a ceiling it keeps the generated sizing
as before. Labels with a pilot interval are sized as before. No judge, tolerance or counted read changes.

## Consequences

- Tests: `HitRatioPilotTest.test_a_kept_generated_sizing_beyond_one_scenario_is_capped_at_its_ceiling`
  (test_prove.py) and
  `PooledPilotSizeTests.test_generated_trials_beyond_one_scenario_get_the_scenario_limit_as_their_ceiling`
  (test_hit_ratio_pooled_pilot.py).
- Only `prove` sizing changes; `generate` is untouched, so the finished-class snapshot digests do not move.
- A capped label may end `insufficient_trials`; it then needs parts
  ([ADR 0195](0195-pool-hit-ratio-parts-and-judge-rates-in-points.md)), as before.
- Documented in `apps/coa-gameplay-test/conformance/docs/generate-and-compare.md` (the `prove` pilot).

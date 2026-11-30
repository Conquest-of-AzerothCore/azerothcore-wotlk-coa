# 1374. hit_ratio: a mean ratio across two entries

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0195](0195-pool-hit-ratio-parts-and-judge-rates-in-points.md) (pooled hit_ratio parts)

## Context

Ranger Flank (claim 376) deals its weapon percent twice with a dagger. A within-entry `hit_ratio` (+1000 attack power
against none) cancels the factor: both arms carry it (Ranger pr1 report, design 1). The absolute per-hit means of a
Daggers-set entry and a Polearm-set entry discriminate it (pr1 design 2: 520.72 / 519.51 against 358.04 / 359.51,
ratio 1.454 / 1.445 against a modelled 1.4486 with the doubling and 0.7243 without), but the judge only compared arms
within one scenario, so pr1 read the ratio offline from the verdict texts.

## Decision

- Opt-in `mean_ratio: {of, arm, expected, band_points?}` on `hit_ratio` adds a second expectation `<label> mean_ratio`
  (check `behaviour_hit_ratio`, the entry's metric) carrying this entry's reads of `arm`.
- `compare.evaluate` judges it after the other verdicts, with every run of both labels: each side pooled over its parts
  (`bonus.per_event_sample`), the ratio and its Welch interval (`bonus.bonus_of`, two independent samples), the
  hit_ratio band and status rule (`bonus.bonus_status`).
- Generation refuses a missing partner, the entry itself, or a partner of another metric, critical filter or observed
  spell; the judge refuses (`unmeasured`) parts that did not run, a metric mismatch and missing reads. Swings, rates,
  versus, `expected_token` and stated parts are refused.

## Consequences

- Ranger tool13 prove-05 (a diagnostic: Flank is held for owner question Q-r2-1; the pr1 +1000 attack power entries
  on the Daggers and Polearm sets, 166 trials each, two runs): `582530 behaviour_hit_ratio rap_daggers mean_ratio` read
  1.4620 (99% interval +43.46% to +48.93%) and 1.4583 (+43.18% to +48.49%) against the stated 1.4486 (+44.86%),
  `insufficient_trials` at one part per entry (half-width above half the band); the ratio without the doubling
  (0.7243) lies far outside both intervals.
- No class file names `mean_ratio`, so every finished class regenerates byte-identical (generation before and after,
  `diff -rq`, tool13 notes). The second expectation uses the existing `behaviour_hit_ratio` evidence row (by metric).
- The expected ratio is the author's model of two weapon sets; the verdict names the partner label.
- Tests: `test_hit_ratio_mean_ratio.py` (the ratio expectation and its reads, an entry without the option unchanged,
  refused shapes and partners, pooled means judged ok, a mutant without the doubling alerting, missing parts, another
  metric or a missing read not judged).

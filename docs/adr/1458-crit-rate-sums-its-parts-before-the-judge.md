# ADR 1458 — Crit rate sums its parts before the judge

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Pouch of Stardust 504694 (Starcaller): "Increases the critical strike chance and critical damage of consumed
  Scattered Stars by $s1%." The chance half is a `crit_rate` entry that casts Lunar Lance 801132 on a dummy carrying
  four Scattered Stars 804378 and counts the Scattered Star hits 804995 (ADR 1449).
- Two runs of 250 trials (1000 hits per arm) read `measured`: +9.10 and +11.90 points, 99% intervals about 3 points
  wide on each side against the band of +-2. 250 trials already fill one scenario's 3.6 M ms accelerated cap, so more
  hits cannot come from more trials in one scenario.
- `crit_rate` had no parts: an entry with `parts` wrote one scenario per part, and each part was judged on its own
  under the same label.

## Decision

- `crit_rate` takes the existing entry key `parts` (opt-in, at least 1). Generation already writes one scenario per
  part (`add_behaviour`); the crit rate model now carries `parts` and the contract states that the part's landed and
  critical hits are summed per arm before the judge.
- `behaviour_crit_rate` joins `POOLED_CHECKS`. `compare` collects the parts of a label and judges them once with
  `behaviour_crit_rate_pooled_verdict`: each part is checked as before (its reads, its minimum landed hits per arm,
  its `knows_spell` reads; a failure names the part), then the hits and critical hits of each arm are summed and the
  unchanged judge (Newcombe interval of the share difference, or `treatment_share`) reads the sums. A label with a
  missing part stays `unmeasured` (`N of M pooled parts ran`), as for the other pooled checks.
- The summed hits treat every hit as an independent trial, the judge's own assumption for one scenario; no
  between-part variance term is added.

## Consequences

- No harness change. A single run goes through the same function with one part and gives the same verdict as before;
  entries without `parts` generate unchanged, and the source stage regenerates the finished classes against their
  digests.
- The verdict's `hits_needed_per_arm` is the count at which the interval's half-width equals the band, so it passes
  only when the measured difference lands on the stated value. Sizing a pass that fails at most 0.1% of the time on a
  true stated value needs about (2.576 + 3.29)^2 / 2.576^2, about 5.2 times that count (normal approximation). For
  504694 at the measured shares (60 of 2000 control, 270 of 2000 treatment) that is about 12,550 hits per arm, 13
  parts of 250 trials; 3 parts (3000 hits) pass only about one time in four.
- Tests: `test_crit_rate_parts.CritRatePartsTests` (registered in `test_behaviours.py`), with seeded parts that pass
  when summed, stay `measured` alone, and alert without the bonus.

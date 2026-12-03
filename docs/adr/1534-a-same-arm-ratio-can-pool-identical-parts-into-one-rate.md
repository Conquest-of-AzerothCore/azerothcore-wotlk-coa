# ADR 1534 — A same-arm ratio can pool identical parts into one rate

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-11-A3 (tool item T10-3); shared tool change under O-12
- **Extends:** ADR 1237 (`metric_delta` `same_arm_ratio`), ADR 0195 (pooled parts, rates judged in points)

## Context

- Claims 28 (Lesser Pestilence of Famine) and 30 (of Conquest) state a 20% chance per hit of the Greater Imp. Lot E7b
  judged three 3600 s samples per run, each with its own label and a point estimate against 0.20 +- 0.05, a widened
  band that G-20 forbids. Pooled per run, the 99% intervals (famine 19.46% [17.35, 21.57] and 19.69% [17.57, 21.81],
  conquest 20.96% [18.79, 23.13] and 19.37% [17.27, 21.48]) leave the 18-22% band, so M-11-A3 holds both claims out of
  the count (G-20 step 1) and asks for a pooled proof (step 2).
- One scenario holds about 780 imp hits; an interval inside the band needs several thousand.

## Considered options

1. More labelled samples per entry, pooled by hand: not a verdict of the tool.
2. `same_arm_ratio` `parts`: N identical scenarios under one label, pooled by the judge (ADR 0195 shape). Chosen,
   opt-in.

## Decision

- `same_arm_ratio` takes `parts` N >= 2 in place of `tolerance`, for a `ratio` below 1 (a rate). `generate` writes N
  identical scenarios (`-part-<n>`, the name suffixed) with one label, and the expectation model carries `parts` and
  the option's `pooled_parts`. An entry-level `parts` on the same entry is refused.
- Each part is judged as before up to the ratio: its metric delta verdict, a missing read, a gain of the second metric
  below `least`, or an after reading at or above `main_below`. A part that is not ok decides the pooled verdict (an
  alert first, else the first other status).
- The judge sums the reading's gains (events) and the second metric's gains (trials) over the parts. A part whose
  gains are not whole counts with 0 <= events <= trials is unmeasured. The pooled rate's 99% Wilson interval is
  judged as the proc rates are (`rate_judgement`, `banded_rate`): alert when it excludes `ratio`, ok when it also lies
  inside the larger of 5% of `ratio` and 2 points, else `measured` ("effect present, interval stated, not final",
  G-20). Every part must have run (else unmeasured).

## Consequences

- E8b can pilot 28 and 30 (and the chance halves of 31 and 52) with one part, then size the counted pair; about 12
  parts per claim per run gives a half-width near 1.07 points (M-11-A3 estimate from the p7 hit counts).
- A pooled entry writes no expiry pair (the parts branch of `add_behaviour` returns before it).
- Entries without `parts` are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_same_arm_ratio.py` `SameArmRatioPartsTests` (N parts under one label, the model
  and contract, an entry without parts unchanged, the refusals; seeded parts pooled to 20% are ok, a mutant 30%
  server alerts, too few trials are `measured`, a missing, faulty or short part and a non-zero before arm are not ok).

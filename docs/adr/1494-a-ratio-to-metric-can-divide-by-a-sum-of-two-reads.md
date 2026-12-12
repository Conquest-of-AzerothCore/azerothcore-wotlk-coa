# 1494. A ratio to metric can divide by a sum of two reads

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 1030 (ratio_to_metric), ADR 1472 (the `$q` misc value read, unmodelled as a value)

## Context

Beetle Form 803183: "and your maximum health by $803216q2% of your Intellect and Agility" (Venomancer claim 381.0).
`$803216q2` is EffectMiscValue[1] = 500 (ADR 1472 reads it as `misc_value`, which a value scenario cannot compare), and
the server adds int32(5 x (Intellect + Agility)) to the maximum health (AscensionVenomancerAuras.cpp:146-147). The
stated share is of a sum of two stats; `ratio_to_metric` divides by one read.

## Decision

`ratio_to_metric` takes `sum_fields`, the fields of a second read of the base metric, read right after the base and
added to it, so each judged reading is divided by the sum. Refused with `increments`, or when it names the base read
itself or the measured reading.

## Consequences

- An entry without `sum_fields` generates and judges as before; no finished class uses it, so classes 13, 14, 15, 19
  (and 19 with `--stack`), 20, 21, 23, 25, 27, 30 and 31 regenerate byte-identically.
- Venomancer `max_health_stats`: max_health / (stat 3 + stat 1) gains 5 on a real Beetle Form cast (tolerance 0.01,
  the engine's integer truncation).
- Tests: `metric_delta_options/test_ratio_to_metric.py`.

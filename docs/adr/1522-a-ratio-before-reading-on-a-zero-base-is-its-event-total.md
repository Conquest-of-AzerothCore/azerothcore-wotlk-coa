# ADR 1522 — A ratio before reading on a zero base is its event total

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-8-C5 / M-8-F1 item 5 (tool item T7); shared tool change under O-12
- **Extends:** ADR 1030 (`ratio_to_metric`), ADR 1101 (`increments`)

## Context

- Hellbound Leash 804168 (claim 310): "While active, $s2% of all damage it takes is redirected to you." Lot K4 read the
  split exactly and repeatably: 140 to the caster, 560 kept, 140 / 700 = 0.200 (k4-16 both runs, k4-18 run 1).
- The entry divides the split (`spell_damage_total` of 804168, dummy to caster) by the damage the demon keeps
  (`spell_damage_total` of 28601, dummy to dummy) with `increments`. The before phase has no Leash and no self cast,
  so both reads are 0 and the before ratio 0 / 0 was left missing. The judge then could not read the control, and a
  `target_casts_before` self cast made the before hit random (k4-19).

## Considered options

1. Keep the before self cast: the before reading depends on a random hit.
2. An opt-in flag: with `increments` and an event-total measured metric, a before reading whose base reads 0 is the
   measured total itself. Chosen (M-8-C5).

## Decision

- `ratio_to_metric.zero_base_before: true` keeps the before reading as its measured total when its base reads 0;
  a missing base still leaves it missing, and every other reading is divided as before. The after reading stays the
  increments ratio.
- Refused without `increments` or when the measured metric is not an event total (`coverage.metric_evidence()`).

## Consequences

- Lot E5b can prove the k4-19 form of 310 without `target_casts_before`: expected 0 before and 0.25 (20 / 80, 804168
  Effect[1] `SPLIT_DAMAGE_PCT` 20) after. A server that splits damage without the Leash reads a nonzero before total
  and alerts.
- Entries without the flag generate and judge as before; no finished class sets it, so finished classes regenerate
  byte-identical (snapshot suites).
- Tests: `metric_delta_options/test_ratio_to_metric.py` `ZeroBaseBeforeTests`.

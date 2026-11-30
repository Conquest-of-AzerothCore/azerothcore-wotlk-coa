# 1354. hit_period can place the dummy outside a minimum range

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger lot A and lot B gap T2; extends ADR 0552

## Context

`hit_period` always stood the dummy 3 yd away. A trigger with a minimum range, such as Ranger Toxic Dart 807330
(range index 54), is refused with `SPELL_FAILED_TOO_CLOSE` there and reads 0 hits, so the tick-rate claims on Toxic
Dart and Serrated Shot (Skirmisher 92115, Lethal Wounds 705055, Razorquills 705072 claim 224) had no reading.

## Decision

- `hit_period` takes an optional `dummy_distance`, through the shared `behaviours.dummy_placement` (above 0, up to the
  `metric_delta` limit), and the contract names it. Only the creature's distance changes.

## Consequences

- Run 20261127-175940 (temporary class-file entries, compare in the tool lane's plan folder): Toxic Dart at 10 yd
  without Skirmisher ticks every 2991 ms (3 ticks, ok against 3000). The same entry at the default 3 yd (the mutant)
  reads 0 ticks and stays `unmeasured`.
- Run 20261127-180026: with Skirmisher 92115 learned, Toxic Dart still ticks every 2992.5 ms against the 2100 ms the
  lot A author expects: an alert for the author lane to classify, not a tool matter.
- A travelling trigger lands after its flight (the first tick at 219 to 238 ms at 10 yd), so `read_at_cast` does not
  fit it; the entries run without it.
- Without the option nothing changes; the seven finished classes regenerate byte-identical.
- Tests: `kinds/test_hit_period.HitPeriodDummyDistanceTests`.

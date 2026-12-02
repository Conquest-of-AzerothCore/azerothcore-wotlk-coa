# 1482. A cooldown cut series can judge a flat cut

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01

## Context

`cooldown_cut_series` (ADR 1026) judges each tick's excess fall of a running cooldown as a share of the remaining
cooldown. Venomancer Ambush Predator 800878 cuts Burrow 806154 (300000 ms) by a flat 1000 ms every 1 sec while Skulk is
active: as a share that is 0.33%, inside the 2-point G-19 band, so no cut, a doubled cut and a fivefold cut would all
pass. A single `cooldown_ms` read stays data (ADR 0342), so the claim stayed data in wave c5-B13.

## Options

- A new kind. Rejected: the series, the arms, the tick detection and the period judge are the same.
- A metric for the amount of `SMSG_MODIFY_COOLDOWN`. Rejected: a harness C++ change.
- An opt-in flat target on the existing kind. Chosen.

## Decision

- An entry may state `expected_cut_ms` instead of `expected_pct` (both, or `pct_source` with it, are refused), with
  `cut_source` `[spell, effect]` tying it to that effect's points (generation refuses a mismatch).
- The amount judge then brackets each tick's excess e by the read jitter, `[e - jitter, e + jitter]`, against
  `expected_cut_ms` +- the G-19 band (5% of the value): all inside is `ok`, any wholly outside alerts. A control pair
  whose excess passes the jitter alerts (a flat cut has no share of the remaining cooldown to tolerate). The period
  judge is unchanged. The amount expectation's model carries `unit: "ms"`.

## Consequences

- Without the key the scenario, the models and the judges are unchanged: the finished classes regenerate
  byte-identically.
- Venomancer: Ambush Predator 800878 `cooldown_tick_ms` (1000 +- 50 ms: a cut 10% off or doubled fails).
- Tests: `kinds/test_cooldown_cut_series.FlatCutTests`.

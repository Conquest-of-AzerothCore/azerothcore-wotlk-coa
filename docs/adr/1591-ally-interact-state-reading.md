# ADR 1591 — A state reading for the ally_interact aura form

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m7, lane T5 item T5-c (claim 395); shared tool change under O-12
- **Extends:** ADR 1220 (`ally_interact`), ADR 1516 (its aura form)

## Context

- Claim 395: Charged Battery 570716 "Movement speed increased by $s1% for $d." (aura 31, BasePoints 29 + 1 = 30,
  DurationIndex 29 = 12000 ms). Only the Battery Recharge Station 506051 (Build: Battery Recharge Station 805308) gives
  it, to a grouped player who interacts with it (`sGossipHello`, `AscensionTinkerSummons.cpp:623-642`).
- The aura form read only the ally's `aura` or `aura_apply_count` of the aura (lot L-STA gaps.md); setting 570716 with
  `set_aura` is refused because the aura is the subject (G-21 point 6), and the blink form reads positions only.

## Considered options

1. A new option that interacts and reads any metric: duplicates the aura form's ungrouped control.
2. The aura form with a state metric: `run_speed_rate` without fields, the same ungrouped control and grouped
   treatment. Chosen; the allowed state metrics are one tuple (`STATE_METRICS`), so another one is a one-word change.

## Decision

- `ally_interact {"entry", "aura"}` accepts `metric: "run_speed_rate"` with empty `fields`, besides `aura` and
  `aura_apply_count` of the aura. The contract names the state and the aura that changes it.
- `run_speed_rate` keeps its evidence class (`state`, promised by "movement speed", `coverage.STATE_PROMISES`).

## Consequences

- Claim 395 gets `570716 behaviour_metric_delta battery_speed`, `battery_held` and `battery_gone` (prove c1, ok in
  both runs): 1.0 ungrouped, 1.3 grouped 3000 and 11000 ms after the interaction, 1.1 at 13500 ms (570716 gone; the
  station, which pulses every 1000 ms, gives back Depleting Battery 560774, +10%, `AscensionTinkerSummons.cpp:546,
  615-618`).
- Entries reading an aura generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_ally_interact.py` (`StateReadTests`).

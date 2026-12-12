# ADR 1585 — The ally_interact vehicle form

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 item T4-f (claim 66); shared tool change under O-12
- **Extends:** ADR 1220 (`ally_interact`), ADR 1516 (its aura form)

## Context

- Claim 66: Battle Turret X-13 504680 "Allies can enter the turret giving them access to unique abilities and the
  turret's health pool for the duration." 504680 summons 457772 (VehicleId 116, device AI); its `sGossipHello`
  (`AscensionTinkerSummons.cpp:623-633`) seats a living player within 5 yd who is the creator or in the creator's
  raid (`Player::EnterVehicle`).
- `ally_interact` read only positions or auras; the harness already has `vehicle_base_entry` (the entry of the unit's
  vehicle base, 0 on foot), with no evidence class in `coverage`.

## Considered options

1. A charm or seat read in `CoAGameplayTest.cpp`: not needed, `vehicle_base_entry` exists.
2. `{"entry": N, "vehicle": true}`: the aura form's ungrouped control and grouped treatment, reading
   `vehicle_base_entry`. Chosen.

## Decision

- `ally_interact` takes `vehicle: true`, alone with `entry`; the entry casts in both phases and reads the ally's
  `vehicle_base_entry` without fields.
- The option declares `vehicle_base_entry` as a `state` metric, promised by "enter", "vehicle" or "ride".

## Consequences

- Claim 66's "Allies can enter the turret" half gets `504680 behaviour_metric_delta ally_enters` (prove f3: 0
  ungrouped, 457772 grouped, ok in both runs). "Unique abilities" and "the turret's health pool" are not read.
- The entry's cast-failure voiding excepts two background casts refused with SPELL_FAILED_DONT_REPORT (27) in prove
  f2: Self-Sustaining Technology 707698 and the X-13 field 524935.
- Entries without `vehicle` generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_ally_interact.py` (`VehicleTests`).

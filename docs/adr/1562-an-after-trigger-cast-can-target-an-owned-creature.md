# ADR 1562 — An after-trigger cast can target a creature the caster owns

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-2-2 (lane T item T-3, claim 107); shared tool change under O-12
- **Extends:** ADR 1028 and ADR 1161 (`after_trigger_casts`)

## Context

- Beacon Charging 524834 (claim 107): "Beacons now have Overcharge effects which can be activated by healing them with
  Repair Shot or using Overcharge." A Repair Shot (801707 chain) that hits a creature the Tinker owns calls Overcharge
  on it when the Tinker has 524834 (`AscensionTinkerAbilities.cpp:275-277`); an overcharged Restorative Beacon (entry
  50037) casts 560710 on allies in 15 yd (`AscensionTinkerSummons.cpp:209-212`).
- `after_trigger_casts` casts only at the caster, the dummy or the ally. The harness player `cast` step already accepts
  `target_owned_entry` (`CoAGameplayTest.cpp`, the player's own living creature of that entry), and `run.py validate`
  accepts it without `target`.

## Considered options

1. The beacon summon as a setup cast and Repair Shot as the trigger: the trigger has no owned-creature target either.
2. A harness change: not needed, the step exists.
3. A `target_owned_entry` key on an `after_trigger_casts` item. Chosen: Python only.

## Decision

- An `after_trigger_casts` item may carry `target_owned_entry` (a positive creature entry) instead of `target` and
  `destination_unit` (both refused with it). Its cast step sends `target_owned_entry` and no `target`; the contract
  names the cast "at its own creature N".

## Consequences

- Claim 107's Repair Shot route is read as 0 heals of 560710 from the beacon before 524834 is learned and 1 after
  (`repair_shot_overcharge`, ok x2: a beacon built by the trigger 801801, Repair Shot at it 1600 ms later in both
  phases).
- Without the key the steps and the contract are unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_after_trigger_casts.py` (the cast step and contract, refused shapes).

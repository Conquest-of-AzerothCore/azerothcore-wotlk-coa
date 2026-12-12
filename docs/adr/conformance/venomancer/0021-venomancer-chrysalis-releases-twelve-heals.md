# 0021. Chrysalis releases twelve heals

- Status: accepted (mentor decision D-21, 2026-12-01; cause in the cycle-5 root-cause study c7, item 4)
- Date: 2026-12-01

## Context

Chrysalis 808082: "When the chrysalis matures, each of the next $808083n direct attacks against the target heals them
for the stored amount." 808083 has ProcCharges 12. The c5-B10 pair read 7 heals for 8 and for 13 hits.

Cause: the class spends the charges by hand and turns the core's charge use off (`AscensionVenomancerAuras.cpp`,
`SetCharges(12); SetUsingCharges(false)`). Its proc (`AscensionVenomancerEvents.cpp`, case 808083) decrements with
`SetCharges(GetCharges() - 1)`, but `Aura::SetCharges` sets `m_isUsingCharges` to `charges != 0`
(`SpellAuras.cpp`). From the second hit on, `Aura::PrepareProcToTrigger` also takes a charge: 12, 11, 9, 7, 5, 3, 1,
and the seventh hit finds 0 and removes the aura.

## Options

- Switch the core's charge use off again after the hand decrement. Chosen: one line, the class keeps its own count.
- Drop the hand decrement and let the core consume. Rejected: the class turns charge use off in two places on purpose,
  and the removal at the last charge would move to the core.

## Decision

- Case 808083 calls `SetUsingCharges(false)` after `SetCharges(GetCharges() - 1)`.

## Consequences

- Regression: `808082 behaviour_metric_delta release_count` (13 direct hits after the chrysalis matures: 12 heals of
  808084) turns from alert to ok.
- Observation, not changed: `AscensionVenomancerAbilities.cpp` (504737) and `AscensionVenomancerContracts.cpp`
  (505203) also call `SetCharges(n - 1)` on auras the class set to `SetUsingCharges(false)`; whether a core proc then
  takes a second charge was not traced.
- Reruns: the 808082 entries.

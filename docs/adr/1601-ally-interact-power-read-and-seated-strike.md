# ADR 1601 — Ally power read and seated strike in ally_interact

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9, lane T6 item T6-d (claim 391; claim 66 health-pool half); shared tool change
  under O-12
- **Extends:** `metric_delta` option `ally_interact` (ADR 1220, 1516, 1585)

## Context

- Battery Recharge Station 805308 "replenish $570715s1% maximum health and mana, and $570715s2% maximum Rage,
  Energy, Focus, and Runic Power" (claim 391): the station's gossip hello restores 15% of the interacting player's
  maximum mana (Mana(), an energize of 561267) and 50% of each other power whose maximum is above 0
  (EnergizeBySpell 570715), AscensionTinkerSummons.cpp:623-642.
- The `ally_interact` aura form read only an aura, an apply count or `run_speed_rate`.
- The energize logs cannot be read on the ally: the harness filters them by the reading actor as caster, and the
  Tinker is the caster.
- Claim 66 "the turret's health pool": `ally_strikes` landed before the interaction (lot L-END3a probe p7), so no
  strike reached a seated ally.
- A probe (2026-12-06) read every CoA class 12-32 at level 60: Rage 1000, Energy 100 and Runic Power 1000 for all,
  Focus 100 for Ranger 21 only, mana for 13, 15, 16, 22-29, 31 and 32.

## Options

1. Read the energize logs on the caster with the ally as target: the measured actor of `ally_interact` is the ally.
2. Read the ally's power after the interaction, emptied before the trigger, with regeneration off, divided by its
   maximum (`ratio_to_metric`). Python only.
3. For the seated strike, move `ally_arm` `ally_strikes` after the interaction when the vehicle form asks for it.

## Decision

Option 2 (`power` with `{"power": index}`, requiring `disable_regeneration` and `ally_power` `[[index, 0]]`) and
option 3 (`"strike_seated": true` on the vehicle form, reading the ally's `health`).

## Consequences

- Claim 391 proved 2026-12-06 (prove d1, both runs): 0 ungrouped; grouped 385 of 2567 mana (0.149981, Witch Doctor
  13) and 0.5 of Rage, Energy, Runic Power (Witch Doctor 13) and Focus (Ranger 21).
- The seated-strike probe (2026-12-06) struck the seated ally (vehicle_base_entry 457772) for 953 and the ungrouped
  ally on foot for 925; the X-13 kept 2370 health in both phases. The server gives the passenger no share of the
  turret's health pool; claim 66's health-pool half stays open for an owner ruling, with no server change.
- Existing entries without these fields generate the same scenarios.

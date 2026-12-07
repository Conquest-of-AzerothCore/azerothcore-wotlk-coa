# ADR 1573 — `internal_cooldown_gate` accepts a forced ranged crit

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-4-6 and designs-m4 (lane T2 item T2-i, claim 411); shared tool change under
  O-12
- **Extends:** the `internal_cooldown_gate` kind's `force_crit`

## Context

- Tinker claim 411, Scrapshielding 806627: "Can occur only once every 10 seconds." The proc needs a critical damage
  or healing event of the caster (`AscensionTinkerEvents.cpp:134`, a 10000 ms timer). Lot C tried Rocket Launcher
  500235 with a forced spell crit: no event (whether its triggered hit 500220 feeds the handler was not diagnosed).
- The gate's `force_crit` accepts `melee` and `spell` only; Scrap Shot 500549 is a ranged attack (DmgClass 3).

## Considered options

1. Rocket Launcher with `spell`: failed once, cause unknown.
2. A `forced_roll` on the crit: the roll is the proc's, not the hit's.
3. `ranged` in the gate's `force_crit` map (`ranged_crit_rating`, the rating the other kinds already use). Chosen.

## Decision

- `force_crit: "ranged"` sets `ranged_crit_rating` to the forced value on the caster.

## Consequences

- Claim 411 gets an `internal_cooldown_gate` entry with Scrap Shot at a dummy 20 yd away.
- Entries with `melee`, `spell` or no `force_crit` generate unchanged; finished classes regenerate byte-identical.
- Tests: `test_behaviours.py` `IcdGateScenarioTests.test_a_ranged_force_crit_scenario_sets_the_ranged_rating`.

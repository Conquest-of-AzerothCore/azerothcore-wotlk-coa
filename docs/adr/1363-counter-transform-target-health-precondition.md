# 1363. counter_transform brings the dummy to the health a counted spell requires

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-21 point 6; amends ADR 1357 (`counter_transform`)

## Context

Dirty Fighter 806978 counts critical strikes "with Skullpiercer or Assault" (Ranger claim 399). ADR 1357 proved the
Skullpiercer arm. Assault 803108 has `TargetAuraState` 2 (`AURA_STATE_HEALTHLESS_20_PERCENT`, Spell.dbc 4e4ed9ba:
"Only usable on enemies below 20% health"), so a counted Assault cast at the full-health dummy is refused and the arm
could not be written.

## Decision

- When `counted_spell` has a health `TargetAuraState`, the scenario adds the existing
  `values.required_target_health_steps` (the `TARGET_HEALTH_FIXTURES` percent, 15 for below 20%, through the
  harness's `set_health_pct`, then its 1000 ms wait) once, after the learn steps and before the first counted cast.
  The dummy (50,000,000 health) stays below the threshold through the casts; `set_health_pct` cannot raise health, so
  the step is not repeated.
- The contract names it as a precondition fixture, not the subject of any check.
- No new field: the DBC row decides. A counted spell without a health state generates as before.

## Consequences

- Existing entries (Falconstrike 573060 on Quick Shot, Dirty Fighter 806978 on Skullpiercer) and the finished classes
  regenerate byte-identical.
- An Assault arm entry (`counted_spell` 803108, `force_crit: "melee"`) generates with the health step; the existing
  crit reads make a refused cast unmeasured, not ok.
- Tests: `kinds/test_counter_transform.py` (one health step at 15% before the first cast for Assault, none for
  Skullpiercer or Quick Shot, the contract sentence, the Assault arm's ok, early-transform alert and refused-cast
  unmeasured verdicts).

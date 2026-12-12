# ADR 1629 — A proc chance modifier sum is capped at one hundred

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor rulings M-17-2 and M-17-3a (lane T item T-D2); shared tool change under O-12
- **Extends:** ADR 0586 (`chance_modifiers`), ADR 1612 (DBC points triple)

## Context

- Claim 81: Zenith 712389 Effect[0] is a flat SPELLMOD_CHANCE_OF_SUCCESS of +100 on the Weapon Engraving mask. Held
  on Fire Engraving 653211 (30%), `chance_modifiers` summed 30 + 100 = 130 and `proc_plan` refused the entry with
  negative trial counts. Only the per-stack form (`per_stack_chance`) capped its sum at 100.
- A chance cannot exceed 100%, so the cap hides nothing for a +100 clause: every roll fires.
- At 100% the band and residual sizings (`p (1 - p)`) gave zero trials, and `baseline_attempts` took the logarithm
  of zero.

## Considered options

1. Leave the sum uncapped and let the author write a 100% entry by hand: no such kind exists.
2. Cap the sum at 100 in `proc_chance` and in `compare`, and size a 100% chance by the all-fired interval. Chosen.

## Decision

- `proc_chance` caps the aura chance plus the `chance_modifiers` points at 100; `compare` (`stated_chance`) applies
  the same cap when the model has `chance_modifiers` or `chance_modifier_points`.
- A 100% chance is sized so that an all-fired run's Wilson interval clears the band edge: `certain_trials(z)` is the
  smallest N with N / (N + z^2) >= 1 - band (127 trials at the 99% z, 231 at the residual z of target 0.001).
  `band_trials_needed` and `residual_sizing` use it at p = 1, and `proc_plan` takes the residual count as its need
  there. The band judges the run as any banded rate: an interval inside 95-105% is `ok`, one below it alerts.
- `baseline_attempts` at 100% is the minimum baseline count.

## Consequences

- Entry 653211 with Zenith 712389 held, `chance_modifiers` [[712389, 712389, 0]]: 30 -> 100 (claim 81).
- A chance above 100 before the cap was refused at generation, so no finished class entry changes (`snapshots`).
- Test: `test_chance_modifier_cap.py`.

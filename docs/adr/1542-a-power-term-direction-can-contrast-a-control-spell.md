# 1542. A power term direction can contrast a control spell

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

`power_term_direction` proves that a talent adds a damage term that grows with a power (attack power, block value,
...): the same spell is cast before and after the talent is learned, at a low and a high power. Ram 573211 states
its block value term in its own tooltip ("scaling with your block value"); the server adds the worn shield's block
value to its effect 0 (`AscensionGuardianCompletion.cpp`), so there is no talent to learn and the control arms of
the existing design would already grow (ADR 1540, Guardian claim 347).

## Options

- `stat_slope` on Ram alone: judges a figure, but the tooltip gives none for the term.
- A `control_spell` in place of the talent: the control arms cast a spell without the term (Pulverize 573292 without
  Footman's Call), the treatment arms cast the spell under test. The interaction stays (treatment growth) - (control
  growth), so a power that moved every hit (armor, a global modifier) is still cancelled. Chosen.

## Decision

- An entry takes exactly one of `talent` and `control_spell`. With `control_spell` the arms are: the control spell
  at low then high power, the cast spell at high then low power; both spells are learned at the start and nothing
  between the arms. `cast_power` is required and pays both flat costs; `hit_spell` and `sample` are refused.
- The model carries `control_spell` and `cast_spell` only with the option; the alert texts name the two spells.

## Consequences

- Every existing entry (with `talent`) generates a byte-identical scenario, model and verdict text.
- Guardian Ram 573211 `block_value_control`: Pulverize 550 at 72 and 1072 block value (growth 0), Ram growth about
  925 per +1000 block value (z about 100), ok in a counted pair; the mutant with Ram as its own control alerts in both
  runs.
- Ram's own armor debuff 807184 builds during the first Ram arm (high power), which can only lower the measured growth.

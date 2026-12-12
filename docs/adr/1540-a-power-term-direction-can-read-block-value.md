# 1540. A power term direction can read block value

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04
- Extends: ADR 1192 and 1269 (power term direction and its stat options)

## Context

Guardian Footman's Call 705376: "Damage dealt by Pulverize is increased by ${$707662m1}, plus an additional amount
scaling with your block value." The text states no figure for the block value term; the server's 0.3 of the shield
block value (`AscensionGuardianCompletion.cpp`, `DynamicAmount` of 707662) is a local-policy number (M-1-D), so the
direction alone is judged. `power_term_direction` judges a stated-without-figure term on four arms (control low and
high, learned high and low) but only for attack power, Agility, maximum health and defense rating; `stat_arms` reads
no damage event metric (lot V pass 2 gap V2-2).

## Options

- `stat_arms` input `block_value`: also needs a damage output metric and its sampling; larger diff.
- `power_term_direction` `power_metric: "block_value"`: one metric name, one aura check. Chosen (smaller diff).

## Decision

- `power_metric` accepts `block_value`: the power aura must carry aura 158 `SPELL_AURA_MOD_SHIELD_BLOCKVALUE` or 150
  `SPELL_AURA_MOD_SHIELD_BLOCKVALUE_PCT`, the read is `block_value`, and the attack power is held equal in every
  read, as for the other non-attack-power metrics.

## Consequences

- Entries without `power_metric: "block_value"` are byte-identical.
- Guardian claim 242: Pulverize damage grows by 273 per +1000 block value only with 705376 learned (control growth
  -0.15 / +0.20, not significant); the same entry learning an unrelated spell instead of the talent alerts.
- Ram 573211 ("scaling with your block value" on its own damage) has no talent to contrast, so this kind cannot judge
  it; its lot needs another design.

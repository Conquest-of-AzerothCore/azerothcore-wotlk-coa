# 0006. Tinker Innate Brilliance drain counts its per-level points once

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-6-3 (fix note F-tk-4, confirmed defect after its step 0)

## Context

Magic Augmentation 572545 (Tinker claim 156): "and drains `${$653244m1+$653244ppl1+$RAP*.1}` of your target's mana."
653244 Effect[0] is SPELL_EFFECT_POWER_DRAIN, BasePoints 4, DieSides 1, RealPointsPerLevel 3.0, BaseLevel = SpellLevel
20 (Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba): 4 + 40 x 3 + 1 = 125 at level 60, plus int(0.1 x RAP). G-44
(the server follows the DBC per-level points) gives the same 125. Live combat logs hold no 653244 or 653273 event
(coa-history, 186 logs), so the tooltip governs.

The Scrap Shot hook casts 653244 with `SPELLVALUE_BASE_POINT0 = Amount(653244, 0, player) + int32(RAP x 0.1)`
(`AscensionTinkerAbilities.cpp:287-289`). `Amount` with a caster is `CalcValue(caster)`, already level-scaled (125).
`Spell::SetSpellValue` stores `CalcBaseValue` of it (minus the die), and at the hit `SpellEffectInfo::CalcValue(caster,
&bp)` adds the 40 x 3 per-level points a second time: 245 + int(0.1 x RAP) before the done and taken multipliers.

Step 0 (before the change, enemy player without regeneration, two arms): RAP 236 drains 187, RAP 2236 drains 327 in
both runs. Slope (327 - 187) / (223 - 23) = 0.70 is the combined multiplier; intercept 187 / 0.70 - 23 = 244, inside
245 +- 2 (double scaling), not 125 +- 2. The 0.70 is the class tuning 887016 (x0.8) and a further x0.875 on the enemy
player that is not identified; it is the same with and without the change.

## Options

- Keep the hand-off: the drain carries 120 extra points at level 60.
- Subtract the per-level part from `Amount(653244, 0, player)`: two scalings that cancel.
- Hand over the unscaled base `Amount(653244)` (no caster: BasePoints + die, 5) so the hit's `CalcValue` scales it once.

## Decision

`Amount(653244)` replaces `Amount(653244, 0, player)` in the 653244 hand-off. Nothing else changes.

Regression (class file, claim 156): `653273 behaviour_metric_delta mana_drain` and `mana_drain_rap`, the parked lane T3
design with `enemy_regeneration_off` (ADR 1578), at RAP 236 and with `player_ranged_attack_power` 2000. The before
phase (Scrap Shot without 653273) is the control at 2435 mana. Expected 0.70 x (125 + 23) = 103 and
0.70 x (125 + 223) = 243, tolerance 1. Counted pair after the change: 2435 -> 2332 and 2435 -> 2192, both runs; the
other 572545 and 653273 entries (fourth, third, range, scrap_shot, duration) stay ok. Value link:
`572545 effect_value 653244e0 #2` (the C0 read 125, without the script's RAP term) to both drain labels.

## Consequences

- Innate Brilliance drains 120 less mana at level 60 (before the multipliers), matching the tooltip.
- Effect modifiers on 653244 Effect[0], if any, are no longer applied twice either (`CalcValue` without a caster skips
  `ApplyEffectModifiers`).
- Only Tinker's own abilities file changes. No other Tinker `CastCustomSpell` hand-off passes `Amount(x, slot, caster)`;
  of the literal hand-off targets (560786, 561267, 573054, 578346, 653244, 681308, 706255) only 653244 has
  RealPointsPerLevel.

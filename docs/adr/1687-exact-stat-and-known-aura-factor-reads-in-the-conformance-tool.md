# 1687. Exact stat and known aura factor reads in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 1 tool lane T1 (mentor batch M-1, M-1-2b and the alert table of M-1-2e)
- Builds on: ADR 0135, ADR 0141, ADR 1472

Two opt-in reads for the Chronomancer (class 22). No finished class lists either key, so their generation and their
verdicts are unchanged (guide 14.5).

## A. A stat scale passive reads the pre-truncation before value

### Context

Five passives raise Spirit by a percentage: Artificer's Empowerment 806167 (+8 %), 807895 (+16 %), 807896 (+25 %)
and Rippling Power 806300 (+8 %), 807893 (+15 %). The reference Human reads Spirit 135 before the learn and 146, 146,
156, 157 and 169 after it. `passive_delta` expected the truncation of 135 x the factor (+10, +10, +20, +21, +33) and
raised five alerts, each one point below the reading.

The engine computes a stat as `((base x base_pct) + total_value) x total_pct` in float (`Unit::GetTotalStatValue`,
`Unit.cpp:13784-13797`), with `total_pct` the product of the `SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE` auras
(`AuraEffect::HandleModTotalPercentStat`, `SpellAuraEffects.cpp:4629-4644`), and stores the truncation
(`Player::UpdateStats`, `SetStat(stat, int32(value))`, `StatSystem.cpp:159-161`). The scenario's parallel `stat_exact`
read (`Player::GetExactStatValue`) gives 135.95999 before the learn: 132 x 1.03, which matches The Human Spirit 20598
(aura 137, Spirit, +3 %) on the Human reference character. The after values are 146.8368, 156.354, 157.7136 and
169.95, the product of 135.96 and the stated factor. The server applies the stated percentage; the model started
from the truncated 135.

Every finished class's reference character is built the same way. One finished verdict has this shape (Runemaster
561351 `stat 4`, 100 to 111 for +10 %, an alert in its count of record); its exact reads are not in the record.

### Options

1. No change, record the five as known engine rounding: false, the engine truncates once, at the end.
2. Start every `stat` `scale` rule from the exact before value: changes finished-class verdicts without a rerun.
3. Opt-in class-file key.

### Decision

Option 3. `passive_stat_exact_before: true` makes `compare.exact_before_verdict` judge a single-reading
`passive_delta` on the `stat` metric with relation `scale` from the parallel `stat_exact` reads: the expected integer
delta is the truncation of the float emulation (`engine_percent_value`, ADR 0141) of the exact before value times the
stated factor, minus the integer before value; the verdict is `ok` only when the integer delta equals it and the exact
delta is within 0.01 of the exact before value times the stated percentage. Without the exact reads, or for another
metric or relation, the existing rules apply. Combined effects (`judge_combined`) keep their rule.

## B. A known aura's factor in a tooltip counts once

### Context

Forty-four Chronomancer heal ranks print the class aura in their formula, for example Epoch 504575
`${($m1+0+$SP*0.5)*((100+$887010ppl3)/100)}`. 887010 effect 2 is aura 136 (healing done, misc 127, base points -1,
`EffectRealPointsPerLevel` -0.4): -20 % at level 60. With 887010 in `known_auras` (I-0), the reader evaluated the
factor (0.8) and the hit model folded aura 136 again. I-0's focused run: Epoch `effect_value` expected 655.6 against
the `CalcValue` mean 821.375 (the engine's `CalcValue` has no healing-done modifier), and `hit_mean` expected 523.591
(0.64 of the bare formula) against 653.87 (the server applies aura 136 once). Fortify Timeline 804491, 807455-807458
and Correct the Mistake 572360 show the same.

Starcaller (finished) prints `$887014ppl3`; 887014 effect 2 has no per-level points, so its factor reads 1.

### Options

1. Divide the `effect_value` expectation by the factor and skip the fold in the hit model: two special cases for one
   cause.
2. Remove the known aura from `known_auras`: the hit model of heals whose text lacks the factor would lose it.
3. Opt-in token read: a `$<id>pplN` of a known aura reads 0, so the text gives the bare formula and the hit model
   folds the aura once.

### Decision

Option 3. `token_reads` name `known_aura_factors`: `Tooltip.math_variable` returns 0 for `$<id>pplN` when `<id>` is
in `CasterStats.known_auras` (copied from the class file by `profile.character_of` under the switch only, so the
`CasterStats` of every other class is unchanged). An `effect_value` read compares
the bare formula with `CalcValue`; a heal hit carries the factor once, through the known modifier.

## Consequences

- Measured in the lane's focused runs (`P/c1/lot-t1/compare-spirit`, `P/c1/lot-t1/compare-heal`, plans folder): the five
  Spirit reads `ok` at +11, +11, +21, +22, +34 with exact deltas within 0.01; Epoch `effect_value` 821.875 against
  819.5 and `hit_mean` 656.52 against 655.20, Fortify Timeline 807458 `hit_mean` 226.08 against 226.0 (9 of 9 parts),
  Reverse Wound 572628 `effect_value` 914.82 against 916.5, Correct the Mistake 572360 399.47 against 401.39, all `ok`.
- A neighbouring percentage misses the exact Spirit delta (+7 % or +9 % at 135.96 moves the exact value by about 1.4).
- A check that reads a known-aura heal from the tooltip and compares it with a landed heal without the known-modifier
  fold now expects the bare value; behaviour entries state their own expected values.
- A finished class adopts either key only with its own rerun.

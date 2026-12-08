# 1659. A stat scale passive reads the pre-truncation before value

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 1 tool lane T1-b (mentor batch M-1, alert table M-1-2e)
- Builds on: ADR 0135, ADR 0141

## Context

Five Chronomancer passives raise Spirit by a percentage: Artificer's Empowerment 806167 (+8 %), 807895 (+16 %),
807896 (+25 %) and Rippling Power 806300 (+8 %), 807893 (+15 %). The reference Human reads Spirit 135 before the
learn and 146, 146, 156, 157 and 169 after it. `passive_delta` expected the truncation of 135 x the factor (+10, +10,
+20, +21, +33) and raised five alerts, each one point below the reading.

The engine computes a stat as `((base x base_pct) + total_value) x total_pct` in float (`Unit::GetTotalStatValue`,
`Unit.cpp:13784-13797`), with `total_pct` the product of the `SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE` auras
(`AuraEffect::HandleModTotalPercentStat`, `SpellAuraEffects.cpp:4629-4644`), and stores the truncation
(`Player::UpdateStats`, `SetStat(stat, int32(value))`, `StatSystem.cpp:159-161`). The scenario's parallel `stat_exact`
read (`Player::GetExactStatValue`) gives 135.95999 before the learn: 132 x 1.03, which matches The Human Spirit 20598
(aura 137, Spirit, +3 %) on the Human reference character. The after values are 146.8368, 156.354, 157.7136 and
169.95, the product of 135.96 and the stated factor. The server applies the stated percentage; the model started
from the truncated 135.

Every finished class's reference character is built the same way, so the same model applies to their stat passives;
one finished verdict (Runemaster 561351 `stat 4`, 100 to 111 for +10 %, alert in its count of record) has this shape.
Changing the rule for every class would change finished-class verdicts (guide 14.5).

## Options

1. No change, record the five as known engine rounding: false, the engine rounds once, at the end, as the model
   should.
2. Change the `scale` rule of every `stat` passive to start from the exact before value: right for every class, but it
   changes finished-class verdicts without a rerun.
3. Opt-in class-file key that makes the `stat` `scale` rule start from the exact before value.

## Decision

Option 3. `passive_stat_exact_before: true` in a class file makes `compare.exact_before_verdict` judge a
`passive_delta` on the `stat` metric with relation `scale` and a single reading from the parallel `stat_exact` reads:
the expected integer delta is the truncation of the float emulation (`engine_percent_value`, ADR 0141) of the exact
before value times the stated factor, minus the integer before value; the verdict is `ok` only when the integer delta
equals it and the exact delta is within 0.01 of the exact before value times the stated percentage. Without the exact
reads, or for another metric or relation, the existing rules apply.

## Consequences

- Each of the five Spirit reads now proves its percentage twice: the integer the game uses and the exact delta, which
  a neighbouring percentage misses (+7 % or +9 % at 135.96 moves the exact value by about 1.4).
- No finished class lists the key; their generation and their verdicts are unchanged. Whether Runemaster 561351 has
  the same cause is not checked here (no exact read in its count of record); a finished class adopts the key only
  with its own rerun.
- Combined effects of one passive on one stat (`judge_combined`) keep their rule.

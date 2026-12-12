# 0034. Rapid Acceleration heals 15% of the 15 received ticks, times the class factor

- Status: accepted
- Date: 2026-12-08
- Mentor ruling: M-3-10 (confirmed defect, item F32, the live value), lane LE fix note fn-le-1
- Claim: row 100, behaviour entries `570149 rapid_heal_slope`, `570149 rapid_heal_p0`, `570149 rapid_tick_p0`

## Context

Rapid Acceleration `570149`: "Your Accelerated Recovery instantly heals the target for $s2% of the total periodic
effect." Effect 1 BasePoints 14 + 1 = 15 (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`). The class hook `ApplyRapidAcceleration`
(`AscensionChronomancerTime.cpp`) cast `804500` for the stored tick amount x `GetTotalTicks()` x 15%. The stored
amount of a periodic heal is taken before the caster's `SPELL_AURA_MOD_HEALING_DONE_PERCENT`
(`SpellAuraEffects.cpp` `HandlePeriodicHealAurasTick` applies it per tick), and `804500` ignores caster modifiers
(class contract), so the class tuning `887010` effect 2 (-20% at level 60) never reached it. Lane LE measured
`804500` = 2.815 x the received tick at two powers (x2). `GetTotalTicks()` also counts the ticks Eternal `706777`
adds (+6000 ms on Accelerated Recovery).

Three values: the text 0.15 x 15 = 2.25 ticks; ours 2.81; live 1.789 x the next non-critical received tick (median
of 2,197 pairs in 9 caster-logs, 2026-08-09 to 08-24, the same on 21 s and 15 s applications) = 2.25 x 0.8.

## Options

- 15% of the stored amount x the extended tick count (the previous code). Rejected: fits neither the text nor live.
- 15% of the text's total (2.25 ticks). Rejected: live reads 1.79.
- 15% x 15 x the received tick x the class factor (0.15 x 15 x 0.8 = 1.8 ticks). Chosen (M-3-10): live, and no
  invented number (0.12 x 15 gives the same value and is not separable).

## Decision

- `ApplyRapidAcceleration` takes the tick as the tick handler leaves it on the caster's side (the stored amount x
  `GetTotalAuraMultiplier(SPELL_AURA_MOD_HEALING_DONE_PERCENT)`), the rank's DBC duration over its amplitude
  (15000 / 1000 = 15, not the count extended by Eternal), $s2 and the class factor read from `887010` effect 2
  (`1 + amount / 100`, 1 when the aura is absent). The target's healing taken modifiers apply to `804500` itself, so
  the target receives 1.8 x the tick it receives.

## Consequences

- Prove `lf-b` runs 1 and 2: `rapid_heal_slope` +761 per hit for +2000 bonus healing (stated 0.15 x 15 x 0.8 x 0.2116
  = 0.38088 per point, +761.8), ok; `rapid_slope` unchanged (+423 for +2000), ok; at 0 bonus healing `804500` reads 135
  against a tick of 75 (`rapid_heal_p0` `mean_ratio` 0.12 per cast of 15 ticks = 1.80 ticks), ok; with Eternal learned
  the tick (75) and `804500` (135) are unchanged (`rapid_tick_p0` and `rapid_heal_p0` ratio 1.0), ok. Before the fix
  the code would have read 21 ticks with Eternal (code reading, not measured).
- Text list (class end): the class factor is missing from the tooltip.
- Accelerated Recovery's live tick rhythm (card Q-ch-12) does not change this value: the count is the rank's 15.

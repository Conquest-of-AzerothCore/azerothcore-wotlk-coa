# 0022. Weakening Venom and Blight Venom scale with spell power

- Status: accepted (mentor decision D-21, 2026-12-01, which settles the Blight Venom coefficient by D-4; cause in the
  cycle-5 root-cause study c7, item 5)
- Date: 2026-12-01

## Context

- Weakening Venom 706000 (cast by Weakening Venom 805778 and by Pinch 704235): "Deals
  ${$706000m2+$706000ppl2+$SP*.125} Shadow Damage". The text is the same in 805778, 704235 and 706000.
- Blight Venom 805896 (the poison of Blight Venom 805776): the learned 805776 says
  `${($805896d*1000/$805896T1)*($805896m1*$<scalingbp>+$SP*.18)}` over 6 ticks; the poison's own buff text says
  `${$m1*$<scalingbp>+$SP*0.035}` per tick.

Both have EffectBonusMultiplier 0, no `spell_bonus_data` row and no row in `AscensionVenomancerData.h`, so they ignored
spell power. The c5-B15 pair read 810 to 822 over 6 s at 20000 spell power and 808 to 832 at 0. Live logs scale both
with spell power (706000: 20569 hits, mean 177 against a base of 58 to 61; 805896: 193196 ticks, mean 350 against
about 136); against 706000's .125 the implied per-tick coefficient of 805896 is 0.22 to 0.32, which excludes .035.

The poison's base 805896m1 takes the level curve (`$<scalingbp>`) in a separate UnitScript
(`AscensionVenomancerVenomPayloads.cpp`) that runs after the class's coefficient hook: with a coefficient row the curve
would scale the spell power term too (0.987 at level 60).

## Options

- Blight Venom at .18 per tick, the learned tooltip (D-4: the learned spell's text over the buff text). Chosen by D-21.
- Blight Venom at .035 per tick, the buff text. Rejected: about a fifth of the learned value, against live.
- Leave the curve in its own UnitScript. Rejected: it would scale `$SP*.18`, which the tooltip adds after the curve.

## Decision

- `AscensionVenomancerData.h` rows `{ 706000, 1, sp 0.125, school 32 }` and `{ 805896, 0, sp 0.18, school 32 }`.
- The curve of 805896 moves into the class hook before the coefficient rows, as for Rejuvenating Venom 630869:
  `ScaleRejuvenatingVenomBaseValue` becomes `ScaleVenomPeriodicBaseValue` (630869 and 805896) and the separate
  UnitScript is removed. The base value of both is unchanged.

## Consequences

- Regressions: `706000 behaviour_metric_delta pinch_dmg_sp20000` (Pinch 704235), `805778 behaviour_metric_delta
  dmg_sp20000` and `805776 behaviour_metric_delta dmg_sp20000` turn from alert to ok; their spell power 0 arms keep
  the base value.
- Reruns: the 704235, 805778 and 805776 damage entries.

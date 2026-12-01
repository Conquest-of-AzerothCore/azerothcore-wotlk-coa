# 0027. Gravesite scales with attack power

- Status: accepted (mentor M-r13-2, 2026-11-30)
- Date: 2026-11-30

## Context

Gravesite `572213` (claim 142): "Direct critical strikes made against enemies within a Gravesite now deals
${$300979m1*$<scalingbp>+$AP*0.36} Shadow damage." The hit `300979` (Effect[0] SCHOOL_DAMAGE, BasePoints 529,
DmgClass melee, `SPELL_ATTR2_CANT_CRIT`) has `EffectBonusMultiplier` 0 and had no `spell_bonus_data` row, so
`Unit::SpellDamageBonusDone` added no attack power. Pair final01 read the value of `572213 effect_value 300979e0 #1`
at 533.9 / 531.6 against 676.5 [670.2, 681.8] in both runs, and a postpair diagnostic hit at attack power 394
(`.cache/verify-all/20261130-202852`) landed 533, the scaled base alone, against about 676 with the 0.36 x 394 term.
coa-history has no event of `300979` or "Gravesite" in its 186 logs (positive controls in the same logs: Soulrend
`572342` 510 hits, Harvesting Grounds `707591` 436 applications), so no live value contradicts the tooltip; the
mentor rule M-r13-2 gives a GO when the logs show no flat value.

## Options

- A `spell_bonus_data` row on `300979` with `ap_bonus` 0.36, the shape of Reaper ADRs 0003 and 0022.
- No change and a text alignment to the base value: no live evidence of a flat value supports it.

## Decision

`rev_20261130_122_reaper_gravesite_power.sql` adds `(300979, 0, 0, 0.36, 0)`. `300979` has no rank chain, so the
row is read on the hit itself.

## Consequences

- Every Gravesite hit gains 0.36 x attack power before the damage multipliers.
- Catalog scenario `reaper-gravesite-power-arms.json`, judged by `check_reaper_power_coefficients.py 300979`: a base
  arm (attack power 394) and an ap arm (+5000 by fixture aura 619740), 20 Gravesite hits each after forced-critical
  Murders inside a fresh Gravesite; the attack power slope must lie in the G-19 band around 0.36 x m. Expected before
  the run: about 675 x m per base hit and 2475 x m per ap hit.
- The conformance value read of `572213 effect_value 300979e0 #1` models the row's term on top of the CalcValue read
  (`bonus_data.py`), so the label compares CalcValue + 141 with the tooltip value.

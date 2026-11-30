# 0022. The Jailer's Call scales with attack power

- Status: accepted (mentor M-r10-2, 2026-11-30)
- Date: 2026-11-30

## Context

The Jailer's Call `805195` (claim 332): "Attacks against enemies below 20% health deal an additional
${$704299m1*$<scalingbp>+$AP*0.18} Shadow damage." The hit `704299` (Effect[0] SCHOOL_DAMAGE, BasePoints 139 + 1,
DieSides 1, DmgClass magic) has `EffectBonusMultiplier` 0 and had no `spell_bonus_data` row, so
`Unit::SpellDamageBonusDone` added no attack power. Lot B prove-28 (server 59d513df58) read 138 per non-critical
hit at 394 and at 1394 attack power, ratio 1.000 against 1.8606 (209.16 / 389.16). Live Ascension logs
(coa-history, 2026-07-12, one Reaper, 35 hits) land at 425-430 non-critical in the lowest band, about three times the
scaled base 138, so the live server added an attack power term. The owner rule of 2026-11-30 puts live logs first.

## Options

- A `spell_bonus_data` row on `704299` with `ap_bonus` 0.18, the shape of Reaper ADR 0003.
- No change and a text alignment to the base value: contradicted by the live hits.

## Decision

`rev_20261130_41_reaper_jailers_call_power.sql` adds `(704299, 0, 0, 0.18, 0)`. `704299` has no rank chain, so the
row is read on the hit itself.

## Consequences

- Every Jailer's Call hit gains 0.18 x attack power before the damage multipliers.
- Catalog scenario `reaper-jailers-call-power-arms.json`, judged by `check_reaper_power_coefficients.py 704299`:
  pair `20261130-162436` / `20261130-162541` (both runs, worldserver sha256 `6460da27067d`): base arm (attack power
  394) 208 per non-critical hit, ap arm (5394) 1108, probe 1070 / 1970, slope 0.180 against 0.18 x m (m 0.999).
  The same slope gives 388 per hit at the claim's +1000 attack power (computed, not measured), ratio 1.865 inside the
  G-19 band around 1.8606.

# 0046. Barbed Quills bleed ranged attack power calibrated on live logs

- Status: accepted (owner Q-r47-1 `live_calib`; mentor decisions M-r47 sections 5-6 and M-r48 section 7b)
- Date: 2026-11-29

## Context

- Barbed Quills `800077` makes Wild Strike, Flank and Quills apply `801472` (server Spell.dbc `4e4ed9ba1c2e`): aura 3,
  BasePoints 22 + DieSides 3, RealPointsPerLevel 0.4 from level 13, 3000 ms, 9 s with an initial tick, 4 stacks,
  Nature, DmgClass melee, bleed mechanic. The tooltip borrows `$801472o1` without a power token. At level 60 the
  server ticks 32 to 34 per stack after the class tuning `887009`.
- `801472` has no `spell_bonus_data` row, so `Unit::SpellDamageBonusDone` adds no power term.
- Live logs (`coa-log-history`, 15 logs with 801472) show a per-stack amount fixed at each application that follows
  the caster's power: 121 per stack in Blackrock Depths on 2026-08-11, 194 to 262 a week later. The logs carry no
  attack power.
- Owner Q-r47-1 chose live calibration with a power term, as for Poison Quiver (ADR 0043), with the server value
  kept if the coefficient could not be pinned within 25%.

## Options

- A ranged attack power term (`ap_dot_bonus` plus the Ranger ranged attack power flag), calibrated on the logs.
- A melee attack power term (`ap_dot_bonus` alone; 801472 is DmgClass melee, so a row alone reads melee attack power).
- No change (32 to 34 per stack): 6 to 8 times below live at level 60 (mentor M-r47 section 5.2).
- Coefficient 0.049 (the two measured players weighted equally) instead of 0.045 (per player-log mean, as ADR 0043):
  rejected, one 16-pair log would weigh as much as twelve logs and about 4,500 pairs, a new convention rather than a
  correction.

## Decision

`rev_20261129_05_ranger_barbed_quills_coefficient.sql` sets `801472` `ap_dot_bonus` 0.045 (per tick, per stack;
`direct_bonus`, `dot_bonus`, `ap_bonus` 0). `ranger_secondary_contracts::OnLoadSpellCustomAttr` adds `801472` to the
`UseRangedAttackPowerForDamage` spells (with `801935`, `586212`, `500104`). The stock per-level term stays.

The value comes from pairing each bleed snapshot with the same player's Serrated Shot snapshot within 1 s (Physical
bleed, tooltip `$RAP*.25`); multipliers shared by the two bleeds cancel. Twelve logs of the main player give c mean
0.0446, SD 0.0016, 95% CI 0.0436-0.0456, unchanged across a 2.3 times power change; Toxic Dart (`$RAP*.1`) gives
0.044-0.045; a second player reads 0.054 on one log; the mean per player-log is (12 x 0.0446 + 0.0536) / 13 = 0.0453.
Ranged rather than melee, on moderate evidence: snapshots after a Quills hit and after a Wild Strike hit read the same
coefficient, and within a fight the bleed follows Serrated Shot (median r 0.87) more closely than Ravage, a melee
attack power bleed (0.57). The coefficient is measured in ranged attack power units, so a ranged implementation
reproduces the measurement. Study: `.agents/plans/ranger-conformance/answers/q-r47-1/study.md` (not committed).

## Consequences

- At level 60 a Ranger with 240 ranged attack power ticks 40 to 42 per stack against creatures, 76 to 78 with 1240
  (the roll of 22 + 1..3 is made once per application).
- One player provides 98.6% of the measured ticks; the second reads 20% higher, and in Q-rg-21 the same main player
  read about 25% under the five-player mean (0.023 against 0.030). Both 0.045 and 0.054 are inside the owner's 25%
  condition, so the server-value fallback does not apply.
- Melee attack power is not excluded by the logs; if live used it, the equivalent melee coefficient is about 0.037 at
  the reference 240 ranged and 291 melee attack power.
- The class tuning keeps the server about 20% under live at equal ranged attack power, as for Poison Quiver.
- The client text for `800077` gains the ranged attack power term (0.18 per stack over the 4 ticks of 9 s), delivered
  with the client text SQL.
- Regression `ranger-barbed-quills-scales-with-ranged-attack-power`: the first tick at 1 and 4 stacks with the
  reference ranged attack power (39 to 43 and 156 to 172) and with QA Test +1000 RaP `300114` (75 to 79 and 300 to 316),
  fixture stacks, non-critical ticks with `823764`. The band is the roll range widened by one point per tick for the
  float truncation; the 300114 arm separates the flag (a row without it reads melee attack power, 43 to 44 per tick).
  The calibration uncertainty lives here, never in the band.

## References searched

- Combat logs (`coa-history`, 15 logs with `801472`): the fit above.
- Study and per-log scripts: `.agents/plans/ranger-conformance/answers/q-r47-1/` (not committed).

# 0043. Poison Quiver ranged attack power calibrated on live logs

- Status: accepted (owner Q-rg-21 `live_calib`, confirmed "calibrate on ranged attack power"; mentor decision M-r46)
- Date: 2026-11-29

## Context

- Poison Quiver `800260` fires `500104` (server Spell.dbc `4e4ed9ba1c2e`): aura 3, BasePoints 5 + DieSides 1,
  RealPointsPerLevel 0.636364 from level 14, 3000 ms, 3 stacks, Nature, DmgClass 3. The tooltip borrows `$500104o1`
  without an attack power token. At level 60 the server ticks 35 per stack (28 after the class tuning `887009`).
- `500104` has no `spell_bonus_data` row, so `Unit::SpellDamageBonusDone` adds no power term.
- Live logs (`coa-log-history`, 20 logs with 500104) show each tick as stacks times a per-stack value that follows
  the player's ranged power: 5 to 8 in the lowest content, 97 to 176 per stack in Blackrock Depths, Upper Blackrock
  Spire and Molten Core. The logs carry no ranged attack power.
- Owner Q-rg-21 chose live calibration and asked whether spell power or Nature damage should affect the spell; the
  confirmation names ranged attack power, with Nature damage bonuses kept.

## Options

- A ranged attack power term in `spell_bonus_data` (`ap_dot_bonus`), calibrated on the logs, with the Ranger ranged
  attack power flag.
- A spell power term (`dot_bonus`): Rangers have no spell power (reference character 0), so it cannot reach live.
- No change (stock 35 per stack): 3 to 5 times below live at level 60.

## Decision

`rev_20261129_03_ranger_poison_quiver_coefficient.sql` sets `500104` `ap_dot_bonus` 0.03 (per tick, per stack;
`direct_bonus`, `dot_bonus`, `ap_bonus` 0). `ranger_secondary_contracts::OnLoadSpellCustomAttr` adds `500104` to the
`UseRangedAttackPowerForDamage` spells (with `801935`, `586212`). The stock per-level term stays.

The value comes from the same players' Toxic Dart ticks (Nature, periodic, DmgClass 3, tooltip `$RAP*.1`), which give
each player's ranged attack power. Multipliers shared by the two Nature periodic spells cancel. Eight player-logs of
five players (levels 18 to 60) give c mean 0.0315, SD 0.0059, range 0.023 to 0.039, 95% interval of the mean 0.027 to
0.036; the three level 58 to 60 values are 0.023, 0.026 and 0.030. Keeping the per-level base fits better than dropping
it (CV 19% against 34%, no level trend). The two Nature anchors (Toxic Dart, Neurotoxin Arrow) agree within 10 to 20%.

## Consequences

- At level 60 a Ranger with 240 ranged attack power ticks 33 per stack (100 at 3 stacks) against creatures, 57 (172)
  with 1240. Nature percent modifiers apply as before.
- Talents the logs cannot show bound the absolute value: Skirmisher's +30% on Toxic Dart could put the live value up to
  0.039; Elven Enchantments and Elven Quivers on the measured players could put it down to about 0.02. Two players
  (Misdiagnosed, Soppsopp) read about twice the core value and are not explained. The live servers are closed, so
  these bounds cannot be narrowed.
- Live ticks ran at about 2.4 s for half the players; the server keeps 3000 ms. The tick period is not changed here.
- The client text for `800260` gains the ranged attack power term (Toxishot shape), delivered with the client text SQL.
- Regression `ranger-poison-quiver-scales-with-ranged-attack-power`: the first tick at 1 and 3 stacks with the
  reference ranged attack power and with QA Test +1000 RaP `300114` (ranged only), within one point per tick (the
  float truncation; the amounts are deterministic), and a control without the quiver. The 300114 arm separates the
  ranged attack power flag: a row without it reads melee attack power (34 and 104 per tick).
- The calibration uncertainty lives here, never in the band: the regression proves the implementation of 0.03, not
  the live match.

## References searched

- Combat logs (`coa-history`, 20 logs with `500104`, 8 player-logs fitted): the fit above.
- Study and per-log scripts: `.agents/plans/ranger-conformance/answers/q-rg-21/` (not committed).

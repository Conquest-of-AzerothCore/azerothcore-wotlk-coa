# 1700. A script hit value can read the class file base points

- Status: accepted
- Date: 2026-12-09
- Decided by: Chronomancer closing plan tool lane T12 (mentor M-4-8, B1)
- Builds on: ADR 0762

## Context

Two Chronomancer rows state the flat part of a triggered normalized weapon hit: Artificer's Wand 561357 "Ranged
Weapon damage plus ${$m1+0}" (52, passed through aura 227 to the wand attack 561064) and Discovery 704197 "an
additional ${$806201m1+$spa*0.212+$spi*0.25+$RAP*0.1}" (the bonus hit 806201). `script_hit` with `normalized_value`
(ADR 0762) already models such a hit absolutely: the hand's weapon roll plus attack power / 14 x its normalized
speed, plus the value spell's tooltip points. It models 561064 as written. For 806201 the tooltip reader gives
`$806201m1` = 1 (BasePoints 0 + DieSides 1), while the server adds the per-level points of the DBC (63 at level 60).
The class file already records that value: `effect_overrides` 806201 effect 0 `base_points` 62 under ruling G-44 (the
server follows the DBC value at the cap level). Value scenarios read it (`compare.OverriddenPoints`); `script_hit`
did not.

## Decision

An opt-in `script_hit` flag `value_overrides` (a boolean, only with `value_spell`): the reference and the measured
hit models read the `value_spell` tooltip through the class file's `effect_overrides` base points. A `value_spell`
effect without such a base point leaves the hit unmodelled. The flag is written to the expectation record. Absent,
the scenario, the record and the judge are unchanged. No harness change.

## Consequences

- Row 290: `561357 script_hit 561064 aw_flat` needs no flag (wand 5239 roll plus 52); row 14:
  `704197 script_hit 806201 disc_base` sets it (staff 2535 roll plus 99 = int(63 + 0.25 x 135 + 0.1 x 25)). Both ok
  in both runs of prove `t12b`.
- If the owner rules that the server follows the description instead (Q-ch-18 B), the `effect_overrides` entry and
  the flag are removed and the same entry judges the description's base.
- No finished class sets the flag: their generated scenarios are byte-identical.

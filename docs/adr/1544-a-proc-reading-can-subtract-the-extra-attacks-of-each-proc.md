# 1544. A proc reading can subtract the extra attacks of each proc

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Upper Hand 802295 "Your melee auto attacks now have a $h% chance to strike 2 additional times." procs 802289, whose
only effect is `SPELL_EFFECT_ADD_EXTRA_ATTACKS` with BasePoints 1 and DieSides 1 (2 extra attacks). An `attack`
`procs` entry counts every landed swing as a trial, the granted extra swings included, so it read 0.1438 / 0.1432
against 0.2 and alerted (Guardian lot G3, gap G3-5). `trial_readings.minus_events` subtracts one trial per event, not
two. Live logs (mentor ruling M-5-3) give 150 procs of 802289 in 1081 swings: raw 0.139, 0.192 on the 781 primary
swings, so the extra swings do not roll and the rate is judged on the primary swings. A manual correction of the
server's counts is not a verdict: the tool must judge it.

## Options

- A typed factor in the entry: refused by the ruling, the count is a DBC value.
- `"minus_events": "extra_attacks"`: the factor k is read from `proc_spell`. Chosen.

## Decision

- A `trial_readings` reading may set `minus_events` to `"extra_attacks"`. Generation reads k from the proc spell's
  only `SPELL_EFFECT_ADD_EXTRA_ATTACKS` effect (BasePoints + DieSides, with DieSides 0 or 1 and no per-level points;
  anything else is refused), needs `events_per_proc` 1, and writes `minus_events: true` with `minus_events_factor: k`
  in the reading's model. The comparison subtracts `events x minus_events_factor` (1 when absent).
- Any other non-boolean `minus_events` is refused.

## Consequences

- Without the key the generated readings are unchanged, so every finished class regenerates byte-identical.
- Guardian 802295 on the primary swings: 3188 / 15947 (0.1999) and 3196 / 15963 (0.2002), inside the 18..22% band,
  ok in a counted pair; the mutant with one swing per proc (`minus_events: true`) reads 0.1670 / 0.1673 and alerts in
  both runs.
- Valorous Strikes 524932 (one extra strike, 572714) can use the same reading later.
- Tests: `test_procs.ProcCompareTest.test_extra_attacks_subtracted_per_event_leave_the_primary_swings`,
  `test_one_swing_subtracted_per_extra_attack_proc_alerts`,
  `test_procs.ProcScenarioTest.test_an_extra_attacks_reading_takes_its_factor_from_the_proc_spell`.

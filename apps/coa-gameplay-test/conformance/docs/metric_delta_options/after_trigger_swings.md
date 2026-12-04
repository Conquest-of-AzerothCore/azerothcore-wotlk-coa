# After-trigger swings (`metric_delta` `after_trigger_swings`, ADR 1550, provisional)

`after_trigger_swings` is `{"ms": 100..30000, "min_swings": n}` with an optional `"delay_ms"` (at least 0): in both
phases, right after the trigger cast (or `delay_ms` after it), the caster melees the dummy for `ms` (the harness
`attack`, a wait, `stop_attack`), before the entry's `wait_ms` and its reading. A cast never starts auto attack, so a
claim about the melee attacks that follow a cast ("your next 3 melee attacks") needs swings after that cast; the
`attack_swings` mode replaces the cast with swings instead.

The caster's `melee_attack_count` is read right before the attack and right after `stop_attack` in each phase. A phase
with fewer than `min_swings` swings, or a witness that was not read, voids the trial (`unmeasured`), so a reading cut
short by too few swings is never judged. The entry must cast its trigger at the dummy in both phases (`cast_in_before`,
no `trigger_only_after`, `setup_only_after` or trigger item), keep the default gate timing and set no `attack_swings`.
Absent, the scenario is unchanged.

Named points: `after_trigger_steps` (the witness reads and the swings), `fixtures` (the contract), `model` and
`verdict` (the witness check).

Guardian: Reverberations 520650 `swing_charges` (Ram 573211, then 11500 ms of swings, at least 4: 3 Reverberations
520651 damage events with the passive, none without).

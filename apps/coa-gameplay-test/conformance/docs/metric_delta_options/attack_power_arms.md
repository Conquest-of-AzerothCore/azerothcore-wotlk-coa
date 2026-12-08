# Attack power arms (`metric_delta` `attack_power_arms`, ADR 1284 and 1652, provisional)

`attack_power_arms` is `{"aura": A, "wait_ms": W, "source": text}`, with an optional `"recast": true`, on a plain
learned-contrast entry (gate learned between the phases, no `setup_only_after`, swings, expiry read, phase power, gain,
ratio or after bounds). It judges "grows with attack power" without asserting a coefficient or the before value.

Right after the before reading (spell not learned) the caster reads its attack power (`control low`), takes the
fixture aura `A` (harness `set_aura`), waits `W` ms, reads its attack power (`control high`) and the entry's metric
(`<spell> <metric> control high`), then loses `A` (`set_aura` stacks 0). Right after the after reading (spell learned)
it repeats the step (`learned low`, `A`, `W`, `learned high`, `<spell> <metric> learned high`). Attack power labels are
`<spell> attack_power_arms attack_power <arm>`.

Without `recast` the metric is a state (Armor, a resistance, a stat, an aura amount). An event-log metric (the
`spell_damage_*`, `spell_heal_*`, absorb, resist and log reads, `melee_damage_*`, `melee_attack_count`, the
`owned_creature_*` damage, heal, cast and proc reads, `pet_melee_*`, `spell_energize_*`, `spell_proc_count`,
`spell_cast_count`, `spell_go_count`) is refused: no event enters between the two reads of an arm, so the high read
would repeat the low one.

`recast` (ADR 1652) is for a hit that reads attack power when it lands, such as a pet proc. It needs
`cast_in_before: false` and a running maximum (`spell_damage_max`, `spell_heal_max`); a total or a count is refused,
because it rises with any new event. The learned arm repeats the entry's treatment cast block (the steps after the
last `let the first effect fully expire` wait up to the after reading) between `learned high` attack power and its
metric read; the control arm is unchanged. A read of the repeated block is labelled `<label> attack_power_arms
recast`, so the first block keeps its own label, and the trial is void when it differs from the first block's read
by more than 0.5. When the added waits pass 80,000 ms, or the scenario already had a timeout, the timeout is
recomputed.

The fixture's attack power gain is read, not assumed. The trial is void (`unmeasured`) when the control gain is not
above 0.5, or when either learned attack power differs from its control by more than 0.5 (the two arms would not
compare the same two attack powers), or when a reading is missing.

Judged on the direction only; the plain before/after bands are not applied:

- low gain = after - before, above the entry's `tolerance`;
- high gain = learned high - control high, above the low gain plus `tolerance`.

`ok` when both hold, else `alert` (a flat bonus, no bonus or a falling bonus). The verdict detail carries
`arm_gains` and the four attack powers. One entry judges one metric: Armor and each resistance school are separate
entries.

Named points: `check`, `fixtures` (the arms and the contract), `model`, `verdict` (ORDER 43, after
`void_on_cast_failure`; an `unmeasured` verdict is kept).

Barbarian: Ale of The God-King 573064 `ale_ap` (`recast`, `spell_damage_max` of the Ancestor's 805785, `critical`
false, `tolerance` 30), QA Test +1000 Melee and Ranged AP 10031, `W` = 500 ms.

Felsworn: Burning Commander 92089 `armor_ap_arms` and `resist_<school>_ap_arms` (schools 1 to 6), Attack Power 980
35785, `W` = 3600 ms (one 3000 ms tick of the passive).

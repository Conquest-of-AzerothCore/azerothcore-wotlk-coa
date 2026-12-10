# `rage_per_swing` (metric_delta option, ADR 1523, provisional)

`"rage_per_swing": {"weapon_speed_ms": MS, "energize_spells": [S, ...]}` judges the Rage auto-attacks generate against
the stock formula of `Unit::RewardRage`. The entry reads the caster's Rage (`metric: "power"`, `fields: {"power": 1}`)
with `disable_regeneration` after `attack_swings`, states a `before_expected` and an `expected` factor, and sets no
`phase_power` (the attack path does not apply it): the option resets the caster's Rage to 0 at the start of each phase.
`MS` must be the class file's main-hand weapon speed.

Right before each Rage reading the option reads the caster's cumulative `melee_damage_total`, `melee_damage_count`, the
critical `melee_damage_count`, `melee_attack_count` and `melee_attacks_taken`, and the current `attack_time_ms`,
`level` and Rage `max_power`, plus `spell_energize_count` of each listed spell. Per phase, with D the damage, N the
landed hits and c the level's Rage conversion (`0.0091107836 L^2 + 3.225598133 L + 4.2652911`, plus `13.27 (L - 70)`
above level 70), the formula value is F = 10 x (7.5 D / c + N x int(MS / 1000 x 3.5)) / 2 tenths of Rage, and the
judged value is Rage / F. Each swing truncates its Rage to whole tenths, so a phase is `ok` in
[e - N / F, e] (a relative float margin of 1e-5 on both ends), with e its stated factor; both phases must hold for
`ok`, else `alert`, and a control phase off the formula says so in the explanation.

The verdict is `unmeasured` when a reading is missing, a phase lands no hit, a swing did not land (dodged, parried,
missed or fully blocked swings give Rage from damage the counters do not see), a hit is critical (its doubled speed
factor meets the per-swing cap below 8 c / 7.5 damage, so a phase aura such as Reduce Critical Strike Chance 64481
keeps the hits plain), the caster takes a melee attack, the
attack time is not `MS` (haste would change the factor), a listed energize fires, or the Rage reaches the cap. The
`min(addRage, 2 x rageFromDamage)` cap of a swing below `4 c / 7.5` damage is not modelled: it shows as a control below
1, which alerts.

Knight of Xoroth: Jagged Edge 707614 ("Increases your Rage generated from damage dealt by $s1%."), before 1 and after
1.2, a 3600 ms main-hand weapon.

Evidence: the model names the evidence metric `rage_per_swing`, a state the module declares with its promise words
`rage generated from damage dealt` (ADR 1008's pattern).

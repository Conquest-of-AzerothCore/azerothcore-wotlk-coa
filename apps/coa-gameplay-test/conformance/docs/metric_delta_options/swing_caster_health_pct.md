# Caster health on swing phases (`metric_delta` `swing_caster_health_pct`, ADR 1637, provisional)

`swing_caster_health_pct` is a whole percent strictly between 0 and 100. Through the named point
`attack_phase_steps`, each `attack_swings` phase first sets the caster to that share of the fixture maximum health
(`set_health`, as `caster_health_pct` does before a cast) and reads its `health_pct` back, before the phase's settle
wait and its attack. A read above the set percent, or a missing read, voids the trial (`unmeasured`), so a phase that
did not swing at the stated health is never judged. The caster's landed main-hand hits (`melee_damage_count`, hand 0)
are read right after that and right before the phase's reading; a phase without one landed hit is unmeasured too, so
an absence read after no swing is never a pass. The entry must set `attack_swings` and `disable_regeneration`
(health regeneration off for the scenario) and neither `caster_health_pct` nor `caster_health`, which stay cast-only.
Absent, the scenario is unchanged.

Named points: `check`, `attack_phase_steps` (the fixture, its read and the first hit count), `fixtures` (the second
hit count and the contract), `model` and `verdict` (the read and hit checks).

Barbarian: Savagery 800943 `auto_attack_low_health` (30%: Born in Blood 560521 on the caster after one auto attack with
the passive, absent without it) and `auto_attack_high_health` (60%: absent in both phases).

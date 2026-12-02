# Monotone (`metric_delta` `monotone`, ADR 0712)

`monotone` is `{"levels": [power, ...], "cumulative": true|false}` on an entry with `phase_power` (power type, control,
first treatment). After the after reading, the treatment phase (from the expiry wait to the after reading) is repeated
once per level with the phase power set to that level, each read labelled `<spell> <metric> level <power>`. The judge
replaces the plain before/after bands: the readings at the control, the first treatment and each level must rise
strictly; with `cumulative` each phase is its own increase of the metric (a cumulative total such as
`spell_damage_total`). A missing reading alerts. It states no amount: a direction-only claim (mentor ruling D-165).

Named point: `verdict(verdict, run, value)` (`metric_delta_options.option_verdict`); `fixtures` adds the phases.

Witch Hunter: Damnation 520217 `rage_monotone` (25, 50, 75 and 100 Rage, claim 77.1 "converting each point of Rage
into additional damage").

Time form (ADR 1492, provisional): `{"waits": [ms, ...], "cumulative": true|false}` in place of `levels`, on an entry
with exactly one setup cast and a positive `setup_wait_ms` (no `phase_power`). After the after reading, the treatment
phase (from the expiry wait to the after reading) is repeated once per wait with the wait after the setup cast set to
that wait, each read labelled `<spell> <metric> wait <ms>`. The readings at the control, at `setup_wait_ms` and at
each wait must rise strictly, as above. For a claim whose effect grows with the time a setup effect is held and that
states no figure.

Venomancer (ADR 1492): Barbed Stinger 803196 `rip_scaling` (the stinger left in 1600, 4000 and 7000 ms before the rip:
803208 damage rising, claim 391.1 "scaling based on how long the stinger was left in them").

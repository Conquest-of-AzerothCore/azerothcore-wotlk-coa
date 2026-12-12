# Ratio to metric (`metric_delta` `ratio_to_metric`, ADR 1030)

`ratio_to_metric` is `{"metric": name, "fields": {...}}`, a second metric of the measured unit. Right after each
judged reading (before, after, expired) the scenario reads that metric with these fields, labelled `<reading> ratio
base`, and the judge sees the reading divided by it in place of the reading. A missing or zero base leaves the reading
missing (the plain judge then alerts on the missing measurement). It cannot divide a summed reading (`fields_sum`,
`area_sum`, `ring_sum`) or divide a metric by itself. Absent, the scenario is unchanged.

Use it for a share of one value that another read of the same unit carries, when the tooltip states the share and
not the value: the share is then independent of the unit's stats.

Named point: `run_values(values, model)`, as `fields_sum`; `fixtures` adds the reads.

Witch Doctor: Spiritual Traditions 705911 `regen_casting` (`mana_regen_interrupted` over `mana_regen`, 0 without the
passive and 0.40 with it).

`increments` (ADR 1101, default false): both reads are running totals (event totals), so the after reading is the
increase of the reading over the after phase divided by the increase of the base over it; the before reading stays the
plain ratio. Witch Doctor: Voodoo Strings 705910 `strike_share`, Master of Concoctions 801690 `master_share`, Malefic
Arrow 707854 `arrow_heal`.

`before_trigger` (ADR 1505, provisional, default false): the base of a judged reading is read right before the last
cast of the entry's `trigger_spell` in that reading's phase (after its setup casts, health and phase auras), still
labelled `<reading> ratio base`; a phase without that cast keeps the base right after its reading. Use it when the
unit the base reads does not outlive the trigger cast (an owned creature sacrificed by it). The model and judge are
unchanged. Refused with `increments`, and when no judged reading follows a trigger cast. Knight of Xoroth: Sacrificial
Circle 805677 `heal_imp` (the 706753 heal from the imp entry 50301 over the imp's `owned_creature_max_health`, 0.25)
and Soul Furnace 706758 `shield_imp` (the 706759 effect 2 absorb amount over it, 0.15).

`zero_base_before` (ADR 1522, provisional, default false): with `increments` and an event-total measured metric
(`coverage.metric_evidence()` class `event`), a before reading whose base reads 0 is judged as the measured total
itself instead of missing: no event without the spell is the control, and any event there alerts against
`before_expected`. A missing base still leaves it missing; the after reading is unchanged. Refused without
`increments` or on a state metric. Knight of Xoroth: Hellbound Leash 804168 `redirect_damage` (the 804168 split over
the 28601 damage the demon keeps: 0 before, with no Leash and no self cast, and 20 / 80 = 0.25 after).

`sum_fields` (ADR 1494, provisional): the fields of a second read of the base metric, read right after the base and
added to it, so each judged reading is divided by the sum of the two reads (`<reading> ratio base part`). Refused with
`increments` or `before_trigger`, or when it names the base read itself or the measured reading. Venomancer: Beetle
Form 803183 `max_health_stats` (maximum health over Intellect plus Agility gains `$803216q2` / 100 = 5 on a real
cast).

`actor` (ADR 1595, provisional): the unit the base is read on, instead of the measured unit, right after each judged
reading. Refused when it names the measured unit, with `sum_fields` or with `before_trigger`. Tinker: Control
Mechanical 807846 `short_circuit_share` (claim 438): the caster's `spell_damage_total` of one 807846 tick on the dummy
over the dummy's `max_health`, 0.02 ($s3 = 2%), 0 uncast.

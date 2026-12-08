# Void on cast failure (`metric_delta` `void_on_cast_failure`, ADR 1207, provisional)

`void_on_cast_failure: true` makes the verdict `unmeasured`, never `ok` or `alert`, when the run's `cast_failures`
list any refused cast (a setup cast, a step cast or the trigger; the entry does not judge a cast). The readings keep
their explanation, followed by the refusals. It adds no step and no reading. Refused for a `cast_failure` metric, which
judges the cast itself. Absent, the verdict is unchanged.

Named exceptions (ADR 1387, provisional): `{"except": [[spell, reason], ...]}` voids the trial like `true`, except for
refusals of the named spell with the named reason, which the fixture itself causes and which the contract names
(distinct positive pairs; anything else is refused). Any other refusal still voids the trial.

Sun Cleric: Learning Light 300360 "or 3 casts". Illumination 500143 has a 2000 ms cast time; a cast submitted while
the previous one runs is refused (reason 105), so the count of casts that ran is not the count the entry meant.

Ranger (ADR 1387): Highwayman 707744 `one_attack_left` and `two_attacks_spent` wear the Polearm set, so the off-hand
strike Wild Strike (Off Hand) 560962 that every Wild Strike 501732 triggers is refused with SPELL_FAILED_DONT_REPORT
(27): `{"except": [[560962, 27]]}`.

`setup_count_max` (ADR 1684, provisional): the option's own verdict (ORDER 32) used to replace the void of this option
(ORDER 27). An entry that declares both now has the void applied to the `setup_count_max` verdict, so a refused cast
makes it `unmeasured`.

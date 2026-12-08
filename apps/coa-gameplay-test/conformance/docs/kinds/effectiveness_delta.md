# Effectiveness of an effect (`behaviour_metric_delta`, `kind: "effectiveness_delta"`, ADR 0601)

A `metric_delta` entry (same fields) for a modifier that "increases the effectiveness" of another spell's effect.
`trigger_spell`, the effect, is cast for real in both phases; `gate_spell`, the modifier, is learned between them
(`gate_timing` `between`, `cast_in_before` true), and `expire_ms` lets the first effect end before the second cast.
The read (`metric`: `spell_power`, `stat`, `dodge_chance` or `parry_chance`, ADR 0671, `run_speed_rate`, ADR
1160, `resistance` with its `school` field, ADR 1275, `attack_power`, ADR 1300, `attack_time_ms`, ADR 1343
provisional, `armor`, `cast_speed_multiplier` and `spell_crit_chance`, ADR 1663 provisional, or `mana_regen`, ADR 1674
provisional) is judged by the `metric_delta`
judge. The verdict
names the state metric `effectiveness_<metric>`, declared in the module with the promise word `effectiveness`,
so a clause that names only the effectiveness counts the learned-contrast read as behaviour.

Necromancer: Improved Mandates 560613 on Grim Mandate 572789 (Shadow spell power 49 -> 58) and Foul Mandate 573298
(Stamina 122 -> 132), claim 117.0.

Witch Hunter: Dark Barrier 705520 on Stoicism 804802 (`dodge` and `parry`: +30% each, 37% with the talent, int32 of
30 x 1.25; judged as `expected_gain` 7 within 0.01, ADR 0671).

Witch Doctor (ADR 1160, provisional): Shadow Enchantments 301361 on Lethargy Jinx 802065 (`jinx_effect`: the slow on
the dummy, `measure_actor` `dummy`, run speed rate 0.57143 -> 0.285715, -50% raised by half to -75%), claim 23.1.

Felsworn (ADR 1275, provisional): Pact Hunter 704612 on Vengeful Pact 803885 (`pact_effectiveness`: the Shadow
resistance of a party ally, `measure_actor` `ally`, `ally_arm`, 65 -> 97, floor(65 x 1.5), the truncation of 97.5 being
the known engine rounding, tolerance 0.5).

Cultist (ADR 1300, provisional): Improved Sermon of Dread 706177 on Sermon of Dread 620614 (`sermon_attack_power`:
the debuffed dummy's `attack_power`, `measure_actor` `dummy`, buffed with Attack Power 980 35785 to avoid zero clamp,
-144 -> -201 = int32(-144 x 1.40), `expected_gain` -57 within 0.5).

Stormbringer (ADR 1663, provisional): Spellstorm Mastery 705659 / 705660 on Whirlwind Aegis 680594
(`aegis_effectiveness`: the caster's `armor`, two real casts past the 1500 ms global cooldown, the second refreshing
the aura with the talent's modifier, `expected_gain` 84 / 168 = 560 x 15% / 30%), claims 179 and 180.

Stormbringer (ADR 1674, provisional): Storm Sorcery 705689 on Greater Call of the Wind 680291
(`storm_regen_effectiveness`: the caster's `mana_regen` per second, two real casts, the absolute regeneration
modifier 15.64 -> 16.84, the aura's 33 per 5 s raised by 20% to 39.6, int32 39 or 40 per 5 s; each read within 0.25,
bands that do not overlap), claim 198.

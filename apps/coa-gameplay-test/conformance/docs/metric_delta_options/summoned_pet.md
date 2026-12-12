# Summoned pet (`metric_delta` `summoned_pet`, ADR 1530, provisional)

`summoned_pet` is an object or absent. Absent, the scenario is unchanged.

| Field | Default | Purpose |
|---|---|---|
| `spell` | required | Summon spell, learned and cast once at the caster (a real cast, `gate_cast_steps`) |
| `entry` | required | Pet `creature_template` entry: `pet_entry` must reach it within `summon_wait_ms` |
| `pet_stance` | required | React state `0`/`1`/`2` the pet takes before each phase's attack |
| `summon_wait_ms` | `5000` | Poll timeout (`within_ms`, 1000..60000) of the `pet_entry` assert after the summon |
| `settle_ms` | `1000` | Wait after the summon (0..10000) |
| `pet_autocast` | `[]` | `[spell, enabled]` pairs set once after the summon (`pet_autocast`) |
| `pet_attack_ms` | `null` | After a trigger cast (required there, refused under `attack_swings`): the attack time |
| `pet_attack_in_before` | `true` | After a trigger cast: also send the pet in the control phase |
| `pet_auras` | `[]` | `[spell, stacks]` pairs (stacks 1..255) set once on the pet after the summon (ADR 1609) |
| `attack_until_aura` | `null` | `{spell, timeout_ms}` (timeout 1000..90000): in the treatment phase, before the trigger cast, the pet attacks until the caster holds `spell` (ADR 1683) |
| `pet_health` | `null` | `[value]` or `[value, maximum]` set on the pet in each phase, before the trigger (ADR 1649) |

The summon steps go after the learns that follow the base steps, so the passives an entry learns are known when the pet
is raised; a gate learned between the phases is not. After the summon the pet is set passive (stance 0) and its autocast
list applied, then each `pet_auras` aura set on it (`set_aura` with `pet: true`; the contract and the expectation model
name them). With `pet_health`, each phase starts with a `set_health` step on the pet (`tamed_pet`'s parse and step), so
a heal on the pet has missing health to fill; under `attack_swings` it comes before the pet is sent at the dummy. In
each phase the pet takes `pet_stance`, is sent at the dummy (`attack` with `pet: true`) and its `pet_entry` is read
(`<spell> summoned_pet engaged before|after`). After a trigger cast the pet attacks for `pet_attack_ms` and is set
passive; under `attack_swings` it attacks from the start of the phase and is set passive after the caster's
`stop_attack`.

The judge returns `unmeasured` unless the ready read and every engaged read equal `entry`. Refused: with `tamed_pet`;
`pet_auras` empty, with stacks outside 1..255, a third item or a repeated spell; `pet_health` other than one or two
positive ints, or a value above its maximum; with a setup cast or gate cast of the
summon spell (a second summon is refused in game); without the dummy; with `pet_attack_ms` under `attack_swings` or
without it after a trigger cast; `pet_attack_in_before` true when the control phase does not cast the trigger.

`attack_until_aura` (ADR 1683, provisional): the pet takes `pet_stance` and is sent at the dummy in the treatment phase
only, before the trigger cast (the `phase_steps` point, after the phase auras); an `assert` of `aura` `spell` `min` 1
on the caster with `within_ms` `timeout_ms` follows, then the pet is set passive and 500 ms pass, and the trigger is cast.
The control phase never sends the pet. A run whose aura never arrives fails its assert (a failed scenario, not a verdict);
the judge also returns `unmeasured` when the aura read is below 1. It replaces `pet_attack_ms` and refuses
`pet_attack_in_before` true, `attack_swings` and a `timeout_ms` outside 1000..90000. Absent, the scenario is unchanged.
Stormbringer: Aurat Scripts 712431 `gale_real_proc` and `gale_next_only` (claim 300): the Air Elemental attacks until a
real proc casts 500019 (a 15% roll per pet damage event, charge set to 1 by the class script) and the next Gale is
read; a second Gale 1600 ms later must read the plain value.

Knight of Xoroth: Summon: Greater Imp 520661 raises the Greater Imp 510100, which learns Burning Slap 630930 and Imp
Rush 630931 with autocast on (`AscensionXoroth.cpp:255-270`); the harness `pet_stance`, `attack` with `pet: true`
and `pet_autocast` steps act on `GetPet()` (`CoAGameplayTest.cpp`, the `pet_stance`, `attack` and `pet_autocast`
actions). Before this option a gate cast of the summon ran in both phases and the second was refused
(ALREADY_HAVE_SUMMON, lot E6b), so the control phase had no pet.

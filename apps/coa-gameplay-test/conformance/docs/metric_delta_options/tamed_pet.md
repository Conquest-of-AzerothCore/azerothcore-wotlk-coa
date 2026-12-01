# Tamed pet (`metric_delta` `tamed_pet`, ADR 1340, provisional)

ADR 1340 has a provisional number and is renumbered at merge (guide 14.4).

`tamed_pet` spawns a tameable beast fixture (`spirit`, default entry `1188`, level `19`, health `100000`, distance
`5 yd`), optionally switches specialization (default `59`, Wildwalker), tames the beast via `tame_spell` (default
`574301` *Harness Animal Spirit*), waits for `pet_entry == entry` (`within_ms: tame_wait_ms`, default `24000`), and
guards that precondition in the judge (any mismatch returns `unmeasured`). Zero C++ harness changes.

## Options

| Field | Default | Purpose |
|---|---|---|
| `entry` | `1188` | Tameable beast `creature_template` entry spawned as `spirit` |
| `level` | `19` | Beast fixture level (`1..80`) |
| `health` | `100000` | Beast fixture health |
| `distance` | `5.0` | Beast spawn distance in `(0, 100]` yd |
| `tame_spell` | `574301` | Taming spell cast on `spirit` |
| `specialization` | `59` | Specialization switched before taming (`null` skips switch) |
| `tame_wait_ms` | `24000` | Poll timeout (`within_ms`) for `pet_entry == entry` |
| `settle_ms` | `2000` | Post-tame and post-state-change settle wait for GCD & scaling |
| `initial_state` | `"alive"` | `"alive"`, `"dismissed"` (`pet_entry == 0`), or `"dead"` (`pet_health == 0`) |
| `dismiss_spell` / `dismiss_wait_ms` | `574303` / `5000` | Dismiss spell & timeout when `initial_state: "dismissed"` |
| `pet_stance` | `null` | React state `0`/`1`/`2` after taming (defaults to `0` if `pet_attack_ms` set) |
| `pet_autocast` | `[]` | List of `[spell, enabled]` pairs applied via `pet_autocast` after taming |
| `pet_auras` / `after_pet_auras` | `[]` | `[spell, stacks[, "pet"\|"caster"]]` set on pet in both / after phases |
| `pet_power` | `null` | `[power, value]` set via `set_power` with `pet: true` in both phases |
| `pet_health` | `null` | `[value]` or `[value, maximum]` set via `set_health` (`pet: true`) in both phases |
| `target_pet` | `false` | Rewrites trigger `cast` steps to `target_pet: true` instead of `target` |
| `pet_attack_ms` | `null` | Pet attacks `dummy` for this duration, then resets to `pet_stance: 0` |
| `pet_attack_in_before` | `true` | Runs the pet attack in `before` too (must be `false` on uncast `before`) |
| `pet_casts` | `[]` | `{"spell", "delay_ms", "target"?: "dummy"\|"caster", "in_before"?: bool}` (`cast_charm`) |
| `unlearn_after_tame` | `[]` | Auto-learned specialization spells unlearned after taming, before `before` |

## Validation and symmetry rules

- `tamed_pet` refuses the separate `specialization` option unconditionally (even when `tamed_pet.specialization` is
  `null`), because `specialization` runs in `before` `phase_steps` after taming and `AscensionCompat.cpp` removes any
  active pet on specialization switch.
- Under `attack_swings`, `attack_phase_steps` runs `phase_steps` first so `pet_auras`, `after_pet_auras`, `pet_power`,
  `pet_health`, and non-zero `pet_stance` restoration apply before each arm's attack window.
- When `pet_attack_ms` is set with a non-zero `pet_stance` (`1` or `2`), `phase_steps` restores `pet_stance` at the
  start of each arm after the previous arm's `pet_stance: 0` stop.
- When the `before` arm does not cast the trigger (`cast_in_before: false`, `trigger_only_after: true`, or
  `setup_only_after: true` with `trigger_item`), `pet_attack_in_before` must be `false` and `pet_casts` entries cannot
  set `in_before: true`.

## Evidence rows

The module also registers the C++ `pet_*` metrics in `METRIC_EVIDENCE` and `STATE_PROMISES`:

- `event`: `pet_aura_stacks`, `pet_melee_swings`, `pet_melee_damage`
- `readback`: `pet_aura_amount`, `pet_aura_duration_ms`
- `state`: `pet_power`, `pet_max_power`, `pet_max_health`, `pet_attack_power`, `pet_attack_time_ms`,
  `pet_run_speed_rate`, `pet_free_talent_points`, `pet_distance`, `pet_stat` (using resource words `mana|energy|rage|
  focus|runic power` rather than bare `power`, and `talent\w*` for `pet_free_talent_points`)

`pet_entry` and `pet_health` are base `coverage.py` `state` rows (ADR 1336): they prove a claim only when its words
promise the pet (`pet_entry`: hound, pet, summon, dismiss, bring back, tame; `pet_health`: dead, resurrect, revive,
bring back, health).

Named points: `phase_steps`, `after_trigger_steps`, `attack_phase_steps`, `fixtures`, `model`, `verdict`.

Primalist: Wildwalker Animal Spirit spells (`92148`, `574302`, `574303`, `500860`, `570335`, `500764`, `502732`,
`706494`, `707367`, `537218`, `504226`, `504874`, `800141`, `800184`, `801234`, `802595`, `803347`, `806549`,
`706176`, `806552`, `806559`, `573364`).

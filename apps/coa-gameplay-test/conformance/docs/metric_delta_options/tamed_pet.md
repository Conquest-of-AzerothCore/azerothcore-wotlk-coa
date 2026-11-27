# Tamed pet (`metric_delta` `tamed_pet`, ADR 1328, provisional)

ADR 1328 has a provisional number and is renumbered at merge (guide 14.4).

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
| `settle_ms` | `2000` | Post-tame (and post-state-change) settle wait for GCD & pet scaling |
| `initial_state` | `"alive"` | `"alive"`, `"dismissed"` (casts `dismiss_spell`, asserts `pet_entry == 0`), or `"dead"` (`die` with `pet: true`, reads `pet_health == 0`) |
| `dismiss_spell` / `dismiss_wait_ms` | `574303` / `5000` | Dismiss spell & poll timeout when `initial_state: "dismissed"` |
| `pet_stance` | `null` | Optional react state `0`/`1`/`2` after taming (defaults to `0` passive when `pet_attack_ms` is set) |
| `pet_autocast` | `[]` | List of `[spell, enabled]` pairs applied via `pet_autocast` after taming |
| `pet_auras` / `after_pet_auras` | `[]` | Lists of `[spell, stacks[, "pet"\|"caster"]]` set via `set_aura` with `pet: true` in both phases / after phase only |
| `pet_power` | `null` | `[power, value]` set via `set_power` with `pet: true` in both phases |
| `pet_health` | `null` | `[value]` or `[value, maximum]` set via `set_health` with `pet: true` in both phases |
| `target_pet` | `false` | Rewrites trigger `cast` steps to use `target_pet: true` instead of `target` |
| `pet_attack_ms` / `pet_attack_in_before` | `null` / `true` | Commands the pet to attack `dummy` for `pet_attack_ms`, then resets `pet_stance: 0` |
| `pet_casts` | `[]` | List of `{"spell", "delay_ms", "target"?: "dummy"\|"caster", "in_before"?: bool}` executed via `cast_charm` with `pet: true` |
| `unlearn_after_tame` | `[]` | Spells auto-learned by specialization that are unlearned after taming, before the control phase |

## Evidence rows

The module also registers the C++ `pet_*` metrics in `METRIC_EVIDENCE` and `STATE_PROMISES`:

- `event`: `pet_entry`, `pet_aura_stacks`, `pet_health`, `pet_melee_swings`, `pet_melee_damage`
- `readback`: `pet_aura_amount`, `pet_aura_duration_ms`
- `state`: `pet_power`, `pet_max_power`, `pet_max_health`, `pet_attack_power`, `pet_attack_time_ms`,
  `pet_run_speed_rate`, `pet_free_talent_points`, `pet_distance`, `pet_stat`

Named points: `phase_steps`, `after_trigger_steps`, `attack_phase_steps`, `fixtures`, `model`, `verdict`.

Primalist: Wildwalker Animal Spirit spells (`92148`, `574302`, `574303`, `500860`, `570335`, `500764`, `502732`,
`706494`, `707367`, `537218`, `504226`, `504874`, `800141`, `800184`, `801234`, `802595`, `803347`, `806549`,
`706176`, `806552`, `806559`, `573364`).

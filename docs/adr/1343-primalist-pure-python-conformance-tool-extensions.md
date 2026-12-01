# ADR 1343 — Additive pure-Python conformance tool extensions (`A1..A7`, `A9`, `H3`)

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-11-28

## Context

Primalist conformance triage identified nine pure-Python tool gaps (`A1..A9`) and one `effectiveness_delta` metric gap
(`H3`) blocking 27 Primalist claim parts even though the underlying C++ gameplay harness already supports the needed
actions and metrics (25-player `schema: 2`, `forced_forward`, `attack`, `client_packet`, `pet_entry`, `attack_time_ms`).
ADR 1342 covers `A8` (`spirit_stable`); this ADR records the remaining strictly additive pure-Python extensions.

## Decision

Keep every extension opt-in so omitting new keys leaves all 7 finished classes' generated scenarios and digests
byte-identical:

1. **`A1` — `metric_delta_options/weapon_set.py` (`ORDER = 47`)**: Optional `"weapon_set": "<name>"` on `metric_delta`
   or `effectiveness_delta` entries overrides `spell_weapon_sets` using `class_file["weapon_sets"]`, validates the key
   and weapon fitness via `weapon_set_unfit_reason`, and skips `for_entry` pre-arming in `conformance.add_behaviour`
   when non-null so other sets' `skill_lines` do not leak.
2. **`A2` — Active self-buff melee procs & expiry (`procs.py`, `kinds/last_application_expiry.py`)**:
   - Opt-in `cast_self_buff: true` (optional `cast_self_buff_power`) in `procs.py` casts a non-passive self-buff before
     `attack` trials, allows `attempt_auras` on `attack` when opted in, and supports `chance_modifiers` and `baseline`
     (refusing `extra_event_terms` on attack baselines).
   - Opt-in `attack_swings` + `cast_self_buff` in `kinds/last_application_expiry.py` drives melee-procced debuff expiry
     (with `forced_roll` and `melee_damage_count` hit preconditions in both arms).
3. **`A3` — `attack_swings` post-swing timing & `use_time_contrast` cost regex (`behaviours.py`,
   `metric_delta_options/after_trigger_casts.py`, `metric_delta_options/use_time_contrast.py`)**:
   - Widen `use_time_contrast.STATE_PROMISES['spell_power_cost']` to `r'costs?|mana|free'` to match `"costs $s3% less"`.
   - Allow opt-in `post_swing_wait_ms`, `expiry_wait_ms`, `game_time` (ignoring pet `attack` steps), and
     `after_trigger_casts` (with `cast_power` refill) after non-peaceful `attack_swings` stops.
4. **`A4` — `ally_arm` 16 raid allies, `sum_all_players`, `ally_swings`, `ally_refusable_casts`
   (`metric_delta_options/ally_arm.py`)**:
   - Extend `ALLY_IDS` to 16 (`ally`..`ally16`, using existing C++ `schema == 2` 25-player support; `ally5..ally16`
     enforce `reach_source`).
   - Add opt-in `sum_all_players: true` to judge the caster-inclusive sum across `caster + ally..allyN`.
   - Add opt-in `ally_swings` (ally auto-attacks `dummy` in both phases, with control `melee_attack_count` `start`/`end`
     witnesses voiding as `unmeasured` if fewer than 1 swing lands) and `ally_refusable_casts` (ally learns and casts
     spells in both phases with control `cast_failure == 0` & `spell_go_count >= 1` witnesses voiding as `unmeasured`
     if control fails).
5. **`A5` — `forced_forward` metric registration (`coverage.py`)**: Register existing harness metric `forced_forward` as
   `STATE` with `STATE_PROMISES`:
   `r'roll forward|forc(?:e[ds]?|ing)\s+(?:you|the target|them|to move)\s+forward|moves? forward'`.
6. **`A6` — `cooldown_cut_series` `treatment_casts` (`kinds/cooldown_cut_series.py`)**: Opt-in non-empty list of casts
   executed only in treatment (casting `talent`, disjoint from `casts`), guarded by `spell_cast_count` witnesses in
   control (`== 0`, else `alert`) and treatment (`>= expected`, else `unmeasured`).
7. **`A7` — `school_lockout` `tamed_pet` & class-agnostic guard (`expiry.py`, `test_coverage.py`)**: Add opt-in
   `tamed_pet` (requiring `initial_state == 'alive'`) and `cast_power` to `school_lockout`, gating `arm.requires` on
   `ready_label`, and replace the hardcoded two-class dict in `test_coverage.py` with a class-agnostic check.
8. **`A9` — `aggro_redirect` ally target, target cap & taunt duration (`behaviours.py`, `compare.py`)**: Opt-in
   `target: "ally"` (groups `caster` + `ally` and casts at `ally`), `cast_power`, `max_redirected` (aggregate judge
   verifying `before == 1` on all dummies and exact `cap` / `total - cap` split between `caster` and `ally`), and
   `taunt_aura` (+ optional `duration_ms >= 2000`, probing before-expiry against a post-cast `game_time_ms` stamp and
   after-expiry against a pre-cast stamp recorded after the aura reads inside `±10%` fences).
9. **`H3` — `effectiveness_delta` `attack_time_ms` (`kinds/effectiveness_delta.py`)**: Add `'attack_time_ms'` to
   `READ_METRICS`, automatically registering `effectiveness_attack_time_ms`.

## Consequences

- Zero C++ edits, zero SQL edits, zero `classes/*.json` edits, and zero digest changes on all 7 finished classes.
- Unlocks 26 claim parts (27 total together with ADR 1342) plus `effectiveness_attack_time_ms` for melee haste scaling.

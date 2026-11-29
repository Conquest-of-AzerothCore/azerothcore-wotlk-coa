# 1340. `tamed_pet` option and `pet_*` metric evidence prove tamed-pet spells

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: Primalist (class 31) D-4 tool plan (`pr-e2a`, `pr-e2b`, `pr-e3` `573364`)

## Context

Wildwalker Primalist has 22 spells (50+ tooltip claims) that act on or through a tamed Animal Spirit beast
(tamed from beast entry `1188` via `574301` *Harness Animal Spirit* in specialization `59`), covering pet lifecycle
(`574302` Call, `574303` Dismiss, `500860` Recall, `570335` Mend, `573364` Beastmaster's Recall), active pet commands
(`500764` Throat Clamp, `502732` Primal Shred, `706494` Rylak's Bite), and pet procs, boons, bleeds, and enrages
(`537218`, `504226`, `504874`, `707367`, `800141`, `800184`, `801234`, `802595`, `803347`, `806549`, `706176`,
`806552`, `806559`).

`CoAGameplayTest.cpp` already implements every required primitive: `pet_entry`, `pet_aura_stacks`, `pet_aura_amount`,
`pet_aura_duration_ms`, `pet_power`, `pet_max_power`, `pet_health`, `pet_max_health`, `pet_attack_power`,
`pet_attack_time_ms`, `pet_run_speed_rate`, `pet_free_talent_points`, `pet_melee_swings`, `pet_melee_damage`,
`pet_distance`, `pet_stat`, `die` with `pet: true`, `set_aura`/`set_power`/`set_health`/`attack`/`cast_charm` with
`pet: true`, `cast` with `target_pet: true`, `pet_stance`, and `pet_autocast`. Conformance `metric_delta` lacked an
option module to tame and prepare a pet before phases and lacked `coverage.METRIC_EVIDENCE` / `STATE_PROMISES` rows
for these `pet_*` metrics.

## Options

1. Add bespoke one-off kind modules per pet spell family: rejected, because nearly every spell fits standard
   `metric_delta` once a tamed pet fixture and per-phase pet setup are available.
2. Add an additive `metric_delta_options/tamed_pet.py` module (ADR 0582) declaring the `pet_*` `METRIC_EVIDENCE` and
   `STATE_PROMISES` rows and wiring taming, initial pet state (`alive` / `dismissed` / `dead`), per-phase pet auras,
   power, health, `target_pet` cast rewriting, `pet_attack_ms`, and `pet_casts` onto existing `metric_delta` hook
   points. Chosen.

## Decision

Add `apps/coa-gameplay-test/conformance/metric_delta_options/tamed_pet.py` (`ORDER = 46`,
[doc](../../apps/coa-gameplay-test/conformance/docs/metric_delta_options/tamed_pet.md)):

- Spawn a tameable beast fixture (`spirit`, default entry `1188`, level `19`, health `100000`, distance `5 yd`),
  optionally switch specialization (default `59`), cast `tame_spell` (default `574301`) on `spirit`, poll
  `pet_entry == entry` (`within_ms`, default `24000`), and settle (`settle_ms`, default `2000`) before the phases.
- Refuse the separate `specialization` option unconditionally, because `specialization` switches inside `before`
  `phase_steps` after taming and `AscensionCompat.cpp` removes active pets on specialization switch.
- Support `initial_state` of `"alive"` (default), `"dismissed"` (casts `dismiss_spell` `574303` and polls
  `pet_entry == 0`), or `"dead"` (`die` with `pet: true` and reads `pet_health == 0`), plus optional `pet_stance`,
  `pet_autocast`, and `unlearn_after_tame`.
- Support per-phase `pet_auras`, `after_pet_auras`, `pet_power`, and `pet_health` in both trigger-cast and
  `attack_swings` scenarios, trigger `target_pet` rewriting before setup splicing, post-trigger `pet_casts`
  (`cast_charm` with `pet: true`), and `pet_attack_ms` (`attack` with `pet: true`, `pet_stance: 0` stop, non-zero
  `pet_stance` restored before each phase, and refusal of `pet_attack_in_before: true` when `before` skips the trigger).
- Judge the tame (and dismissed/dead) preconditions in `verdict`: any failure returns `unmeasured` instead of a false
  pass.
- Register `pet_*` metrics on the option module's `METRIC_EVIDENCE` and `STATE_PROMISES` without overriding any base
  `coverage.py` row, using tight resource-word regexes (`mana|energy|rage|focus|runic power` rather than bare `power`)
  and `talent\w*` for `pet_free_talent_points`.

## Consequences

- Pure Python additive option; zero C++ harness edits, zero edits to shared `behaviours.py` or `coverage.py`, and
  zero diff on finished-class snapshots.
- Reusable for Primalist Wildwalker, Hunter, and any future tamed-pet class.
- Unit tests in `metric_delta_options/test_tamed_pet.py` validate scenario generation, pass/alert/unmeasured verdicts,
  all initial states, `attack_swings` fixture composition and stance symmetry, coverage evidence rows, and refused
  inputs.

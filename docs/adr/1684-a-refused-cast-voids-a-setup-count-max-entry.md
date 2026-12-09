# ADR 1684 — A refused cast voids a `setup_count_max` entry

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-G item 1 (mentor M-18-3, claim 233); shared tool change under O-12
- **Extends:** `metric_delta` `void_on_cast_failure` (ADR 1207), `setup_count_max` (ADR 1675, ADR 1679)

## Context

- `option_verdict` applies the option hooks in `ORDER`. `void_on_cast_failure.verdict` (ORDER 27) sets `unmeasured`
  when the run lists a refused cast; `setup_count_max.verdict` (ORDER 32) then builds its own `ok`, `alert` or
  `unmeasured` from the reads and replaces the status. Spheres of Power 706434 `one_sphere` and `one_sphere_pressed`
  declared both, 1700 ms setup waits against the 2000 ms Shock cast refused one cast in three
  (`SPELL_FAILED_SPELL_IN_PROGRESS`, 105, in every result), and both entries were judged `ok`.
- `setup_count_max` is declared in `classes/stormbringer.json` only (grep of `classes/*.json`).

## Options

1. `setup_count_max.model` embeds the declared `void_on_cast_failure` value, and `setup_count_max.verdict` applies the
   `void_on_cast_failure` judge to its own result.
2. Move `void_on_cast_failure` after ORDER 32: every entry that declares it and any option ordered between 27 and 32
   (`enemy_shooter`, `after_setup_reads`, `after_setup_stacks`, `after_trigger_casts_landed`, `apply_stamp`,
   `before_trigger_reads`, `vehicle_landed`, `aura_state_before_trigger`, `relog_before_read`) would change the order
   in which it sees the void; the explanation text and a later guard of those options could change.
3. Apply the void again at the end of `option_verdict` for every entry: changes the verdict of any entry whose later
   hook turns a voided status into `ok` or `alert` (list below).

## Decision

- Option 1: the smallest change that keeps the verdict of every other entry. Without a declared void the model has no
  `void_on_cast_failure` key and the verdict is the one of before. With it, a refused cast (any `cast_failures` row but
  the named exceptions) gives `unmeasured` and the refusals appended to the explanation, whatever the reads say
  (`ok`, `alert` or `unmeasured`).

## Consequences

- Only entries that declare `setup_count_max` with `void_on_cast_failure` change: the two Spheres of Power 706434
  entries, one removed and one redesigned below. Sun Cleric (27) and Cultist (25) regenerate byte-identical.
  Test: `metric_delta_options/test_setup_count_max.py` (a `cast_failures` row on reads that would be
  `ok` or `alert` is `unmeasured`; without the row `ok`; named exceptions; an entry without the declaration).
  Docs: `docs/metric_delta_options/setup_count_max.md`, `docs/metric_delta_options/void_on_cast_failure.md`.
- Entry `706434 one_sphere` is removed (not a ledger label); `706434 one_sphere_pressed` uses 300 Electrocute casts
  501428 one every 1700 ms at a dummy 34 yd away. Electrocute has TargetAuraState 13 (the dummy is held at 30% health
  with `phase_target_health_pct`) and a 6000 ms category cooldown, cleared before each cast and, with
  `trigger_reset_after_setup`, before the final trigger cast. The two first attempts of this design are the reason:
  without the health step 301 casts were refused with `SPELL_FAILED_TARGET_AURASTATE` (111); without the last reset
  the trigger cast was refused with `SPELL_FAILED_NOT_READY` (67).
- For the owner, read from the sources and not run: the hooks of the other options ordered after 27 and what they can do
  with a voided status.
  - Can turn `unmeasured` into `alert` (they test their own reads and never look at the incoming status):
    `before_reference` (before count not 0), `ended_read` (read not back to the before value), `mid_expiry_read`
    (read off its expected value), `target_order` and `channel_lengths` (a missing read or a wrong hit count; their
    last return keeps a status other than `ok`). 16 entries declare `void_on_cast_failure` with one of these:
    primalist `ended_read` 8, felsworn `stack_feed` 2 / `target_order` 2 / `before_reference` 2 / `channel_lengths` 1,
    witch_hunter `mid_expiry_read` 1.
  - Can turn `unmeasured` into `ok` or `alert`: `stack_feed` (it builds the status from its trials alone).
  - Return the incoming status or turn it into `unmeasured` only: `enemy_shooter`, `after_setup_reads`,
    `after_setup_stacks`, `before_trigger_reads`, `vehicle_landed`, `aura_state_before_trigger`, `relog_before_read`,
    `step_out`, `tamed_pet`, `summoned_pet`, `after_trigger_swings`.
  - Start with `if verdict.status == 'unmeasured': return verdict`: `after_trigger_casts_landed`, `apply_stamp`,
    `after_window_tick`, `attack_power_arms`, `stat_arms`, `weapon_damage_arms`, `game_time_anchor`,
    `ally_accepts_summon`, `aura_timeline`.
  - A voided entry that also declares one of the first two groups can therefore end `ok` or `alert` today. This ADR
    changes none of them.

# ADR 1530 — A metric delta can engage a summoned pet

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-10-C1 and M-10-C3 item 1 (tool item T9-1); shared tool change under
  O-12
- **Extends:** ADR 1340 (`tamed_pet`), ADR 1511 (`summoned_pet_power`)

## Context

- The Greater Imp claims (3, 26, 28, 29, 30, 31, 52, 276, 277, 278) need the pet the Knight summons (Summon: Greater
  Imp 520661, pet 510100) attacking the dummy in both phases. Lot E6b raised it with `gate_cast`, which summons in
  both phases: the second summon was refused (ALREADY_HAVE_SUMMON) or, without it, the control phase had no pet and
  the pet never engaged.
- The harness already commands a current pet (`pet_stance`, `attack` with `pet: true`, `pet_autocast`, all through
  `GetPet()`), and `tamed_pet` uses them for a tamed beast. Nothing raised a summoned pet once and sent it in both
  phases (M-10-C1: a Python gap, not a harness gap).

## Considered options

1. Extend `tamed_pet` with a summon route: its taming, specialization and state options do not apply, and its rules
   would grow for every finished class that reads it.
2. A separate opt-in `metric_delta` option `summoned_pet`. Chosen.

## Decision

- `summoned_pet` (`spell`, `entry`, `pet_stance` required) learns and casts the summon spell once, after the learns
  that follow the base steps, asserts `pet_entry == entry` within `summon_wait_ms`, waits `settle_ms`, sets the pet
  passive and applies the optional `pet_autocast` list.
- Each phase sets `pet_stance`, sends the pet at the dummy (`attack`, `pet: true`; the step shapes of
  `behaviours.py`'s swing cleave and of `tamed_pet`) and reads `pet_entry`. After a trigger cast the pet attacks for
  `pet_attack_ms` (required there) and is set passive; under `attack_swings` it attacks for the swing window and is
  set passive after the caster's `stop_attack`. `pet_attack_in_before` false leaves the control phase without it.
- The verdict is `unmeasured` unless the ready read and each phase's read equal `entry`.
- Refused with `tamed_pet`, with a setup or gate cast of the summon spell, without the dummy, with `pet_attack_ms`
  under `attack_swings` or without it after a trigger cast, and with `pet_attack_in_before` when the control phase
  casts no trigger. Control and treatment differ by the entry's gate learn or auras, as before.

## Consequences

- Lot E7b can write the second designs of the Greater Imp group (3, 26, 28, 29, 30, 31, 52, 276, 277, 278).
- A gate learned between the phases is not known when the pet is raised; a passive the pet reads only at its summon
  must be an entry `learn` or an aura instead.
- Entries without the key are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_summoned_pet.py` (one summon after the learns, the passive stance and autocast,
  the stance, attack and read in both phases for swings and for a trigger cast, an unchanged scenario without it,
  the refusals; pet hits in the treatment phase are ok, a mutant server where the pet never engages alerts, a
  missing or other pet in a phase is unmeasured).

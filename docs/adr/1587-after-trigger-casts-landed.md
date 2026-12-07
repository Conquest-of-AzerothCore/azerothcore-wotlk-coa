# ADR 1587 — Counting the packets of after-trigger casts

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 item T4-k (fixture diagnosis); shared tool change under O-12
- **Extends:** ADR 1028 (`after_trigger_casts`), ADR 1207 (`void_on_cast_failure`)

## Context

- Lot L-MOD cast Build: Mortar Turret 500537 as an `after_trigger_casts` cast after Deathball 500236: no turret and
  no cooldown cut, while the same spell cast as the trigger spent its mana. The entry was removed as a fixture problem
  with no cause found.
- `void_on_cast_failure` voids a trial on a refused cast, but only when the server sends `SMSG_CAST_FAILED`. A cast
  the server drops without any answer left the reading judged as if the cast had run.

## Considered options

1. A new kind for refused casts: it would judge the cast itself, while the need is a guard on another reading.
2. An option `after_trigger_casts_landed: true`: the harness `spell_go_count` read of each after-trigger spell,
   marked before the trigger and read after the after reading; fewer packets than casts make the run unmeasured.
   Chosen.

## Decision

- New option module `metric_delta_options/after_trigger_casts_landed.py` (ORDER 29, after `after_trigger_casts`).
- The mark is a `phase_steps` read in the after phase only; the second read follows the after reading (`fixtures`).
- Required rise per spell: its after-phase casts, plus the trigger when it is the same spell. Pet casts use the
  `pet` field of `spell_go_count`; charm casts are not counted.
- Refused without a counted cast, with `attack_swings` or `in_pet_window` casts (no mark before the trigger in those
  flows), and when a cast spell is also a setup cast.

## Consequences

- Diagnostic prove k1 (two runs, entries not kept): the Mortar entry read 0 of 1 casts and became `unmeasured`
  (before: `alert`); its cast step reports `spell_active` false, so the L-MOD fixture lacked `learn` for 500537. The
  Restorative Beacon entry read 1 of 1 and stayed `ok`.
- Entries without the option generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_after_trigger_casts_landed.py`.

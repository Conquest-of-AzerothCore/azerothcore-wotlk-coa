# 1693. Recorded shift option for a restored state

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 2 tool lane T6-T8 (mentor batch M-2-21, item T7)
- Builds on: ADR 1692

## Context

Rewind 801294 returns the caster to where its Infinite Clone 804492 was summoned and restores the health and mana it
had then (`spell_ascension_rewind`, `AscensionChronomancerMovement.cpp`). Rows 248 to 251 had no fixture: a phase that
casts the clone and Rewind at the same spot with unchanged health reads the same values with or without the restore.

## Decision

An opt-in `metric_delta` option, `metric_delta_options/recorded_shift.py`:
`recorded_shift: {"index": i, "dx": yards, "health"?: points, "mana"?: points}`. Each phase starts by moving the caster
`dx` yd along x (0 < |dx| <= 20), so setup cast `index` records that place; right after it the caster moves back and,
when set, its health and mana are set to the given values (`set_health`, `set_power`), in both phases. The treatment
cast is the only difference between the phases, and the restore reads apart from the phase start. Refused without
`setup_in_before`, with a cast in the before phase, a setup index out of range, swings, gate timing other than
`between`, `setup_only_after`, a health value without `caster_health` or equal to it or above its maximum, a mana value
without `cast_power` or with `phase_power`.

## Consequences

- Opt-in: no finished class file sets the key; the 18 finished classes regenerate byte-identically.
- Chronomancer: eight Rewind 801294 entries (position, health, mana, the 50% speed bonus 801294 Effect[2], the 50%
  slow 572883 on a nearby enemy, and the restore under stun 853, fear 5782 and disorient 2094); ok in two runs (lane
  T6-T8 plans folder, prove t7c).
- Not measured: the duration of the speed bonus (row 250 "for $d").

# ADR 1650 — `power_term_direction` dummy distance

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-D item T-m11-1 (row 106, mentor M-11-5); shared tool
  change under O-12
- **Extends:** the `power_term_direction` kind (B-PTD, mentor D-94, ADR 1269 and 1641)

## Context

- Power Tosser 570242: "Damage dealt by Throw Weapon now scales with your Agility." The text states no figure, so only
  `power_term_direction` may judge it; the only number is the server's own Agility term, which proves nothing when
  judged against itself.
- The kind builds its dummy with `creature_fixture(class_file)` at the default 3 yd. Throw Weapon 572614 has
  RangeIndex 54 (5 to 30 yd, SpellRange.dbc), so every cast at 3 yd is refused and no sample is read.
- The kind read no `dummy_distance` and ignored the key silently (observation O-m11-3).

## Options

1. An opt-in `dummy_distance` on the kind: a number of yards above 0 and at most the `metric_delta` limit (100),
   passed to `creature_fixture`, and named in the contract.
2. Another kind: every other kind that measures a spell's damage judges a figure, and the text holds none (M-11-5).

## Decision

Option 1. `power_term_direction_spec` reads `dummy_distance` and keeps it in the spec; the scenario places the dummy
at that distance and its contract says "at the dummy N yd away". It is refused with `sample: "absorb"`, whose cast is
on the caster. The four arms, the reads, the model and the judge are unchanged.

## Consequences

- Absent field: `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31) and 19 with `--stack` is
  byte-identical before and after (`diff -r`).
- The game server's behaviour is unchanged: no C++ or SQL change.
- Unit tests: `kinds/test_power_term_direction.PowerTermDirectionDummyDistanceTests` (run by `test_kinds.py`).
- Barbarian entry `570242 agility_direction` (row 106) places the dummy 15 yd away.

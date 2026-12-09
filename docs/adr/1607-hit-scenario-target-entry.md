# ADR 1607 — Hit scenario: a class-file target creature entry

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m11 T8-a (claim 400); shared tool change under O-12
- **Extends:** the generated `hit_mean` scenario (`hits.py`), the class-file `hit_location` precedent (ADR 0940)

## Context

- Spanner Smash 805656 "Smash an enemy with your spanner, dealing $s2% Weapon Damage plus ${$m1+0}." (claim 400) has a
  generated hit scenario, but it spawns the stock dummy, creature entry 36, which is Mechanical. Against it every
  Smash is a critical hit (lot L-END3b1 gaps), so no non-critical hit is read for the mean.
- `behaviours.py` entries take `target_entry` (`script_hit`, `cost_gate`, `crit_guarantee`), but the generated
  hit scenario of a spell cannot, and `script_hit` refuses `hit_spell == spell`.
- The model of the hit reads the target's armor and level from the scenario (`armor`, `view_level` reads), not from a
  constant, so another creature entry only changes the creature that is summoned.

## Options

1. `script_hit` allowing `hit_spell == spell`: a second model path for a hit the generated scenario already models.
2. A class-file list `hit_target_entry` of `{"spell", "entry", "reason"}`, one entry per max rank, read by
   `hit_parts` like `hit_location`.
3. Change the default dummy for the class: moves every Tinker hit and would change finished-class-style scenarios.

## Decision

Option 2: `hit_target_entry` `[{"spell": <max rank>, "entry": <creature_template entry>, "reason": "..."}]`. Every hit
part of that rank summons the dummy with that entry (the other fields of the creature fixture are unchanged); the
expectation records `hit_target_entry`, the measured model builds its `TargetProfile` with that entry, and the hit rule
names the entry. A listed heal rank (no hostile hit), a second entry for one rank, a non-integer, boolean or
non-positive entry, or a missing reason is refused. Tinker: 805656 on entry 6 (Kobold Vermin, Humanoid, the entry
the V2/T5 designs use).

## Consequences

- Ranks without an entry generate unchanged (byte-identical scenarios); no finished class uses the key.
- The creature entry is part of the scenario bytes, so the sha256 of the 805656 hit scenario changes.
- Seeded tests and mutants in `test_hit_target_entry.py` (the summoned entry, unchanged steps, the measured profile,
  malformed lists refused).

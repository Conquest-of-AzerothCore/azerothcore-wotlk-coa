# ADR 1606 — Hit model: auras a cast fixture brings, read before the first cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9 M-9-4 (claim 402), lane T7 item T7-b; shared tool change under O-12
- **Extends:** the class-file `cast_auras` field (hit and periodic-total scenarios) and `known_auras`

## Context

- Mechsuit: Laser Beam 807291 "dealing $s3% Ranged Weapon Damage plus ${$m1+0} as Fire Damage" (claim 402). Its
  class-file `cast_auras` sets Scrap 801816 x100 and the suit aura 801384 before every cast. Applying 801384 runs the
  Tinker `Refresh` (`AscensionTinkerAuras.cpp:45-46`), which adds the helper 801385 (`AscensionTinker.cpp:328`):
  Effect[2] aura 79 MOD_DAMAGE_PERCENT_DONE, BasePoints 9, all schools, +10% (Spell.dbc 4e4ed9ba).
- The hit model applies a class aura only through `known_auras`, read at the scenario start (`profile.py:320-321`)
  and applied when that read is above 0. The suit is not on at the start, so lot L-END3b1 measured 239.219 and
  238.860 against a model of 217.524 (`alert`), and adding 801385 to `known_auras` only added a read of 0 to every
  Tinker scenario (fix note 402-suit-bonus.md).

## Options

1. Read the class's `known_auras` again after the cast fixture: every rank of every class would gain reads, and a
   known aura is by definition present from the start.
2. An explicit per-rank list on the `cast_auras` entry that brings the aura, read once right before the first cast and
   applied when present.
3. A fixed multiplier on the rank (`scripted_hit_factor`): hides which aura carries the bonus and does not check that
   it is on.

## Decision

Option 2: a `cast_auras` entry may carry `"model_auras": [spell, ...]` (non-empty, distinct positive ids, none
already in `known_auras`; otherwise generation refuses the class file). For that rank's hit parts the reference model
includes the auras; each part reads `aura` `cast_aura <spell>` right before its first cast (after the fixture steps);
the expectation records the `[spell, label]` pairs (`cast_aura_reads`), and `measured_hit_model` adds each aura whose
read is above 0. The hit rule names the read auras.

Tinker: the 807291 entry lists 801385. The model mean becomes 239.202 (sigma 22.624); two gameplay runs of the four
hit parts (891 usable hits each) read 240.089 and 239.587, `ok` both.

## Consequences

- Ranks without `model_auras` generate unchanged; no finished class uses the key.
- The read is taken once per part, before the first cast: an aura that falls off between casts is not seen. The
  fixture sets the bringing aura again before every cast, so it is the same state for each cast.
- Seeded tests and mutants in `test_hit_cast_auras.py` (the read's place, the reference mean with and without the key,
  the measured model with the helper read 1 and 0, malformed or already-known lists refused).

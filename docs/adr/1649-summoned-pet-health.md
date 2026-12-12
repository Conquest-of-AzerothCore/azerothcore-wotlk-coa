# ADR 1649 — Summoned pet: the pet's health set in each phase

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-C item T-m10-1 (mentor batch M-10, M-10-4, row 306);
  shared tool change under O-12
- **Extends:** the `metric_delta` `summoned_pet` option (ADR 1530, ADR 1609); the same key as the `tamed_pet` option's
  `pet_health`

## Context

- Honor the Ancestors 500061 ("Your Honored Ancestor receives $500061s2% of your healing taken.", row 306): the
  proc handler casts 500534 at the Ancestor 51265 with a base point of 30% of the effective heal the caster took
  (`AscensionBarbarianEvents.cpp`, `case 500061`, `GetEffectiveHeal() * 30 / 100`). A heal on a pet at full health
  is not effective, so a read of the 500534 heal needs the Ancestor below its maximum.
- `summoned_pet` raises the Ancestor by a real cast of 804834 but has no way to set its health. `tamed_pet` has
  `pet_health` (`[value]` or `[value, maximum]`, a `set_health` step with `pet: true` in each phase); the harness
  `set_health` step with `pet` acts on `Player::GetPet()`, the same unit the `summoned_pet` `pet_stance` and `attack`
  steps act on.

## Options

1. An optional `pet_health` key on `summoned_pet`, parsed by `tamed_pet.parse_pet_health`, emitted as `tamed_pet`
   emits it: one `set_health` step on the pet at the start of each phase.
2. Damage the Ancestor before the trigger with a dummy or striker attack: an uncontrolled amount, and the pet's
   health would also move with its own regeneration and the dummy's swings.
3. A new option module for any owned creature's health: wider than the row needs.

## Decision

Option 1. `pet_health` (default absent) is `[value]` or `[value, maximum]` with positive ints and the value not above
the maximum. `summoned_pet.phase_steps` emits one `set_health` step (`pet: true`, plus `maximum` when given) in each
phase, among the option phase steps that precede the trigger cast; under `attack_swings` the step opens each phase's
attack prefix, before the pet is sent at the dummy. When present the contract states it and the expectation model
carries `pet_health`; the judge is unchanged. No C++ change: the game server's behaviour is unchanged.

## Consequences

- Entries without the key generate unchanged: `conformance.py generate` on the 17 class files (12-15, 17-21, 23,
  25-31) and on 19 with `--stack` is byte-identical before and after (`diff -r`).
- Seeded tests in `metric_delta_options/test_summoned_pet.py` (run by `test_kinds.py`): one `set_health` on the pet in
  each phase after the summon and before the trigger, with and without a maximum, before each pet attack under
  `attack_swings`; only that step added against the entry without the key; refused shapes.
- Barbarian row 306 (`500534 ancestor_share`, `pet_health` [2000] of the Ancestor's 3052): the fixture holds (the
  pet reads 2000 in the treatment phase) but the entry still reads no 500534 heal, so it is not in the class file;
  the option stays for the next design of that row.

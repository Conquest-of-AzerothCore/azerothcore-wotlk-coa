# ADR 1683 — A summoned pet can attack until an aura arrives

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-F item 1 (mentor M-16b-4, claim 300); shared tool change under O-12
- **Extends:** the `metric_delta` `summoned_pet` option (ADR 1530), `pet_auras` (ADR 1609)

## Context

- Aurat Scripts 712431 "Your pet damage has a 15% chance to empower your next Gale, increasing its damage by 200%."
  The empowerment 500019 has no ProcCharges in the DBC; the class script sets one charge after the real proc
  (`AscensionStormbringerPet.cpp:164-169`). A fixture aura set by the harness has no charge and is never consumed, so
  it cannot show "next". The real proc is a bare `roll_chance_i` that `forced_chance` cannot move, and `pet_attack_ms`
  runs the pet window after the trigger cast, whose proc history is random.

## Options

1. A `summoned_pet` key `attack_until_aura` `{spell, timeout_ms}`: before the trigger cast, in the treatment phase, the
   pet attacks until the caster holds the aura (the harness `assert` with `within_ms`), then is set passive.
2. A harness setter for aura charges: harness C++, and the charge would still be a fixture, not the real proc.
3. Many `pet_attack_ms` trials: the read depends on the order of the proc and the cast, never on "next".

## Decision

- Option 1. The pet takes `pet_stance`, is sent at the dummy, `assert aura <spell> min 1 within_ms <timeout_ms>`, then
  `pet_stance` 0 and 500 ms. The control phase never sends the pet. It replaces `pet_attack_ms` and refuses
  `pet_attack_in_before` true and `attack_swings`. The judge adds an `unmeasured` when the aura read is below 1.
- Timeout 90000 ms: no proc in about 50 swings is 0.85^50 = 3e-4 (M-16b-4's arithmetic); a run that never gets the
  aura fails its assert.

## Consequences

- Absent key: unchanged scenario, contract and verdict; the finished classes that use `summoned_pet` (17, 28) and
  classes 27 and 25 regenerate byte-identical. Test: `metric_delta_options/test_summoned_pet_attack_until_aura.py`.
  Docs: `docs/metric_delta_options/summoned_pet.md`, `docs/behaviour-scenarios.md`.
- Entries `712431 gale_real_proc` and `712431 gale_next_only` (claim 300).

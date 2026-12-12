# ADR 1646 — `cooldown_reset_rate` `prime_casts`: the reset target is on cooldown before every trial

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-B item T-2 (designs-2 batch C2-D, row 110, gap G-H1-1);
  shared tool change under O-12
- **Extends:** `cooldown_reset_rate` (ADR 0603), its `reset_between_attempts` fixture subtraction and `trial_casts`
  (ADR 1192)

## Context

- Spear Thrower 574321 ("Casting Throw Weapon now has a $h% chance to reset the cooldown of your Spears.", row 110,
  ProcChance 30): `HandleAscensionBarbarianCast` (`AscensionBarbarian.cpp`) rolls 30% on a non-triggered Throw Weapon
  572614 cast (SpellFamilyName 18, SpellFamilyFlags[1] 0x00040000) and calls `Player::RemoveSpellCooldown(id, true)`
  for each spell of the cooldown map whose rank chain starts at a Spear (804137, 500984, 560881, 804139). A Spear not
  in the cooldown map is never reset, so the kind's loop of trigger casts reads no packet (G-H1-1).
- The harness `reset_cooldown` step calls `RemoveSpellCooldown(spell, true)`: it always sends one
  `SMSG_CLEAR_COOLDOWN` of that spell. The kind already subtracts such fixture packets when `reset_between_attempts`
  resets the reset target itself.

## Options

1. Kind fields `prime_casts` (spells cast at the dummy before every trial, each after a fixture reset of its own
   cooldown) and `prime_wait_ms` (the wait before the next step), refused without `trial_casts`; a primed
   `reset_spell` counts one fixture packet per trial, subtracted as for `reset_between_attempts`.
2. Wait out the Spear's 6000 ms cooldown instead of resetting it: no fixture packet, but every trial would last at
   least 6 s instead of about 4.4 s, and the 13,936 trials of the 30% band would need about 36% more game time.
3. Set the cooldown with a new harness step: a worldserver change for what existing steps already do.

## Decision

Option 1 (`kinds/cooldown_reset_rate.py`). Per trial: for each prime a `reset_cooldown`, a cast at the dummy and a
`prime_wait_ms` wait, then the refills (`cast_power`, `base_mana_per_attempt`, attempt auras) and the trigger cast.
The primes are learned after the trigger, the reset spell and `base_learn` (a prime already learned there is not
learned twice). `fixture_resets` counts one packet per cast when `reset_spell` is a prime. Refused: an empty or
repeated list, the trigger as a prime, a missing or non-positive `prime_wait_ms`, `prime_wait_ms` alone, and
`prime_casts` without `trial_casts` (the handler rolls on the cast). Absent, nothing changes.

## Consequences

- Absent fields: `conformance.py generate` on the 18 class files (12-15, 17-21, 23, 25-31 and 19 with `--stack`) is
  byte-identical before and after (`diff -r`).
- Unit tests (`kinds/test_cooldown_reset_rate.py`, run by `test_kinds.py`): every trigger cast follows a fixture
  reset, a prime cast and the wait; the fixture packets are subtracted and a control that is not 1:1 alerts; a prime
  that is not the reset spell adds no fixture count; the refusals; no prime step without the field.
- Barbarian entry `574321 behaviour_metric_delta reset_rate`: Headhunter's Spear 503406 primed 1600 ms before each
  Throw Weapon (2500 ms cast), 9 pooled parts of 1550 casts (about 6,980 s of game time per part). One pair runs past
  10 minutes, so it is handed to the controller as a script.

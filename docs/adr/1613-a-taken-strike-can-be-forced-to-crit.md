# ADR 1613 — A taken strike can be forced to crit

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor rulings M-15-4 T-b and M-16-3a (lane T item T-D1); shared tool change under O-12

## Context

- Claim 283, 800756: "Critical damage taken reduces the cooldown of Rune of Guarding by $800753s1%". The read needs a
  striker hit on the caster that is a crit every time.
- `strike` (metric_delta, cost_gate) has no crit field, and `force_crit` sets the caster's own crit rating. The run
  schema has no creature crit field; a harness change (CoAGameplayTest.cpp) would need a mentor note first.
- For a creature, `Unit::SpellDoneCritChance` (Unit.cpp) adds SPELL_AURA_MOD_WEAPON_CRIT_PERCENT (52) to a melee or
  ranged damage class strike; a magic strike reads SPELL_AURA_MOD_SPELL_CRIT_CHANCE_SCHOOL instead. Aura 34640 (the
  crit suppressor of `critical_trials`) has Effect[0] aura 52, and a harness `set_aura` may set an effect amount.

## Considered options

1. A creature crit field in the run schema and harness: C++ change, needs a G-39 note.
2. A strike field `crit: true` that sets 34640 Effect[0] to +100000 on the striker before each block of strikes,
   with an assert that no landed strike was plain. Chosen.

## Decision

- `strike.crit` (boolean, default false; refused with `owned_entry`). Before each block of strikes the striker gets
  34640 (one stack) and its Effect[0] amount 100000; after the block an assert reads the caster's cumulative
  `spell_damage_count` of the strike spell by the striker on the caster with `critical: false` at most 0.
- Generation refuses a strike spell whose damage class is not melee (2) or ranged (3), or that has
  SPELL_ATTR2_CANT_CRIT. The contract states the fixture and the assert.

## Consequences

- Lot pass 2 can write claim 283 as a cost_gate (Rune of Guarding recast after a forced-crit strike).
- Dodged or parried strikes are not caught by the assert; an entry that needs every strike landed sets the caster's
  avoidance (metric_delta `caster_avoidance`) or reads them.
- Finished classes: byte-identical; without the field the strike steps are unchanged (`snapshots` check).
- Test: `test_metric_delta_strike_crit.py`.

## Known limits (mentor M-17-3d, 2026-12-07)

- The assert did not hold live in lot D-1 pass 2: plain landed strikes were read with Arcane Shot 3044 (ranged class,
  run x04) and Heroic Strike 78 (melee class, runs x05), on both the cost_gate and the metric_delta path. The cause is
  not established; a hypothesis to check is that the striker casts were triggered (the harness default
  `TRIGGERED_FULL_MASK`) as well.
- Claim 283 does not use this field: it is read with Light of the Naaru 41394 cast untriggered by the striker
  (ADR 1536) against a caster holding Vulnerable 213, and a `spell_damage_count` critical read proves the strike
  critical (lot D-1 pass 2b). No code was changed for this limit.

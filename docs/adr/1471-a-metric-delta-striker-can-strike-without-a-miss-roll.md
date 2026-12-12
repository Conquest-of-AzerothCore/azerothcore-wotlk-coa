# 1471. A metric_delta striker can strike without a miss roll

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Decided by: Venomancer wave G (slot 200.0, rootcause c9 group G2)
- Extends: the `metric_delta` `strike` (ADRs 0530, 0654, 0771, 1426)

## Context

Agitation 705969: "Dodging an attack now generates $/10;572909s1 Rage." The entry `rage_dodge` sets the caster's dodge
to 100 and has a striker cast the melee Strike 11976 at the caster three times; it expects 90 raw Rage (3 x 30) and
read 60 in three runs. The striker fixture sets `spell_hit_bonus` 100 (`m_modSpellHitChance`), but a melee-class
spell rolls its miss in `Unit::MeleeSpellMissChance`, which subtracts `m_modMeleeHitChance`. So every strike keeps
the base miss chance, and a missed strike never reaches the dodge roll. The harness already reads a creature
`melee_hit_bonus` (`CoAGameplayTest.cpp:4023-4024`); the `duration_ratio` striker already uses it.

## Options

- An aura on the striker that adds melee hit: no striker actor in `phase_auras`, and it adds a foreign aura.
- Opt-in `strike.melee_hit_bonus`: the striker fixture carries `melee_hit_bonus: 100`.

## Decision

`strike.melee_hit_bonus: true` adds `melee_hit_bonus: 100` to the `metric_delta` striker fixture, and the scenario
contract says that its melee strikes cannot miss. It is a boolean; the default `false` leaves the fixture and the
contract as before. No harness change, no judge change.

## Consequences

- Tests: `test_behaviours.py` (strike melee_hit_bonus scenario and parse tests).
- Only entries that set it generate another fixture; finished-class digests do not move.

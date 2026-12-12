# ADR 1511 — A metric_delta can set a summoned pet's power before the read

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-6-C item 3 (tool item T5); shared tool change under O-12
- **Extends:** the `metric_delta` option points (`metric_delta_options`, `setup_cast_steps`)

## Context

- Lesser Pestilence (claim 27): "regenerates ${$m2+$ppl2} of its mana every $t2 sec". 806962 Effect[1] is aura 24
  `PERIODIC_ENERGIZE` on the Greater Imp; the aura is permanent (DurationIndex 21), and
  `AuraEffect::HandlePeriodicEnergizeAuraTick` skips a permanent aura's tick at full power. The imp is summoned at
  full mana, so lot H3 read 0 ticks in two designs (`c2/lot-h/questions.md`, h14, h18, h19).
- The harness `set_power` step accepts `pet: true` (`CoAGameplayTest.cpp`, the current pet; `run.py` allows the key),
  but the generator reaches a pet's power only through `tamed_pet`, which tames a beast.

## Considered options

1. Fight with the imp until it spends mana: H3 design 2, the imp kept 1897/1897.
2. A `tamed_pet` route: the Greater Imp is summoned, not tamed.
3. A `metric_delta` option that runs the existing `set_power` with `pet: true` after the last setup cast. Chosen: no
   harness change.

## Decision

- `metric_delta_options/summoned_pet_power.py`, entry key `summoned_pet_power` `{"power": 0 to 6, "value": n}`: after
  the last setup cast of each phase, `set_power` on the current pet; a contract sentence; the model carries the key.
  Refused without `setup_casts`, with `tamed_pet`, or in another shape. The harness fails the run without a pet.
- `classes/knight_of_xoroth.json`: `300398 lesser_mana` (`spell_energize_total` of 806962 on the imp over 12 s, 890 =
  2 x 445) and `lesser_ticks` (`spell_energize_count`, 2), imp mana set to 0 after its summon.

## Consequences

- Claim 27 is read by two event counts on a real aura (prove `t5-3`).
- Without the key nothing changes: finished classes regenerate byte-identical (snapshot suites).
- Test: `metric_delta_options/test_summoned_pet_power.py` (the step after the summon and before the trigger in both
  phases, the contract, absent unchanged, refused shapes).

# ADR 1641 — `power_term_direction` heal sample

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-A item T2 (row 168); shared tool change under O-12
- **Extends:** the `power_term_direction` kind (B-PTD, mentor D-94) and its `absorb` sample

## Context

- Brutal Form 705235: "Increases the tick rate of Born in Blood by $s2%, allows its healing to scale with your
  Agility, and it can now critically heal you." The Agility half has no figure, so it is a direction claim, the shape
  `power_term_direction` judges (Felsworn 574145, Agility with the attack power held by `power_companions`).
- Born in Blood 560521 is a heal over time on the caster (Effect[0] aura 8 PERIODIC_HEAL, amplitude 1000 ms).
  `power_term_direction` samples damage at the dummy (`spell_damage_total`) or an absorbed strike (`sample: absorb`);
  it had no heal sample, so the Agility half could not be judged.
- One cast of a heal over time lands several heals, and 705235 itself changes their number (tick rate +25%), so the
  damage sample's "the count rises by exactly 1" rule does not fit.

## Options

1. Add an opt-in `sample: heal`: the cast is a self cast, each cast reads `spell_heal_total` and `spell_heal_count`
   of the hit spell on the caster with `critical: false`, and the sample of a cast is the healing over the number of
   non-critical heals since the previous cast (the mean non-critical heal of that cast).
2. Judge the total healing per cast: the tick count changes with the talent, so the interaction would mix the tick
   rate with the Agility term.

## Decision

Option 1. `sample` accepts `heal`; the hit spell must carry SPELL_EFFECT_HEAL (10) or SPELL_AURA_PERIODIC_HEAL (8),
and a heal sample takes no `strike_spell` or `refill_spell`. A cast without a non-critical heal is no sample. The four
arms, the power reads, the control check and the direction quantile are unchanged; only the sample, its metric
(`spell_heal_total` in the model) and the verdict words ("mean non-critical heal", "healing") differ.

## Consequences

- `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after: every scenario file
  and manifest of the finished classes is byte-identical (`diff -r`); entries without `sample: heal` are untouched.
- The game server's behaviour is unchanged: no C++ or SQL change; the harness metric `spell_heal_total` already
  filters by spell, target and `critical`.
- Unit tests: `kinds/test_power_term_direction.PowerTermDirectionHealTests` (run by `test_kinds.py`).

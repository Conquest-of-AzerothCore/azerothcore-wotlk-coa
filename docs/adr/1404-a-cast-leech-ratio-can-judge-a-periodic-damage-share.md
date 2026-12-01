# 1404. A cast leech ratio can judge a periodic damage share

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, mentor ruling M-r5-9 (b) (Reaper lot B claim 201); shared tool change under O-12
- Extends: ADR 1436 (`cast_leech_ratio` `damage_spell` and `wait_ms`, with the M-r4-5 conditions)

## Context

Anima Ambusher 705424: "Spectre Stride now deals an additional ${($705425d*1000/$705425T1)*($m1)}% of its damage dealt
over $705425d." Anima Ambush 705425 is aura 3 (periodic damage), amplitude 1000, DurationIndex 28 (5000 ms); 705424
Effect[0] (aura 354) names it in `EffectTriggerSpell`, and `spell_ascension_reaper_anima_ambusher`
(`AscensionReaperAnimaAmbusher.cpp:21-35`) casts it after a hit with each tick set to `$m1` = 25% of the hit damage:
5 ticks x 25% = 125% of the hit. Lot B found no kind reading a periodic total against the hit that triggered it. The
reads exist (`spell_damage_total` per spell on the dummy), so no harness C++ is needed.

## Options

- A new kind for periodic totals against a hit.
- An opt-in `periodic_damage` on `cast_leech_ratio` (ADR 1436), whose second read is then the periodic damage total.

## Decision

`cast_leech_ratio` takes `periodic_damage: true`. The `heal_spell` read becomes its `spell_damage_total` on the dummy;
no heal-done modifier factor is applied; the judge, band and control rule are unchanged, except that a judged periodic
total at or below 0 (control taken out) is `unmeasured`. Generation refuses the field when `heal_spell` is not named by
an `EffectTriggerSpell` of the entry's spell or the cast spell (the contract cites the link), when `wait_ms` is shorter
than `heal_spell`'s duration, and with `damage_also_spell`.

## Consequences

- Tests (`test_behaviours.py`, `CastLeechRatioPeriodicDamageTests`): the periodic total read on the dummy after the
  ticks with the DBC link in the contract, ticks at 1.25 of the hit `ok`, a short total `alert`, no tick `unmeasured`,
  an unlinked spell, a short wait and a non-boolean refused, and the heal read unchanged without the field.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- The periodic ticks go through the caster's damage-done and the dummy's damage-taken modifiers again while the hit
  already carries them, so a modifier that is not 1 on 705425 shows as a ratio away from 1.25; the lot reads that
  before calling it a defect.
- Documented in `apps/coa-gameplay-test/conformance/docs/behaviour-scenarios.md` (controlled leech ratios).

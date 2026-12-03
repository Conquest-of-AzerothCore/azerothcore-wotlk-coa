# ADR 1512 — A stat slope can read spell power with a magic done factor

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-6-C item 4 (tool item T5); shared tool change under O-12
- **Extends:** ADR 1504 (`stat_slope` in `hit_ratio`)

## Context

- Many Knight of Xoroth damage clauses carry a spell power term (`$SP*`, `$spfi*`: claims 67, 224, 256, 336, 359,
  266/268, 370, 390, 391). The server adds `sp x` the school's spell power to the effect value
  (`AscensionXorothData.h` `XorothCoefficients`, `ModifySpellEffectBaseValue`). The reference character reads 0
  spell power, so a hit mean cannot see the term.
- ADR 1504's `stat_slope` judged attack power and block value only, and its done factor read the melee probe, which
  it refused for a magic spell.

## Considered options

1. A `metric_delta` with a spell power aura in one phase: a single before/after read of a rolled hit.
2. `spell_power` as a third `stat_slope` stat, read per school, with the harness `spell_damage_done` probe
   (`Unit::SpellDamageBonusDone`) as the done factor of a magic spell. Chosen: existing reads, the ADR 1504 judge.

## Decision

- `hit_ratio_stat_slope.py`: `spell_power` in `STATS`; the entry names `school` (1 to 6) exactly when it reads spell
  power; the read is `spell_power` of that school. `done_factor` on DmgClass 0 or 1 reads `spell_damage_done` of a 1000
  probe of the observed spell at its target and the model records `done_metric`; DmgClass 2 or 3 keep the melee
  probe. A probe that moves with the spell power differs between the arms and the verdict is `unmeasured`.
- The spell power fixture is QA Test +1000 SP 10030 (Spell.dbc: Effect[0] aura 345
  `SPELL_AURA_ASCENSION_MOD_SPELL_POWER_FLAT`, MiscValue 127, BasePoints 999), which `SpellBaseDamageBonusDone` adds.
- `classes/knight_of_xoroth.json`: Seeking Flame 560668 `sp_slope` (10030 effect 0 at 1000 and 3000, fire spell power,
  attack power held, coefficient 0.336188).

## Consequences

- Claim 370's spell power term is read by `560668 behaviour_hit_ratio sp_slope` (prove `t5-4`).
- Physical spells with a `$SP` term (224) need a school whose spell power the server uses for them; the entry names
  it and its source says why.
- Entries without `spell_power` or with a weapon spell keep their scenario and model; finished classes regenerate
  byte-identical (snapshot suites).
- Test: `test_hit_ratio_stat_slope.py` (school reads and the magic probe before every cast, the weapon entry
  unchanged, refused school shapes; judge: the stated coefficient passes, mutants at 0, 0.25 and 0.42 alert, a done
  factor that moves with the spell power is unmeasured).

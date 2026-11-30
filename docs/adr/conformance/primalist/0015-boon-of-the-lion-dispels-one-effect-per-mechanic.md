# 0015. Boon of the Lion dispels one effect per mechanic

- Status: accepted (provisional number, numbered at merge; owner decision OD-04 option B, 2026-11-29)
- Date: 2026-11-29

## Context

Boon of the Lion 504856: "causes you to dispel 1 fear, charm, and sleep effect from party members within 30 yds every
3 sec." The periodic dispel is 853226: three `SPELL_EFFECT_DISPEL_MECHANIC` effects with MiscValue 1 (charm), 5
(fear) and 10 (sleep), each `BasePoints` 0 and `DieSides` 1 (value 1, shown as `$853226s1`).

`Spell::EffectDispelMechanic` (`SpellEffects.cpp`) stops after the first matching aura only when the raw
`Effects[i].BasePoints == 1`, not when the calculated value is 1. With `BasePoints` 0, every matching aura is removed:
conformance `504856 dispel_fear_count` saw two fears go from 2 to 0 instead of 2 to 1. The same raw test reads 84
`Effect` 108 effects in `Spell.dbc`.

## Options

- A: correct the test in `SpellEffects.cpp` for every spell (rule G-31: shared engine arithmetic is fixed in the core
  or not at all), with the ADR 0591 reruns of the finished classes.
- B: set `BasePoints` to 1 on 853226 in a Primalist script, as Bloodmage does for Coagulation
  (`AscensionBloodmageTalents.cpp`, `SPELL_COAGULATION_DISPEL`).

## Decision

Option B, the owner's explicit choice (OD-04), knowingly against G-31: this is a per-class workaround of a shared
engine test, not a fix of the engine. `primalist_empowered_boons_metadata` (`AscensionPrimalistEmpoweredBoons.cpp`)
sets `BasePoints` to 1 on each 853226 `SPELL_EFFECT_DISPEL_MECHANIC` effect whose DBC layout is still `BasePoints` 0
and `DieSides` 1. No shared file, DBC or SQL change, and no ADR 0591 reruns.

## Consequences

- Each tick of Boon of the Lion removes at most one charm, one fear and one sleep effect per party member.
- The other 83 DBC dispel-mechanic effects keep the raw engine test; a later core fix (option A) would make this
  workaround redundant, and it should then be removed.
- The server effect value of 853226 becomes 2; `Spell::EffectDispelMechanic` does not read it, and the client tooltip
  reads the client DBC.
- Regression: `504856 dispel_fear_count` with the other `504856` dispel entries (prove archive `fix-wave/P3/prove-final`).

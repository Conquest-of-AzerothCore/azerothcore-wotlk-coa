# 0025. Crushing Pressure applies its fields 803567 and 803569

- Status: accepted
- Date: 2026-12-08
- Mentor decisions: M-3-7 (F-6) and M-4-6 (F-6b), confirmed defects, no owner card

## Context

Crushing Pressure 803564 says "...increasing the duration of movement impairing, fear, and horrify effects on enemies
by `$803567s2`%". In the server Spell.dbc, 803564 itself carries only fear (Effect[2], area aura on enemies, aura 232
misc 5, +15). The snare and root carrier is 803567 (two area auras on enemies, aura 232 misc 11 and 7, +20) and the
horror carrier is 803569 (aura 232 misc 24, +15), which the repository already named
`SPELL_CRUSHING_PRESSURE_RANK_3`. Nothing applied 803567 or 803569: lot U read 803567 never on the dummy and a
20000 ms Net gone at 23700 ms where 24000 was expected. The sibling Barometric Pressure 803563 gets its helper 803566
from `aura_ascension_barometric_pressure`, which is bound by a `spell_script_names` row.

## Options

- A `spell_script_names` row for 803564, as the sibling has: SQL, which needs an owner card.
- A class `UnitScript` on `UNITHOOK_ON_AURA_APPLY` and `UNITHOOK_ON_AURA_REMOVE` that adds and removes the fields.

## Decision

The second option: `stormbringer_crushing_pressure_field` (`AscensionStormbringerTalents.cpp`). A self-cast 803564
adds 803567 and 803569 (`CRUSHING_PRESSURE_FIELDS`) on the caster; the removal of 803564, also when another Pressure
replaces it through spell group 1170, removes both. No SQL.

The fields alone lengthen nothing, because `Unit::ModSpellDuration` keeps only negative `MECHANIC_DURATION_MOD`
totals. The duration raise is a separate hook, recorded in
[ADR 0030](0030-crushing-pressure-lengthens-crowd-control-of-every-caster.md).

## Consequences

- Scenario `stormbringer-crushing-pressure-field`: 803567 and 803569 on the caster and on the dummy, both gone after
  Barometric Pressure replaced Crushing Pressure (Barometric's 803566 on the dummy as a control); Net 19990 ->
  23990 ms, Fear 6215 19990 -> 22990 ms, Death Coil 6789 (horror) 2990 -> 3440 ms, Curse of Exhaustion 29539
  11990 -> 14388 ms. The class file's `803564` root, fear and area-aura entries prove the same.
- Text gap, no change: the text gives one figure (20%); the DBC gives +20% for snare and root and +15% for fear and
  horror. The server follows the DBC (owner rule, live > DBC > text).
- Commits `1e72aca4a3` (803567) and `5e38bc07ad` (803569).

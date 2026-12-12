# 0023. Kiss of the Clouds' shield adds the caster's Intellect

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-2-6 (F-3), confirmed defect, no owner card

## Context

Kiss of the Clouds (500039, 501442-501449) says `${0+$m1+$INT*1}`, "scaling with Intellect". Its effect 142 forwards
its value as BasePoints 0 of the shield 500292; no DBC or SQL field carries a stat term. Lot U measured a 616 shield
(`$m1`) at Intellect 101, where 717 was expected. Live logs do not record the absorbed amount per shield, so the
tooltip stands.

## Options

- A `ModifySpellEffectBaseValue` hook on the triggering spell, like the class's Surge of Might hook. Tried first: it
  runs before `ApplyEffectModifiers`, so Cyclone's Embrace 301318 ("Increases the base amount absorbed by your Kiss of
  the Clouds by $s1%", SPELLMOD_EFFECT1 100%) would double the Intellect term too, and the merged scenario
  `stormbringer-damage-mitigation-family-1`, which asserts the 500039 base value 114, failed. Rejected.
- Add the Intellect to the shield's own amount after every modifier: a `UnitScript` on
  `UNITHOOK_ON_AFTER_AURA_EFFECT_CALCULATE_AMOUNT`.

## Decision

The second option, in a new file `AscensionStormbringerKissOfTheClouds.cpp`: for aura 500292 effect 0
(`SPELL_AURA_SCHOOL_ABSORB`) cast by a class-16 player, the amount gains `int32(caster->GetStat(STAT_INTELLECT))`,
once, after the spell modifiers and the forwarded value. 500292 is triggered only by 500039 and 501442-501449
(incoming `EffectTriggerSpell` links); 355241 (x0.25) triggers 355242 and is untouched. No SQL.

## Consequences

- The shield is `$m1` plus Intellect x 1; Cyclone's Embrace raises the base amount only.
- Scenario `stormbringer-kiss-of-the-clouds-intellect-shield`: Intellect 101 -> shield and absorbed 717; with Arcane
  Intellect, Intellect 141 -> 757; with Cyclone's Embrace, 1333 (2 x 616 + 101). The class file's `absorbed`,
  `absorbed_int` and `absorbed_int_stat` entries prove the same. Commit `7dcc5f44cd`.

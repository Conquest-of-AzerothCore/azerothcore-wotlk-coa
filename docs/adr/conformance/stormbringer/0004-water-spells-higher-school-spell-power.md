# 0004. Brine, Torrential Wrath and Deluge take the higher of Frost and Nature spell power

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-sb-5 A (2026-12-07)

## Context

Brine (807105-807111), Torrential Wrath (503352-503360, 804017) and Deluge (806400, 807713-807717) quote a two-school
term in their tooltips: a Frost coefficient when the caster's Frost spell power is higher, a Nature coefficient
otherwise (Brine 0.571 / 0.871, Torrential Wrath 1 / 1.5, Deluge 0.3 / 0.3). None of the 23 records has a
`spell_bonus_data` row or a script, and every one has `EffectBonusMultiplier` 0, so spell power added nothing to them.
A `spell_bonus_data` row holds one coefficient and cannot choose between two schools.

## Options

- One `spell_bonus_data` row per spell at the Nature coefficient: wrong for a Frost-heavy caster.
- Owner choice A: a class-scoped term that reads both spell powers and applies the coefficient of the strictly higher
  school (Nature on a tie).

## Decision

Option A. `AscensionStormbringerWaterSpellPower.cpp` (`stormbringer_higher_school_spell_power`, a
`UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE` hook) adds to Effect[0] of a Stormbringer player's school-damage cast of
these ids: the higher of `SpellBaseDamageBonusDone(FROST)` and `SpellBaseDamageBonusDone(NATURE)`, times the matching
coefficient plus the flat Ascension coefficient bonus, through the Ascension coefficient modifiers and
`SPELLMOD_BONUS_MULTIPLIER` once, times the level penalty.

The term is counted once: the spells keep no `spell_bonus_data` row, so `Unit::SpellDamageBonusDone` adds no second
spell-power term; no aura 107 / 108 modifier of the bonus-multiplier operations names their family flags; the
`SPELLMOD_BONUS_MULTIPLIER` modifiers are applied only inside this hook. Deluge stays out of the F-2 SQL file for
this reason.

## Consequences

- Scenario `stormbringer-water-spells-higher-school-spell-power` reads equal powers, Frost only, Nature only and
  Frost 3000 over Nature 1000 on all three spells. Lot M's e09 arms and one Nature-only arm per spell (stock passive
  7690) measure landed hits.
- A later `spell_bonus_data` row for any of these ids would double the term; such a row needs this hook removed.

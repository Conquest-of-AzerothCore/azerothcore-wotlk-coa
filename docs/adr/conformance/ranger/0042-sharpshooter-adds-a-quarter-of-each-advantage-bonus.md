# 0042. Sharpshooter adds a quarter of each Advantage bonus

- Status: accepted (owner Q-r22-2 `pct_relative`, Q-r22-3 `quills_one`; mentor decision M-r46, claims 164 and 128)
- Date: 2026-11-29

## Context

Sharpshooter `582855` (server Spell.dbc, sha256 4e4ed9ba…): "Adds $s1% to the bonuses that your stacks of Advantage
provide." Effect[0] is aura 107 `SPELL_AURA_ADD_FLAT_MODIFIER`, MiscValue 8 (`SPELLMOD_ALL_EFFECTS`), BasePoints 24 +
DieSides 1 = 25, class mask (0, 2097152, 0), target caster. A Spell.dbc scan (family 27, SpellFamilyFlags[1] &
2097152) shows the mask matches exactly three spells: the Advantage companions `801429` and `801700` and Advantage
`804329` itself.

The server added 25 points to every effect of the three spells: Precision Shot +40% per stack became +65%, Incendiary
Shot +20% became +45%, Quills +1 target per stack became +26, with 5 stacks measured at `801429` 200 to 325, 100 to
225, 5 to 130 and `801700` 100 to 225. Owner Q-r22-2 chose "+25% of each bonus" (40% to 50%, 20% to 25%); owner
Q-r22-3 chose to keep Quills at +1 target per stack (10 to 5 charges). Measured before the change: Precision Shot
+41.59% against +16.67% relative (flow author s5b, prove-02).

Effect values of the three spells:

| Spell | Effect | Kind | Per stack, flat today | Per stack after |
|---|---|---|---|---|
| 801429 | e0 +40% damage | percent | 65 | 50 |
| 801429 | e1 +1 target | none | 26 | 1 |
| 801429 | e2 +20% damage | percent | 45 | 25 |
| 801700 | e0 +2000 ms duration | duration | 2025 | 2025 |
| 801700 | e1 +20 chance | percent | 45 | 25 |
| 801700 | e2 +5000 ms duration | duration | 5025 | 5025 |
| 804329 | e0 +50% damage | percent | 75 | 62 |
| 804329 | e1 +4000 ms duration | duration | 4025 | 4025 |
| 804329 | e2 +30% damage | percent | 55 | 37 |

## Options

- (H) A load contract on `582855` Effect[0] that removes the flat modifier, and a `UnitScript`
  `ModifySpellEffectBaseValue` hook that scales the three spells' base values. No SQL, no engine file.
- (P) Convert Effect[0] to `SPELL_AURA_ADD_PCT_MODIFIER` in the same contract, as `ApplyStuddedArrowsDamageModifier`
  does. It keeps the engine's recalculation, but it cannot exempt effects: the durations would also grow by 25%
  (+500 and +1250 ms per stack) and the owner card never showed that.
- (A) An `AuraScript` `DoEffectCalcAmount` on each companion. It needs `spell_script_names` rows and one registration
  per spell for the same values.

## Decision

Route H, in `AscensionRangerScaling.cpp`.

- `ranger_sharpshooter_contract` (`OnLoadSpellCustomAttr`) checks the `582855` record (family 27, Effect[0] apply
  aura, `ADD_FLAT_MODIFIER`, MiscValue `SPELLMOD_ALL_EFFECTS`, BasePoints 24, DieSides 1, `TARGET_UNIT_CASTER`, the
  class mask) and turns Effect[0] into `SPELL_AURA_DUMMY`, which carries no gameplay value. BasePoints stay 24, so the
  share still reads 25 and the value reader still finds the effect (an `Effect` of 0 made `582855 effect_value e0 #0`
  fail with "Spell effect does not exist"; an empty class mask was the other candidate). A record of another shape is
  logged and left alone.
- `ranger_sharpshooter_scaling` (`MODIFY_SPELL_EFFECT_BASE_VALUE`) acts on the table above for a Ranger player holding
  `582855`: a percent effect gains `share` percent of its base value (the share is read from `582855` Effect[0], 25),
  a duration effect gains `share` ms, the Quills target effect is untouched. The hook returns first on the spell id,
  then on the caster.
- `ranger_sharpshooter_recalculation` (`PlayerScript`, `ON_LEARN_SPELL` and `ON_FORGOT_SPELL`) recalculates the amounts
  of Advantage and its two companions when a Ranger learns or forgets `582855`. The removed spell modifier did this
  through `AuraEffect::ApplySpellMod`; without it a held Advantage would keep stale amounts until its next stack change
  (`Aura::SetStackAmount`), because the companions follow the stack count only when it differs.
- D1: `804329` is treated like the two companions. The chosen option says "+25% of each bonus" and the tooltip names
  "the bonuses that your stacks of Advantage provide"; the owner card named two spells because the earlier scan missed
  the third. Truncation per stack is the engine's: 62.5 reads 62, 37.5 reads 37.
- D2: durations keep +25 ms per stack, as the owner card showed ("+25 ms par charge, negligeable").
- D3: `801700` Effect[1] (+20 chance) is a percentage bonus and grows to 25 per stack. Its only consumer is the stock
  proc chance of Rub It In `705085`; the refund the server rolls is the constant 20 in
  `AscensionClassMechanics.cpp`. No class file entry.

## Consequences

- At 5 stacks with Sharpshooter: `801429` 250 / 5 / 125, `801700` 10125 / 125 / 25125, `804329` 310 / 20125 / 185.
  Quills strikes 5 + stacks targets (8 at 3 stacks) instead of every enemy in range.
- A Ranger without Sharpshooter is unchanged; so is every status-1 scenario of the Advantage spells.
- The generated passive labels `582855 e0 spell_modifier <801429|801700|804329>` read 0 against +25 and are not
  generated (class-file `unmodelled_effects` entry for 582855 effect 0); the behaviour entries carry the bonus.
- Client display (code reading, not rendered): the client DBC is unchanged, so the `582855` tooltip still shows 25%.
  The server no longer sends the flat spell-modifier packet for this mask (`Player.cpp:10775`), so values the client
  computes for the Advantage spells show their base values (40, not the old 40 + 25).
- Regression `ranger-sharpshooter-adds-a-quarter-of-each-advantage-bonus`: the nine amounts above against the
  unchanged amounts of a Ranger that did not learn Sharpshooter, for a Ranger that learned it before Advantage and for
  one that learned it while holding five stacks.
- Class file entries (claims 164 and 128): `582855 precision_relative`, `incendiary_relative`,
  `quills_advantage_sharpshooter`, `targets_3_stack_sharpshooter`.

## References searched

- Spell.dbc scan of all family 27 records and `coa-dbc-viewer` (this session): the mask matches three spells.
- Owner cards Q-r22-2 and Q-r22-3; mentor decision M-r46 (D1 to D3). Combat logs, videos and snapshots: not searched,
  the ruling is the owner's.

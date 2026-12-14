# 0025. Owner ruling: Primalist parry rating from 25% of Strength (818049)

- Status: accepted (owner ruling 2026-12-14; provisional number, numbered at merge)
- Date: 2026-12-14

## Context

Issue #12570: on live, a Primalist (class 31) gained parry rating from Strength. The issue and a later comment list
seven live sheet readings (69 to 350 Strength, levels 33 and 60) that fit 5% plus int(Strength x 25%) parry rating.
Since [Primalist ADR 0005](0005-owner-ruling-od-05-primalist-native-parry.md) the Primalist knows Parry 3127 and has
the 5% base, but nothing converted Strength: no Primalist grant carries `SPELL_AURA_MOD_RATING_FROM_STAT` (220) for
`CR_PARRY`, and `Player::UpdateRating` (`PlayerUpdates.cpp:665-678`) only adds `int32(CalculatePct(stat, amount))` for
such an aura. `Spell.dbc` holds the rule in a hidden passive: 818049 "Descension Aura: Strength to parry conversion",
`Effect[0]` aura 220, `MiscValue` 8 (`1 << CR_PARRY`), `MiscValueB` 0 (Strength), `BasePoints` 19 + `DieSides` 1 = 20%,
`SpellFamilyName` 11, Attributes 0x1D0 (`IS_ABILITY`, `PASSIVE`, `DO_NOT_DISPLAY`, `DO_NOT_LOG`), empty description.

## Options

- Grant 818049 to Primalists and correct it to 25% with a SpellInfo correction. Chosen by the owner.
- Add a Primalist-only aura effect to Parry 3127. Rejected: 3127 is shared with Bloodmage and the stock classes.
- A class-31 term in `Player::UpdateRating`. Rejected: an engine rule, not an aura, as for ADR 0005.
- A new server-only spell id. Rejected: no sourced id.

## Decision

Owner ruling, 2026-12-14: "grant the existing DBC spell 818049 to Primalists only, corrected to 25% through a SpellInfo
correction. No new spell id, no engine rule, no change to the shared Parry spell 3127."

- Grant: `{31, 0, 818049}` in `AscensionLiveBaseline::Spells` only, the mechanism of the hidden Barbarian helper
  passive 561174 ([Barbarian ADR 0001](../barbarian/0001-barbarian-base-spells-in-extra-spells.md)).
  `SynchronizeProgression` learns every missing baseline spell at login (also a new character's first login) and at
  every level change, and its reconcile pass only removes `ClassSpells` entries, so a character that lost the passive
  gets it back at its next login. Unlike the visible Parry of ADR 0005 it gets no
  `ClassSpells`, `playercreateinfo_spell_custom` or trainer row, which would list a hidden spell.
- Amount: `AscensionPrimalistStrengthParry.cpp` sets `Effect[0]` `BasePoints` to 24 (25%) when the DBC shape matches.
- Ledger: 818049 is in `excluded_extra_spells` of `classes/primalist.json`: it has no tooltip claim, and scenario
  `primalist-strength-parry-12570` measures it (+100 Strength gives +25 parry rating, 1.8116% parry at level 60; a
  Bloodmage gains nothing).

## Consequences

- A level-60 Primalist with the reference 73 Strength holds 18 more parry rating (1.3043% parry). The Stone Skin
  806583 hit-ratio entries `parry_rating_no_can_parry`, `parry_geode_barrage`, `parry_geode` and `parry_seismic` scale
  with displayed parry and now expect 1.3408 and 1.3285. Entries that judge a parry or parry-rating gain (570183,
  300728, 680406, 706161, 707808) keep their values, since each aura adds its own rating or percentage.
- The scenarios that assert an absolute Primalist parry (`custom-class-parry-melee-fallback-6775`, the untrained arm of
  `primalist-unyielding-form`) unlearn 818049 first, as they measure the base and the form.
- The 25% applies to 818049 wherever it is known. The DBC also teaches it to the classless Hero (class 10) through
  `SkillLineAbility` rows 851 and 12774 (skill line 50, `ClassMask` 512, `AcquireMethod` 2), so a Hero that holds skill
  line 50 would convert 25% instead of 20%. Whether a Hero reaches skill line 50 in play was not checked.

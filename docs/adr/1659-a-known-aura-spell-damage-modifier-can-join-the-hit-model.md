# ADR 1659 — A known aura's spell damage modifier can join the hit model

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Stormbringer mentor ruling M-2-10 (lane T item T-1); shared tool change under O-12
- **Extends:** the known aura modifiers of the hit model (`hits.aura_modifiers`)

## Context

- The Stormbringer class tuning aura 887004 has three effects: aura 341 (+36% PvE damage done at level 60), aura 87,
  and aura 108 (SPELL_AURA_ADD_PCT_MODIFIER) with `EffectMiscValue` 0 (SPELLMOD_DAMAGE), 10% (`EffectBasePoints` 9,
  `EffectDieSides` 1), `SpellFamilyName` 22, `EffectSpellClassMask` word 1 = 0x2.
- Arm of Thorim 567520 (family 22, `SpellFamilyFlags` [2, 2, 32]) matches the mask; Call Lightning 501395 (flags
  [0, 16, 32]) does not.
- `hits.aura_modifiers` keeps only auras 341, 136, 79 and 118, so the hit model left the +10% out and the Arm of
  Thorim `hit_mean` read about 1.10 times the model (claim 316, lot C gap C-1).
- The server: `Unit::SpellDamageBonusDone` applies SPELLMOD_DAMAGE to a direct hit and SPELLMOD_DOT to a periodic
  one; `Unit::SpellHealingBonusDone` and `Unit::MeleeDamageBonusDone` apply SPELLMOD_DAMAGE as well.
  `Player::ApplySpellMod` multiplies percent SPELLMOD_DAMAGE modifiers; `SpellInfo::IsAffected` matches the family
  and the class mask; `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS` turns spell modifiers off.

## Considered options

1. Add aura 108 to `MODIFIER_AURAS` for every class: it would change finished classes' manifests, and aura 108's
   `EffectMiscValue` is a modifier operation, not a school mask.
2. An opt-in class-file key that adds family-matched SPELLMOD_DAMAGE modifiers of the known auras. Chosen.

## Decision

- `known_aura_spell_modifiers: true` in a class file: for a hit spell, every `known_auras` effect with aura 108 and
  `EffectMiscValue` 0 whose `EffectSpellClassMask` meets the hit spell's family flags (same `SpellFamilyName`, or a
  family 0 aura) adds a `Modifier` (aura 108, its `effect_points` at the class level) to the done modifiers of the hit
  model. It applies to direct damage, weapon and heal hits, never to a periodic amount, and never to a hit spell with
  `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS`. An effect with an empty class mask is unmodelled (its targets come from
  `SpellAffectTargets`).
- The model and the measured model (`compare`) both read it, from the same `known_aura` presence reads as aura 341.
- `known_modifiers` in the manifest gains one row per such effect: `applies_to: spell_damage`, `school_mask` 0, plus
  `family` and `class_mask`. The school-matched folds (periodic aura amounts, `done_damage_fold`; talent deltas,
  `known_percents`, `present_rows`) filter on `applies_to` `damage` or `heal` and so leave it out: SPELLMOD_DAMAGE
  never reaches a periodic amount.

## Consequences

- Stormbringer sets the key: the Arm of Thorim hit model is 1.10 times higher (1243.4 to 1367.7 at the reference
  stats); no other Stormbringer hit changes.
- Without the key, manifests are byte-identical: Runemaster and Starcaller regenerated before and after with no
  difference, and the finished-class snapshots check covers the rest.
- Known limit: the talent-delta composition (`known_percents`) does not list a spell damage row among the other
  modifiers of a hit.
- Test: `test_hits.py` `KnownAuraSpellDamageModifierTest`.

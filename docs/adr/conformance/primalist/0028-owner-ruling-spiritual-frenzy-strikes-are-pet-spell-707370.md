# 0028. Owner ruling: Spiritual Frenzy strikes are the pet spell 707370

- Status: accepted (owner ruling 2026-12-14; provisional number, numbered at merge)
- Date: 2026-12-14

## Context

Spiritual Frenzy 707367: "Casting Primal Shred now empowers your pet, causing its auto attacks to strike up to
$707369s1 nearby enemies for $707369d." The server made each damaging pet auto attack under 707369 re-run the pet's
melee swing on up to three more enemies, so the extra damage was logged as pet "Melee". Issue #13580 reports that
Spiritual Frenzy is missing next to the live combat log.

The archived live logs (`coa-history spell 707370`) hold 8,053 SPELL_DAMAGE and 10 SPELL_MISSED events of Spiritual
Frenzy 707370, all from the pet, some critical. A damaging pet swing that 707370 follows at the same timestamp has
one to three 707370 hits, never more than three, which usually include the swing's victim. A
noncritical 707370 hit is proportional to the swing's damage, critical swing included: the median ratio is 0.92 to
1.06 in the log of 2026-08-01 and 1.35 to 2.14 in later logs, stable within one log.

Spell.dbc 707370: SPELL_EFFECT_SCHOOL_DAMAGE, BasePoints 0, DieSides 0, physical, DmgClass melee,
TARGET_UNIT_TARGET_ENEMY, ChainTarget 0, MaxAffectedTargets 3, no `spell_bonus_data` row. The row alone deals no
damage.

## Decision

Owner ruling, 2026-12-14: do it as live. Spiritual Frenzy's extra hits are the pet spell 707370, visible separately
in the combat log.

- Each damaging pet auto attack under 707369 makes the pet cast 707370, triggered, with the swing's damage as its
  base points, on the swing's victim and then on the nearest other living melee-range enemies, up to 707370's
  MaxAffectedTargets (3). No extra melee swing is made.
- The pet's native spell pipeline then applies its spell damage done, the victim's damage taken, armor, the melee
  hit roll and the melee critical roll. No coefficient is added.
- The higher live ratios of later logs are not reproduced: their source is unknown.

This supersedes the re-swing design of `AscensionPrimalistSpiritualFrenzy.cpp` (#3125); no earlier ADR recorded it.

## Consequences

- C++: `AscensionPrimalistSpiritualFrenzy.cpp` (`aura_ascension_spiritual_frenzy_pet`).
- One auto attack now strikes at most three enemies, not four: `$707369s1` reads 4 (BasePoints 3 + DieSides 1), but
  live and 707370 cap the strikes at three. The tooltip text is unchanged.
- Scenario `primalist-spiritual-frenzy` and its check count 707370 per damaging swing on the victim and two of five
  extra enemies, and compare the mean noncritical hit with the swing damage through `spell_damage_done` and
  `armor_reduced_damage`.
- Class file: 707367 `cleave_4_enemies` becomes `strike_3_enemies` (pet swings 1 -> 2, 707370 hits 0 -> 3).

## Amendment (2026-12-14, review 2): damage base

The base points of 707370 are the swing's damage before armor and before the swing's critical multiplier: the
amount `Unit::CalculateMeleeDamage` passes to `UnitScript::ModifyMeleeDamage`, after the pet's melee damage done and
the victim's melee damage taken, before `CalcArmorReducedDamage` and the crit bonus. 707370 then goes through the
spell pipeline once: spell damage done and taken, armor, its own hit and crit rolls. The proc's `DamageInfo` has no
field for that amount: `GetDamage()` is after armor, crit and absorb, and `GetUnmitigatedDamage()` includes the crit
and counts `cleanDamage` twice in the melee amalgamation constructor.

This model is inferred from the live ratio, not read from data, and is open to an owner correction. A noncritical
707370 hit is 0.92 to 1.06 times the same target's swing in the 2026-08-01 log. The earlier base (the swing after
armor) gave about 1.05 x 0.638 = 0.67 on the level 80 test dummy (done x1.05, armor x0.638, verify run
20261214-134132), a ratio live never shows; a base before armor gives the pet's spell damage done, 1.05. 707370 has
no `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS`, `SPELL_ATTR6_IGNORE_CASTER_DAMAGE_MODIFIERS` or
`SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS`, so the pet's percent damage done and the victim's damage taken apply to
the swing and again to 707370. The Context's reading that a critical swing raises the following 707370 hit (swing
crit and noncrit ratios 1.536 and 1.534) is not reproduced by a base taken before the crit; the owner may prefer the
crit included.

Correction (2026-12-14, integration 3): the base includes the swing's critical multiplier, replacing "before the
swing's critical multiplier" above, because in the live logs a noncritical 707370 hit stands in the same ratio to the
swing that triggered it whether that swing crit (1.536) or not (1.534), and a critical 707370 doubles again (3.07).

## Amendment (2026-12-14, review 3): critical multiplier from the attacker

The swing's critical multiplier in the base is the attacker's alone: the base is the amount before armor times
(2 + the pet's critical damage bonus percent / 100), with the bonus summed as `Unit::CalculateMeleeDamage` sums its
attacker terms (`GetTotalCritDamageBonusAuraModifier`, `SPELL_AURA_MOD_CRIT_PERCENT_VERSUS` for the victim's
creature type, `ASCENSION_CONDITIONAL_CRIT_DAMAGE`). It is no longer read back as dealt damage over the armor-reduced
amount: the dealt damage of a critical swing on a player already carries resilience (`Unit::ApplyResilience`, before
absorb) and the victim's `SPELL_AURA_MOD_ATTACKER_MELEE_CRIT_DAMAGE`, and that reduced base went to every struck
target. Each target's own armor, resilience and damage taken apply once, through 707370. On a creature victim without
those modifiers both readings give the same base.

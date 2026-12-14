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

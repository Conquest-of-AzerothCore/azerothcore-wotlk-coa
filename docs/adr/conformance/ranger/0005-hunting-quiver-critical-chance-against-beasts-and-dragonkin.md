# 0005. Hunting Quiver raises critical strike chance against Beasts and Dragonkin

- Status: accepted (mentor decision M-r7-2, fix note N15; precedent Felsworn ADR 0005, mentor D-36)
- Date: 2026-11-27

## Context

Hunting Quiver `800262` (server Spell.dbc, Description[enUS]): "Increases your damage against Beasts and Dragonkin by
$s1% and your critical strike chance against them by $s2%." Effect[0] is aura 168
`SPELL_AURA_MOD_DAMAGE_DONE_VERSUS` (BasePoints 19, `$s1` = 20). Effect[1] is aura 169
`SPELL_AURA_MOD_CRIT_PERCENT_VERSUS`, MiscValue 3 (creature type mask Beast 1 | Dragonkin 2), BasePoints 9, DieSides
1 (`$s2` = 10). SpellFamilyName 27, the Ranger's (class 21 + 6).

The stock engine reads aura 169 only as critical damage (`Unit.cpp:1748`, `2047`, `10698`, `10739`); no critical
chance path reads it. Fix-lane run `20261127-184158` (build `c221fe62`, level 60, Quick Shot `572732`, metric
`spell_taken_crit_chance`, which holds the caster-versus-victim terms) read the chance 0 -> 0 against a Beast
(`17525`) and a Dragonkin (`149`), 0 -> 0 against the Humanoid control (`6`), and critical damage 2000 -> 2200 against
the Beast: the +10 landed on critical damage, which the tooltip does not state. `spell_done_crit_chance`, read by
earlier passes, ignores its victim (`Unit.cpp:10319`) and could not see either term.

CoA already delivers "critical strike chance against <creature type>" tooltips in class code with aura 112
`SPELL_AURA_OVERRIDE_CLASS_SCRIPTS` and selector `ASCENSION_CREATURE_GLOBAL_CRIT`, which
`Unit::GetAscensionConditionalCombatModifier` adds to the critical strike chance when the effect's family is the
caster's class + 6 and `victim->GetCreatureTypeMask() & MiscValueB` (`Unit.cpp:4419-4510`). It feeds the weapon
critical chance (`Unit.cpp:4593`) and the spell critical chance taken (`Unit.cpp:10662`). Felsworn moves Cruelty's
aura 169 this way (`AscensionFelswornContracts.cpp:103-108`, Felsworn ADR 0005); Sun Cleric adds Sintorcher's chance
in its own code. The Ranger had no such contract.

## Options

- Move Effect[1] of `800262` to aura 112 with selector `ASCENSION_CREATURE_GLOBAL_CRIT` in the Ranger's
  `OnLoadSpellCustomAttr`, keeping the DBC base points and taking MiscValueB from the DBC creature mask.
- Make aura 169 a critical chance for every caster: a shared engine change that also alters Scourgebane `520007`
  (G-31). Rejected.
- No change: the tooltip's critical strike chance stays absent and critical damage keeps a bonus nobody states.

## Decision

`ranger_archery_contracts::OnLoadSpellCustomAttr` (`AscensionRangerArchery.cpp`) runs
`ApplyHuntingQuiverCreatureCriticalChance`: for `800262` only, when Effect[1] is still aura 169 with a positive
creature mask, it sets ApplyAuraName to `SPELL_AURA_OVERRIDE_CLASS_SCRIPTS`, MiscValueB to the DBC MiscValue (3) and
MiscValue to `ASCENSION_CREATURE_GLOBAL_CRIT`. Base points stay the DBC's (9, so 10). Any other record shape is
logged and left as it is. No shared file changes.

## Consequences

- With Hunting Quiver active, a Ranger's critical strike chance rises by 10 against Beasts and Dragonkin, on spells
  and weapon attacks, and no longer adds 10% critical damage against them. Other targets are unchanged.
- Regression `apps/coa-gameplay-test/scenarios/ranger-hunting-quiver-creature-crit.json`, with direct assertions and
  no extra checker. Two level-60 arms with the Daggers set and bow `3027`: `quiver` casts Hunting Quiver for real,
  `control` never does. On the spell path (`spell_taken_crit_chance` for Quick Shot) the quiver arm reads 0 before
  the cast, then 10 against Beast `17525` and Dragonkin `149` and 0 against Humanoid `6`; the control arm reads 0.
  `spell_critical_damage` stays 2000 on both arms, which also guards against a partial conversion. Then 200 Quick
  Shots per arm at its own Beast: the control's critical hits must be 0 (chance 0) and the quiver's between 3 and 50.
  With a 10% chance, P(at most 2 of 200) is about 1.9e-7 and P(more than 50) about 3e-10. Run `20261127-190656`
  (rev `1ff9adf566` plus this change) read 25 of 200 against 0 of 200.
- The weapon path (`Unit.cpp:4593`) receives the same term and is not read by the regression.
- Not changed: Verdant Quiver `803747` carries the same text and aura 169 data. It stays out of this fix (mentor
  M-r7-2) until its own alert is reproduced; it is recorded as an observation and a lead for the next pass.

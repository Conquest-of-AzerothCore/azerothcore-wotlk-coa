# 0024. Inferno Blast reads Burning through a class-17 engine condition

- Status: accepted (owner ruling Q-kx-2 a, 2026-12-03; mentor M-12-A2)
- Date: 2026-12-03

## Context

Claims 385 and 411: Inferno Blast `805697` and `807899`, "Increases your critical damage against Burning targets by
$s1%." ($s1 = 20 and 40). The owner ruled (Q-kx-2 a) that a target is Burning when it holds any harmful aura of the
Fire school with SPELL_AURA_PERIODIC_DAMAGE or SPELL_AURA_PERIODIC_LEECH, from any caster. ADR 0017 records that
definition for Seething Strikes.

In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) both ranks have Effect[0] aura 112
SPELL_AURA_OVERRIDE_CLASS_SCRIPTS with MiscValueB 30. The class contract sets MiscValue to
ASCENSION_STATE_GLOBAL_CRIT_DAMAGE. `Unit::GetAscensionConditionalCombatModifier` then ended in
`HasAscensionConditionalCombatState(30)`, which has no case for 30 and returns false, so the bonus never applied.

The mentor's DBC scan (M-12-A2) found aura 112 with MiscValueB 30 on 300375, 680719, 805697 and 807899 (family 23),
on the Starcaller's 561062 and 707751, the Pyromancer's 706877 and 706889, and on 707254 (family 34).

## Options

- Knight-only route in the class files: none reaches the crit-damage modifier, which the engine sums inside
  `Unit::CalculateSpellDamageTaken` and `Unit::SpellCriticalDamageBonus`.
- A class-17 branch for condition 30 in `Unit::GetAscensionConditionalCombatModifier`, beside the condition-31
  disease branch of the Necromancer and the Son of Arugal.

## Decision

The engine branch: when the caster's class is CLASS_FLESHWARDEN (17), a non-creature condition 30 returns whether the
victim holds an applied, non-positive aura of the Fire school with SPELL_AURA_PERIODIC_DAMAGE or
SPELL_AURA_PERIODIC_LEECH, any caster. The predicate copies ADR 0017's definition; it is not linked to the Starcaller
code. The modifier only reads effects whose SpellFamilyName equals the class plus 6, so only family-23 effects can
change: 300375 is dummied by the class contract and 680719 is in no Knight spell list or class file. The other
classes' condition-30 effects keep their current result. `Spell.cpp` already pays the finished-class rerun for
ADR 0025, so this branch adds no rerun cost.

## Consequences

- A melee critical adds crit_bonus = damage raised by crit_mod, so against a Burning target a critical Sever is
  (2 + (M + 20)/100) / (2 + M/100) of a critical Sever against a non-Burning one for rank 1, and +40 for rank 2. The
  fixture's M is 0 (lane F9c diagnostic: `spell_critical_damage` of Sever 501505 reads 2000 with rank 1 learned and
  a Shadow periodic aura on the dummy, 2200 with a Fire periodic aura).
- Regressions: `805697 behaviour_hit_ratio burning_crit` (expected 1.10) and `807899 behaviour_hit_ratio
  burning_crit` (expected 1.20), Flame Shock 8050 (Fire, not the Knight's) against Shadow Word: Pain 589 (Shadow) on
  the dummy.
- `Unit.cpp` is a shared engine file: the finished-class rerun runs once on the integrated tree (I-12).

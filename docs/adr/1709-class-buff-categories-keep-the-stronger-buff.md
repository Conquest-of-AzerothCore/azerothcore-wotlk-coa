# ADR 1709 — Class buff categories keep the stronger buff

- **Status:** accepted
- **Number:** provisional; the owner assigns the final shared number at merge (class-conformance 14.3, 14.4)
- **Date:** 2026-12-16
- **Decided by:** owner ruling 2026-12-15 on #15288 (card Q-rm-2, option B): a weaker buff of a category is refused
  while the target holds a stronger one ("A more powerful spell is already active"); a group buff skips, without a
  message, the members who hold a stronger buff of the category and still lands on the others. Owner rulings
  2026-12-16: the same rule for every class, including two casters of one class (Q1); at equal strength the newest
  replaces, even when the older buff carries an extra bonus (Q2); only effects of the same form are compared, and
  buffs giving the same thing under different forms are not compared, so the newest replaces (Q3); the always-on
  class auras stay out of the rule (Q4)
- **Supersedes:** the stack rule 1 decision recorded in `rev_20261009_50_coa_class_buff_categories.sql` (lines 1-7,
  #7045) and kept by `rev_20261122_01_coa_class_buff_cross_class_categories.sql` (#13237), "the newest buff replaces
  the older one"; for the pair groups 1039-1044 (`rev_1790528029285116425.sql`, #5385) and 1116
  (`rev_20261111_95_coa_class_buff_spell_power_mandate_pheromones_11990.sql`), "the later of the pair replaces the
  earlier, whoever cast it"
- **Related:** #15288, #7045, #13237, #5385, #11990; Felsworn ADR 0034 and Ranger ADR 0047 stay valid

## Context

- The CoA class buff categories are `spell_group` rows with `spell_group_stack_rules` rule 1
  (`SPELL_GROUP_STACK_RULE_EXCLUSIVE`): `Aura::CanStackWith` lets the newest buff remove the older one whatever their
  amounts. #15288 reports a Runemaster's Etching of the Dextrous replaced by another class's weaker Agility buff.
- `SpellMgr::CheckSpellGroupStackRules` returns the rule of the lowest common group with a rule, so the
  Edict, Etching and Toxic Pheromones pair groups 1039-1044 and 1116 (rule 1) decide those pairs before the
  categories.
- Stock rule 4 (`SPELL_GROUP_STACK_RULE_EXCLUSIVE_HIGHEST`) refuses a weaker buff (`Unit::IsHighestExclusiveAuraEffect`,
  `Spell::CheckCast` with `SPELL_FAILED_AURA_BOUNCED`, `Unit::_RemoveNoStackAurasDueToAura` for group casts), but it
  compares effects by aura type alone and breaks a tie by the number of aura effects.
- Ascension logs 2026-05 to 2026-08 show both directions: three weaker replacements, all on one Greater Beetle
  Pheromones holder, refusals of weaker cross-class buffs inferred from "A more powerful spell is already active"
  (the log does not name the target), and many equal buffs replacing each other.

## Options

- Stock rule 4 on the categories: no engine change, but the tie-break refuses equal buffs with fewer effects (Q2),
  misc-blind comparison refuses Greater Earthen Endurance on Earthen Endurance (+20 resistances against +150 armor),
  and single-target buffs with a cosmetic visual kit effect fail silently after paying their cost.
- A CoA cast hook on rule 1: no hook can veto an aura inside `Unit::_AddAura`, so group buffs would still remove a
  stronger buff.
- A new rule 5 (chosen).

## Decision

- `SPELL_GROUP_STACK_RULE_EXCLUSIVE_STRONGEST` (5) is added after rule 4. Rules 0-4 keep their code paths.
- `Unit::IsHighestExclusiveAuraEffect` compares a rule-5 pair like rule 4 with two differences: an existing effect is
  compared only when it has the same aura type and, for the aura types whose handler reads the misc value as a stat,
  school mask or power type (`MOD_STAT`, `MOD_TOTAL_STAT_PERCENTAGE`, `MOD_RESISTANCE`, `MOD_RESISTANCE_EXCLUSIVE`,
  `ASCENSION_MOD_SPELL_POWER_FLAT`, `MOD_DAMAGE_PERCENT_DONE`, `MOD_POWER_COST_SCHOOL_PCT`, `MOD_POWER_REGEN`,
  `PERIODIC_ENERGIZE`), the same misc value (Q3); equal amounts count as highest, with no effect-count tie-break (Q2).
  Attack power, crit and haste ignore the misc value, so Power Module's melee attack power with misc 1 is compared
  with Greater Devotion of Dawn's misc 0 (design review I1). The misc value is passed to the function by its two
  callers.
- `Aura::CanStackWith` and `Spell::CanAutoCast` treat rule 5 like rule 4.
- `Spell::CheckCast` refuses a weaker rule-5 buff even when its only non-aura effect is
  `SPELL_EFFECT_ASCENSION_PLAY_SPELL_VISUAL_KIT` (Mana Module, Void Blessing, Resourceful Wuju); rule 4 spells keep the
  old exemption.
- `Unit::_RemoveNoStackAurasDueToAura`: a new area aura that its own owner outranks only through rule-5 pairs is not
  deleted (design review C1). The owner keeps his stronger buff, `Aura::UpdateTargetMap` keeps the area aura off the
  owner (it refuses a target that is not highest) and the aura still reaches the rest of the group. An area aura with
  no application on its owner is a stock shape (`APPLY_AREA_AURA_ENEMY` and `APPLY_AREA_AURA_OWNER` never target
  their owner); it expires through the owner's owned-aura update, and a later target update gives the owner his
  application once nothing stronger is left.
- Rule 5 goes on the timed buff and support buff categories 2110001-2110006, 2110012, 2113001, 2113004, 2113005,
  2113008, 2113009, 2113013, 2113014 and on the pair groups 1039-1044 and 1116 (Q1). The always-on aura categories
  2113002, 2113003, 2113006, 2113007, 2113010, 2113011, 2113012 and 2113015 keep rule 1 (Q4).
  `tools/coa_class_buffs.py` gives new buff and support categories rule 5 and new aura categories rule 1.

## Consequences

- A weaker single-target category buff is refused with `SPELL_FAILED_AURA_BOUNCED` before cost and cooldown. A group
  buff succeeds and skips the members, the caster included, who hold a stronger buff of the category; the others get
  it. Two casters of one class follow the same rule, also between ranks of one chain that a category or pair group
  decides.
- Cases left as they were, each with the one place that would change it:
  - Same-category buffs of one class whose pair, or whose rank chain, a stack rule 2 group decides first (1135, 1136,
    1138, 1154, 1160, 1171, 103955; for example Beetle and Greater Beetle Pheromones, Illidari Intuition and Greater
    Illidari Intuition, two ranks of Illidari Intuition) still stack from two casters and let the newest replace from
    one caster. The owner's Q1 wording reaches them; the question put to the owner named only the rule 1 pair groups.
    Changing them needs data and new group ids: a negative subgroup in each rule 2 group naming its same-category
    members, as group 1083 does for the Intellect buffs, so that `CheckSpellGroupStackRules` skips the rule 2 group
    for those pairs and the category decides them.
  - An equal area aura does not replace another class's buff on a non-owner: `Aura::UpdateTargetMap` keeps the first
    one (its `CanStackWith` loop, which stops two nearby area aura owners from swapping the buff every update), as
    under rule 1. Uniting Voice over Horn of Alacrity, seen live, is not reproduced.
  - A stronger buff landing on the owner of a weaker rule-5 area aura removes that area aura for the whole group
    (`Unit::_RemoveNoStackAurasDueToAura`, owned stage), as rule 1 did.
  - A buff stronger in one effect and weaker in another of the same form is refused both ways (the first stays).
    Today's data has no such pair.
- `Spell::CheckCast` uses `SpellEffectInfo::CalcValue` with the caster's modifiers; the per-target check uses the
  aura amount. A spell whose amount script differs between the two can be accepted at cast and skipped on a target.
- Rolling back the binary alone makes the server reject the rule-5 rows (`SpellMgr::LoadSpellGroupStackRules`); the
  groups then have no rule and cross-family category buffs stack. A rollback restores rule 1 by SQL together with
  the binary. Restoring rule 1 by SQL alone restores the old behaviour without removing the code.
- The change runs in shared engine files for every finished class: Tier 2 under class-conformance 14.5.
- Regressions: gameplay scenarios `class-buff-weaker-refused-15288`, `class-buff-strength-same-form-15288`,
  `class-buff-group-skips-stronger-15288`; scenarios rewritten to the ruled behaviour:
  `class-buff-categories-exclusive`, `class-buff-category-strength`, `class-buff-category-mana-regeneration`,
  `class-buff-category-mana-regeneration-devotion`, `coa-class-buff-spell-power-7106`,
  `coa-class-buff-spell-power-mandate-pheromones-11990`, `witch-hunter-edicts-exclusive`.

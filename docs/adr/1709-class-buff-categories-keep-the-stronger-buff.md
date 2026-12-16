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
  class auras stay out of the rule (Q4). Owner rulings 2026-12-16 on the implementation review (cards Q3-rm-1 to
  Q3-rm-4): the "one per caster" families follow the rule now (OQ1, B); when the owner of a group aura receives a
  stronger buff of the category, only the owner swaps and the rest of the group keeps the aura until it ends
  (OQ2, B); two equal group auras keep the first one, an accepted limit (OQ3, A); a caster can always refresh his
  own buff, even with a lower value (OQ4, B). Owner rulings 2026-12-16 on the second review: the Barbarian shouts
  (group 1210) follow the rule (card Q4-rm-1, A); Uniting Voice's talent keeps extending the group's Uniting Voice
  while the Barbarian holds Horn of Alacrity (card Q4-rm-2, B)
- **Supersedes:** the stack rule 1 decision recorded in `rev_20261009_50_coa_class_buff_categories.sql` (lines 1-7,
  #7045) and kept by `rev_20261122_01_coa_class_buff_cross_class_categories.sql` (#13237), "the newest buff replaces
  the older one"; for the pair groups 1039-1044 (`rev_1790528029285116425.sql`, #5385) and 1116
  (`rev_20261111_95_coa_class_buff_spell_power_mandate_pheromones_11990.sql`), "the later of the pair replaces the
  earlier, whoever cast it"; for same-category buffs of one family, the stack rule 2 groups 1135, 1136
  (`rev_20260907_11_allied_buff_exclusivity.sql`), 1138 (`rev_20260922_01_venomancer_pheromones.sql`), 1154
  (`rev_20260928_97_felsworn_illidari_intuition_exclusivity.sql`), 1160
  (`rev_20260929_70_templar_zeal_fervor_exclusivity.sql`), 1171 (`rev_20260929_88_stormbringer_calls_exclusivity.sql`),
  1210 (`rev_20260930_95_barbarian_shout_exclusivity.sql`) and 103955 (`rev_1790822517061585293.sql`), "one buff per
  caster: from one caster the newest replaces; from two casters both stay for two different spells of the family,
  and the newest replaces for two ranks of one chain"; these groups keep deciding pairs of two categories
- **Related:** #15288, #7045, #13237, #5385, #11990; Felsworn ADR 0033 (D-6, Illidari and Man'ari Intuition one per
  caster, two categories), Felsworn ADR 0034 and Ranger ADR 0047 stay valid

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
  school mask, power type or creature type mask (`MOD_STAT`, `MOD_TOTAL_STAT_PERCENTAGE`, `MOD_RESISTANCE`,
  `MOD_RESISTANCE_EXCLUSIVE`, `ASCENSION_MOD_SPELL_POWER_FLAT`, `MOD_DAMAGE_PERCENT_DONE`,
  `MOD_POWER_COST_SCHOOL_PCT`, `MOD_POWER_REGEN`, `PERIODIC_ENERGIZE`, `MOD_MELEE_ATTACK_POWER_VERSUS`), the same misc
  value (Q3); equal amounts count as highest, with no effect-count tie-break (Q2).
- Own refresh (OQ4): `Spell::CheckCast` passes the original caster's GUID (`m_originalCasterGUID`, the GUID the aura
  is created with) to `Unit::IsHighestExclusiveAuraEffect`, which does
  not compare a rule-5 aura of the same caster and the same spell id (`IsCasterRefreshingOwnBuff` in `Unit.cpp`, the
  one place to change this reading). The cast then refreshes that aura through
  `Unit::_TryStackingOrRefreshingExistingAura`, which gives it the new cast's value. Another rank of the same chain by
  the same caster, and the same spell from another caster, stay under the general rule: refused while weaker. The
  rule-4 comparison is unchanged.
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
- Owner swap (OQ2): when the owner of a rule-5 area aura receives a buff that is not an area aura and that the area
  aura cannot stack with under rule 5 (stronger, equal, or of another form), `Unit::_RemoveNoStackAurasDueToAura`
  removes only the owner's application of the area aura (`Unit::_UnapplyAura`, the call `Aura::UpdateTargetMap` makes
  for a target that leaves the area) and keeps the aura for the rest of the group. `Aura::UpdateTargetMap` does not
  give the owner his application back while he holds an aura of his own that the area aura cannot stack with under
  rule 5, so an equal, newer buff is not taken back either. When that buff ends, the next target update (500 ms)
  gives the owner the area aura again. A new area aura cast by its owner still replaces his own older buffs as
  before, and an area aura replacing another area aura of the same owner removes it whole.
- One per caster (OQ1): each stack rule 2 group gets one subgroup per category it holds (`spell_group` 2110740 to
  2110752, `rev_20261216_15288_coa_class_buff_one_per_caster_families.sql`), the pattern group 1083 uses for the
  Intellect families. `SpellMgr::CheckSpellGroupStackRules` skips a group when both spells sit in one of its negative
  subgroups, so a pair of one category reaches its category (rule 5); a pair of two categories inside the group
  (one Tinker's Power Module and Mana Module) has no shared subgroup and stays on rule 2. The subgroups carry no stack
  rule. Groups: 1135 Chromie's Wisdom; 1136 Power Module, Mana Module; 1138 Spider and Beetle Pheromones; 1154
  Illidari Intuition; 1160 Gift of Zeal, Gift of Fervor; 1171 Call of the Wind; 1210 Brutal Shout, Enduring Shout;
  103955 Grove and Primal Instinct, each with its Greater form. 1210 is not among the seven families of card
  Q3-rm-1; the owner confirmed it under the rule on 2026-12-16 (card Q4-rm-1, A). A pair scan of every first rank
  sharing a group (`spell_group` rebuilt from the tree's SQL, ranks from the client SpellRank.dbc) changes exactly
  the 35 same-category pairs of these groups and no other pair. Families
  whose pairs another group decides before the rule 2 group are left as they are: Nozdormu's Wisdom and Call of
  the Storm (Intellect, no rule-5 category; group 1083, rule 4, and the rule 2 group within the family), Man'ari
  Intuition and its Greater form (group 1089, rule 4), Toxic Pheromones (group 1116, already rule 5).
- Rule 5 goes on the timed buff and support buff categories 2110001-2110006, 2110012, 2113001, 2113004, 2113005,
  2113008, 2113009, 2113013, 2113014 and on the pair groups 1039-1044 and 1116 (Q1). The always-on aura categories
  2113002, 2113003, 2113006, 2113007, 2113010, 2113011, 2113012 and 2113015 keep rule 1 (Q4).
  `tools/coa_class_buffs.py` gives new buff and support categories rule 5 and new aura categories rule 1.

## Consequences

- A weaker single-target category buff is refused with `SPELL_FAILED_AURA_BOUNCED` before cost and cooldown. A group
  buff succeeds and skips the members, the caster included, who hold a stronger buff of the category; the others get
  it. Two casters of one class follow the same rule, also between ranks of one chain and between the two buffs of a
  "one per caster" family of one category (OQ1); one caster's weaker buff of such a family no longer replaces his own
  stronger one. A family's buffs of two categories keep their stack rule 2: one per caster, two casters both stay.
- A caster refreshing his own buff with the same spell is never refused, whatever his current value (OQ4). Another
  rank of his chain is compared like any other buff (refused while weaker): the ruling names the buff, and the
  same-spell reading keeps one aura per caster and spell, the shape `Unit::_TryStackingOrRefreshingExistingAura`
  refreshes; another rank is a new aura that the general rule decides. The rule-4 groups keep refusing a weaker
  own refresh.
- The owner of a group aura who receives a stronger or equal buff of its category keeps that buff, and the rest of
  the group keeps the group aura until it ends (OQ2; the equal case follows Q2, the newest replaces). While the owner
  has no application of his area aura, its effects that reach only the owner are off for him too (Tailwind's +10%
  damage done, for example). Barbarian talent 705162 still extends the group's Uniting Voice 560946 on its owner's
  critical strikes while he holds Horn of Alacrity (owner ruling, 2026-12-16 (card Q4-rm-2 B)): `Extend` in
  `AscensionBarbarianCompletion.cpp` finds the aura among the owner's owned auras (`Unit::GetOwnedAura`) before his
  applications. The area aura still expires and keeps updating its targets through the owner's owned
  auras (`Aura::UpdateOwner`), and is removed with every application it has when the owner dies or leaves the world
  (`Unit::RemoveAllAurasOnDeath`, `Unit::RemoveAllAuras` from `Unit::CleanupBeforeRemoveFromMap`,
  `Aura::_Remove`); `Aura::_UnapplyForTarget` starts a cooldown on event only for spells with that attribute, which
  no rule-5 area aura carries (Spell.dbc attribute 0x02000000; the spell category flag was not checked).
- Cases left as they were, each with the one place that would change it:
  - Two equal group auras: on a member who already holds one, the other does not replace it; the first stays
    (`Aura::UpdateTargetMap`, its `CanStackWith` loop, which stops two nearby area aura owners from swapping the buff
    every update), as under rule 1. Accepted by the owner as a limit (OQ3, A, 2026-12-16; card Q3-rm-3: "the first
    stays, accepted limit; live replaced with the newest"). The example seen live, Uniting Voice over Horn of
    Alacrity, shows this limit: their only common group is 2113008 (stack rule 3 group 2000182 holds Uniting Voice
    but not Horn of Alacrity), so a member holding Horn of Alacrity keeps it and does not receive Uniting Voice. In
    the other order the per-target Horn of Alacrity replaces Uniting Voice: only an arriving area aura is refused.
    Another rule-5 pair of two equal area auras is Tailwind and Vitality Surge.
  - The owner of a weaker rule-5 area aura does not receive a stronger area aura of another owner: the other aura's
    target update refuses him while his own area aura is applied (`Aura::UpdateTargetMap`, the same loop), as under
    rule 1 and stock rule 4. Today's data has no stronger rule-5 area aura over a weaker one.
  - A buff stronger in one effect and weaker in another of the same form is refused both ways (the first stays).
    Today's data has no such pair.
  - In the target update gap (up to 500 ms) after the owner's received buff ends, and likewise after a C1 start or
    a relog, the owner has no application of his area aura: a weaker buff of the category he receives then lands,
    and `Aura::UpdateTargetMap` (the owner branch, which has no strength check) keeps him off his stronger area aura
    until that buff ends.
  - After a relog, an owner who had swapped gets back the state the load order gives: the aura loaded last goes
    through the same rules (`PlayerStorage` aura loading, not changed).
- `Spell::CheckCast` uses `SpellEffectInfo::CalcValue` with the caster's modifiers; the per-target check uses the
  aura amount. A spell whose amount script differs between the two can be accepted at cast and skipped on a target.
- Rolling back the binary alone makes the server reject the rule-5 rows (`SpellMgr::LoadSpellGroupStackRules`); the
  groups then have no rule and cross-family category buffs stack. A rollback restores rule 1 by SQL together with
  the binary. Restoring rule 1 by SQL alone restores the old behaviour without removing the code.
- The change runs in shared engine files for every finished class: Tier 2 under class-conformance 14.5.
- Rolling back `rev_20261216_15288_coa_class_buff_one_per_caster_families.sql` by deleting its rows restores the
  rule 2 decision for the one-per-caster families; the subgroups carry no rule and are inert without the parents'
  negative rows.
- Regressions: gameplay scenarios `class-buff-weaker-refused-15288`, `class-buff-strength-same-form-15288`,
  `class-buff-group-skips-stronger-15288`, `class-buff-one-per-caster-families-15288` (OQ1),
  `class-buff-area-aura-owner-swaps-15288` (OQ2), `class-buff-own-refresh-15288` (OQ4),
  `barbarian-uniting-voice-extends-while-owner-swapped-15288` (Q4-rm-2); scenarios rewritten to the
  ruled behaviour: `class-buff-categories-exclusive`, `class-buff-category-strength`,
  `class-buff-category-mana-regeneration`, `class-buff-category-mana-regeneration-devotion`,
  `coa-class-buff-spell-power-7106`, `coa-class-buff-spell-power-mandate-pheromones-11990`,
  `witch-hunter-edicts-exclusive`, `primalist-instinct-same-caster-exclusive-3955`,
  `barbarian-shout-all-ranks-exclusive-5626`, `templar-4449-zeal-fervor-exclusivity`,
  `felsworn-illidari-intuition-exclusivity`, `class-buff-support-crit-banner-and-horn` (OQ3).

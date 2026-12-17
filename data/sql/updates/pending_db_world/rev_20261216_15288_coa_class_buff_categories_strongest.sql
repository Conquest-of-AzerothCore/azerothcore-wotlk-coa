-- #15288, owner ruling 2026-12-15: a weaker class buff of a category is refused when the target holds a stronger one
-- ("A more powerful spell is already active"), and a group buff skips those members silently. Owner rulings
-- 2026-12-16: the same rule for two casters of one class (Q1), equal strength lets the newest replace (Q2), only
-- effects of the same form are compared (Q3), and the always-on class auras stay as they are (Q4).
-- Stack rule 5 (SPELL_GROUP_STACK_RULE_EXCLUSIVE_STRONGEST, ADR 1709) replaces rule 1 on the timed buff and support
-- buff categories and on the Edict, Etching and Toxic Pheromones pair groups that sort below them. The aura
-- categories 2113002, 2113003, 2113006, 2113007, 2113010, 2113011, 2113012 and 2113015 keep rule 1.
DELETE FROM `spell_group_stack_rules` WHERE `group_id` IN (
    1039, 1040, 1041, 1042, 1043, 1044, 1116, 2110001, 2110002, 2110003, 2110004, 2110005, 2110006, 2110012, 2113001,
    2113004, 2113005, 2113008, 2113009, 2113013, 2113014
);
INSERT INTO `spell_group_stack_rules` (`group_id`, `stack_rule`, `description`) VALUES
(1039, 5, 'Local CoA: Knight\'s Edict and Greater Knight\'s Edict'),
(1040, 5, 'Local CoA: Inquisitor\'s Edict and Greater Inquisitor\'s Edict'),
(1041, 5, 'Local CoA: Witching Edict and Greater Witching Edict'),
(1042, 5, 'Local CoA: Etching of the Dextrous and its Greater version'),
(1043, 5, 'Local CoA: Etching of the Leylines and its Greater version'),
(1044, 5, 'Local CoA: Etching of the Magi and its Greater version'),
(1116, 5, 'Local CoA: Toxic Pheromones and Greater Toxic Pheromones'),
(2110001, 5, 'CoA class buffs: agility'),
(2110002, 5, 'CoA class buffs: stamina'),
(2110003, 5, 'CoA class buffs: attack power'),
(2110004, 5, 'CoA class buffs: armor and all attributes'),
(2110005, 5, 'CoA class buffs: spirit'),
(2110006, 5, 'CoA class buffs: all attributes percent'),
(2110012, 5, 'CoA class buffs: spell power'),
(2113001, 5, 'CoA class support buffs: ap:melee, ap:ranged, spell_power:127'),
(2113004, 5, 'CoA class buffs: cost_pct:127'),
(2113005, 5, 'CoA class support buffs: crit:SPELL_AURA_MOD_CRIT_PCT'),
(2113008, 5, 'CoA class support buffs: haste:SPELL_AURA_HASTE_SPELLS, haste:SPELL_AURA_MOD_MELEE_RANGED_HASTE'),
(2113009, 5, 'CoA class support buffs: haste:SPELL_AURA_MOD_CASTING_SPEED_NOT_STACK, haste:SPELL_AURA_MOD_MELEE_RANGED_HASTE'),
(2113013, 5, 'CoA class buffs: regen:0'),
(2113014, 5, 'CoA class buffs: stat:0');

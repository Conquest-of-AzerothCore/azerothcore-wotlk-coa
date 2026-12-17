-- #15288, owner ruling 2026-12-16 (OQ1, option B): the "one per caster" class buff families follow the strongest
-- rule of their category, also between two casters of one class. Their stack rule 2 groups sort below the categories,
-- so SpellMgr::CheckSpellGroupStackRules decided their same-category pairs first (both buffs from two casters, the
-- newest from one caster). Each rule 2 group gets a subgroup per category it holds; a pair inside one subgroup skips
-- the rule 2 group and its category (stack rule 5, ADR 1709) decides it. Pairs of different categories, such as one
-- Tinker's Power Module and Mana Module, keep rule 2. Barbarian shouts (1210) have the same shape (owner ruling
-- 2026-12-16, Q1: the same rule for every class).
-- 2110740 Chromie's Wisdom (1135), 2110741 Power Module, 2110742 Mana Module (1136), 2110743 Spider Pheromones,
-- 2110744 Beetle Pheromones (1138), 2110745 Illidari Intuition (1154), 2110746 Gift of Zeal, 2110747 Gift of Fervor
-- (1160), 2110748 Call of the Wind (1171), 2110749 Brutal Shout, 2110750 Enduring Shout (1210), 2110751 Grove
-- Instinct, 2110752 Primal Instinct (103955); first ranks plus the unranked Greater raid forms.
START TRANSACTION;

DELETE FROM `spell_group` WHERE `id` BETWEEN 2110740 AND 2110752;
INSERT INTO `spell_group` (`id`, `spell_id`) VALUES
(2110740, 680307),
(2110740, 801523),
(2110741, 680315),
(2110741, 706742),
(2110742, 803658),
(2110742, 803665),
(2110743, 680312),
(2110743, 803177),
(2110744, 803651),
(2110744, 803657),
(2110745, 680308),
(2110745, 800212),
(2110746, 680306),
(2110746, 706634),
(2110747, 572629),
(2110747, 572630),
(2110748, 680291),
(2110748, 804018),
(2110749, 300857),
(2110750, 680302),
(2110751, 572810),
(2110751, 572817),
(2110752, 680310),
(2110752, 800197);

DELETE FROM `spell_group` WHERE `id` IN (1135, 1136, 1138, 1154, 1160, 1171, 1210, 103955)
    AND `spell_id` BETWEEN -2110752 AND -2110740;
INSERT INTO `spell_group` (`id`, `spell_id`) VALUES
(1135, -2110740),
(1136, -2110741),
(1136, -2110742),
(1138, -2110743),
(1138, -2110744),
(1154, -2110745),
(1160, -2110746),
(1160, -2110747),
(1171, -2110748),
(1210, -2110749),
(1210, -2110750),
(103955, -2110751),
(103955, -2110752);

COMMIT;

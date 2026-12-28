DROP TEMPORARY TABLE IF EXISTS `coa_techbot_copy`;
CREATE TEMPORARY TABLE `coa_techbot_copy` AS SELECT * FROM `creature_template` WHERE `entry` IN (6231, 7732);
UPDATE `coa_techbot_copy` SET `entry` = `entry` + 100000, `difficulty_entry_1` = 0, `difficulty_entry_2` = 0,
    `difficulty_entry_3` = 0, `AIName` = '', `ScriptName` = '';
INSERT INTO `creature_template` SELECT * FROM `coa_techbot_copy`
ON DUPLICATE KEY UPDATE `entry` = `creature_template`.`entry`;
UPDATE `coa_techbot_copy` SET `entry` = `entry` + 100000;
INSERT INTO `creature_template` SELECT * FROM `coa_techbot_copy`
ON DUPLICATE KEY UPDATE `entry` = `creature_template`.`entry`;
DROP TEMPORARY TABLE `coa_techbot_copy`;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (106231, 206231, 107732, 207732);
INSERT INTO `creature_template_model`
    (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(106231, 0, 7288, 1, 1, 12340),
(206231, 0, 7288, 1, 1, 12340),
(107732, 0, 3233, 1, 1, 51831),
(207732, 0, 3233, 1, 1, 51831);
DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (106231, 206231);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(106231, 0, 10852, 12340),
(106231, 1, 10855, 12340),
(206231, 0, 10852, 12340),
(206231, 1, 10855, 12340);

UPDATE `creature_template` SET `minlevel` = 63, `maxlevel` = 63, `lootid` = `entry`, `mingold` = 281, `maxgold` = 372,
    `ExperienceModifier` = 2, `CreatureImmunitiesId` = -229 WHERE `entry` IN (106231, 206231);
UPDATE `creature_template` SET `DamageModifier` = 17.56 WHERE `entry` = 106231;
UPDATE `creature_template` SET `DamageModifier` = 37.87 WHERE `entry` = 206231;
UPDATE `creature_template` SET `minlevel` = 61, `maxlevel` = 61 WHERE `entry` IN (107732, 207732);
UPDATE `creature_template` SET `difficulty_entry_1` = 106231, `difficulty_entry_2` = 206231,
    `ScriptName` = 'boss_techbot' WHERE `entry` = 6231;
UPDATE `creature_template` SET `difficulty_entry_1` = 107732, `difficulty_entry_2` = 207732,
    `ScriptName` = 'npc_techbot_bug' WHERE `entry` = 7732;

DELETE FROM `coa_dungeon_health` WHERE `map_id` = 90 AND `creature_entry` IN (6231, 7732);
INSERT INTO `coa_dungeon_health`
    (`map_id`, `difficulty`, `creature_entry`, `max_health`, `evidence`, `source`) VALUES
(90, 1, 6231, 372100, 'source', 'Live Heroic combat log 2026-07-31; Techbot'),
(90, 2, 6231, 483730, 'model', 'Mythic health of Electrocutioner 6000 and Grubbis; Techbot'),
(90, 1, 7732, 4261, 'source', 'Live Heroic combat log 2026-07-31; Techbot''s bug'),
(90, 2, 7732, 5539, 'model', 'Heroic health x 1.30; Techbot''s bug');

DELETE FROM `creature` WHERE `guid` = 13000700;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
    `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`) VALUES
(13000700, 6231, 90, 7, 1, 0, -366.731, 135.22313, -154.74329, 4.8226533, 86400, 0, 0, 2);
DELETE FROM `creature_addon` WHERE `guid` = 13000700;
INSERT INTO `creature_addon` (`guid`, `path_id`, `bytes2`) VALUES (13000700, 130007000, 1);
DELETE FROM `waypoint_data` WHERE `id` = 130007000;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`) VALUES
(130007000, 1, -366.731, 135.22313, -154.74329),
(130007000, 2, -365.62497, 81.56727, -154.74329),
(130007000, 3, -383.70465, 62.893967, -156.97151),
(130007000, 4, -405.54333, 41.588108, -154.77274),
(130007000, 5, -455.79, 37.44649, -154.74329),
(130007000, 6, -476.46405, 46.938683, -154.7286),
(130007000, 7, -505.53516, 76.22928, -154.77727),
(130007000, 8, -507.02835, 132.48845, -154.74414),
(130007000, 9, -467.5193, 175.73854, -154.73561),
(130007000, 10, -417.62, 178.70465, -154.74301),
(130007000, 11, -467.5193, 175.73854, -154.73561),
(130007000, 12, -507.02835, 132.48845, -154.74414),
(130007000, 13, -505.53516, 76.22928, -154.77727),
(130007000, 14, -476.46405, 46.938683, -154.7286),
(130007000, 15, -455.79, 37.44649, -154.74329),
(130007000, 16, -405.54333, 41.588108, -154.77274),
(130007000, 17, -383.70465, 62.893967, -156.97151),
(130007000, 18, -365.62497, 81.56727, -154.74329);

DELETE FROM `spell_script_names` WHERE `spell_id` = 2102809 AND `ScriptName` = 'spell_techbot_lag';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (2102809, 'spell_techbot_lag');

DELETE FROM `creature_loot_template` WHERE `Entry` IN (106231, 206231);
INSERT INTO `creature_loot_template`
    (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
    `Comment`) VALUES
(106231, 9277, 0, 100, 1, 1, 0, 1, 1, 'Techbot (Heroic) - Techbot''s Memory Core'),
(106231, 9309, 0, 100, 1, 1, 0, 1, 1, 'Techbot (Heroic) - Robo-mechanical Guts'),
(106231, 1559486, 0, 0, 0, 1, 1, 1, 1, 'Techbot (Heroic) - Supercharger Battle Axe'),
(106231, 1559487, 0, 0, 0, 1, 1, 1, 1, 'Techbot (Heroic) - Hi-tech Supergun'),
(106231, 1559488, 0, 0, 0, 1, 1, 1, 1, 'Techbot (Heroic) - Oscillating Power Hammer'),
(206231, 9277, 0, 100, 1, 1, 0, 1, 1, 'Techbot (Mythic) - Techbot''s Memory Core'),
(206231, 9309, 0, 100, 1, 1, 0, 1, 1, 'Techbot (Mythic) - Robo-mechanical Guts'),
(206231, 1659486, 0, 0, 0, 1, 1, 1, 1, 'Techbot (Mythic) - Supercharger Battle Axe'),
(206231, 1659487, 0, 0, 0, 1, 1, 1, 1, 'Techbot (Mythic) - Hi-tech Supergun'),
(206231, 1659488, 0, 0, 0, 1, 1, 1, 1, 'Techbot (Mythic) - Oscillating Power Hammer');

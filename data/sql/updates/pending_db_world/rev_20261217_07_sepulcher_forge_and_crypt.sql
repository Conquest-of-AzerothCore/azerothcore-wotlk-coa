-- Sepulcher, from World Edit: William Bentley and Frederick Lind moved; Nadia Vernon moved down into the crypts
UPDATE `creature` SET `position_x` = 520.429, `position_y` = 1561.904, `position_z` = 128.895, `orientation` = 4.737 WHERE `guid` = 12105137 AND `id` = 360011;
UPDATE `creature` SET `position_x` = 536.23, `position_y` = 1573.1, `position_z` = 128.488, `orientation` = 4.7244 WHERE `guid` = 12105139 AND `id` = 360016;
UPDATE `creature` SET `position_x` = 598.759, `position_y` = 1665.661, `position_z` = 94.474, `orientation` = 3.4685 WHERE `guid` = 17620 AND `id` = 9553;

-- Sepulcher, from World Edit: a new Silverpine Deathguard walks the road down from the Sepulcher to its south gate
-- and back (6 points, 247 yd round trip), waiting 10 seconds at the top
DELETE FROM `creature` WHERE `guid` = 12142615;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142615, 7489, 0, 0, 0, 1, 1, 1, 508.649, 1498.767, 122.358, 1.9919, 300, 0, 0, 0, 0, 2, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, Sepulcher road patrol (World Edit)');

DELETE FROM `creature_addon` WHERE `guid` = 12142615;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142615, 121426150, 0, 0, 1, 0, 0, '');

DELETE FROM `waypoint_data` WHERE `id` = 121426150;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121426150, 1, 508.649, 1498.767, 122.358, 1.9919, 0, 10000, 0, 0, 0, 100, 0),
(121426150, 2, 513.643, 1490.745, 117.999, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 3, 548.754, 1459.314, 104.569, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 4, 561.994, 1442.391, 99.824, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 5, 578.237, 1421.906, 96.254, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 6, 586.504, 1407.853, 94.048, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 7, 578.237, 1421.906, 96.254, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 8, 561.994, 1442.391, 99.824, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 9, 548.754, 1459.314, 104.569, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 10, 513.643, 1490.745, 117.999, NULL, 0, 0, 0, 0, 0, 100, 0);

-- Sepulcher, from World Edit: Sister Florence kneels at a grave west of the road (footage MGocPWZ-ntk 0:58:35 puts her
-- in the graveyard just inside the wall); William Bentley nudged
UPDATE `creature` SET `position_x` = 498.155, `position_y` = 1566.178, `position_z` = 127.863, `orientation` = 4.6717 WHERE `guid` = 12105119 AND `id` = 360119;
DELETE FROM `creature_addon` WHERE `guid` = 12105119;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105119, 0, 0, 8, 1, 0, 0, '');
UPDATE `creature` SET `position_x` = 520.564, `position_y` = 1561.572, `position_z` = 128.91, `orientation` = 4.6913 WHERE `guid` = 12105137 AND `id` = 360011;

-- Sage Greenhorn <Lorespeakers> (45841) beside Mura Runetotem at the Sepulcher, as in y68IE5e6hPk 4:30 (the two
-- tauren together by the low stone wall) and _ptwXCFnWbI 2:58:16. Name, subname, display 7628 and health/mana modifiers
-- from the realm creature cache; level 28 and Thunder Bluff from the _ptwXCFnWbI tooltip; other fields copied from
-- Mura Runetotem (8385), with a mana class for his mana modifier. His commissions are in rev_20261126_71.
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`,
    `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`,
    `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`,
    `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`,
    `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`,
    `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`,
    `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`,
    `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
VALUES
(45841, 0, 0, 0, 0, 0, 'Sage Greenhorn', 'Lorespeakers', NULL, 0, 28, 28, 0, 104, 2, 1, 1.14286, 1, 1, 18, 0, 0, 1,
    2000, 2000, 1, 1, 2, 4608, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.2775, 1.19333, 1, 1, 0, 0, 1, 0,
    2, '', 12340)
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = VALUES(`difficulty_entry_1`), `difficulty_entry_2` = VALUES(`difficulty_entry_2`),
    `difficulty_entry_3` = VALUES(`difficulty_entry_3`), `KillCredit1` = VALUES(`KillCredit1`),
    `KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`), `subname` = VALUES(`subname`),
    `IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`),
    `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`),
    `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`),
    `speed_swim` = VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`),
    `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`),
    `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`),
    `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
    `dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type` = VALUES(`type`),
    `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` = VALUES(`pickpocketloot`),
    `skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`),
    `VehicleId` = VALUES(`VehicleId`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
    `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`),
    `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`),
    `RacialLeader` = VALUES(`RacialLeader`), `movementId` = VALUES(`movementId`),
    `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`),
    `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 45841;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(45841, 0, 7628, 1, 1, 0);

DELETE FROM `creature` WHERE `guid` = 12143910;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12143910, 45841, 0, 0, 0, 1, 1, 0, 455.11, 1610.66, 140.972, 5.43, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Sage Greenhorn, beside Mura Runetotem');

-- Sepulcher crypts, the hall behind the crypt fence: mindless undead shuffling about, as seen through the fence in
-- Noobhealer's stream y68IE5e6hPk (4:48-4:56, about eight small figures, ghouls and zombies). Fodder ghouls and the
-- existing friendly Mindless Zombie (143015) wander 2.5-3 yd on the lower floor, non-attackable and immune to players
-- and NPCs (per-spawn unit_flags 770).
DELETE FROM `creature` WHERE `guid` BETWEEN 12143930 AND 12143937;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12143930, 361229, 0, 130, 228, 1, 1, 0, 531, 1630, 103.312, 4.1, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Fodder penned in the crypt hall'),
(12143931, 143015, 0, 130, 228, 1, 1, 0, 545, 1629, 103.312, 3.6, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Mindless Zombie penned in the crypt hall'),
(12143932, 361229, 0, 130, 228, 1, 1, 0, 522.5, 1621.5, 103.312, 0.4, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Fodder penned in the crypt hall'),
(12143933, 143015, 0, 130, 228, 1, 1, 0, 534.5, 1617, 102.871, 5.3, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Mindless Zombie penned in the crypt hall'),
(12143934, 361229, 0, 130, 228, 1, 1, 0, 547.5, 1613, 103.312, 2.2, 300, 2.5, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Fodder penned in the crypt hall'),
(12143935, 143015, 0, 130, 228, 1, 1, 0, 537, 1604, 102.871, 1.3, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Mindless Zombie penned in the crypt hall'),
(12143936, 361229, 0, 130, 228, 1, 1, 0, 527, 1599.5, 103.312, 0.9, 300, 2.5, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Fodder penned in the crypt hall'),
(12143937, 143015, 0, 130, 228, 1, 1, 0, 546.5, 1599, 103.312, 2.8, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Mindless Zombie penned in the crypt hall');

-- Sepulcher crypts: the three Fodder ghouls by "Cuddles", moved with World Edit and wrapped in green plague clouds as in
-- the footage (the stock Disease Cloud 41290: the cloud visual only, a dummy aura with no damage)
UPDATE `creature` SET `position_x` = 537.486, `position_y` = 1680.137, `position_z` = 103.313, `orientation` = 1.6078 WHERE `guid` = 12105126 AND `id` = 361229;
UPDATE `creature` SET `position_x` = 538.364, `position_y` = 1680.169, `position_z` = 103.313, `orientation` = 1.6078 WHERE `guid` = 12105125 AND `id` = 361229;
UPDATE `creature` SET `position_x` = 541.98, `position_y` = 1680.303, `position_z` = 103.313, `orientation` = 1.6078 WHERE `guid` = 12105124 AND `id` = 361229;

DELETE FROM `creature_addon` WHERE `guid` IN (12105124, 12105125, 12105126);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105124, 0, 0, 0, 1, 0, 0, '41290'),
(12105125, 0, 0, 0, 1, 0, 0, '41290'),
(12105126, 0, 0, 0, 1, 0, 0, '41290');

-- Sepulcher crypts, from World Edit: a Silverpine Scientist moved and set to work (emote state 69)
UPDATE `creature` SET `position_x` = 631.586, `position_y` = 1646.528, `position_z` = 94.164, `orientation` = 5.2363 WHERE `guid` = 12105133 AND `id` = 500340;
DELETE FROM `creature_addon` WHERE `guid` = 12105133;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105133, 0, 0, 0, 1, 69, 0, '');

-- Sepulcher, the smithing corner by the copper and iron bars: the stock Forge (1745, Tradeskill_Forge_01, a working
-- smelting focus) that the realm footage shows there (j5votdz1HJo 19:08, a player smelting copper at it), at the
-- contributor's spot; scaled 1.3 to match its size beside the crates in the frame
DELETE FROM `gameobject` WHERE `guid` = 12143940;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12143940, 1745, 0, 130, 228, 1, 1, 579.592, 1575.486, 132.728, 0.4179, 0, 0, 0.207407, 0.978255, 300, 100, 1, '', 0, 'Forge, Sepulcher smithing corner');

DELETE FROM `gameobject_scale` WHERE `guid` = 12143940;
INSERT INTO `gameobject_scale` (`guid`, `scale`) VALUES
(12143940, 1.3);

-- Sepulcher, set by the contributor from realm footage (Brother Greyson's tooltip in front of the tomb): Brother
-- Greyson moved to the tomb door; he keeps his work animation
UPDATE `creature` SET `position_x` = 418.6, `position_y` = 1582.783, `position_z` = 144.604, `orientation` = 6.2338 WHERE `guid` = 12105118 AND `id` = 360118;

-- Sepulcher, from World Edit: Sage Greenhorn and Mura Runetotem turned to face each other
UPDATE `creature` SET `position_x` = 455.461, `position_y` = 1605.602, `position_z` = 140.847, `orientation` = 1.234 WHERE `guid` = 12143910 AND `id` = 45841;
UPDATE `creature` SET `orientation` = 4.2656 WHERE `guid` = 17633 AND `id` = 8385;

-- Diana Crowder (360006), Sepulcher graveyard, set by the contributor: sobs (emote 18) every 8 seconds
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 360006;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 360006 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(360006, 0, 0, 0, 1, 0, 100, 0, 2000, 2000, 8000, 8000, 0, 0, 5, 18, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Diana Crowder - Out of Combat - Play Emote Cry (every 8 s)');

-- Gina Walders (360012): the contributor's own graveyard route from World Edit (18 points, 123 yd, about a minute a
-- lap, a 10 s pause at the east end), replacing the first design
UPDATE `creature` SET `position_x` = 495.042, `position_y` = 1561.797, `position_z` = 127.944, `orientation` = 0.0237 WHERE `guid` = 12142620 AND `id` = 360012;

DELETE FROM `waypoint_data` WHERE `id` = 121051410;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121051410, 1, 495.042, 1561.797, 127.944, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 2, 508.322, 1562.262, 128.366, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 3, 520.543, 1562.857, 128.816, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 4, 531.346, 1561.884, 129.121, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 5, 538.720, 1561.668, 129.268, 4.7322, 0, 10000, 0, 0, 0, 100, 0),
(121051410, 6, 549.294, 1562.481, 129.234, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 7, 551.487, 1563.112, 129.244, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 8, 552.122, 1565.331, 129.140, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 9, 551.901, 1567.614, 129.010, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 10, 549.066, 1567.676, 128.853, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 11, 542.069, 1567.811, 129.030, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 12, 536.029, 1568.299, 128.832, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 13, 529.539, 1567.569, 128.637, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 14, 521.370, 1567.619, 128.315, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 15, 509.596, 1567.691, 128.278, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 16, 496.139, 1567.774, 127.875, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 17, 491.899, 1566.828, 127.894, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 18, 491.908, 1565.323, 127.904, NULL, 0, 0, 0, 0, 0, 100, 0);

-- Gina Walders (360012): robe and shoes set by the contributor with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 360012 AND `display_id` = 58;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360012, 58, 5, 1, 1, 2, 3, 5, 15, 0, 0, 0, 0, 0, 15599, 0, 0, 155519, 0, 0, 0, 0);

-- Sepulcher forge (12143940), from World Edit: settled 0.11 yd lower with a 2 degree roll, at stock size
UPDATE `gameobject` SET `position_z` = 132.618, `orientation` = 0.4179, `rotation0` = 0.0170696, `rotation1` = 0.00361952, `rotation2` = -0.207401, `rotation3` = -0.9781 WHERE `guid` = 12143940 AND `id` = 1745;
DELETE FROM `gameobject_scale` WHERE `guid` = 12143940;

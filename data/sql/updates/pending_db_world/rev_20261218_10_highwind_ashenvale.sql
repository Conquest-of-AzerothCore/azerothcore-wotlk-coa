-- Highwind Hold and Ashenvale. Quest text, requirements, rewards, progression and POIs are in the cache import.
-- The ground crew use the same immunity to NPC combat as Xanis Flameweaver, whose model the caretakers share.
INSERT INTO `creature_template`
(`entry`, `KillCredit1`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`,
 `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `HealthModifier`, `ManaModifier`,
 `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`, `skinloot`) VALUES
(991592, 0, 'Brammuk Earthhoof', 'Master Wyvern Trainer', 184200, 60, 60, 104, 3, 0,
 2, 512, 2048, 0, 7, 0, 1, 1, 2000, 2000, 2, '', 0, 0),
(428365, 0, 'Wyvern Trainer', NULL, 0, 60, 60, 104, 0, 0, 1, 512, 2048, 0, 7, 0, 1.104, 1, 2000, 2000, 2, '', 0, 0),
(428367, 0, 'Wyvern Caretaker', NULL, 0, 60, 60, 104, 0, 0, 1, 512, 2048, 0, 7, 0, 1.104, 1, 2000, 2000, 2, '', 0, 0),
(518366, 0, 'Domesticated Wyvern', NULL, 0, 60, 60, 104, 0, 0,
 1, 512, 2048, 0, 1, 0, 1.104, 1, 2000, 2000, 2, '', 0, 0),
(418363, 0, 'Domesticated Wyvern', NULL, 0, 60, 60, 104, 0, 0,
 1, 512, 2048, 0, 1, 0, 1.104, 1, 2000, 2000, 2, '', 0, 0),
(418364, 0, 'Domesticated Wyvern', NULL, 0, 60, 60, 104, 0, 0,
 1, 512, 2048, 0, 1, 0, 1.104, 1, 2000, 2000, 2, '', 0, 0),
(418365, 0, 'Domesticated Wyvern', NULL, 0, 60, 60, 104, 0, 0,
 1, 512, 2048, 0, 1, 0, 1.104, 1, 2000, 2000, 2, '', 0, 0),
(4213425, 0, 'Domesticated Wyvern Cub', NULL, 0, 5, 5, 104, 0, 0,
 1, 512, 2048, 0, 1, 0, 1.104, 1, 2000, 2000, 2, '', 0, 0),
(255341, 1009036, 'Eikta', NULL, 184201, 28, 28, 35, 3, 0, 2, 512, 2048, 0, 7, 0, 1.02, 1.2, 2000, 2000, 2, '', 0, 0),
(255340, 0, 'Mishu', NULL, 184202, 29, 29, 7, 1, 1,
 1, 0, 2048, 4, 1, 1, 6, 1, 2000, 2000, 0, 'SmartAI', 255340, 100010),
(255342, 0, '[KC] Mishu Fed', NULL, 0, 1, 1, 35, 0, 0,
 1, 33555202, 2048, 0, 10, 2147483648, 1, 1, 2000, 2000, 130, '', 0, 0),
(1009036, 0, '[KC] Foulweald Furbolg', NULL, 0, 1, 1, 35, 0, 0,
 1, 33555202, 2048, 0, 10, 2147483648, 1, 1, 2000, 2000, 130, '', 0, 0)
ON DUPLICATE KEY UPDATE
    `KillCredit1` = VALUES(`KillCredit1`), `name` = VALUES(`name`), `subname` = VALUES(`subname`),
    `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
    `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`),
    `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
    `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
    `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
    `flags_extra` = VALUES(`flags_extra`), `AIName` = VALUES(`AIName`),
    `lootid` = VALUES(`lootid`), `skinloot` = VALUES(`skinloot`);

DELETE FROM `creature_model_info` WHERE `DisplayID` = 141655;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`) VALUES
(141655, 0.611, 1.5, 2);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN
(255340, 255341, 255342, 418363, 418364, 418365, 428365, 428367, 518366, 991592, 1009036, 4213425);
INSERT INTO `creature_template_model`
(`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(991592, 0, 59, 1, 1, 0),
(428365, 0, 4516, 1, 1, 0),
(428367, 0, 4542, 1, 1, 0),
(518366, 0, 17719, 1, 1, 0),
(418363, 0, 17699, 1, 1, 0),
(418364, 0, 17700, 1, 1, 0),
(418365, 0, 17701, 1, 1, 0),
(4213425, 0, 30413, 1, 1, 0),
(255341, 0, 6821, 1, 1, 0),
(255340, 0, 141655, 1, 1, 0),
(255342, 0, 11686, 1, 1, 0),
(1009036, 0, 11686, 1, 1, 0);

-- Brammuk's cached streamed appearance 521749 is absent from the local DBC.
DELETE FROM `creature_display_preset` WHERE `entry` = 991592;
INSERT INTO `creature_display_preset`
(`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`,
 `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`,
 `item_hands`, `item_back`, `item_tabard`) VALUES
(991592, 59, 6, 0, 7, 8, 0, 0, 0, 0, 0, 0, 39743, 0, 53578, 53551, 53613, 19027, 0, 62312, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` = 255340;
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`) VALUES
(255340, 3, 1);

-- The trainer crosses the upper landing while the quest givers and the sleeping bear stay on their filmed marks.
DELETE FROM `creature` WHERE `guid` BETWEEN 12820000 AND 12820021;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`,
 `MovementType`) VALUES
(12820000, 991592, 1, 406, 1820, 1509.880, 659.224, 172.819, 5.151, 300, 0),
(12820001, 255341, 1, 331, 331, 2437.960, -816.674, 134.973, 5.599, 300, 0),
(12820002, 255340, 1, 331, 331, 2391.330, -876.639, 149.214, 0.163, 180, 0),
(12820003, 518366, 1, 406, 1820, 1505.698, 656.799, 172.817, 5.567, 300, 0),
(12820004, 518366, 1, 406, 1820, 1515.081, 661.053, 172.820, 4.803, 300, 0),
(12820005, 428365, 1, 406, 1820, 1497.495, 665.930, 142.742, 1.681, 300, 0),
(12820006, 428365, 1, 406, 1820, 1514.017, 673.091, 142.656, 2.408, 300, 0),
(12820007, 428365, 1, 406, 1820, 1527.418, 597.018, 142.601, 5.443, 300, 0),
(12820008, 428365, 1, 406, 1820, 1545.439, 604.749, 142.244, 4.845, 300, 0),
(12820009, 428367, 1, 406, 1820, 1586.015, 634.675, 153.881, 3.832, 300, 0),
(12820010, 428365, 1, 406, 1820, 1546.404, 651.312, 170.080, 0.436, 300, 2),
(12820011, 428365, 1, 406, 1820, 1463.953, 624.366, 173.526, 3.236, 300, 0),
(12820012, 428367, 1, 406, 1820, 1461.063, 623.715, 173.526, 0.618, 300, 0),
(12820013, 418363, 1, 406, 1820, 1453.849, 628.242, 173.525, 1.487, 300, 0),
(12820014, 418363, 1, 406, 1820, 1468.452, 603.782, 173.526, 4.342, 300, 0),
(12820015, 418363, 1, 406, 1820, 1458.014, 604.761, 173.526, 5.240, 300, 0),
(12820016, 4213425, 1, 406, 1820, 1453.309, 617.564, 173.526, 4.003, 300, 0),
(12820017, 4213425, 1, 406, 1820, 1453.456, 615.543, 173.526, 2.104, 300, 0),
(12820018, 418364, 1, 406, 1820, 1576.225, 653.849, 173.526, 5.673, 300, 0),
(12820019, 418365, 1, 406, 1820, 1571.199, 678.257, 173.525, 1.993, 300, 0),
(12820020, 4213425, 1, 406, 1820, 1578.785, 672.910, 173.526, 1.318, 300, 0),
(12820021, 428367, 1, 406, 1820, 1576.375, 671.928, 173.525, 0.387, 300, 0);

DELETE FROM `creature_addon` WHERE `guid` = 12820010;
INSERT INTO `creature_addon` (`guid`, `path_id`, `bytes2`) VALUES
(12820010, 128200100, 1);

DELETE FROM `waypoint_data` WHERE `id` = 128200100;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `delay`, `move_type`) VALUES
(128200100, 1, 1546.404, 651.312, 170.080, 1800, 0),
(128200100, 2, 1549.816, 652.749, 170.003, 0, 0),
(128200100, 3, 1553.916, 654.607, 169.912, 0, 0),
(128200100, 4, 1557.560, 656.259, 169.831, 1500, 0),
(128200100, 5, 1557.555, 651.425, 169.870, 0, 0),
(128200100, 6, 1556.972, 647.866, 169.917, 0, 0),
(128200100, 7, 1554.652, 645.716, 169.986, 0, 0),
(128200100, 8, 1550.510, 642.740, 170.080, 2500, 0),
(128200100, 9, 1549.356, 647.708, 170.066, 0, 0);

-- Captured greetings 25581, 58276 and 58275. The client receives text0_0 for either gender.
DELETE FROM `npc_text` WHERE `ID` IN (184200, 184201, 184202);
INSERT INTO `npc_text`
(`ID`, `text0_0`, `Probability0`) VALUES
(184200,
    'Ah, a new face - and a curious one too. As you probably know by now, these creatures aren''t for the '
    'faint of heart. The wyverns here are powerful and loyal, but not all of them are friendly.$B$BWe''ve '
    'got a few aggressive ones still in the area—dangerous too. If you don’t know what you’re doing, it '
    'would be wise to keep your distance.$B$BThe ones I train can be trusted, but it takes time to earn '
    'their respect. Approach with caution, and if you''re looking to learn, be prepared to work for it.', 1),
(184201,
    'The tribe no longer has a place for me. I will search for a new home, but not until I have at least '
    'tried to save an old friend.', 1),
(184202,
    '<The bear is locked in a restless slumber.>', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (184200, 184201, 184202);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184200, 184200),
(184201, 184201),
(184202, 184202);

DELETE FROM `creature_queststarter` WHERE `id` IN (991592, 255341) AND `quest` IN (254078, 254085, 255058, 255059);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(991592, 254078),
(991592, 254085),
(255341, 255058),
(255341, 255059);

DELETE FROM `creature_questender` WHERE `id` IN (991592, 255341) AND `quest` IN (254078, 254085, 255058, 255059);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(991592, 254078),
(991592, 254085),
(255341, 255058),
(255341, 255059);

-- Eggs for Highwind Hold. The WyvernNest01 map doodads contain the visible eggs even after looting.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data8`) VALUES
(254688, 3, 980926, 'Wyvern Eggs', 'Looting', 1.5, 43, 254688, 1, 254078)
ON DUPLICATE KEY UPDATE
    `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
    `castBarCaption` = VALUES(`castBarCaption`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`),
    `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`), `Data8` = VALUES(`Data8`);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 254688;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(254688, 0, 4);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 254688;
INSERT INTO `gameobject_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
 `Comment`) VALUES
(254688, 354664, 0, 100, 1, 1, 0, 1, 3, 'Wyvern Eggs - Wyvern Egg');

-- The invisible cube intersects the egg crown. Its center sits 0.165 yd above the mesh for an open line of sight.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12820100 AND 12820109 AND `id` = 254688;
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation3`,
 `spawntimesecs`, `animprogress`, `state`) VALUES
(12820100, 254688, 1, 406, 464, 1481.255, 765.470, 150.877, 0, 1, 180, 255, 1),
(12820101, 254688, 1, 406, 464, 1460.545, 739.545, 156.853, 0, 1, 180, 255, 1),
(12820102, 254688, 1, 406, 406, 1776.622, 616.296, 207.190, 0, 1, 180, 255, 1),
(12820103, 254688, 1, 406, 406, 1780.251, 619.769, 206.683, 0, 1, 180, 255, 1),
(12820104, 254688, 1, 406, 464, 1396.027, 1021.709, 167.987, 0, 1, 180, 255, 1),
(12820105, 254688, 1, 406, 464, 1536.824, 539.984, 172.708, 0, 1, 180, 255, 1),
(12820106, 254688, 1, 406, 464, 1511.897, 531.388, 159.531, 0, 1, 180, 255, 1),
(12820107, 254688, 1, 406, 1820, 1600.669, 569.916, 184.519, 0, 1, 180, 255, 1);

-- Meat for the Hold uses the existing Stag Meat 5471 from Antlered Courser 4018.
-- Keep the normal meat and venom sacs. The cache lists the egg in the Consort's second quest item slot.
DELETE FROM `creature_questitem` WHERE (`CreatureEntry` = 3817 AND `ItemId` = 355104)
    OR (`CreatureEntry` = 4014 AND `ItemId` = 354664);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(3817, 0, 355104, 0),
(4014, 1, 354664, 0);

DELETE FROM `creature_loot_template` WHERE (`Entry` = 3817 AND `Item` = 355104)
    OR (`Entry` = 4014 AND `Item` = 354664);
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
 `Comment`) VALUES
(3817, 355104, 0, 49.2886, 1, 1, 0, 1, 1, 'Shadowhorn Stag - Shadowhorn Stag Meat'),
(4014, 354664, 0, 100, 1, 1, 0, 1, 1, 'Pridewing Consort - Wyvern Egg');

-- Mishu can be attacked. Use the level 29 portion of the Giant Ashenvale Bear's drops, without its own whistle.
DELETE FROM `creature_loot_template` WHERE `Entry` = 255340;
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
 `Comment`) VALUES
(255340, 1, 1000029, 100, 0, 1, 0, 1, 1, 'Mishu - World Loot Level 29'),
(255340, 2940, 0, 28.4337, 0, 1, 0, 1, 1, 'Mishu - Bloody Bear Paw'),
(255340, 3173, 0, 71.403, 0, 1, 0, 1, 1, 'Mishu - Bear Meat'),
(255340, 3702, 0, 27.1486, 0, 1, 0, 1, 1, 'Mishu - Bear Gall Bladder'),
(255340, 3730, 0, 45.1406, 0, 1, 0, 1, 1, 'Mishu - Big Bear Meat'),
(255340, 5635, 0, 5.0602, 0, 1, 0, 1, 1, 'Mishu - Sharp Claw'),
(255340, 5637, 0, 2.008, 0, 1, 0, 1, 1, 'Mishu - Large Fang'),
(255340, 11406, 0, 30.7631, 0, 1, 0, 1, 1, 'Mishu - Rotting Bear Carcass'),
(255340, 11407, 0, 30.2811, 0, 1, 0, 1, 1, 'Mishu - Torn Bear Pelt');

-- A Sleeping Bear. Recheck both conditions on selection in case another player has woken Mishu.
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 184202 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option`
(`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`) VALUES
(184202, 0, 0, '<Carefully feed Mishu.>', 1, 1);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 184202 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = -12820002 AND `SourceId` = 0;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
 `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
(15, 184202, 0, 0, 0, 9, 0, 255059, 0, 'Mishu - Offer feeding only during A Sleeping Bear'),
(15, 184202, 0, 0, 0, 42, 1, 0, 3, 'Mishu - Offer feeding only while asleep'),
(22, 1, -12820002, 0, 0, 9, 0, 255059, 0, 'Mishu - Require A Sleeping Bear for feeding credit'),
(22, 1, -12820002, 0, 0, 42, 1, 0, 3, 'Mishu - Require sleep for feeding credit');

DELETE FROM `smart_scripts` WHERE `entryorguid` = -12820002 AND `source_type` = 0;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `event_flags`, `event_param1`,
 `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`,
 `comment`) VALUES
(-12820002, 0, 0, 1, 62, 100, 0, 184202, 0, 0, 0, 33, 255342, 0, 7, 'Mishu - On feeding - Give Mishu Fed credit'),
(-12820002, 0, 1, 0, 61, 100, 0, 0, 0, 0, 0, 72, 0, 0, 7, 'Mishu - After feeding - Close gossip'),
(-12820002, 0, 2, 0, 21, 100, 0, 0, 0, 0, 0, 90, 3, 0, 1, 'Mishu - On reaching home - Go back to sleep'),
(-12820002, 0, 3, 0, 0, 100, 0, 2100, 2400, 9400, 10800, 11, 15793, 0, 2, 'Mishu - In combat - Cast Maul'),
(-12820002, 0, 4, 0, 2, 100, 1, 0, 10, 0, 0, 11, 4148, 0, 1, 'Mishu - At low health - Growl of Fortitude');

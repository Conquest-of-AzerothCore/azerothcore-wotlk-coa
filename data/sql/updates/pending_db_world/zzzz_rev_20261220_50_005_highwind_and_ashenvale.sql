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
START TRANSACTION;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = -12820002 AND `SourceId` = 0;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
 `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
(15, 184202, 0, 0, 0, 9, 0, 255059, 0, 'Mishu - Offer feeding only during A Sleeping Bear'),
(15, 184202, 0, 0, 0, 42, 1, 0, 3, 'Mishu - Offer feeding only while asleep'),
(22, 1, -12820002, 0, 0, 9, 0, 255059, 0, 'Mishu - Require A Sleeping Bear for feeding credit'),
(22, 1, -12820002, 0, 0, 42, 1, 0, 3, 'Mishu - Require sleep for feeding credit');

-- Positive effect zero and no initial threat. Neither step should provoke the sleeping bear.
INSERT IGNORE INTO `spell_custom_attr`
    (`spell_id`, `attributes`)
VALUES (355604, 33554448), (355606, 33554448);

-- Linked aura ownership and removal follow the caster on cancellation or expiry.
DELETE FROM `spell_linked_spell` WHERE (`spell_trigger`, `spell_effect`, `type`) IN ((355604, 355607, 2), (355606, -355604, 1));
INSERT INTO `spell_linked_spell`
    (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(355604, 355607, 2, 'Ursol - Limit the lock to the lifetime of the channel'),
(355606, -355604, 1, 'Ursol - End the channel after the cleansing hit');

-- Check again on the actual cleansing hit. Smart event groups are script ids plus one.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 355604;
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(17, 0, 355604, 0, 0, 2, 0, 355111, 1, 0, 0, 'Ursol - Cast - Carrying the Rod of Ursol'),
(17, 0, 355604, 0, 0, 8, 0, 255059, 0, 0, 0, 'Ursol - Cast - Returned to Eikta after feeding Mishu'),
(17, 0, 355604, 0, 0, 25, 0, 364443, 0, 0, 1, 'Ursol - Cast - Has not learned the mount'),
(17, 0, 355604, 0, 0, 2, 0, 559205, 1, 1, 1, 'Ursol - Cast - Has no mount item in bags or bank'),
(17, 0, 355604, 0, 0, 42, 1, 0, 3, 0, 0, 'Ursol - Cast - Mishu is asleep'),
(17, 0, 355604, 0, 0, 106, 1, 0, 0, 0, 1, 'Ursol - Cast - Mishu is out of combat'),
(17, 0, 355604, 0, 0, 31, 1, 3, 255340, 12820002, 0, 'Ursol - Cast - Only the wild bear in Ashenvale'),
(17, 0, 355604, 0, 0, 1, 1, 355607, 0, 0, 1, 'Ursol - Cast - No active rod user'),
(17, 0, 355604, 0, 0, 1, 1, 355604, 0, 0, 1, 'Ursol - Cast - No channel in progress'),
(22, 6, -12820002, 0, 0, 2, 0, 355111, 1, 0, 0, 'Ursol - Finish - Carrying the Rod of Ursol'),
(22, 6, -12820002, 0, 0, 8, 0, 255059, 0, 0, 0, 'Ursol - Finish - Returned to Eikta after feeding Mishu'),
(22, 6, -12820002, 0, 0, 25, 0, 364443, 0, 0, 1, 'Ursol - Finish - Has not learned the mount'),
(22, 6, -12820002, 0, 0, 2, 0, 559205, 1, 1, 1, 'Ursol - Finish - Has no mount item in bags or bank'),
(22, 6, -12820002, 0, 0, 42, 1, 0, 3, 0, 0, 'Ursol - Finish - Mishu is asleep'),
(22, 6, -12820002, 0, 0, 106, 1, 0, 0, 0, 1, 'Ursol - Finish - Mishu is out of combat'),
(22, 6, -12820002, 0, 0, 1, 1, 355607, 0, 0, 0, 'Ursol - Finish - Lock active on the bear'),
(22, 6, -12820002, 0, 0, 1, 1, 355604, 0, 0, 0, 'Ursol - Finish - Channel still active'),
(22, 10, -12820002, 0, 0, 106, 1, 0, 0, 0, 1, 'Ursol - Rest - Do not sleep during combat');

-- Award only on spell 355606. The five-second timer handles posture alone.
DELETE FROM `smart_scripts` WHERE `entryorguid` = -12820002 AND `source_type` = 0;
INSERT INTO `smart_scripts`
    (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `comment`) VALUES
(-12820002, 0, 0, 1, 62, 0, 100, 0, 184202, 0, 0, 0, 33, 255342, 0, 0, 7, 'Mishu - On feeding - Give Mishu Fed credit'),
(-12820002, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 7, 'Mishu - After feeding - Close gossip'),
(-12820002, 0, 2, 0, 21, 0, 100, 0, 0, 0, 0, 0, 90, 3, 0, 0, 1, 'Mishu - On reaching home - Go back to sleep'),
(-12820002, 0, 3, 0, 0, 0, 100, 0, 2100, 2400, 9400, 10800, 11, 15793, 0, 0, 2, 'Mishu - In combat - Cast Maul'),
(-12820002, 0, 4, 0, 2, 0, 100, 1, 0, 10, 0, 0, 11, 4148, 0, 0, 1, 'Mishu - At low health - Growl of Fortitude'),
(-12820002, 0, 5, 6, 8, 0, 100, 0, 355606, 0, 1000, 1000, 56, 559205, 1, 0, 7, 'Mishu - On Ursol cleansing - Give mount to the caster'),
(-12820002, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 91, 3, 0, 0, 1, 'Mishu - After cleansing - Wake'),
(-12820002, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 66, 0, 0, 0, 7, 'Mishu - After cleansing - Face the caster'),
(-12820002, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 67, 355606, 5000, 5000, 1, 'Mishu - After cleansing - Schedule return to rest'),
(-12820002, 0, 9, 10, 59, 0, 100, 0, 355606, 0, 0, 0, 66, 0, 0, 0, 1, 'Mishu - Return to rest - Face home'),
(-12820002, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 90, 3, 0, 0, 1, 'Mishu - Return to rest - Sleep');
COMMIT;

-- Highwind Hold and Mirkfallon Lake, Kalimdor. Move three patrols, one gate-side wyvern and three Deepmoss spiders clear of the Hold.
-- Rows are specific to the local spawns after the November Pridewing placement update.
-- Allow the half-unit rounding of six-significant-digit mysqldump FLOAT values.
-- Each row lists its expected start and destination. Skip a customized home or path as a unit.
CREATE TEMPORARY TABLE `tmp_hh_home` (
    `guid` INT UNSIGNED PRIMARY KEY, `entry` INT UNSIGNED, `path_id` INT UNSIGNED, `points` INT UNSIGNED,
    `x0` FLOAT, `y0` FLOAT, `z0` FLOAT, `o0` FLOAT, `radius0` FLOAT, `motion0` TINYINT,
    `x1` FLOAT, `y1` FLOAT, `z1` FLOAT, `o1` FLOAT, `radius1` FLOAT, `motion1` TINYINT,
    `ready` TINYINT NOT NULL DEFAULT 0
);

REPLACE INTO `tmp_hh_home` (`guid`, `entry`, `path_id`, `points`, `x0`, `y0`, `z0`, `o0`, `radius0`, `motion0`, `x1`, `y1`, `z1`, `o1`, `radius1`, `motion1`) VALUES
(29737, 4007, 0, 0, 1515.390014648, 649.192993164, 139.164993286, 0.369626999, 15, 1, 1595, 729, 136.715, 0.369626999, 5, 1),
(29739, 4007, 0, 0, 1554.520019531, 684.82800293, 140.350006104, 4.824389935, 15, 1, 1562.5, 708.5, 140.1546, 4.824389935, 5, 1),
(29771, 4007, 0, 0, 1453.859985352, 636.737976074, 149.020996094, 1.404999971, 3, 1, 1439.5, 651.25, 146.9058, 1.404999971, 3, 1),
(29940, 4012, 299400, 15, 1495.260375977, 597.751464844, 142.781463623, 2.729520082, 0, 2, 1506.51, 566.379, 146.3189, 2.135387, 0, 2),
(29945, 4012, 0, 0, 1529.933227539, 594.583190918, 142.763244629, 4.926080227, 0, 0, 1546, 562, 154.0176, 3.7812, 0, 0),
(29949, 4012, 299490, 17, 1511.130004883, 714.947021484, 141.035003662, 3.818749905, 0, 2, 1493.427, 699.853, 142.4873, 3.081098, 0, 2),
(29954, 4013, 299540, 23, 1572.280029297, 623.50201416, 150.542007446, 2.904910088, 0, 2, 1583.279, 600.483, 149.4845, 2.828447, 0, 2),
(29960, 4014, 0, 0, 1419.420043945, 1028.819946289, 171.033996582, 2.517479897, 0, 0, 1420.02, 1028.82, 170.874, 5.56324, 0, 0),
(29961, 4014, 0, 0, 1404.939941406, 1026.069946289, 183.011001587, 3.273969889, 0, 0, 1404.939941406, 1026.069946289, 183.011001587, 3.273969889, 0, 0),
(29962, 4014, 0, 0, 1566.979980469, 887.737976074, 150.643005371, 4.09197998, 0, 0, 1566.979980469, 887.737976074, 150.643005371, 4.09197998, 0, 0),
(29963, 4014, 0, 0, 1663.069946289, 1151.310058594, 159.296005249, 3.800640106, 0, 0, 1663.07, 1151.31, 160.482, 3.800640106, 0, 0),
(29964, 4014, 0, 0, 1396.920043945, 1021.030029297, 168.229003906, 0.566154003, 0, 0, 1394.98, 1019.4, 167.621, 2.9275, 0, 0),
(29965, 4014, 0, 0, 1481.780029297, 765.892028809, 150.570999146, 3.945189953, 0, 0, 1480.28, 766.192, 150.996, 0.58905, 0, 0),
(29966, 4014, 0, 0, 1460.790039062, 739.315002441, 156.81199646, 3.128319979, 0, 0, 1460.790039062, 739.315002441, 156.81199646, 3.128319979, 0, 0),
(29967, 4014, 0, 0, 1511.969970703, 531.479003906, 158.705993652, 3.564140081, 0, 0, 1511.07, 532.079, 159.485, 2.35619, 0, 0),
(29968, 4014, 0, 0, 1536.8359375, 539.608154297, 172.615997314, 0.764825106, 0, 0, 1536.8359375, 539.608154297, 172.615997314, 1.7017, 0, 0),
(29969, 4014, 0, 0, 1776.599975586, 616.041992188, 207.138000488, 3.562580109, 5, 1, 1776.599975586, 616.041992188, 207.138000488, 3.562580109, 0, 0),
(29970, 4014, 0, 0, 1644.290039062, 681.690979004, 190.223999023, 6.169429779, 5, 1, 1644.290039062, 681.690979004, 190.223999023, 4.77784, 0, 0),
(29971, 4014, 0, 0, 1600.91003418, 569.875, 183.623001099, 0.761725008, 5, 1, 1600.61, 569.875, 184.439, 1.7017, 0, 0),
(29972, 4014, 0, 0, 1651.150024414, 674.375976562, 190.199996948, 2.506299973, 5, 1, 1651.150024414, 674.375976562, 190.199996948, 3.07614, 0, 0),
(29973, 4014, 0, 0, 1606.729980469, 851.567993164, 145.919998169, 5.639679909, 0, 0, 1606.729980469, 851.567993164, 145.919998169, 5.639679909, 0, 0);

CREATE TEMPORARY TABLE `tmp_hh_route` (
    `id` INT UNSIGNED, `point` INT UNSIGNED, `x0` FLOAT, `y0` FLOAT, `z0` FLOAT,
    `x1` FLOAT, `y1` FLOAT, `z1` FLOAT, PRIMARY KEY (`id`, `point`)
);

-- 299400 east woods, 299490 west woods, 299540 ridge north of the ramp.
REPLACE INTO `tmp_hh_route` (`id`, `point`, `x0`, `y0`, `z0`, `x1`, `y1`, `z1`) VALUES
(299400, 1, 1486.398071289, 591.360107422, 143.121032715, 1505.8, 567.5, 146.0817),
(299400, 2, 1476.105224609, 587.886474609, 145.513092041, 1507.637, 569.566, 145.9558),
(299400, 3, 1487.693847656, 602.388183594, 142.285293579, 1509.709, 571.029, 145.9622),
(299400, 4, 1501.390014648, 607.630859375, 142.632522583, 1512.46, 570.754, 146.4128),
(299400, 5, 1508.258056641, 609.371887207, 142.420471191, 1515.034, 569.805, 146.6658),
(299400, 6, 1512.127685547, 605.237243652, 142.580307007, 1517.564, 568.692, 147.0951),
(299400, 7, 1513.890136719, 597.853271484, 142.725402832, 1519.395, 566.686, 147.5137),
(299400, 8, 1516.566040039, 592.091125488, 143.209945679, 1520.965, 564.472, 147.9212),
(299400, 9, 1507.776733398, 583.078186035, 143.623687744, 1520.225, 561.809, 148.1013),
(299400, 10, 1498.430053711, 560.380981445, 146.064056396, 1518.497, 559.797, 148.0286),
(299400, 11, 1490.050048828, 543.054992676, 147.776763916, 1516.193, 559.713, 147.756),
(299400, 12, 1490.857543945, 548.104980469, 147.123703003, 1513.891, 561.186, 147.3652),
(299400, 13, 1511.45690918, 563.407775879, 146.957580566, 1512.164, 563.344, 146.9639),
(299400, 14, 1509.360595703, 576.466003418, 145.087585449, 1509.65, 564.167, 146.7479),
(299400, 15, 1503.9609375, 594.458251953, 143.134231567, 1507.279, 565.164, 146.4864),
(299490, 1, 1507.119995117, 713.367980957, 140.925003052, 1491, 700, 142.4481),
(299490, 2, 1498.099975586, 703.443969727, 142.04800415, 1484.465, 701.192, 142.5491),
(299490, 3, 1488.540039062, 694.111999512, 142.574005127, 1477.883, 701.941, 143.0704),
(299490, 4, 1477.810058594, 685.382019043, 143.645004272, 1471.931, 698.995, 144.5276),
(299490, 5, 1476.849975586, 671.218994141, 144.145996094, 1465.301, 698.522, 146.1527),
(299490, 6, 1479.459960938, 656.530029297, 141.610565186, 1458.72, 699.397, 146.8497),
(299490, 7, 1487.229980469, 653.123291016, 141.603683472, 1452.092, 699.869, 146.9762),
(299490, 8, 1492.051147461, 664.827636719, 142.371109009, 1448.75, 704.375, 147.0279),
(299490, 9, 1515.930053711, 674.734069824, 142.882873535, 1450.602, 709.927, 146.3375),
(299490, 10, 1531.08996582, 669.569335938, 140.688919067, 1453.336, 707.159, 146.5729),
(299490, 11, 1544.800048828, 672.300537109, 141.772003174, 1458.115, 703.506, 146.6871),
(299490, 12, 1554.020019531, 681.103515625, 141.550292969, 1464.753, 703.838, 145.8297),
(299490, 13, 1562.489990234, 695.580810547, 141.197402954, 1471.395, 704, 144.2231),
(299490, 14, 1554.270019531, 697.860656738, 141.339920044, 1478.01, 704.501, 142.9973),
(299490, 15, 1538.650024414, 695.189025879, 141.764007568, 1484.491, 705.83, 142.7656),
(299490, 16, 1521.640014648, 699.50402832, 140.059005737, 1490.796, 707.932, 142.1487),
(299490, 17, 1515.989990234, 713.736999512, 141.410995483, 1494, 703.174, 142.2255),
(299540, 1, 1574.5703125, 628.194335938, 144.619903564, 1582.3, 600.8, 149.0625),
(299540, 2, 1563.074951172, 622.197814941, 144.189682007, 1584.258, 601.67, 149.8526),
(299540, 3, 1565.763916016, 606.452819824, 145.154632568, 1586.247, 602.468, 150.7135),
(299540, 4, 1607.270019531, 615.607971191, 158.956314087, 1588.254, 603.22, 151.5398),
(299540, 5, 1621, 612.223022461, 175.494003296, 1590.26, 603.973, 152.3517),
(299540, 6, 1636.719970703, 606.239013672, 184.072006226, 1592.267, 604.725, 153.1873),
(299540, 7, 1629.780029297, 600.632019043, 179.730667114, 1594.167, 605.7, 153.9846),
(299540, 8, 1620.310058594, 598.469970703, 171.703216553, 1596.004, 606.803, 154.7818),
(299540, 9, 1610.609985352, 594.609985352, 165.918228149, 1597.842, 607.905, 155.5859),
(299540, 10, 1600.150024414, 593.046691895, 160.2081604, 1599.175, 606.433, 156.5084),
(299540, 11, 1589.050048828, 596.169006348, 155.277313232, 1600.461, 604.718, 157.3133),
(299540, 12, 1578.780029297, 594.369995117, 150.431686401, 1601, 602.755, 157.9279),
(299540, 13, 1565.989990234, 585.735595703, 147.677368164, 1601, 600.611, 158.2691),
(299540, 14, 1553.599975586, 583.224975586, 147.368774414, 1601, 598.468, 158.4448),
(299540, 15, 1541.219970703, 585.065979004, 145.234237671, 1599.596, 597.087, 157.9514),
(299540, 16, 1534.650024414, 593.184020996, 144.312271118, 1597.574, 596.843, 157.0405),
(299540, 17, 1532.33996582, 602.562988281, 144.921051025, 1595.442, 597.056, 155.8965),
(299540, 18, 1529.939941406, 613.50201416, 145.135864258, 1593.307, 597.243, 154.8433),
(299540, 19, 1528.987670898, 623.949584961, 146.26234436, 1591.168, 597.377, 154.1696),
(299540, 20, 1529.763305664, 632.771240234, 145.540237427, 1589.116, 597.649, 153.2605),
(299540, 21, 1539.286743164, 603.15234375, 142.997421265, 1588.059, 599.514, 152.1903),
(299540, 22, 1557.499633789, 610.311645508, 144.449127197, 1586.493, 600.428, 151.1883),
(299540, 23, 1556.988647461, 629.192260742, 143.580596924, 1584.356, 600.275, 150.063);

START TRANSACTION;

UPDATE `tmp_hh_home` AS `h`
INNER JOIN `creature` AS `c` ON `c`.`guid` = `h`.`guid` AND `c`.`map` = 1 AND `c`.`id` = `h`.`entry`
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `h`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `h`.`guid`
SET `h`.`ready` = 1
WHERE `c`.`position_x` BETWEEN `h`.`x0` - 0.0051 AND `h`.`x0` + 0.0051
  AND `c`.`position_y` BETWEEN `h`.`y0` - 0.0051 AND `h`.`y0` + 0.0051
  AND `c`.`position_z` BETWEEN `h`.`z0` - 0.00055 AND `h`.`z0` + 0.00055
  AND `c`.`orientation` BETWEEN `h`.`o0` - 0.000006 AND `h`.`o0` + 0.000006 AND `c`.`wander_distance` = `h`.`radius0` AND `c`.`MovementType` = `h`.`motion0`
  AND `m`.`SpawnId` IS NULL
  AND ((`h`.`path_id` = 0 AND `a`.`guid` IS NULL)
    OR (`h`.`path_id` <> 0 AND `a`.`path_id` = `h`.`path_id`
        AND NOT EXISTS (SELECT 1 FROM `creature_addon` AS `other` WHERE `other`.`path_id` = `h`.`path_id` AND `other`.`guid` <> `h`.`guid`)
        AND NOT EXISTS (SELECT 1 FROM `creature_template_addon` AS `ta` WHERE `ta`.`path_id` = `h`.`path_id`)
        AND `h`.`points` = (
            SELECT
                COUNT(*)
            FROM `waypoint_data` WHERE `id` = `h`.`path_id`)
        AND `h`.`points` = (
            SELECT
                COUNT(*)
            FROM `waypoint_data` AS `w`
            INNER JOIN `tmp_hh_route` AS `r` ON `r`.`id` = `w`.`id` AND `r`.`point` = `w`.`point`
            WHERE `w`.`id` = `h`.`path_id` AND `w`.`position_x` BETWEEN `r`.`x0` - 0.0051 AND `r`.`x0` + 0.0051
              AND `w`.`position_y` BETWEEN `r`.`y0` - 0.0051 AND `r`.`y0` + 0.0051
              AND `w`.`position_z` BETWEEN `r`.`z0` - 0.00055 AND `r`.`z0` + 0.00055
              AND `w`.`orientation` IS NULL AND `w`.`delay` = 0 AND `w`.`velocity` = 0 AND `w`.`move_type` = 0
              AND `w`.`smoothTransition` = 0 AND `w`.`action` = 0 AND `w`.`action_chance` = 100 AND `w`.`wpguid` = 0)));

UPDATE `waypoint_data` AS `w`
INNER JOIN `tmp_hh_route` AS `r` ON `r`.`id` = `w`.`id` AND `r`.`point` = `w`.`point`
INNER JOIN `tmp_hh_home` AS `h` ON `h`.`path_id` = `w`.`id`
SET `w`.`position_x` = `r`.`x1`, `w`.`position_y` = `r`.`y1`, `w`.`position_z` = `r`.`z1`
WHERE `h`.`ready` = 1;

UPDATE `creature` AS `c`
INNER JOIN `tmp_hh_home` AS `h` ON `h`.`guid` = `c`.`guid`
SET `c`.`position_x` = `h`.`x1`, `c`.`position_y` = `h`.`y1`, `c`.`position_z` = `h`.`z1`,
    `c`.`orientation` = `h`.`o1`, `c`.`wander_distance` = `h`.`radius1`, `c`.`MovementType` = `h`.`motion1`
WHERE `h`.`ready` = 1;

-- Animation tier 2 is the high byte of UNIT_FIELD_BYTES_1. Keep ground movement, melee and Screech.
-- The stationary guards use the existing hover animation. No flight flags or physical Z lift.
INSERT IGNORE INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
SELECT `guid`, 0, 0, 33554432, 1, 0, 0, NULL
FROM `tmp_hh_home`
WHERE `ready` = 1 AND `entry` = 4014;

COMMIT;

DROP TEMPORARY TABLE `tmp_hh_route`;
DROP TEMPORARY TABLE `tmp_hh_home`;

-- Meat for the Hold (254085). Keep the ordinary cooking item, both existing Courser Eyes and world loot.
-- The original local rates are 34.9757% / 35.5681%. A 60% quest roll on misses gives 73.99028% / 74.22724%.
-- These rolls share one exclusive group. The reference is the only zero-chance entry in that group.
START TRANSACTION;

SELECT (
    EXISTS (SELECT 1 FROM `quest_template` WHERE `ID` = 254085 AND `RequiredItemId1` = 5471 AND `RequiredItemCount1` = 6)
    AND EXISTS (SELECT 1 FROM `creature_questitem` WHERE `CreatureEntry` = 4018 AND `Idx` = 0 AND `ItemId` = 5585)
    AND EXISTS (SELECT 1 FROM `creature_questitem` WHERE `CreatureEntry` = 4019 AND `Idx` = 0 AND `ItemId` = 5585)
    AND EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry` = 4018 AND `Item` = 5471 AND `Chance` BETWEEN 34.9756 AND 34.9758
        AND `Reference` = 0 AND `QuestRequired` = 0 AND `LootMode` = 1 AND `GroupId` = 0 AND `MinCount` = 1 AND `MaxCount` = 1)
    AND EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry` = 4019 AND `Item` = 5471 AND `Chance` BETWEEN 35.5680 AND 35.5682
        AND `Reference` = 0 AND `QuestRequired` = 0 AND `LootMode` = 1 AND `GroupId` = 0 AND `MinCount` = 1 AND `MaxCount` = 1)
    AND NOT EXISTS (SELECT 1 FROM `creature_questitem` WHERE `CreatureEntry` IN (4018, 4019) AND (`Idx` = 1 OR `ItemId` = 5471))
    AND NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry` IN (4018, 4019) AND (`GroupId` = 1 OR `Item` = 3))
    AND NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Reference` = 254085)
    AND NOT EXISTS (SELECT 1 FROM `reference_loot_template` WHERE `Entry` = 254085 OR `Reference` = 254085)
    AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId` = 10 AND `SourceGroup` = 254085)
) INTO @hh_meat;

-- Send the second quest-item slot in the creature query response.
INSERT IGNORE INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`)
SELECT `CreatureEntry`, 1, 5471, 0
FROM `creature_questitem`
WHERE @hh_meat = 1 AND `CreatureEntry` IN (4018, 4019) AND `Idx` = 0 AND `ItemId` = 5585;

-- Gate the fallback itself. The ordinary meat roll remains unconditional.
INSERT IGNORE INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 254085, 5471, 0, 60, 1, 1, 0, 1, 1, 'Meat for the Hold - Stag Meat on a missed normal roll'
WHERE @hh_meat = 1;

INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT 10, 254085, 5471, 0, 0, 9, 0, 254085, 0, 0, 0, 0, 0, '', 'Stag Meat fallback requires Meat for the Hold in progress'
WHERE @hh_meat = 1;

UPDATE `creature_loot_template`
SET `GroupId` = 1
WHERE @hh_meat = 1 AND `Entry` IN (4018, 4019) AND `Item` = 5471 AND `Reference` = 0 AND `GroupId` = 0;

-- Reference keys 1 and 2 already select the regional world loot in group 5.
INSERT IGNORE INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `Entry`, 3, 254085, 0, 0, 1, 1, 1, 1, 'Meat for the Hold - offer quest roll only after normal meat misses'
FROM `creature_loot_template`
WHERE @hh_meat = 1 AND `Entry` IN (4018, 4019) AND `Item` = 5471 AND `Reference` = 0 AND `GroupId` = 1;

COMMIT;

-- The original five-yard grazing circle crossed the sleeping bear.
-- Keep this stag on the gentler shelf below Mishu, with the same movement and loot.
UPDATE `creature` AS `c`
INNER JOIN `creature` AS `bear` ON `bear`.`guid` = 12820002 AND `bear`.`id` = 255340 AND `bear`.`map` = 1
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `c`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `c`.`guid`
SET `c`.`position_x` = 2389.5, `c`.`position_y` = -858.75, `c`.`position_z` = 146.6652
WHERE `c`.`guid` = 34634 AND `c`.`id` = 3817 AND `c`.`map` = 1
  AND `c`.`spawnMask` = 1 AND `c`.`phaseMask` = 1
  AND `c`.`MovementType` = 1 AND `c`.`wander_distance` = 5 AND `c`.`currentwaypoint` = 0
  AND `a`.`guid` IS NULL AND `m`.`SpawnId` IS NULL
  AND ABS(`c`.`position_x` - 2391.41) < 0.0051 AND ABS(`c`.`position_y` + 880.808) < 0.00055
  AND ABS(`c`.`position_z` - 150.454) < 0.00055 AND ABS(`c`.`orientation` - 3.76321) < 0.000006
  AND ABS(`bear`.`position_x` - 2391.33) < 0.0051 AND ABS(`bear`.`position_y` + 876.639) < 0.00055
  AND ABS(`bear`.`position_z` - 149.214) < 0.00055;

-- EX creature_loot gives each chief one ordinary, ungrouped fragment per kill.
-- Check each chief independently. Leave an existing drop, custom condition or shared loot table alone.
INSERT IGNORE INTO `creature_loot_template`
    (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `c`.`lootid`, `i`.`entry`, 0, 100, 0, 1, 0, 1, 1,
    CASE `c`.`entry`
        WHEN 9462 THEN 'Rod of Ursol - Chieftain Bloodmaw - Carved Fang'
        WHEN 10738 THEN 'Rod of Ursol - High Chief Winterfall - Inscribed Claw'
    END
FROM `creature_template` AS `c`
INNER JOIN `item_template` AS `i` ON
    (`c`.`entry` = 9462 AND `c`.`name` = 'Chieftain Bloodmaw' AND `c`.`rank` = 0
        AND `c`.`minlevel` = 56 AND `c`.`maxlevel` = 56 AND `i`.`entry` = 355108 AND `i`.`name` = 'Carved Fang')
    OR (`c`.`entry` = 10738 AND `c`.`name` = 'High Chief Winterfall' AND `c`.`rank` = 1
        AND `c`.`minlevel` = 59 AND `c`.`maxlevel` = 59 AND `i`.`entry` = 355110 AND `i`.`name` = 'Inscribed Claw')
LEFT JOIN `creature_template` AS `other` ON `other`.`lootid` = `c`.`lootid` AND `other`.`entry` <> `c`.`entry`
LEFT JOIN `creature_loot_template` AS `l` ON `l`.`Entry` = `c`.`lootid` AND `l`.`Item` = `i`.`entry`
LEFT JOIN `conditions` AS `k` ON `k`.`SourceTypeOrReferenceId` = 1
    AND `k`.`SourceGroup` = `c`.`lootid` AND `k`.`SourceEntry` = `i`.`entry`
WHERE `c`.`lootid` = `c`.`entry` AND `other`.`entry` IS NULL AND `l`.`Entry` IS NULL AND `k`.`SourceGroup` IS NULL
    AND `i`.`class` = 15 AND `i`.`subclass` = 0 AND `i`.`Quality` = 1 AND `i`.`bonding` = 1
    AND `i`.`Flags` = 0 AND `i`.`FlagsExtra` = 8192 AND `i`.`startquest` = 0
    AND `i`.`maxcount` = 0 AND `i`.`stackable` = 1
    AND NOT EXISTS (SELECT 1 FROM `reference_loot_template` AS `r` WHERE `r`.`Item` = `i`.`entry`);

-- Spell 364443 looks up 378882 for its mount display. The archived creature has one model, 141655.
-- The Ashenvale bear already supplies its model info. Do not replace an occupied entry or create a spawn.
START TRANSACTION;

SELECT (
    EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 559205 AND `name` = 'Mishu'
        AND `spellid_1` = 55884 AND `spellid_2` = 364443 AND `spelltrigger_2` = 6)
    AND EXISTS (SELECT 1 FROM `creature_model_info` WHERE `DisplayID` = 141655 AND `DisplayID_Other_Gender` = 0)
    AND NOT EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 378882)
    AND NOT EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 378882)
    AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id` = 378882)
) INTO @mishu_mount_ready;

INSERT IGNORE INTO `creature_template`
    (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `unit_class`, `type`, `BaseAttackTime`, `RangeAttackTime`, `VerifiedBuild`)
SELECT 378882, 'Mishu', 1, 1, 35, 1, 12, 2000, 2000, 0 WHERE @mishu_mount_ready;

INSERT IGNORE INTO `creature_template_model`
    (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 378882, 0, 141655, 1, 1, 0 WHERE @mishu_mount_ready;

COMMIT;

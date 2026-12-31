-- Dyani Stonehoof, Arathi Highlands. The companion quest migration owns the quests, rewards, texts and POIs.
-- SuperTrack 8516 locates Dyani on the rise north of Refuge Pointe. Use the terrain under the marker.
-- The WDB gives her female tauren display and modifiers. The objective entry is an unspawned credit.
INSERT INTO `creature_template` (`entry`, `name`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`, `AIName`,
  `MovementType`, `HealthModifier`, `ManaModifier`, `movementId`, `flags_extra`) VALUES
(131174, 'Dyani Stonehoof', 184330, 34, 34, 35, 3, 2000, 2000, 1, 770, 2048, 7, 134217728, 'SmartAI', 0, 1.8165, 1, 999, 66),
(131175, 'Drink the Sapta', 0, 1, 1, 35, 0, 2000, 2000, 1, 33555202, 2048, 10, 0, 'NullCreatureAI', 0, 1, 1, 0, 194),
(1843301, 'Spirit of Earth', 0, 34, 34, 35, 0, 2000, 2000, 1, 33555202, 2048, 4, 0, 'NullCreatureAI', 2, 1, 1, 0, 66),
(1843302, 'Spirit of Air', 0, 34, 34, 35, 0, 2000, 2000, 1, 33555202, 2048, 4, 0, 'NullCreatureAI', 2, 1, 1, 0, 66),
(1843303, 'Spirit of Fire', 0, 34, 34, 35, 0, 2000, 2000, 1, 33555202, 2048, 4, 0, 'NullCreatureAI', 2, 1, 1, 0, 66),
(1843304, 'Spirit of Water', 0, 34, 34, 35, 0, 2000, 2000, 1, 33555202, 2048, 4, 0, 'NullCreatureAI', 2, 1, 1, 0, 66)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `gossip_menu_id` = VALUES(`gossip_menu_id`),
  `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`),
  `npcflag` = VALUES(`npcflag`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
  `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`),
  `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`),
  `type_flags` = VALUES(`type_flags`), `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`),
  `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
  `movementId` = VALUES(`movementId`), `flags_extra` = VALUES(`flags_extra`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (131174, 131175, 1843301, 1843302, 1843303, 1843304) AND `Idx` = 0;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
  `VerifiedBuild`) VALUES
(131174, 0, 4605, 1, 1, 0),
(131175, 0, 11686, 1, 1, 0),
(1843301, 0, 9587, 0.91, 1, 0),
(1843302, 0, 5490, 0.66, 1, 0),
(1843303, 0, 2172, 0.9, 1, 0),
(1843304, 0, 5561, 0.82, 1, 0);

DELETE FROM `creature_queststarter` WHERE `id` = 131174 AND `quest` IN (254104, 254105);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(131174, 254104),
(131174, 254105);

DELETE FROM `creature_questender` WHERE `id` = 131174 AND `quest` IN (254104, 254105);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(131174, 254104),
(131174, 254105);

-- A restrained brewing spot. All three objects are stock decorative models, pitched to the hill.
DELETE FROM `gameobject` WHERE `guid` IN (12833001, 12833002, 12833003) AND `id` IN (180414, 188346, 184858);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`,
  `Comment`) VALUES
(12833001, 180414, 0, 1, 1, -1003.63, -2457.59, 55.618397, 2.199115, 0.018012, 0.047338, 0.889738, 0.453652, 90, 100, 1, 'Dyani Stonehoof - Brewing fire'),
(12833002, 188346, 0, 1, 1, -1000.44, -2461.01, 55.423339, 1.815142, 0.036542, 0.026171, 0.787551, 0.614608, 90, 100, 1, 'Dyani Stonehoof - Tauren rug'),
(12833003, 184858, 0, 1, 1, -1000.19, -2461.82, 55.437862, 4.310963, 0.033852, -0.024782, 0.833468, -0.550973, 90, 100, 1, 'Dyani Stonehoof - Herb sack');

-- The vision uses each Circle's Exile appearance. The spirits are non-interactive, have no loot and
-- follow separate contours. The quest and Sapta Sight checks below restrict them to the drinker.
DELETE FROM `waypoint_data` WHERE `id` IN (1843301, 1843302, 1843303, 1843304);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
  `delay`, `smoothTransition`, `move_type`) VALUES
(1843301, 1, -1003.51, -2451.73, 55.091, NULL, 2.72, 0, 1, 1),
(1843301, 2, -1005.41, -2449.23, 54.943, NULL, 2.72, 0, 1, 1),
(1843301, 3, -1006.81, -2445.53, 54.517, NULL, 2.72, 0, 1, 1),
(1843301, 4, -1006.91, -2442.13, 53.952, NULL, 2.72, 0, 1, 1),
(1843301, 5, -1005.51, -2440.43, 53.476, NULL, 2.72, 0, 1, 1),
(1843301, 6, -1002.91, -2441.83, 53.383, NULL, 2.72, 0, 1, 1),
(1843301, 7, -1001.41, -2445.13, 53.889, NULL, 2.72, 0, 1, 1),
(1843301, 8, -1001.01, -2448.63, 54.486, NULL, 2.72, 0, 1, 1),
(1843301, 9, -1001.81, -2451.43, 54.946, NULL, 2.72, 0, 1, 1),
(1843302, 1, -1005.91, -2470.43, 55.865, NULL, 3.87, 0, 1, 1),
(1843302, 2, -1006.71, -2474.13, 55.868, NULL, 3.87, 0, 1, 1),
(1843302, 3, -1005.91, -2477.13, 55.616, NULL, 3.87, 0, 1, 1),
(1843302, 4, -1003.91, -2478.63, 55.19, NULL, 3.87, 0, 1, 1),
(1843302, 5, -1001.51, -2477.43, 54.778, NULL, 3.87, 0, 1, 1),
(1843302, 6, -1000.21, -2474.63, 54.664, NULL, 3.87, 0, 1, 1),
(1843302, 7, -1000.21, -2470.33, 54.931, NULL, 3.87, 0, 1, 1),
(1843302, 8, -1001.51, -2466.53, 55.37, NULL, 3.87, 0, 1, 1),
(1843302, 9, -1002.91, -2465.73, 55.595, NULL, 3.87, 0, 1, 1),
(1843302, 10, -1004.41, -2467.13, 55.762, NULL, 3.87, 0, 1, 1),
(1843303, 1, -994.01, -2456.83, 55.143, NULL, 3.55, 0, 1, 1),
(1843303, 2, -992.51, -2458.23, 55.17, NULL, 3.55, 0, 1, 1),
(1843303, 3, -990.31, -2457.33, 55.127, NULL, 3.55, 0, 1, 1),
(1843303, 4, -989.61, -2454.43, 55.001, NULL, 3.55, 0, 1, 1),
(1843303, 5, -990.41, -2450.83, 54.6, NULL, 3.55, 0, 1, 1),
(1843303, 6, -992.21, -2447.13, 53.932, NULL, 3.55, 0, 1, 1),
(1843303, 7, -994.41, -2445.23, 53.562, NULL, 3.55, 0, 1, 1),
(1843303, 8, -995.91, -2445.73, 53.713, NULL, 3.55, 0, 1, 1),
(1843303, 9, -996.21, -2448.53, 54.27, NULL, 3.55, 0, 1, 1),
(1843303, 10, -995.51, -2452.93, 54.893, NULL, 3.55, 0, 1, 1),
(1843304, 1, -991.41, -2468.03, 54.224, NULL, 3.26, 0, 1, 1),
(1843304, 2, -993.11, -2471.43, 53.891, NULL, 3.26, 0, 1, 1),
(1843304, 3, -995.31, -2472.83, 53.971, NULL, 3.26, 0, 1, 1),
(1843304, 4, -996.61, -2471.53, 54.295, NULL, 3.26, 0, 1, 1),
(1843304, 5, -996.01, -2468.33, 54.527, NULL, 3.26, 0, 1, 1),
(1843304, 6, -994.81, -2464.33, 54.849, NULL, 3.26, 0, 1, 1),
(1843304, 7, -992.71, -2461.83, 54.997, NULL, 3.26, 0, 1, 1),
(1843304, 8, -990.71, -2461.93, 54.944, NULL, 3.26, 0, 1, 1),
(1843304, 9, -990.51, -2464.63, 54.651, NULL, 3.26, 0, 1, 1);

DELETE FROM `creature` WHERE `guid` BETWEEN 12833000 AND 12833004 AND `id` IN (131174, 1843301, 1843302, 1843303, 1843304);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `curhealth`, `curmana`, `MovementType`,
  `Comment`) VALUES
(12833000, 131174, 0, 1, 1, 0, -1002.61, -2459.93, 55.606, 3.54, 90, 0, 1, 0, 0, 'Dyani Stonehoof - Arathi Highlands'),
(12833001, 1843301, 0, 1, 1, 0, -1001.81, -2451.43, 54.946, 3.316265, 90, 0, 1, 0, 2, 'Embracing the Elementals - Spirit of Earth'),
(12833002, 1843302, 0, 1, 1, 0, -1004.41, -2467.13, 55.762, 4.285761, 90, 0, 1, 0, 2, 'Embracing the Elementals - Spirit of Air'),
(12833003, 1843303, 0, 1, 1, 0, -995.51, -2452.93, 54.893, 5.079563, 90, 0, 1, 0, 2, 'Embracing the Elementals - Spirit of Fire'),
(12833004, 1843304, 0, 1, 1, 0, -990.51, -2464.63, 54.651, 4.453618, 90, 0, 1, 0, 2, 'Embracing the Elementals - Spirit of Water');

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 12833001 AND 12833004 AND `path_id` IN (1843301, 1843302, 1843303, 1843304);
INSERT INTO `creature_addon` (`guid`, `path_id`, `bytes2`, `auras`) VALUES
(12833001, 1843301, 1, '8203'),
(12833002, 1843302, 1, '8203'),
(12833003, 1843303, 1, '8203'),
(12833004, 1843304, 1, '8203');

-- The four Circles already have 56 Exiles. Retain their unusual drops, spells, spawn points and stock quests.
-- The 75 percent bracer rate follows the Burning Exile's existing quest drop 1305.
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN ((2592, 487292), (2762, 487293), (2760, 487294), (2761, 487295));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
  `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(2592, 487292, 0, 75, 1, 1, 0, 1, 1, 'Rumbling Exile - Crumbling Bracer'),
(2762, 487293, 0, 75, 1, 1, 0, 1, 1, 'Thundering Exile - Crackling Bracer'),
(2760, 487294, 0, 75, 1, 1, 0, 1, 1, 'Burning Exile - Smoldering Bracer'),
(2761, 487295, 0, 75, 1, 1, 0, 1, 1, 'Cresting Exile - Dripping Bracer');

-- The cached objective supplies the gossip label. Use a hidden personal credit spell, following 9978014.
-- SmartAI action 33 would complete the drink for nearby party members. A self-cast avoids shared state.
DELETE FROM `spell_dbc` WHERE `ID` = 1843308;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`,
  `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1843308, 384, 1, 1, -1, 90, 1, 131175, 1, 'Drink the Sapta', 16712190);

DELETE FROM `gossip_menu` WHERE `MenuID` = 184330 AND `TextID` = 68;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184330, 68);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 184330 AND `OptionID` = 1;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`,
  `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`) VALUES
(184330, 1, 0, 'Drink the Sapta', 1, 1, 0, 0, 0, 0, '');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 184330 AND `SourceEntry` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 131174 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 0 AND `SourceEntry` IN (1843301, 1843302, 1843303, 1843304) AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `Comment`) VALUES
(15, 184330, 1, 0, 0, 9, 0, 254105, 0, 0, 0, 'Dyani Stonehoof - Offer Sapta for the unfinished vision'),
(22, 1, 131174, 0, 0, 9, 0, 254105, 0, 0, 0, 'Dyani Stonehoof - Check the drinker again on selection'),
(30, 0, 1843301, 0, 0, 1, 0, 33019, 0, 0, 0, 'Spirit of Earth - Require Sapta Sight'),
(30, 0, 1843301, 0, 0, 47, 0, 254105, 2, 0, 0, 'Spirit of Earth - Only between drinking and turning in the quest'),
(30, 0, 1843302, 0, 0, 1, 0, 33019, 0, 0, 0, 'Spirit of Air - Require Sapta Sight'),
(30, 0, 1843302, 0, 0, 47, 0, 254105, 2, 0, 0, 'Spirit of Air - Only between drinking and turning in the quest'),
(30, 0, 1843303, 0, 0, 1, 0, 33019, 0, 0, 0, 'Spirit of Fire - Require Sapta Sight'),
(30, 0, 1843303, 0, 0, 47, 0, 254105, 2, 0, 0, 'Spirit of Fire - Only between drinking and turning in the quest'),
(30, 0, 1843304, 0, 0, 1, 0, 33019, 0, 0, 0, 'Spirit of Water - Require Sapta Sight'),
(30, 0, 1843304, 0, 0, 47, 0, 254105, 2, 0, 0, 'Spirit of Water - Only between drinking and turning in the quest');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 131174 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
  `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
  `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
  `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
  `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(131174, 0, 0, 1, 62, 0, 100, 0, 184330, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dyani Stonehoof - Sapta selected - Close gossip'),
(131174, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 5, 432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dyani Stonehoof - Linked - Pass the drink'),
(131174, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 5, 7, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dyani Stonehoof - Linked - Drink'),
(131174, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843308, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dyani Stonehoof - Linked - Credit the drinker alone'),
(131174, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 33019, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dyani Stonehoof - Linked - Grant one minute of Sapta Sight'),
(131174, 0, 5, 0, 20, 0, 100, 0, 254105, 0, 0, 0, 0, 0, 28, 33019, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dyani Stonehoof - On reward - End the vision');

-- Stromgarde Keep, Arathi Highlands. The companion migration owns quest data and POIs.
-- Use the existing prince, crypt caretaker, Nials, Varian, patrols and original ogres.
-- Neither the Horde sigil line nor existing trainer, trade and transport services are replaced.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` = 2607;
UPDATE `creature_template` SET `npcflag` = `npcflag` | 3, `gossip_menu_id` = 1843411 WHERE `entry` = 2782 AND `gossip_menu_id` IN (0, 1843411);

-- The apparition and the challenge use the same costume. Separate entries keep a challenger
-- from turning another player's quest giver hostile. The second Stephana is a personal fallen pose.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`,
  `npcflag`, `rank`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`,
  `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HealthModifier`, `ManaModifier`,
  `movementId`, `flags_extra`) VALUES
(255344, 'Innkeeper Sindony', 'Innkeeper', 184340, 36, 36, 35, 3, 0, 2000, 2000, 8, 770, 2048, 7, 134217728, 0, 0, 0, 'SmartAI', 0, 2.05, 1.0, 999, 66),
(255347, 'Smith Galwell', 'Blacksmithing Trainer', 0, 36, 36, 35, 0, 0, 2000, 2000, 1, 770, 2048, 7, 134217728, 0, 0, 0, '', 0, 1.02, 1.0, 999, 66),
(255380, 'Eldridge', '', 0, 36, 36, 87, 0, 0, 2000, 2000, 4, 0, 2048, 7, 0, 255380, 40, 234, 'SmartAI', 2, 1.12, 1.0, 999, 0),
(255381, 'Esdras Malyns', '', 0, 37, 37, 35, 2, 1, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 3.8, 1.0, 999, 66),
(255382, 'Stephana Fryth', 'Stromgarde Soldier', 184341, 37, 37, 35, 1, 1, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 4.05, 1.0, 999, 66),
(1843401, 'Stephana Fryth', 'Stromgarde Soldier', 0, 37, 37, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'NullCreatureAI', 0, 4.05, 1.0, 999, 66),
(255383, 'Voice From the Shadows', '', 0, 37, 37, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 999, 66),
(255384, 'Voice From the Shadows', '', 0, 37, 37, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 999, 66),
(255385, 'Voice From the Shadows', '', 0, 37, 37, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 999, 66),
(255386, 'Voice From the Shadows', '', 0, 37, 37, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 999, 66),
(255387, 'Voice From the Shadows', '', 0, 40, 40, 35, 2, 1, 2000, 2000, 8, 770, 2048, 7, 0, 0, 0, 0, '', 0, 15.0, 20.0, 999, 66),
(1843400, 'Queen Sybell', 'Mad Queen of Strom', 0, 40, 40, 35, 2, 1, 2000, 2000, 8, 770, 2048, 7, 0, 0, 0, 0, '', 0, 15.0, 20.0, 999, 66),
(255388, 'Queen Sybell', 'Mad Queen of Strom', 0, 40, 40, 7, 0, 1, 2000, 2000, 8, 0, 2048, 7, 0, 255388, 192, 847, 'SmartAI', 0, 15.0, 20.0, 999, 0),
(255389, 'Stromgarde Troll Hunter', '', 0, 37, 37, 35, 0, 1, 2000, 2000, 2, 33555202, 2048, 7, 0, 0, 0, 0, 'NullCreatureAI', 0, 4.05, 1.0, 999, 66),
(255390, 'Stromgarde Defender', '', 0, 37, 37, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'NullCreatureAI', 0, 3.8, 1.0, 999, 66),
(255391, 'Esdras Malyns', '', 0, 37, 37, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'NullCreatureAI', 0, 3.8, 1.0, 999, 66),
(255392, 'Stromgarde Vindicator', '', 0, 38, 38, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'NullCreatureAI', 0, 3.99, 1.0, 999, 66),
(255393, 'Prince Galen Trollbane', '', 0, 44, 44, 35, 0, 1, 2000, 2000, 2, 33555202, 2048, 7, 0, 0, 0, 0, 'NullCreatureAI', 0, 4.01, 1.0, 999, 66),
(255394, 'Caretaker Nevlin', 'Caretaker of the Crown', 0, 41, 41, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'NullCreatureAI', 0, 3.81, 1.0, 999, 66),
(255395, 'Caretaker Weston', 'Caretaker of the Ring', 0, 41, 41, 35, 0, 1, 2000, 2000, 1, 33555202, 2048, 7, 0, 0, 0, 0, 'NullCreatureAI', 0, 3.81, 1.0, 999, 66),
(255396, 'Caretaker Alaric', 'Caretaker of the Chalice', 0, 41, 41, 35, 0, 1, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 3.56, 1.0, 999, 66),
(255399, 'Wynefrede Marten', 'Orphanage Matron', 184342, 35, 35, 35, 1, 0, 2000, 2000, 1, 770, 2048, 7, 134217728, 0, 0, 0, '', 0, 1.1, 1.0, 999, 66),
(255400, 'Myrna', '', 0, 1, 1, 35, 0, 0, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 1.056, 1.0, 999, 66),
(255401, 'Sidney', '', 0, 1, 1, 35, 0, 0, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 1.056, 1.0, 999, 66),
(255402, 'Ellyn Sindony', '', 0, 1, 1, 35, 0, 0, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 1.056, 1.0, 999, 66),
(255403, 'Gabriell', '', 0, 1, 1, 35, 0, 0, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 1.056, 1.0, 999, 66),
(255404, 'Kaiden', '', 0, 1, 1, 35, 0, 0, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 1.056, 1.0, 999, 66),
(255405, 'Elisha', '', 0, 1, 1, 35, 0, 0, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 1.056, 1.0, 999, 66),
(255406, 'Wynefrede Marten', 'Orphanage Matron', 184343, 35, 35, 35, 1, 0, 2000, 2000, 1, 770, 2048, 7, 134217728, 0, 0, 0, 'SmartAI', 0, 1.1, 1.0, 999, 66),
(255407, 'Sergeant Kerrisk', '', 184344, 38, 38, 35, 1, 1, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 3.99, 1.0, 999, 66),
(255408, 'Sergeant Kerrisk', '', 184345, 38, 38, 35, 1, 1, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 3.99, 1.0, 999, 66),
(255409, 'Subdued Hammerfall Grunt', '', 184346, 35, 35, 35, 1, 0, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 1.128, 1.0, 999, 66),
(255410, 'Subdued Hammerfall Grunt', '', 184347, 35, 35, 35, 1, 0, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 1.128, 1.0, 999, 66),
(255411, 'Zengu', '', 0, 38, 38, 7, 0, 0, 2000, 2000, 1, 0, 2048, 7, 0, 255411, 43, 262, 'SmartAI', 0, 4.2, 1.0, 999, 0),
(255412, 'Gnoll Mercenary', 'Employed by Zengu', 0, 36, 36, 7, 0, 0, 2000, 2000, 1, 0, 2048, 7, 0, 255412, 37, 245, 'SmartAI', 0, 1.02, 1.0, 999, 0),
(255413, 'Lieutenant Valorcall', '', 0, 38, 38, 35, 2, 1, 2000, 2000, 2, 770, 2048, 7, 0, 0, 0, 0, '', 0, 6.125, 1.5, 999, 66),
(255414, 'Lionel Valorcall', 'Lord Regent of Stromgarde', 184348, 38, 38, 35, 3, 1, 2000, 2000, 2, 770, 2048, 7, 0, 0, 0, 0, 'SmartAI', 0, 6.125, 1.5, 999, 66),
(255415, 'Caretaker Alaric', 'Caretaker of the Chalice', 184349, 41, 41, 35, 3, 1, 2000, 2000, 1, 770, 2048, 7, 0, 0, 0, 0, '', 0, 3.56, 1.0, 999, 66),
(255416, 'Smith Galwell', 'Blacksmithing Trainer', 1843410, 36, 36, 35, 1, 0, 2000, 2000, 1, 770, 2048, 7, 134217728, 0, 0, 0, 'SmartAI', 0, 1.02, 1.0, 999, 66),
(764784, 'Syndicate Wraithweaver', '', 0, 37, 37, 87, 0, 1, 2000, 2000, 8, 0, 2048, 7, 1, 764784, 180, 774, 'SmartAI', 0, 2.0, 6.0, 999, 0),
(764840, 'Thalanis the Mad', '', 0, 37, 37, 87, 0, 1, 2000, 2000, 8, 0, 2048, 7, 0, 764840, 192, 847, 'SmartAI', 0, 3.5, 1.0, 999, 0),
(255419, 'Shadow of Old', '', 0, 40, 40, 14, 0, 3, 2000, 2000, 1, 33555202, 2048, 10, 72, 0, 0, 0, '', 0, 4.0, 1.0, 999, 66)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`),
  `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
  `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`),
  `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`),
  `MovementType` = VALUES(`MovementType`), `HealthModifier` = VALUES(`HealthModifier`),
  `ManaModifier` = VALUES(`ManaModifier`), `movementId` = VALUES(`movementId`),
  `flags_extra` = VALUES(`flags_extra`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (255344, 255347, 255380, 255381, 255382, 255383, 255384, 255385, 255386, 255387, 255388, 255389, 255390, 255391, 255392, 255393, 255394, 255395, 255396, 255399, 255400, 255401, 255402, 255403, 255404, 255405, 255406, 255407, 255408, 255409, 255410, 255411, 255412, 255413, 255414, 255415, 255416, 255419, 764784, 764840, 1843400, 1843401) AND `Idx` = 0;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
  `VerifiedBuild`) VALUES
(255344, 0, 50, 1, 1, 0),
(255347, 0, 49, 1, 1, 0),
(255380, 0, 49, 1, 1, 0),
(255381, 0, 49, 1, 1, 0),
(255382, 0, 50, 1, 1, 0),
(1843401, 0, 50, 1, 1, 0),
(255383, 0, 4629, 1, 1, 0),
(255384, 0, 4629, 1, 1, 0),
(255385, 0, 4629, 1, 1, 0),
(255386, 0, 4629, 1, 1, 0),
(255387, 0, 50, 1, 1, 0),
(1843400, 0, 50, 1, 1, 0),
(255388, 0, 50, 1, 1, 0),
(255389, 0, 4139, 1, 1, 0),
(255390, 0, 4137, 1, 1, 0),
(255391, 0, 49, 1, 1, 0),
(255392, 0, 4143, 1, 1, 0),
(255393, 0, 1364, 1, 1, 0),
(255394, 0, 2435, 1, 1, 0),
(255395, 0, 2436, 1, 1, 0),
(255396, 0, 2434, 1, 1, 0),
(255399, 0, 50, 1, 1, 0),
(255400, 0, 76551, 1, 1, 0),
(255401, 0, 257, 1, 1, 0),
(255402, 0, 344, 1, 1, 0),
(255403, 0, 77047, 1, 1, 0),
(255404, 0, 251, 1, 1, 0),
(255405, 0, 262, 1, 1, 0),
(255406, 0, 50, 1, 1, 0),
(255407, 0, 49, 1, 1, 0),
(255408, 0, 49, 1, 1, 0),
(255409, 0, 4032, 1, 1, 0),
(255410, 0, 4032, 1, 1, 0),
(255411, 0, 4013, 1, 1, 0),
(255412, 0, 10852, 1, 1, 0),
(255413, 0, 4141, 1, 1, 0),
(255414, 0, 4141, 1, 1, 0),
(255415, 0, 2434, 1, 1, 0),
(255416, 0, 49, 1, 1, 0),
(764784, 0, 50, 1, 1, 0),
(764840, 0, 50, 1, 1, 0),
(255419, 0, 254030, 1, 1, 0);

-- Use the bounds of the other four children and of the shadow apparitions.
-- Preserve any model metadata supplied independently.
INSERT IGNORE INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`) VALUES
(76551, 1, 1, 1),
(77047, 1, 1, 0),
(254030, 1, 1, 2);

DELETE FROM `creature_template_movement` WHERE `CreatureId` = 255419;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES
(255419, 0, 0, 1, 1);

DELETE FROM `creature_template_addon` WHERE `entry` IN (255409, 255410);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `emote`) VALUES
(255409, 8, 0, 0),
(255410, 8, 0, 0);

-- Original custom displays have no local records. Pair the local human base models with reviewed
-- outfits from the Stromgarde garrison, Syndicate and townsfolk. Preserve matching looks across stages.
DELETE FROM `creature_display_preset` WHERE `entry` IN (255344, 255347, 255380, 255381, 255382, 255387, 255388, 255391, 255399, 255406, 255407, 255408, 255416, 764784, 764840, 1843400, 1843401) AND `display_id` IN (49, 50);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`,
  `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`,
  `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(255344, 50, 1, 1, 8, 2, 7, 10, 5, 0, 0, 0, 0, 16478, 0, 5065, 3556, 4455, 0, 0, 0, 0),
(255347, 49, 1, 0, 1, 6, 7, 2, 6, 3, 0, 0, 0, 7892, 7777, 5922, 5747, 5675, 0, 5924, 0, 0),
(255380, 49, 1, 0, 4, 3, 5, 11, 2, 0, 0, 12044, 1170, 147281, 148667, 150364, 1203, 154522, 0, 156977, 19482, 0),
(255381, 49, 1, 0, 1, 4, 1, 6, 2, 0, 0, 0, 145982, 147317, 148684, 150390, 8705, 154551, 0, 157010, 0, 158411),
(255382, 50, 1, 1, 1, 2, 5, 1, 3, 0, 0, 0, 0, 147317, 148684, 150390, 8705, 154551, 0, 0, 0, 158411),
(1843401, 50, 1, 1, 1, 2, 5, 1, 3, 0, 0, 0, 0, 147317, 148684, 150390, 8705, 154551, 0, 0, 0, 158411),
(255387, 50, 1, 1, 8, 3, 14, 2, 0, 0, 0, 18573, 145975, 0, 23013, 0, 152948, 4455, 0, 0, 0, 0),
(1843400, 50, 1, 1, 8, 3, 14, 2, 0, 0, 0, 18573, 145975, 0, 23013, 0, 152948, 4455, 0, 0, 0, 0),
(255388, 50, 1, 1, 8, 3, 14, 2, 0, 0, 0, 18573, 145975, 0, 23013, 0, 152948, 4455, 0, 0, 0, 0),
(255391, 49, 1, 0, 1, 4, 1, 6, 2, 0, 0, 0, 145982, 147317, 148684, 150390, 8705, 154551, 0, 157010, 0, 158411),
(255399, 50, 1, 1, 1, 4, 11, 12, 9, 0, 0, 0, 0, 3555, 14770, 5065, 3556, 4455, 0, 0, 0, 0),
(255406, 50, 1, 1, 1, 4, 11, 12, 9, 0, 0, 0, 0, 3555, 14770, 5065, 3556, 4455, 0, 0, 0, 0),
(255407, 49, 1, 0, 1, 4, 8, 7, 3, 7, 0, 0, 145985, 0, 147320, 150393, 8743, 154554, 0, 157013, 0, 158414),
(255408, 49, 1, 0, 1, 4, 8, 7, 3, 7, 0, 0, 145985, 0, 147320, 150393, 8743, 154554, 0, 157013, 0, 158414),
(255416, 49, 1, 0, 1, 6, 7, 2, 6, 3, 0, 0, 0, 7892, 7777, 5922, 5747, 5675, 0, 5924, 0, 0),
(764784, 50, 1, 1, 9, 0, 14, 3, 0, 0, 0, 145049, 145976, 0, 147301, 150379, 6199, 6965, 0, 156995, 0, 0),
(764840, 50, 1, 1, 8, 6, 0, 5, 4, 0, 0, 0, 145975, 0, 8363, 150374, 6213, 154531, 0, 156989, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (255347, 255380, 255387, 255388, 255389, 255390, 255392, 255393, 255394, 255395, 255396, 255407, 255408, 255409, 255410, 255411, 255412, 255413, 255414, 255415, 255416, 764784, 764840, 1843400) AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(255347, 1, 1903, 0, 0, 0),
(255380, 1, 1897, 0, 0, 0),
(255387, 1, 355165, 0, 0, 0),
(1843400, 1, 355165, 0, 0, 0),
(255388, 1, 355165, 0, 0, 0),
(255389, 1, 1909, 2081, 0, 0),
(255390, 1, 2178, 6434, 0, 0),
(255392, 1, 2557, 0, 0, 0),
(255393, 1, 2178, 13814, 0, 0),
(255394, 1, 1906, 0, 0, 0),
(255395, 1, 0, 13610, 0, 0),
(255396, 1, 1906, 0, 0, 0),
(255407, 1, 2178, 6434, 0, 0),
(255408, 1, 2178, 6434, 0, 0),
(255409, 1, 10612, 0, 0, 0),
(255410, 1, 10612, 0, 0, 0),
(255411, 1, 2023, 0, 0, 0),
(255412, 1, 1909, 0, 0, 0),
(255413, 1, 12934, 6434, 0, 0),
(255414, 1, 12934, 6434, 0, 0),
(255415, 1, 1906, 0, 0, 0),
(255416, 1, 1903, 0, 0, 0),
(764784, 1, 2559, 0, 0, 0),
(764840, 1, 2177, 0, 0, 0);

DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((2700, 255108), (2782, 255084), (255344, 255085), (255381, 255086), (2607, 255087), (2782, 255088), (2607, 255089), (255387, 255090), (255415, 255091), (255415, 255092), (255415, 255093), (255413, 255094), (1843400, 255095), (255414, 255096));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(2700, 255108),
(2782, 255084),
(255344, 255085),
(255381, 255086),
(2607, 255087),
(2782, 255088),
(2607, 255089),
(255387, 255090),
(255415, 255091),
(255415, 255092),
(255415, 255093),
(255413, 255094),
(1843400, 255095),
(255414, 255096);

DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((2607, 255108), (2782, 255084), (255344, 255085), (255381, 255086), (2607, 255087), (2607, 255088), (255387, 255089), (255415, 255090), (255415, 255091), (255415, 255092), (255413, 255093), (1843400, 255094), (255415, 255095), (29611, 255096));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(2607, 255108),
(2782, 255084),
(255344, 255085),
(255381, 255086),
(2607, 255087),
(2607, 255088),
(255387, 255089),
(255415, 255090),
(255415, 255091),
(255415, 255092),
(255413, 255093),
(1843400, 255094),
(255415, 255095),
(29611, 255096);

-- Eldridge follows the recorded Northfold road samples in both directions.
-- Lionel follows a separate walking escort from the dais, through the garden arches, down to the crypt.
DELETE FROM `waypoint_data` WHERE `id` = 1843401;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
  `delay`, `smoothTransition`, `move_type`) VALUES
(1843401, 1, -766.634, -1912.98, 42.493, NULL, 2.25, 6500, 1, 0),
(1843401, 2, -766.622, -1908.305, 42.349, NULL, 2.25, 0, 1, 0),
(1843401, 3, -766.6, -1899.2, 42.525, NULL, 2.25, 0, 1, 0),
(1843401, 4, -759.4, -1895.6, 43.42, NULL, 2.25, 0, 1, 0),
(1843401, 5, -754.207, -1896.898, 44.133, NULL, 2.25, 0, 1, 0),
(1843401, 6, -745.0, -1899.2, 45.846, NULL, 2.25, 0, 1, 0),
(1843401, 7, -737.471, -1901.459, 47.25, NULL, 2.25, 0, 1, 0),
(1843401, 8, -733.0, -1902.8, 47.686, NULL, 2.25, 0, 1, 0),
(1843401, 9, -723.4, -1899.2, 47.58, NULL, 2.25, 2500, 1, 0),
(1843401, 10, -716.693, -1894.17, 47.418, NULL, 2.25, 0, 1, 0),
(1843401, 11, -709.0, -1888.4, 48.823, NULL, 2.25, 0, 1, 0),
(1843401, 12, -704.2, -1881.2, 50.16, NULL, 2.25, 0, 1, 0),
(1843401, 13, -700.086, -1875.029, 50.989, NULL, 2.25, 0, 1, 0),
(1843401, 14, -694.6, -1866.8, 51.508, NULL, 2.25, 0, 1, 0),
(1843401, 15, -701.055, -1874.062, 51.045, NULL, 2.25, 0, 1, 0),
(1843401, 16, -704.2, -1877.6, 50.567, NULL, 2.25, 0, 1, 0),
(1843401, 17, -715.854, -1892.584, 47.551, NULL, 2.25, 2500, 1, 0),
(1843401, 18, -717.67, -1894.919, 47.36, NULL, 2.25, 0, 1, 0),
(1843401, 19, -721.0, -1899.2, 47.571, NULL, 2.25, 0, 1, 0),
(1843401, 20, -733.0, -1902.8, 47.686, NULL, 2.25, 0, 1, 0),
(1843401, 21, -737.471, -1901.459, 47.25, NULL, 2.25, 0, 1, 0),
(1843401, 22, -745.0, -1899.2, 45.846, NULL, 2.25, 0, 1, 0),
(1843401, 23, -754.207, -1896.898, 44.133, NULL, 2.25, 0, 1, 0),
(1843401, 24, -759.4, -1895.6, 43.42, NULL, 2.25, 0, 1, 0),
(1843401, 25, -766.6, -1899.2, 42.525, NULL, 2.25, 0, 1, 0),
(1843401, 26, -766.622, -1908.305, 42.349, NULL, 2.25, 0, 1, 0),
(1843401, 27, -766.634, -1912.98, 42.493, NULL, 2.25, 0, 1, 0),
(1843401, 28, -764.2, -1924.4, 43.162, NULL, 2.25, 0, 1, 0);

DELETE FROM `waypoints` WHERE `entry` = 1843402;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`,
  `point_comment`) VALUES
(1843402, 1, -1528.3, -1887.5, 70.272, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 2, -1528.3, -1886.65, 69.919, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 3, -1528.3, -1886.438, 69.61, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 4, -1528.3, -1885.8, 69.61, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 5, -1528.3, -1862.0, 69.623, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 6, -1528.3, -1859.9, 69.574, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 7, -1528.385, -1856.16, 67.829, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 8, -1528.4, -1855.5, 67.768, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 9, -1529.5, -1853.5, 67.643, NULL, 0, 'Lionel Valorcall - Throne room'),
(1843402, 10, -1532.4, -1852.3, 67.746, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 11, -1537.344, -1852.522, 67.702, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 12, -1541.3, -1852.7, 67.228, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 13, -1545.8, -1855.8, 67.017, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 14, -1547.5, -1860.4, 67.154, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 15, -1549.1, -1864.8, 67.404, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 16, -1549.2, -1878.5, 67.648, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 17, -1549.346, -1891.104, 67.534, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 18, -1549.4, -1895.8, 67.836, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 19, -1549.6, -1908.0, 67.727, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 20, -1549.6, -1915.297, 68.084, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 21, -1549.6, -1915.541, 68.47, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 22, -1549.6, -1917.0, 68.47, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 23, -1549.6, -1923.0, 68.453, NULL, 0, 'Lionel Valorcall - Garden'),
(1843402, 24, -1549.6, -1935.695, 59.486, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 25, -1549.6, -1935.897, 59.096, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 26, -1549.6, -1936.3, 59.096, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 27, -1550.3, -1938.4, 59.096, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 28, -1552.6, -1939.3, 59.096, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 29, -1553.429, -1939.3, 58.97, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 30, -1561.3, -1939.3, 53.551, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 31, -1563.5, -1938.6, 53.551, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 32, -1564.3, -1936.2, 53.55, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 33, -1564.3, -1935.783, 53.55, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 34, -1564.3, -1927.86, 48.195, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 35, -1564.3, -1926.4, 47.613, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 36, -1564.3, -1925.916, 47.338, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 37, -1564.3, -1923.011, 47.338, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 38, -1564.3, -1922.768, 47.643, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 39, -1564.3, -1922.042, 47.643, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 40, -1564.3, -1921.8, 47.149, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 41, -1564.3, -1914.2, 47.149, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 42, -1564.302, -1913.471, 47.149, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 43, -1564.302, -1913.228, 47.643, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 44, -1564.303, -1912.499, 47.643, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 45, -1564.304, -1912.256, 47.338, NULL, 0, 'Lionel Valorcall - Crypt'),
(1843402, 46, -1564.31, -1909.34, 47.338, NULL, 0, 'Lionel Valorcall - Crypt');

DELETE FROM `creature` WHERE `guid` BETWEEN 12834000 AND 12834040 AND `id` IN (255344, 255347, 255380, 255381, 255382, 255383, 255384, 255385, 255386, 255387, 255388, 255389, 255390, 255391, 255392, 255393, 255394, 255395, 255396, 255399, 255400, 255401, 255402, 255403, 255404, 255405, 255406, 255407, 255408, 255411, 255412, 255413, 255414, 255415, 255416, 764784, 764840, 1843400, 1843401);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `curhealth`, `curmana`, `MovementType`,
  `Comment`) VALUES
(12834000, 255344, 0, 1, 1, 0, -1594.313, -1634.423, 68.235, 3.88, 60, 0, 1, 0, 0, 'Innkeeper Sindony - Inside the inn'),
(12834001, 255347, 0, 1, 1, 1, -1640.28, -1660.76, 69.642, 2.18, 60, 0, 1, 0, 0, 'Smith Galwell - At the forge'),
(12834002, 255380, 0, 1, 1, 1, -766.634, -1912.98, 42.493, 1.38, 60, 0, 1, 0, 2, 'Eldridge - Road past Northfold Manor'),
(12834003, 255381, 0, 1, 1, 0, -1516.55, -1724.54, 68.518, 1.6, 60, 0, 1, 0, 0, 'Esdras Malyns - Reading the book on the barracks table'),
(12834004, 255382, 0, 1, 1, 0, -1656.47, -1701.05, 74.026, 4.6, 60, 0, 1, 0, 0, 'Stephana Fryth - Upper floor next to the smithy'),
(12834005, 1843401, 0, 1, 1, 0, -1656.47, -1701.05, 74.026, 4.6, 60, 0, 1, 0, 0, 'Stephana Fryth - After the visit to Stephana'),
(12834006, 255383, 0, 1, 16, 0, -1541.83, -1720.12, 66.745, 0.1, 60, 0, 1, 0, 0, 'Voice From the Shadows - Through the lenses, shadow 1'),
(12834007, 255384, 0, 1, 16, 0, -1592.28, -1700.27, 67.799, 5.2, 60, 0, 1, 0, 0, 'Voice From the Shadows - Through the lenses, shadow 2'),
(12834008, 255385, 0, 1, 16, 0, -1507.8, -1880.04, 68.647, 3.2, 60, 0, 1, 0, 0, 'Voice From the Shadows - Through the lenses, shadow 3'),
(12834009, 255386, 0, 1, 16, 0, -1584.33, -1804.36, 69.261, 2.73, 60, 0, 1, 0, 0, 'Voice From the Shadows - Through the lenses, shadow 4'),
(12834010, 255387, 0, 1, 1, 1, -1631.04, -1808.4, 80.541, 5.23, 60, 0, 1, 0, 0, 'Voice From the Shadows - Apparition beside the ruined fountain'),
(12834011, 1843400, 0, 1, 1, 1, -2284.42, -2503.06, 78.507, 0.05, 60, 0, 1, 0, 0, 'Queen Sybell - Apparition after the blade is recovered'),
(12834012, 255388, 0, 1, 1, 1, -2284.42, -2503.06, 78.507, 0.05, 30, 0, 1, 0, 0, 'Queen Sybell - Clash of Wills'),
(12834013, 255389, 0, 1, 1, 1, -1542.16, -1773.03, 68.566, 1.33, 60, 0, 1, 0, 0, 'Stromgarde Troll Hunter - Beyond the barricade'),
(12834014, 255390, 0, 1, 1, 1, -1533.06, -1831.08, 68.077, 3.66, 60, 0, 1, 0, 0, 'Stromgarde Defender - Along the road to the throne'),
(12834015, 255391, 0, 1, 1, 0, -1516.55, -1724.54, 68.518, 3.3, 60, 0, 1, 0, 0, 'Esdras Malyns - Beside the journal'),
(12834016, 255392, 0, 1, 1, 1, -1525.11, -1875.93, 69.61, 2.1, 60, 0, 1, 0, 0, 'Stromgarde Vindicator - At the throne room entrance'),
(12834017, 255393, 0, 1, 1, 1, -1526.52, -1889.35, 70.304, 1.79, 60, 0, 1, 0, 0, 'Prince Galen Trollbane - Beside the dais'),
(12834018, 255394, 0, 1, 1, 1, -1560.81, -1918.54, 47.149, 4.3, 60, 0, 1, 0, 0, 'Caretaker Nevlin - At the crypt stairs'),
(12834019, 255395, 0, 1, 1, 1, -1578.81, -1913.16, 47.338, 3.51, 60, 0, 1, 0, 0, 'Caretaker Weston - Within the crypt'),
(12834020, 255392, 0, 1, 1, 1, -1532.43, -1882.56, 69.61, 5.11, 60, 0, 1, 0, 0, 'Stromgarde Vindicator - Beyond the throne room pillars'),
(12834021, 255396, 0, 1, 1, 1, -1564.03, -1910.75, 47.338, 2.72, 60, 0, 1, 0, 0, 'Caretaker Alaric - Alaric restored to his duties'),
(12834022, 255399, 0, 1, 1, 0, -1608, -1712.59, 68.73, 0.16, 60, 0, 1, 0, 0, 'Wynefrede Marten - At the temporary orphanage'),
(12834023, 255400, 0, 1, 1, 0, -1605.3, -1713.4, 68.729, 1.08, 60, 0, 1, 0, 0, 'Myrna - At the rug in the orphanage'),
(12834024, 255401, 0, 1, 1, 0, -1604.6, -1711, 68.73, 4.12, 60, 0, 1, 0, 0, 'Sidney - At the rug in the orphanage'),
(12834025, 255402, 0, 1, 1, 0, -1607.6, -1710.5, 68.731, 5.97, 60, 0, 1, 0, 0, 'Ellyn Sindony - At the rug in the orphanage'),
(12834026, 255403, 0, 1, 1, 0, -1606.3, -1710.4, 68.73, 3.25, 60, 0, 1, 0, 0, 'Gabriell - At the rug in the orphanage'),
(12834027, 255404, 0, 1, 1, 0, -1605.3, -1712.05, 68.729, 2.7, 60, 0, 1, 0, 0, 'Kaiden - At the rug in the orphanage'),
(12834028, 255405, 0, 1, 1, 0, -1604.27, -1713.16, 68.729, 2.44, 60, 0, 1, 0, 0, 'Elisha - At the rug in the orphanage'),
(12834029, 255406, 0, 1, 1, 0, -1608, -1712.59, 68.73, 0.16, 60, 0, 1, 0, 0, 'Wynefrede Marten - Protecting the orphans'),
(12834030, 255407, 0, 1, 1, 1, -1521.04, -1727.31, 67.177, 3.5, 60, 0, 1, 0, 0, 'Sergeant Kerrisk - Keeping watch over the barracks'),
(12834031, 255408, 0, 1, 1, 1, -1521.04, -1727.31, 67.177, 3.5, 60, 0, 1, 0, 0, 'Sergeant Kerrisk - Gathering survivors'),
(12834032, 255411, 0, 1, 1, 1, -2277.58, -2503.63, 78.507, 3.17, 35, 0, 1, 0, 0, 'Zengu - At Thandol Span'),
(12834033, 255412, 0, 1, 1, 1, -2275.8, -2501.3, 78.507, 2.91, 35, 0, 1, 0, 0, 'Gnoll Mercenary - Guarding the west side of the span'),
(12834034, 255412, 0, 1, 1, 1, -2276.9, -2506.2, 78.507, 3.49, 35, 0, 1, 0, 0, 'Gnoll Mercenary - Guarding the east side of the span'),
(12834035, 255413, 0, 1, 1, 1, -1528.32, -1888.68, 70.304, 1.56, 60, 0, 1, 0, 0, 'Lieutenant Valorcall - Wounded lieutenant at the throne'),
(12834036, 255414, 0, 1, 1, 1, -1528.32, -1888.68, 70.304, 1.56, 20, 0, 1, 0, 0, 'Lionel Valorcall - New regent and escort'),
(12834037, 255415, 0, 1, 1, 1, -1529.12, -1885.02, 69.61, 5.16, 60, 0, 1, 0, 0, 'Caretaker Alaric - Alaric tending the fallen prince'),
(12834038, 255416, 0, 1, 1, 1, -1640.28, -1660.76, 69.642, 2.18, 60, 0, 1, 0, 0, 'Smith Galwell - Keeping the forge lit'),
(12834039, 764784, 0, 1, 1, 1, -1709.64, -1894.11, 80.526, 0.74, 60, 0, 1, 0, 0, 'Syndicate Wraithweaver - Beyond the ruined fountain'),
(12834040, 764840, 0, 1, 1, 1, -929.307, -2084.04, 48.359, 0.34, 60, 0, 1, 0, 0, 'Thalanis the Mad - At Northfold Manor');

DELETE FROM `creature_addon` WHERE `guid` IN (12834002, 12834003, 12834005, 12834013, 12834014, 12834015, 12834016, 12834017, 12834018, 12834019, 12834020, 12834023, 12834024, 12834025, 12834026, 12834027, 12834028, 12834035, 12834039, 12834040);
INSERT INTO `creature_addon` (`guid`, `path_id`, `bytes1`, `bytes2`, `emote`) VALUES
(12834002, 1843401, 0, 1, 0),
(12834003, 0, 0, 0, 69),
(12834005, 0, 7, 0, 0),
(12834013, 0, 7, 0, 0),
(12834014, 0, 7, 0, 0),
(12834015, 0, 7, 0, 0),
(12834016, 0, 7, 0, 0),
(12834017, 0, 7, 0, 0),
(12834018, 0, 7, 0, 0),
(12834019, 0, 7, 0, 0),
(12834020, 0, 7, 0, 0),
(12834035, 0, 8, 0, 0),
(12834039, 0, 0, 1, 0),
(12834040, 0, 0, 1, 0);

DELETE FROM `creature_formations` WHERE `leaderGUID` = 12834032 AND `memberGUID` IN (12834032, 12834033, 12834034);
INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `point_1`, `point_2`) VALUES
(12834032, 12834032, 0, 0, 3, 0, 0),
(12834032, 12834033, 0, 0, 3, 0, 0),
(12834032, 12834034, 0, 0, 3, 0, 0);

-- The WDB records both relics as reusable loot containers. Each book is consumed and respawns.
-- Adjust the model origins to stand the chalice on the table, lay the ring flat and rest the books
-- on local tables, crates and a bench. The original visual markers remain in the companion migration.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`,
  `Data1`, `Data3`, `Data8`) VALUES
(255046, 3, 185434, 'Chalice of Opal Voices', 'Retrieving', 1, 43, 255046, 0, 0),
(255047, 3, 63517, 'Ring of the Mad Queen', 'Retrieving', 0.4, 43, 255047, 0, 0),
(255048, 3, 2530, 'Syndicate Spellbook', 'Retrieving', 0.8, 43, 255048, 1, 255085)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
  `castBarCaption` = VALUES(`castBarCaption`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`),
  `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`), `Data8` = VALUES(`Data8`);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12834000 AND 12834010 AND `id` IN (255046, 255047, 255048);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`,
  `Comment`) VALUES
(12834000, 255046, 0, 1, 1, -1632.92, -1764.85, 87.309, 1.43, 0.463592, -0.533932, 0.463592, 0.533932, 45, 100, 1, 'Chalice of Opal Voices - Beside the candelabra'),
(12834001, 255047, 0, 1, 1, -1697.78, -1924.9, 86.593, 5.37, 0.311758, 0.634671, 0.311758, -0.634671, 45, 100, 1, 'Ring of the Mad Queen - Upper storey'),
(12834002, 255048, 0, 1, 1, -1622.866, -1850.57, 81.733, 1.69, -0.0, 0.0, 0.747971, 0.663731, 45, 100, 1, 'Syndicate Spellbook - Packing crate'),
(12834003, 255048, 0, 1, 1, -1631.14, -1820.154, 81.027, 5.99, -0.0, -0.0, 0.146068, -0.989275, 45, 100, 1, 'Syndicate Spellbook - Street crate'),
(12834004, 255048, 0, 1, 1, -1630.003, -1844.743, 82.493, 1.31, -0.0, 0.0, 0.609159, 0.793048, 45, 100, 1, 'Syndicate Spellbook - Small work table'),
(12834005, 255048, 0, 1, 1, -1624.528, -1777.476, 82.606, 4.4, -0.0, -0.0, 0.808496, -0.588501, 45, 100, 1, 'Syndicate Spellbook - Crate near the chalice'),
(12834006, 255048, 0, 1, 1, -1697.591, -1857.812, 82.023, 3.35, -0.0, -0.0, 0.994576, -0.104015, 45, 100, 1, 'Syndicate Spellbook - Bench'),
(12834007, 255048, 0, 1, 1, -1717.169, -1864.876, 82.461, 1.28, -0.0, 0.0, 0.597195, 0.802096, 45, 100, 1, 'Syndicate Spellbook - Long table'),
(12834008, 255048, 0, 1, 1, -1633.461, -1887.274, 85.46, 3.31, -0.0, -0.0, 0.996457, -0.084104, 45, 100, 1, 'Syndicate Spellbook - Downstairs crate'),
(12834009, 255048, 0, 1, 1, -1631.876, -1883.87, 93.792, 2.9, -0.0, 0.0, 0.992713, 0.120503, 45, 100, 1, 'Syndicate Spellbook - Upstairs west table'),
(12834010, 255048, 0, 1, 1, -1625.318, -1888.129, 93.792, 5.07, -0.0, -0.0, 0.570071, -0.821595, 45, 100, 1, 'Syndicate Spellbook - Upstairs east table');

DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` IN (255046, 255047, 255048) AND `Idx` = 0;
INSERT INTO `gameobject_questitem` (`GameObjectEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(255046, 0, 355124, 0),
(255047, 0, 355126, 0),
(255048, 0, 355127, 0);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (255046, 255047, 255048) AND `Item` IN (355124, 355126, 355127);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
  `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(255046, 355124, 0, 100, 1, 1, 0, 1, 1, 'Chalice of Opal Voices'),
(255047, 355126, 0, 100, 1, 1, 0, 1, 1, 'Ring of the Mad Queen'),
(255048, 355127, 0, 100, 1, 1, 0, 1, 1, 'Syndicate Spellbook');

-- Eldridge and combat Sybell have direct Exiles drops. Both story items also occur in the WDB.
-- Keep ordinary cloth, provisions and level-appropriate world loot without duplicating the legacy
-- quest items of the local comparison mobs. All relevant item definitions already ship.
DELETE FROM `creature_questitem` WHERE `CreatureEntry` IN (255380, 255411) AND `Idx` = 0;
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(255380, 0, 355125, 0),
(255411, 0, 355130, 0);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (255380, 255388, 255411, 255412, 764784, 764840);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
  `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(255380, 1, 1000136, 100, 0, 1, 0, 1, 1, 'Eldridge - World Loot Level 36'),
(255380, 1707, 0, 4.7434, 0, 1, 0, 1, 1, 'Eldridge - Stormwind Brie'),
(255380, 1708, 0, 2.3867, 0, 1, 0, 1, 2, 'Eldridge - Sweet Nectar'),
(255380, 2592, 0, 4.0493, 0, 1, 0, 1, 3, 'Eldridge - Wool Cloth'),
(255380, 3771, 0, 0.02, 0, 1, 0, 1, 1, 'Eldridge - Wild Hog Shank'),
(255380, 4306, 0, 29.4987, 0, 1, 0, 1, 2, 'Eldridge - Silk Cloth'),
(255380, 4338, 0, 1.0635, 0, 1, 0, 1, 1, 'Eldridge - Mageweave Cloth'),
(255380, 4495, 0, 80, 1, 1, 0, 1, 1, 'Eldridge - Bloodstone Amulet'),
(255380, 4539, 0, 0.02, 0, 1, 0, 1, 1, 'Eldridge - Goldenbark Apple'),
(255380, 4544, 0, 0.02, 0, 1, 0, 1, 1, 'Eldridge - Mulgore Spice Bread'),
(255380, 4607, 0, 0.02, 0, 1, 0, 1, 1, 'Eldridge - Delicious Cave Mold'),
(255380, 5113, 0, 14.6645, 0, 1, 0, 1, 1, 'Eldridge - Mark of the Syndicate'),
(255380, 6986, 0, 2.9609, 0, 1, 0, 1, 1, 'Eldridge - Crimson Lotus'),
(255380, 11411, 0, 0.052, 0, 1, 0, 1, 1, 'Eldridge - Large Bear Bone'),
(255380, 355125, 0, 100, 1, 1, 0, 1, 1, 'Eldridge - Cloak of Elemental Protection'),
(255388, 1, 1000140, 100, 0, 1, 0, 1, 1, 'Queen Sybell - World Loot Level 40'),
(255388, 4450, 0, 80, 1, 1, 0, 1, 1, 'Queen Sybell - Sigil Fragment'),
(255388, 11411, 0, 0.052, 0, 1, 0, 1, 1, 'Queen Sybell - Large Bear Bone'),
(255411, 1, 1000138, 100, 0, 1, 0, 1, 1, 'Zengu - World Loot Level 38'),
(255411, 1708, 0, 2.5676, 0, 1, 0, 1, 1, 'Zengu - Sweet Nectar'),
(255411, 2592, 0, 3.9093, 0, 1, 0, 1, 3, 'Zengu - Wool Cloth'),
(255411, 3771, 0, 4.5753, 0, 1, 0, 1, 1, 'Zengu - Wild Hog Shank'),
(255411, 4306, 0, 29.6332, 0, 1, 0, 1, 2, 'Zengu - Silk Cloth'),
(255411, 4338, 0, 1.9, 0, 1, 0, 1, 1, 'Zengu - Mageweave Cloth'),
(255411, 11166, 0, 2.06, 0, 1, 0, 1, 1, 'Zengu - Skinning'),
(255411, 355130, 0, 100, 1, 1, 0, 1, 1, 'Zengu - Sheathed Trol''kalar'),
(255412, 1, 1000136, 100, 0, 1, 0, 1, 1, 'Gnoll Mercenary - World Loot Level 36'),
(255412, 1707, 0, 0.02, 0, 1, 0, 1, 1, 'Gnoll Mercenary - Stormwind Brie'),
(255412, 1708, 0, 2.4926, 0, 1, 0, 1, 1, 'Gnoll Mercenary - Sweet Nectar'),
(255412, 2592, 0, 4.0074, 0, 1, 0, 1, 3, 'Gnoll Mercenary - Wool Cloth'),
(255412, 3771, 0, 4.6782, 0, 1, 0, 1, 1, 'Gnoll Mercenary - Wild Hog Shank'),
(255412, 4306, 0, 30.0099, 0, 1, 0, 1, 2, 'Gnoll Mercenary - Silk Cloth'),
(255412, 4338, 0, 1.0396, 0, 1, 0, 1, 1, 'Gnoll Mercenary - Mageweave Cloth'),
(255412, 4539, 0, 0.02, 0, 1, 0, 1, 1, 'Gnoll Mercenary - Goldenbark Apple'),
(255412, 4544, 0, 0.02, 0, 1, 0, 1, 1, 'Gnoll Mercenary - Mulgore Spice Bread'),
(255412, 4607, 0, 0.02, 0, 1, 0, 1, 1, 'Gnoll Mercenary - Delicious Cave Mold'),
(255412, 11166, 0, 2.12, 0, 1, 0, 1, 1, 'Gnoll Mercenary - Skinning'),
(764784, 1, 1000137, 100, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - World Loot Level 37'),
(764784, 1707, 0, 4.7544, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - Stormwind Brie'),
(764784, 1708, 0, 2.2528, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - Sweet Nectar'),
(764784, 2592, 0, 4.3746, 0, 1, 0, 1, 5, 'Syndicate Wraithweaver - Wool Cloth'),
(764784, 4306, 0, 27.2823, 0, 1, 0, 1, 4, 'Syndicate Wraithweaver - Silk Cloth'),
(764784, 4338, 0, 1.7, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - Mageweave Cloth'),
(764784, 4544, 0, 0.02, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - Mulgore Spice Bread'),
(764784, 4607, 0, 0.02, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - Delicious Cave Mold'),
(764784, 5113, 0, 13.6084, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - Mark of the Syndicate'),
(764784, 6986, 0, 3.6411, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - Crimson Lotus'),
(764784, 8364, 0, 0.02, 0, 1, 0, 1, 1, 'Syndicate Wraithweaver - Mithril Head Trout'),
(764840, 1, 1000137, 100, 0, 1, 0, 1, 1, 'Thalanis the Mad - World Loot Level 37'),
(764840, 1707, 0, 4.5163, 0, 1, 0, 1, 1, 'Thalanis the Mad - Stormwind Brie'),
(764840, 1708, 0, 2.3517, 0, 1, 0, 1, 1, 'Thalanis the Mad - Sweet Nectar'),
(764840, 3771, 0, 0.06, 0, 1, 0, 1, 1, 'Thalanis the Mad - Wild Hog Shank'),
(764840, 4306, 0, 28.8081, 0, 1, 0, 1, 4, 'Thalanis the Mad - Silk Cloth'),
(764840, 4338, 0, 4.5163, 0, 1, 0, 1, 3, 'Thalanis the Mad - Mageweave Cloth'),
(764840, 4544, 0, 0.06, 0, 1, 0, 1, 1, 'Thalanis the Mad - Mulgore Spice Bread'),
(764840, 4607, 0, 0.04, 0, 1, 0, 1, 1, 'Thalanis the Mad - Delicious Cave Mold'),
(764840, 5113, 0, 15.5532, 0, 1, 0, 1, 1, 'Thalanis the Mad - Mark of the Syndicate'),
(764840, 6986, 0, 4.2758, 0, 1, 0, 1, 1, 'Thalanis the Mad - Crimson Lotus');

-- The player caches preserve the replies. The short interaction prompts are reconstructed.
-- Keep the existing ferry texts 58503 and 58504 untouched. Use hidden effect 90 for personal credit.
DELETE FROM `npc_text` WHERE `ID` IN (58500, 58501, 58502, 58505, 58506, 58507, 58508, 58509, 58510, 58511, 58513, 58514, 58515, 58516, 58517);
INSERT INTO `npc_text` (`ID`, `Probability0`, `text0_0`, `text0_1`) VALUES
(58500, 1, 'Can''t you hear the shadows?$B$BThe window, the walls, the books...$B$BThe shadows are in all of them. If you listen closely, you''ll understand too...', 'Can''t you hear the shadows?$B$BThe window, the walls, the books...$B$BThe shadows are in all of them. If you listen closely, you''ll understand too...'),
(58501, 1, 'You are here to aid us? I had not expect any aid, least of all from the Alliance, considering we cut our ties long ago.$B$BStill, we will not by any means turn you down. It is an honor to meet you, truly.$B$BWe are the Caretakers, dedicated to preserving Stromgarde''s history, though we have removed our cloaks for the present time. It is a precaution so that the Syndicate cannot know our roles, in cast they attempt to capture us for information.', 'You are here to aid us? I had not expect any aid, least of all from the Alliance, considering we cut our ties long ago.$B$BStill, we will not by any means turn you down. It is an honor to meet you, truly.$B$BWe are the Caretakers, dedicated to preserving Stromgarde''s history, though we have removed our cloaks for the present time. It is a precaution so that the Syndicate cannot know our roles, in cast they attempt to capture us for information.'),
(58502, 1, 'I am sorry, my prince. I have failed in my duty...', 'I am sorry, my prince. I have failed in my duty...'),
(58505, 1, 'The old orphanage was in the Arathor District. Doubt there''s much left anymore.$B$BThis was my daughter''s place, she''s out fighting all the time these days, so she let me take the kids here.$B$BThey''re taking it well, but they all deserve better...', 'The old orphanage was in the Arathor District. Doubt there''s much left anymore.$B$BThis was my daughter''s place, she''s out fighting all the time these days, so she let me take the kids here.$B$BThey''re taking it well, but they all deserve better...'),
(58506, 1, 'The old orphanage was in the Arathor District. Doubt there''s much left anymore.$B$BThis was my daughter''s place, she''s out fighting all the time these days, so she let me take the kids here.$B$BThey''re taking it well, but they all deserve better...', 'The old orphanage was in the Arathor District. Doubt there''s much left anymore.$B$BThis was my daughter''s place, she''s out fighting all the time these days, so she let me take the kids here.$B$BThey''re taking it well, but they all deserve better...'),
(58507, 1, 'And Alaric trusts the Syndicate to just let us leave safely, does he?$B$BSure, they''ll let the soldiers walk on out of their way, that''s all fine and good for them, but I''ve heard they''ve been fighting us with dark magic. I''d bet they can summon a powerful demon or two with a few helpless sacrifices. Not like we''d be in a position to refuse one more demand, now would we?', 'And Alaric trusts the Syndicate to just let us leave safely, does he?$B$BSure, they''ll let the soldiers walk on out of their way, that''s all fine and good for them, but I''ve heard they''ve been fighting us with dark magic. I''d bet they can summon a powerful demon or two with a few helpless sacrifices. Not like we''d be in a position to refuse one more demand, now would we?'),
(58508, 1, 'The attack was that bad, was it?$B$BI''d heard we lost Prince Galen and a lot of brave soldiers, but surrendering, just like that?$B$B...Stromgarde is my home. If we''re low on fighters, tell Galen I''ll start studying the more offensive spells in these spellbooks, join the front lines instead of sitting back here dishing out rations. I know it''s looking bad, but I''m not ready to roll over and let those Syndicate bastards have everything.$B$BEllyn''s young, but I''ve taught her a lot. I''m sure she can handle running the inn well enough for a bit.', 'The attack was that bad, was it?$B$BI''d heard we lost Prince Galen and a lot of brave soldiers, but surrendering, just like that?$B$B...Stromgarde is my home. If we''re low on fighters, tell Galen I''ll start studying the more offensive spells in these spellbooks, join the front lines instead of sitting back here dishing out rations. I know it''s looking bad, but I''m not ready to roll over and let those Syndicate bastards have everything.$B$BEllyn''s young, but I''ve taught her a lot. I''m sure she can handle running the inn well enough for a bit.'),
(58509, 1, 'Glad to have you joining us.$B$BCan''t say I''m not a bit jealous, I''d much rather be up at the barricade, crushing some Syndicate heads into the cobblestone.$B$BBut with Lieutenant Valorcall out patrolling, someone needs to hang back and take care of logistics, and I''m the next highest ranked officer here.', 'Glad to have you joining us.$B$BCan''t say I''m not a bit jealous, I''d much rather be up at the barricade, crushing some Syndicate heads into the cobblestone.$B$BBut with Lieutenant Valorcall out patrolling, someone needs to hang back and take care of logistics, and I''m the next highest ranked officer here.'),
(58510, 1, 'The whole attack was a whirlwind. By the time I could even get the soldiers back here mobilized, the Horde already had Trol''kalar and were starting to fall back.$B$BI should''ve been out there. If I couldn''t fend them off, I should at least die fighting alongside my prince.', 'The whole attack was a whirlwind. By the time I could even get the soldiers back here mobilized, the Horde already had Trol''kalar and were starting to fall back.$B$BI should''ve been out there. If I couldn''t fend them off, I should at least die fighting alongside my prince.'),
(58511, 1, 'Surrender?!$B$BHe''s right that we''ve lost a lot, but every soldier who survived the attack is itching for revenge. All I''ve heard about since the attack, is how to make the Horde pay, or get Trol''kalar back, or bolster our defenses so the Syndicate can''t use our weakness.$B$BIs Alaric ready to throw away all their determination because he thinks we''ve already lost?$B$BI meant what I said, I should''ve died in the attack. He can surrender if he wants, but I''ll make my final stand with or without his favor, and I don''t plan on turning down anyone who wants to stand with me.', 'Surrender?!$B$BHe''s right that we''ve lost a lot, but every soldier who survived the attack is itching for revenge. All I''ve heard about since the attack, is how to make the Horde pay, or get Trol''kalar back, or bolster our defenses so the Syndicate can''t use our weakness.$B$BIs Alaric ready to throw away all their determination because he thinks we''ve already lost?$B$BI meant what I said, I should''ve died in the attack. He can surrender if he wants, but I''ll make my final stand with or without his favor, and I don''t plan on turning down anyone who wants to stand with me.'),
(58513, 1, 'That''s Alaric''s plan, is it?$B$BMaybe he''s got a point, I''m probably just stubborn.$B$BI doubt we''ll need new equipment for a while, the dead don''t need any of it, and I''m sure they''d all have wanted it put to better use.$B$BSo, stubborn or not, I''ve got a hammer and two good arms, and it seems neither will be needed in the forge for a bit, so you can tell Alaric to count me in for holding the line.$B$BIf he still wants to surrender, I won''t fight him on it more, but at least make sure he knows I''d rather stay and fight, alright?', 'That''s Alaric''s plan, is it?$B$BMaybe he''s got a point, I''m probably just stubborn.$B$BI doubt we''ll need new equipment for a while, the dead don''t need any of it, and I''m sure they''d all have wanted it put to better use.$B$BSo, stubborn or not, I''ve got a hammer and two good arms, and it seems neither will be needed in the forge for a bit, so you can tell Alaric to count me in for holding the line.$B$BIf he still wants to surrender, I won''t fight him on it more, but at least make sure he knows I''d rather stay and fight, alright?'),
(58514, 1, 'Just strike me down and finish our battle, $R!$B$BThere is no honor in being your prisoner.', 'Just strike me down and finish our battle, $R!$B$BThere is no honor in being your prisoner.'),
(58515, 1, 'I only know a few of us bested your entire city.$B$B<The orc spits.>$B$BPathetic.', 'I only know a few of us bested your entire city.$B$B<The orc spits.>$B$BPathetic.'),
(58516, 1, 'Just strike me down and finish our battle, $R!$B$BThere is no honor in being your prisoner.', 'Just strike me down and finish our battle, $R!$B$BThere is no honor in being your prisoner.'),
(58517, 1, 'That''s all you want? Fine!$B$BIt was wandering adventurers, like you. Much stronger than you, of course! Don''t know their names, probably left already anyways.$B$BBut wasn''t their doing, they just do whatever someone asks. Zengu is the one here to claim the sword, and now he got what he wants.$B$BI''d bet he''s already long gone too!', 'That''s all you want? Fine!$B$BIt was wandering adventurers, like you. Much stronger than you, of course! Don''t know their names, probably left already anyways.$B$BBut wasn''t their doing, they just do whatever someone asks. Zengu is the one here to claim the sword, and now he got what he wants.$B$BI''d bet he''s already long gone too!');

DELETE FROM `gossip_menu` WHERE `MenuID` IN (184340, 184341, 184342, 184343, 184344, 184345, 184346, 184347, 184348, 184349, 1843410, 1843411);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184340, 68),
(184341, 58500),
(184342, 58505),
(184343, 58506),
(184344, 58509),
(184345, 58510),
(184346, 58514),
(184347, 58516),
(184348, 68),
(184349, 58502),
(1843410, 68),
(1843411, 58501);

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (184340, 184341, 184343, 184345, 184346, 184347, 184348, 1843410) AND `OptionID` = 1;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`,
  `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`) VALUES
(184341, 1, 0, 'Stephana, what do the shadows say?', 1, 1, 0, 0, 0, 0, ''),
(184345, 1, 0, 'Alaric has ordered us to surrender the district to the Syndicate.', 1, 1, 0, 0, 0, 0, ''),
(184343, 1, 0, 'Alaric has ordered us to surrender the district to the Syndicate.', 1, 1, 0, 0, 0, 0, ''),
(184340, 1, 0, 'Alaric has ordered us to surrender the district to the Syndicate.', 1, 1, 0, 0, 0, 0, ''),
(1843410, 1, 0, 'Alaric has ordered us to surrender the district to the Syndicate.', 1, 1, 0, 0, 0, 0, ''),
(184346, 1, 0, 'Who ordered the attack on Stromgarde? Who has Trol''kalar?', 1, 1, 0, 0, 0, 0, ''),
(184347, 1, 0, 'Who ordered the attack on Stromgarde? Who has Trol''kalar?', 1, 1, 0, 0, 0, 0, ''),
(184348, 1, 0, 'Shall we walk to the crypt again, Lord Regent?', 1, 1, 0, 0, 0, 0, '');

DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 1843420 AND 1843429;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`,
  `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1843420, 384, 1, 1, -1, 90, 1, 255382, 1, 'Stephana Fryth - Personal credit', 16712190),
(1843421, 384, 1, 1, -1, 90, 1, 255383, 1, 'Voice From the Shadows - Personal credit', 16712190),
(1843422, 384, 1, 1, -1, 90, 1, 255384, 1, 'Voice From the Shadows - Personal credit', 16712190),
(1843423, 384, 1, 1, -1, 90, 1, 255385, 1, 'Voice From the Shadows - Personal credit', 16712190),
(1843424, 384, 1, 1, -1, 90, 1, 255386, 1, 'Voice From the Shadows - Personal credit', 16712190),
(1843425, 384, 1, 1, -1, 90, 1, 255408, 1, 'Sergeant Kerrisk - Personal credit', 16712190),
(1843426, 384, 1, 1, -1, 90, 1, 255406, 1, 'Wynefrede Marten - Personal credit', 16712190),
(1843427, 384, 1, 1, -1, 90, 1, 255344, 1, 'Innkeeper Sindony - Personal credit', 16712190),
(1843428, 384, 1, 1, -1, 90, 1, 255416, 1, 'Smith Galwell - Personal credit', 16712190),
(1843429, 384, 1, 1, -1, 90, 1, 255410, 1, 'Subdued Hammerfall Grunt - Personal credit', 16712190);

-- A hidden normal-phase aura requests an object visibility refresh for stationary players.
-- Apply it only as Stephana collapses, the Queen manifests and the regency passes to Lionel.
DELETE FROM `spell_dbc` WHERE `ID` = 1843440;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `DurationIndex`, `RangeIndex`,
  `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectAura_1`, `EffectMiscValue_1`, `SchoolMask`,
  `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1843440, 384, 1, 21, 1, -1, 6, 1, 261, 1, 1, 'Stromgarde - Scene change', 16712190);

-- The offer uses party confirmation. Lionel gives each nearby companion their own copy of his letter.
-- Keep the native 60-yard travel leash. After five seconds, hand the letter over within 15 yards in the crypt.
DELETE FROM `spell_dbc` WHERE `ID` = 1843441;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `AttributesEx2`, `CastingTimeIndex`, `RangeIndex`,
  `EquippedItemClass`, `Effect_1`, `EffectBasePoints_1`, `ImplicitTargetA_1`, `EffectItemType_1`, `SchoolMask`,
  `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1843441, 384, 4, 1, 11, -1, 24, 1, 25, 355134, 1, 'Valorcall''s Request', 16712190);

-- Lenses 355129 equip the original phase 17 aura. For the attack on the keep, use the supplied
-- phase 65 screen only in Stromgarde between defeating Thalanis and delivering the letter.
-- Visibility predicates below select each stage individually, including in mixed parties.
DELETE FROM `spell_area` WHERE `spell` = 355630 AND `area` = 324 AND `quest_start` = 255090 AND `quest_end` = 255096;
DELETE FROM `spell_area` WHERE `spell` = 1843440 AND `area` IN (324, 880, 881) AND `quest_start` IN (255086, 255094, 255095);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_start_status`, `quest_end`, `quest_end_status`,
  `aura_spell`, `racemask`, `gender`, `autocast`) VALUES
(355630, 324, 255090, 66, 255096, 43, 0, 1101, 2, 1),
(1843440, 324, 255086, 2, 255086, 2, 0, 1101, 2, 1),
(1843440, 880, 255094, 66, 255095, 1, 0, 1101, 2, 1),
(1843440, 881, 255094, 66, 255095, 1, 0, 1101, 2, 1),
(1843440, 324, 255095, 64, 255096, 43, 0, 1101, 2, 1);

-- Retain the grunt's existing melee actions. The two added spell-hit handlers turn guards into
-- recorded prisoners. Only the second knows Zengu's name. The original grunt returns after questioning.
-- Reserve Lionel during the escort to reject stale restart menus. Only accepting or resuming supplies an invoker.
-- At the last waypoint, use the same current party as the regular escort. Each recipient must still be in range.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (255344, 255380, 255382, 255383, 255384, 255385, 255386, 255388, 255406, 255408, 255409, 255410, 255411, 255412, 255414, 255416, 764784, 764840);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
  `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
  `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
  `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
  `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255382, 0, 0, 1, 62, 0, 100, 0, 184341, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - On selection - Close the conversation'),
(255382, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 355654, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - Linked - Stephana Death Anim'),
(255382, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843420, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - Linked - Credit the visitor and change the scene'),
(255383, 0, 0, 0, 10, 0, 100, 0, 1, 5, 300, 300, 1, 0, 134, 1843421, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Voice From the Shadows - Through the lenses - Discover shadow 1'),
(255384, 0, 0, 0, 10, 0, 100, 0, 1, 5, 300, 300, 1, 0, 134, 1843422, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Voice From the Shadows - Through the lenses - Discover shadow 2'),
(255385, 0, 0, 0, 10, 0, 100, 0, 1, 5, 300, 300, 1, 0, 134, 1843423, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Voice From the Shadows - Through the lenses - Discover shadow 3'),
(255386, 0, 0, 0, 10, 0, 100, 0, 1, 5, 300, 300, 1, 0, 134, 1843424, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Voice From the Shadows - Through the lenses - Discover shadow 4'),
(255408, 0, 0, 1, 62, 0, 100, 0, 184345, 1, 0, 0, 0, 0, 98, 0, 58511, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Sergeant Kerrisk - On selection - Reply to the player'),
(255408, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843425, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Sergeant Kerrisk - Linked - Credit the speaker alone'),
(255406, 0, 0, 1, 62, 0, 100, 0, 184343, 1, 0, 0, 0, 0, 98, 0, 58507, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Wynefrede Marten - On selection - Reply to the player'),
(255406, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843426, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Wynefrede Marten - Linked - Credit the speaker alone'),
(255344, 0, 0, 1, 62, 0, 100, 0, 184340, 1, 0, 0, 0, 0, 98, 0, 58508, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Innkeeper Sindony - On selection - Reply to the player'),
(255344, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843427, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Innkeeper Sindony - Linked - Credit the speaker alone'),
(255416, 0, 0, 1, 62, 0, 100, 0, 1843410, 1, 0, 0, 0, 0, 98, 0, 58513, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Smith Galwell - On selection - Reply to the player'),
(255416, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843428, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Smith Galwell - Linked - Credit the speaker alone'),
(255409, 0, 0, 0, 62, 0, 100, 0, 184346, 1, 0, 0, 0, 0, 98, 0, 58515, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Subdued Hammerfall Grunt - On selection - Reply to the player'),
(255410, 0, 0, 1, 62, 0, 100, 0, 184347, 1, 0, 0, 0, 0, 98, 0, 58517, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Subdued Hammerfall Grunt - On selection - Reply to the player'),
(255410, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843429, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Subdued Hammerfall Grunt - Linked - Credit the speaker alone'),
(255414, 0, 0, 1, 19, 0, 100, 0, 255096, 0, 0, 0, 0, 0, 45, 1843441, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - On acceptance - Reserve the walk until respawn'),
(255414, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 53, 1, 1843402, 0, 255096, 3000, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - Linked - Walk down to the crypt with the player'),
(255414, 0, 2, 3, 62, 0, 100, 0, 184348, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - On selection - Close the conversation'),
(255414, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1843441, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - Try the walk again - Reserve the walk until respawn'),
(255414, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 53, 1, 1843402, 0, 255096, 3000, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - Linked - Walk down to the crypt with the player'),
(255414, 0, 5, 6, 40, 0, 100, 0, 46, 1843402, 0, 0, 0, 0, 54, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - In the crypt - Wait for companions on the stairs'),
(255414, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 17, 69, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - Linked - Prepare the letter'),
(255414, 0, 7, 8, 56, 0, 100, 0, 46, 1843402, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - After the pause - Finish the request'),
(255414, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 1843441, 2, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - Linked - Hand the letter to each eligible companion'),
(255414, 0, 9, 0, 58, 0, 100, 0, 46, 1843402, 0, 0, 0, 0, 83, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lionel Valorcall - At the end - Close the offer until the regent returns'),
(255380, 0, 0, 0, 0, 0, 100, 0, 3600, 7000, 14000, 20000, 0, 0, 11, 14873, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Eldridge - In combat - Sinister Strike'),
(255380, 0, 1, 0, 0, 0, 100, 0, 12500, 16500, 22500, 31000, 0, 0, 11, 6713, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Eldridge - In combat - Disarm'),
(764784, 0, 0, 0, 0, 0, 100, 0, 0, 600, 3400, 5500, 0, 0, 11, 355627, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Syndicate Wraithweaver - In combat - Mind Blast'),
(764784, 0, 1, 0, 0, 0, 100, 0, 3500, 7500, 14000, 18500, 0, 0, 11, 355626, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Syndicate Wraithweaver - In combat - Vampiric Touch'),
(764784, 0, 2, 0, 0, 0, 100, 0, 8500, 12500, 25000, 32000, 0, 0, 11, 355638, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Syndicate Wraithweaver - In combat - Curse of Weakness'),
(764840, 0, 0, 0, 0, 0, 100, 0, 0, 850, 3200, 4600, 0, 0, 11, 355645, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thalanis the Mad - In combat - Horrorbolt'),
(764840, 0, 1, 0, 0, 0, 100, 0, 3200, 5600, 15000, 21000, 0, 0, 11, 355637, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thalanis the Mad - In combat - Shadow Word: Pain'),
(764840, 0, 2, 0, 2, 0, 100, 1, 0, 60, 0, 0, 0, 0, 11, 355636, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Thalanis the Mad - At 60 percent - Shadow Shell'),
(764840, 0, 3, 0, 0, 0, 100, 0, 11500, 16000, 24000, 31000, 0, 0, 11, 355643, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thalanis the Mad - In combat - Mind Sunder'),
(255411, 0, 0, 0, 0, 0, 100, 0, 1500, 4000, 6500, 9500, 0, 0, 11, 355639, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Zengu - In combat - Mongoose Bite'),
(255411, 0, 1, 0, 0, 0, 100, 1, 7500, 13000, 25000, 32000, 0, 0, 11, 6533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Zengu - In combat - Net'),
(255412, 0, 0, 0, 0, 0, 100, 0, 2000, 5900, 10500, 16500, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gnoll Mercenary - In combat - Strike'),
(255388, 0, 0, 0, 0, 0, 100, 0, 0, 500, 3200, 4900, 0, 0, 11, 355650, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Queen Sybell - In combat - Wrath of the Mad Queen'),
(255388, 0, 1, 0, 0, 0, 100, 0, 4800, 7700, 16000, 22500, 0, 0, 11, 355651, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Queen Sybell - In combat - Darkwither'),
(255388, 0, 2, 0, 0, 0, 100, 0, 20000, 22000, 27000, 35000, 0, 0, 11, 355643, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Queen Sybell - In combat - Mind Sunder'),
(255388, 0, 3, 0, 0, 0, 100, 0, 10500, 12500, 25000, 27500, 0, 0, 11, 355648, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Queen Sybell - In combat - Shadows of Old'),
(255388, 0, 4, 5, 8, 0, 100, 0, 355648, 0, 3000, 3000, 0, 0, 12, 255419, 3, 8600, 0, 0, 0, 1, 0, 0, 0, 0, -0.35, 2.1, 2.55, 0, 'Queen Sybell - Shadows of Old - First orb'),
(255388, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 255419, 3, 8600, 0, 0, 0, 1, 0, 0, 0, 0, -0.35, -2.1, 1.95, 0, 'Queen Sybell - Linked - Second orb'),
(255388, 0, 6, 0, 0, 0, 100, 0, 2500, 2700, 3900, 4350, 0, 0, 86, 355646, 2, 204, 255419, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Queen Sybell - In combat - Active orbs fire Shadow Crash at the challenger'),
(255388, 0, 7, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1, 0, 0, 0, 0, 0, 204, 255419, 0, 0, 0, 0, 0, 0, 0, 'Queen Sybell - On death - Remove the orbs'),
(255388, 0, 8, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1, 0, 0, 0, 0, 0, 204, 255419, 0, 0, 0, 0, 0, 0, 0, 'Queen Sybell - On evade - Remove the orbs');
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (2619);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2619, 0, 0, 0, 0, 0, 100, 0, 8000, 15900, 11900, 34100, 0, 0, 11, 3427, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Hammerfall Grunt - In Combat - Cast \'Infected Wound\''),
(2619, 0, 1, 2, 2, 0, 100, 0, 0, 30, 16100, 39000, 0, 0, 11, 3019, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hammerfall Grunt - Between 0-30% Health - Cast \'Frenzy\''),
(2619, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hammerfall Grunt - Between 0-30% Health - Say Line 0'),
(2619, 0, 90, 91, 8, 0, 100, 0, 355633, 0, 10000, 10000, 0, 0, 12, 255409, 3, 35000, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hammerfall Grunt - Mace of Mercy - The prisoner knows nothing'),
(2619, 0, 91, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1, 40, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hammerfall Grunt - Linked - Leave the interrogation to the prisoner'),
(2619, 0, 92, 93, 8, 0, 100, 0, 355633, 0, 10000, 10000, 0, 0, 12, 255410, 3, 35000, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hammerfall Grunt - Mace of Mercy - The prisoner knows about Zengu'),
(2619, 0, 93, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1, 40, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hammerfall Grunt - Linked - Leave the interrogation to the prisoner');

-- Keep normal garrison spawns available to Horde and to players outside the attack sequence.
-- Only the nine individual stock spawn GUIDs below take part in the scene.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 0 AND `SourceId` IN (11527, 11531, 11532, 12008, 12013, 12014, 14572, 14628, 14630)
  AND `ConditionTypeOrReference` = 47 AND `ConditionValue1` IN (255090, 255096);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 0 AND `SourceId` = 0 AND `SourceEntry` IN (255344, 255347, 255381, 255382, 255383, 255384, 255385, 255386, 255387, 255388, 255389, 255390, 255391, 255392, 255393, 255394, 255395, 255396, 255399, 255400, 255401, 255402, 255403, 255404, 255405, 255406, 255407, 255408, 255409, 255410, 255411, 255412, 255413, 255414, 255415, 255416, 255419, 1843400, 1843401);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 1 AND `SourceId` = 0 AND `SourceEntry` IN (255046, 255047, 255048);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (184340, 184341, 184343, 184345, 184346, 184347, 184348, 1843410) AND `SourceEntry` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` IN (255344, 255382, 255383, 255384, 255385, 255386, 255406, 255408, 255409, 255410, 255414, 255416) AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 2619 AND `SourceId` = 0 AND `SourceGroup` IN (91, 93)
  AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 1 AND `ConditionValue2` = 2619;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 1843441;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (355633, 355640) AND `ConditionTypeOrReference` IN (9, 31, 38)
  AND `ConditionValue1` IN (255092, 255095, 3, 35);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (355640, 355647) AND `ConditionTypeOrReference` IN (9, 31)
  AND `ConditionValue1` IN (255095, 3);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `Comment`) VALUES
(30, 0, 2607, 12013, 0, 47, 0, 255090, 66, 0, 1, 'Prince Galen Trollbane - Before the attack'),
(30, 0, 2607, 12013, 1, 47, 0, 255096, 64, 0, 0, 'Prince Galen Trollbane - Return to the normal garrison'),
(30, 0, 2612, 14572, 0, 47, 0, 255090, 66, 0, 1, 'Lieutenant Valorcall - Before the attack'),
(30, 0, 2612, 14572, 1, 47, 0, 255096, 64, 0, 0, 'Lieutenant Valorcall - Return to the normal garrison'),
(30, 0, 2782, 11531, 0, 47, 0, 255090, 66, 0, 1, 'Caretaker Alaric - Before the attack'),
(30, 0, 2782, 11531, 1, 47, 0, 255096, 64, 0, 0, 'Caretaker Alaric - Return to the normal garrison'),
(30, 0, 2780, 11532, 0, 47, 0, 255090, 66, 0, 1, 'Caretaker Nevlin - Before the attack'),
(30, 0, 2780, 11532, 1, 47, 0, 255096, 64, 0, 0, 'Caretaker Nevlin - Return to the normal garrison'),
(30, 0, 2781, 11527, 0, 47, 0, 255090, 66, 0, 1, 'Caretaker Weston - Before the attack'),
(30, 0, 2781, 11527, 1, 47, 0, 255096, 64, 0, 0, 'Caretaker Weston - Return to the normal garrison'),
(30, 0, 2585, 12008, 0, 47, 0, 255090, 66, 0, 1, 'Stromgarde Vindicator - Before the attack'),
(30, 0, 2585, 12008, 1, 47, 0, 255096, 64, 0, 0, 'Stromgarde Vindicator - Return to the normal garrison'),
(30, 0, 2585, 12014, 0, 47, 0, 255090, 66, 0, 1, 'Stromgarde Vindicator - Before the attack'),
(30, 0, 2585, 12014, 1, 47, 0, 255096, 64, 0, 0, 'Stromgarde Vindicator - Return to the normal garrison'),
(30, 0, 2584, 14628, 0, 47, 0, 255090, 66, 0, 1, 'Stromgarde Defender - Before the attack'),
(30, 0, 2584, 14628, 1, 47, 0, 255096, 64, 0, 0, 'Stromgarde Defender - Return to the normal garrison'),
(30, 0, 2583, 14630, 0, 47, 0, 255090, 66, 0, 1, 'Stromgarde Troll Hunter - Before the attack'),
(30, 0, 2583, 14630, 1, 47, 0, 255096, 64, 0, 0, 'Stromgarde Troll Hunter - Return to the normal garrison'),
(30, 0, 255344, 0, 0, 6, 0, 469, 0, 0, 0, 'Innkeeper Sindony - Alliance campaign'),
(30, 0, 255347, 0, 0, 6, 0, 469, 0, 0, 0, 'Smith Galwell - Alliance campaign'),
(30, 0, 255347, 0, 0, 47, 0, 255090, 66, 0, 1, 'Smith Galwell - Before the attack'),
(30, 0, 255347, 0, 1, 6, 0, 469, 0, 0, 0, 'Smith Galwell - Alliance after the campaign'),
(30, 0, 255347, 0, 1, 47, 0, 255096, 64, 0, 0, 'Smith Galwell - Return to the normal garrison'),
(30, 0, 255381, 0, 0, 6, 0, 469, 0, 0, 0, 'Esdras Malyns - Alliance campaign'),
(30, 0, 255381, 0, 0, 47, 0, 255090, 66, 0, 1, 'Esdras Malyns - Before the attack'),
(30, 0, 255381, 0, 1, 6, 0, 469, 0, 0, 0, 'Esdras Malyns - Alliance after the campaign'),
(30, 0, 255381, 0, 1, 47, 0, 255096, 64, 0, 0, 'Esdras Malyns - Return to the normal garrison'),
(30, 0, 255382, 0, 0, 6, 0, 469, 0, 0, 0, 'Stephana Fryth - Alliance campaign'),
(30, 0, 255382, 0, 0, 47, 0, 255086, 66, 0, 1, 'Stephana Fryth - Until the visit to Stephana'),
(30, 0, 1843401, 0, 0, 6, 0, 469, 0, 0, 0, 'Stephana Fryth - Alliance campaign'),
(30, 0, 1843401, 0, 0, 47, 0, 255086, 66, 0, 0, 'Stephana Fryth - After the visit to Stephana'),
(30, 0, 1843401, 0, 0, 47, 0, 255090, 66, 0, 1, 'Stephana Fryth - Until the fall of Stromgarde'),
(30, 0, 255383, 0, 0, 6, 0, 469, 0, 0, 0, 'Voice From the Shadows - Alliance campaign'),
(30, 0, 255383, 0, 0, 9, 0, 255088, 0, 0, 0, 'Voice From the Shadows - Seeking the shadows'),
(30, 0, 255383, 0, 0, 1, 0, 355629, 0, 0, 0, 'Voice From the Shadows - True sight active'),
(30, 0, 255383, 0, 0, 3, 0, 355129, 0, 0, 0, 'Voice From the Shadows - Lenses of True Sight equipped'),
(30, 0, 255384, 0, 0, 6, 0, 469, 0, 0, 0, 'Voice From the Shadows - Alliance campaign'),
(30, 0, 255384, 0, 0, 9, 0, 255088, 0, 0, 0, 'Voice From the Shadows - Seeking the shadows'),
(30, 0, 255384, 0, 0, 1, 0, 355629, 0, 0, 0, 'Voice From the Shadows - True sight active'),
(30, 0, 255384, 0, 0, 3, 0, 355129, 0, 0, 0, 'Voice From the Shadows - Lenses of True Sight equipped'),
(30, 0, 255385, 0, 0, 6, 0, 469, 0, 0, 0, 'Voice From the Shadows - Alliance campaign'),
(30, 0, 255385, 0, 0, 9, 0, 255088, 0, 0, 0, 'Voice From the Shadows - Seeking the shadows'),
(30, 0, 255385, 0, 0, 1, 0, 355629, 0, 0, 0, 'Voice From the Shadows - True sight active'),
(30, 0, 255385, 0, 0, 3, 0, 355129, 0, 0, 0, 'Voice From the Shadows - Lenses of True Sight equipped'),
(30, 0, 255386, 0, 0, 6, 0, 469, 0, 0, 0, 'Voice From the Shadows - Alliance campaign'),
(30, 0, 255386, 0, 0, 9, 0, 255088, 0, 0, 0, 'Voice From the Shadows - Seeking the shadows'),
(30, 0, 255386, 0, 0, 1, 0, 355629, 0, 0, 0, 'Voice From the Shadows - True sight active'),
(30, 0, 255386, 0, 0, 3, 0, 355129, 0, 0, 0, 'Voice From the Shadows - Lenses of True Sight equipped'),
(30, 0, 255387, 0, 0, 6, 0, 469, 0, 0, 0, 'Voice From the Shadows - Alliance campaign'),
(30, 0, 255387, 0, 0, 47, 0, 255089, 66, 0, 0, 'Voice From the Shadows - After the Wraithweaver falls'),
(30, 0, 255387, 0, 0, 47, 0, 255090, 66, 0, 1, 'Voice From the Shadows - Until Thalanis falls'),
(30, 0, 1843400, 0, 0, 6, 0, 469, 0, 0, 0, 'Queen Sybell - Alliance campaign'),
(30, 0, 1843400, 0, 0, 47, 0, 255094, 66, 0, 0, 'Queen Sybell - After reclaiming the blade'),
(30, 0, 1843400, 0, 0, 47, 0, 255095, 1, 0, 0, 'Queen Sybell - Before challenging the Queen'),
(30, 0, 255388, 0, 0, 6, 0, 469, 0, 0, 0, 'Queen Sybell - Alliance campaign'),
(30, 0, 255388, 0, 0, 9, 0, 255095, 0, 0, 0, 'Queen Sybell - During the challenge'),
(30, 0, 255389, 0, 0, 6, 0, 469, 0, 0, 0, 'Stromgarde Troll Hunter - Alliance campaign'),
(30, 0, 255389, 0, 0, 47, 0, 255090, 66, 0, 0, 'Stromgarde Troll Hunter - After the attack'),
(30, 0, 255389, 0, 0, 47, 0, 255096, 64, 0, 1, 'Stromgarde Troll Hunter - Until the letter reaches Varian'),
(30, 0, 255390, 0, 0, 6, 0, 469, 0, 0, 0, 'Stromgarde Defender - Alliance campaign'),
(30, 0, 255390, 0, 0, 47, 0, 255090, 66, 0, 0, 'Stromgarde Defender - After the attack'),
(30, 0, 255390, 0, 0, 47, 0, 255096, 64, 0, 1, 'Stromgarde Defender - Until the letter reaches Varian'),
(30, 0, 255391, 0, 0, 6, 0, 469, 0, 0, 0, 'Esdras Malyns - Alliance campaign'),
(30, 0, 255391, 0, 0, 47, 0, 255090, 66, 0, 0, 'Esdras Malyns - After the attack'),
(30, 0, 255391, 0, 0, 47, 0, 255096, 64, 0, 1, 'Esdras Malyns - Until the letter reaches Varian'),
(30, 0, 255392, 0, 0, 6, 0, 469, 0, 0, 0, 'Stromgarde Vindicator - Alliance campaign'),
(30, 0, 255392, 0, 0, 47, 0, 255090, 66, 0, 0, 'Stromgarde Vindicator - After the attack'),
(30, 0, 255392, 0, 0, 47, 0, 255096, 64, 0, 1, 'Stromgarde Vindicator - Until the letter reaches Varian'),
(30, 0, 255393, 0, 0, 6, 0, 469, 0, 0, 0, 'Prince Galen Trollbane - Alliance campaign'),
(30, 0, 255393, 0, 0, 47, 0, 255090, 66, 0, 0, 'Prince Galen Trollbane - After the attack'),
(30, 0, 255393, 0, 0, 47, 0, 255096, 64, 0, 1, 'Prince Galen Trollbane - Until the letter reaches Varian'),
(30, 0, 255394, 0, 0, 6, 0, 469, 0, 0, 0, 'Caretaker Nevlin - Alliance campaign'),
(30, 0, 255394, 0, 0, 47, 0, 255090, 66, 0, 0, 'Caretaker Nevlin - After the attack'),
(30, 0, 255394, 0, 0, 47, 0, 255096, 64, 0, 1, 'Caretaker Nevlin - Until the letter reaches Varian'),
(30, 0, 255395, 0, 0, 6, 0, 469, 0, 0, 0, 'Caretaker Weston - Alliance campaign'),
(30, 0, 255395, 0, 0, 47, 0, 255090, 66, 0, 0, 'Caretaker Weston - After the attack'),
(30, 0, 255395, 0, 0, 47, 0, 255096, 64, 0, 1, 'Caretaker Weston - Until the letter reaches Varian'),
(30, 0, 255396, 0, 0, 6, 0, 469, 0, 0, 0, 'Caretaker Alaric - Alliance campaign'),
(30, 0, 255396, 0, 0, 47, 0, 255090, 66, 0, 0, 'Caretaker Alaric - After the attack'),
(30, 0, 255396, 0, 0, 47, 0, 255096, 64, 0, 1, 'Caretaker Alaric - Until the letter reaches Varian'),
(30, 0, 255396, 0, 0, 47, 0, 255095, 64, 0, 0, 'Caretaker Alaric - After the regency passes to Lionel'),
(30, 0, 255399, 0, 0, 6, 0, 469, 0, 0, 0, 'Wynefrede Marten - Alliance campaign'),
(30, 0, 255399, 0, 0, 47, 0, 255090, 66, 0, 1, 'Wynefrede Marten - Before the attack'),
(30, 0, 255399, 0, 1, 6, 0, 469, 0, 0, 0, 'Wynefrede Marten - Alliance after the campaign'),
(30, 0, 255399, 0, 1, 47, 0, 255096, 64, 0, 0, 'Wynefrede Marten - Return to the normal garrison'),
(30, 0, 255400, 0, 0, 6, 0, 469, 0, 0, 0, 'Myrna - Alliance campaign'),
(30, 0, 255401, 0, 0, 6, 0, 469, 0, 0, 0, 'Sidney - Alliance campaign'),
(30, 0, 255402, 0, 0, 6, 0, 469, 0, 0, 0, 'Ellyn Sindony - Alliance campaign'),
(30, 0, 255403, 0, 0, 6, 0, 469, 0, 0, 0, 'Gabriell - Alliance campaign'),
(30, 0, 255404, 0, 0, 6, 0, 469, 0, 0, 0, 'Kaiden - Alliance campaign'),
(30, 0, 255405, 0, 0, 6, 0, 469, 0, 0, 0, 'Elisha - Alliance campaign'),
(30, 0, 255406, 0, 0, 6, 0, 469, 0, 0, 0, 'Wynefrede Marten - Alliance campaign'),
(30, 0, 255406, 0, 0, 47, 0, 255090, 66, 0, 0, 'Wynefrede Marten - After the attack'),
(30, 0, 255406, 0, 0, 47, 0, 255096, 64, 0, 1, 'Wynefrede Marten - Until the letter reaches Varian'),
(30, 0, 255407, 0, 0, 6, 0, 469, 0, 0, 0, 'Sergeant Kerrisk - Alliance campaign'),
(30, 0, 255407, 0, 0, 47, 0, 255090, 66, 0, 1, 'Sergeant Kerrisk - Before the attack'),
(30, 0, 255407, 0, 1, 6, 0, 469, 0, 0, 0, 'Sergeant Kerrisk - Alliance after the campaign'),
(30, 0, 255407, 0, 1, 47, 0, 255096, 64, 0, 0, 'Sergeant Kerrisk - Return to the normal garrison'),
(30, 0, 255408, 0, 0, 6, 0, 469, 0, 0, 0, 'Sergeant Kerrisk - Alliance campaign'),
(30, 0, 255408, 0, 0, 47, 0, 255090, 66, 0, 0, 'Sergeant Kerrisk - After the attack'),
(30, 0, 255408, 0, 0, 47, 0, 255096, 64, 0, 1, 'Sergeant Kerrisk - Until the letter reaches Varian'),
(30, 0, 255409, 0, 0, 6, 0, 469, 0, 0, 0, 'Subdued Hammerfall Grunt - Alliance campaign'),
(30, 0, 255409, 0, 0, 47, 0, 255092, 10, 0, 0, 'Subdued Hammerfall Grunt - Subdued at Go''Shek Farm'),
(30, 0, 255410, 0, 0, 6, 0, 469, 0, 0, 0, 'Subdued Hammerfall Grunt - Alliance campaign'),
(30, 0, 255410, 0, 0, 47, 0, 255092, 10, 0, 0, 'Subdued Hammerfall Grunt - Subdued at Go''Shek Farm'),
(30, 0, 255411, 0, 0, 6, 0, 469, 0, 0, 0, 'Zengu - Alliance campaign'),
(30, 0, 255411, 0, 0, 9, 0, 255094, 0, 0, 0, 'Zengu - Intercept the troll'),
(30, 0, 255412, 0, 0, 6, 0, 469, 0, 0, 0, 'Gnoll Mercenary - Alliance campaign'),
(30, 0, 255412, 0, 0, 9, 0, 255094, 0, 0, 0, 'Gnoll Mercenary - Intercept the troll'),
(30, 0, 255413, 0, 0, 6, 0, 469, 0, 0, 0, 'Lieutenant Valorcall - Alliance campaign'),
(30, 0, 255413, 0, 0, 47, 0, 255090, 66, 0, 0, 'Lieutenant Valorcall - After the attack'),
(30, 0, 255413, 0, 0, 47, 0, 255096, 64, 0, 1, 'Lieutenant Valorcall - Until the letter reaches Varian'),
(30, 0, 255413, 0, 0, 47, 0, 255092, 66, 0, 0, 'Lieutenant Valorcall - Reported back from the farm'),
(30, 0, 255413, 0, 0, 47, 0, 255095, 64, 0, 1, 'Lieutenant Valorcall - Until the blade returns'),
(30, 0, 255414, 0, 0, 6, 0, 469, 0, 0, 0, 'Lionel Valorcall - Alliance campaign'),
(30, 0, 255414, 0, 0, 47, 0, 255090, 66, 0, 0, 'Lionel Valorcall - After the attack'),
(30, 0, 255414, 0, 0, 47, 0, 255096, 64, 0, 1, 'Lionel Valorcall - Until the letter reaches Varian'),
(30, 0, 255414, 0, 0, 47, 0, 255095, 64, 0, 0, 'Lionel Valorcall - Once Lionel becomes regent'),
(30, 0, 255415, 0, 0, 6, 0, 469, 0, 0, 0, 'Caretaker Alaric - Alliance campaign'),
(30, 0, 255415, 0, 0, 47, 0, 255090, 66, 0, 0, 'Caretaker Alaric - After the attack'),
(30, 0, 255415, 0, 0, 47, 0, 255096, 64, 0, 1, 'Caretaker Alaric - Until the letter reaches Varian'),
(30, 0, 255415, 0, 0, 47, 0, 255095, 64, 0, 1, 'Caretaker Alaric - Before Alaric retires'),
(30, 0, 255416, 0, 0, 6, 0, 469, 0, 0, 0, 'Smith Galwell - Alliance campaign'),
(30, 0, 255416, 0, 0, 47, 0, 255090, 66, 0, 0, 'Smith Galwell - After the attack'),
(30, 0, 255416, 0, 0, 47, 0, 255096, 64, 0, 1, 'Smith Galwell - Until the letter reaches Varian'),
(30, 0, 255419, 0, 0, 6, 0, 469, 0, 0, 0, 'Shadow of Old - Alliance campaign'),
(30, 0, 255419, 0, 0, 9, 0, 255095, 0, 0, 0, 'Shadow of Old - Shadow cast by the Queen'),
(30, 0, 255411, 0, 1, 6, 0, 469, 0, 0, 0, 'Zengu - Alliance after the fight'),
(30, 0, 255411, 0, 1, 47, 0, 255094, 2, 0, 0, 'Zengu - Objective completed and still carrying the quest'),
(30, 0, 255411, 0, 1, 36, 1, 0, 0, 0, 1, 'Zengu - Keep the fallen body available for looting'),
(30, 0, 255412, 0, 1, 6, 0, 469, 0, 0, 0, 'Gnoll Mercenary - Alliance after the fight'),
(30, 0, 255412, 0, 1, 47, 0, 255094, 2, 0, 0, 'Gnoll Mercenary - Objective completed and still carrying the quest'),
(30, 0, 255412, 0, 1, 36, 1, 0, 0, 0, 1, 'Gnoll Mercenary - Keep the fallen body available for looting'),
(30, 0, 255388, 0, 1, 6, 0, 469, 0, 0, 0, 'Queen Sybell - Alliance after the fight'),
(30, 0, 255388, 0, 1, 47, 0, 255095, 2, 0, 0, 'Queen Sybell - Objective completed and still carrying the quest'),
(30, 0, 255388, 0, 1, 36, 1, 0, 0, 0, 1, 'Queen Sybell - Keep the fallen body available for looting'),
(15, 184341, 1, 0, 0, 9, 0, 255086, 0, 0, 0, 'Stephana Fryth - Check on the soldier'),
(22, 1, 255382, 0, 0, 9, 0, 255086, 0, 0, 0, 'Stephana Fryth - Recheck the visitor'),
(22, 1, 255383, 0, 0, 9, 0, 255088, 0, 0, 0, 'Voice From the Shadows - A player seeking hidden shadows'),
(22, 1, 255383, 0, 0, 1, 0, 355629, 0, 0, 0, 'Voice From the Shadows - True sight active'),
(22, 1, 255383, 0, 0, 3, 0, 355129, 0, 0, 0, 'Voice From the Shadows - Check for equipped Lenses of True Sight'),
(22, 1, 255383, 0, 0, 48, 0, 255088, 0, 0, 0, 'Voice From the Shadows - This voice is undiscovered'),
(22, 1, 255384, 0, 0, 9, 0, 255088, 0, 0, 0, 'Voice From the Shadows - A player seeking hidden shadows'),
(22, 1, 255384, 0, 0, 1, 0, 355629, 0, 0, 0, 'Voice From the Shadows - True sight active'),
(22, 1, 255384, 0, 0, 3, 0, 355129, 0, 0, 0, 'Voice From the Shadows - Check for equipped Lenses of True Sight'),
(22, 1, 255384, 0, 0, 48, 0, 255088, 1, 0, 0, 'Voice From the Shadows - This voice is undiscovered'),
(22, 1, 255385, 0, 0, 9, 0, 255088, 0, 0, 0, 'Voice From the Shadows - A player seeking hidden shadows'),
(22, 1, 255385, 0, 0, 1, 0, 355629, 0, 0, 0, 'Voice From the Shadows - True sight active'),
(22, 1, 255385, 0, 0, 3, 0, 355129, 0, 0, 0, 'Voice From the Shadows - Check for equipped Lenses of True Sight'),
(22, 1, 255385, 0, 0, 48, 0, 255088, 2, 0, 0, 'Voice From the Shadows - This voice is undiscovered'),
(22, 1, 255386, 0, 0, 9, 0, 255088, 0, 0, 0, 'Voice From the Shadows - A player seeking hidden shadows'),
(22, 1, 255386, 0, 0, 1, 0, 355629, 0, 0, 0, 'Voice From the Shadows - True sight active'),
(22, 1, 255386, 0, 0, 3, 0, 355129, 0, 0, 0, 'Voice From the Shadows - Check for equipped Lenses of True Sight'),
(22, 1, 255386, 0, 0, 48, 0, 255088, 3, 0, 0, 'Voice From the Shadows - This voice is undiscovered'),
(15, 184345, 1, 0, 0, 9, 0, 255091, 0, 0, 0, 'Sergeant Kerrisk - Campaign conversation'),
(15, 184345, 1, 0, 0, 48, 0, 255091, 0, 0, 0, 'Sergeant Kerrisk - Has not heard the order'),
(22, 1, 255408, 0, 0, 48, 0, 255091, 0, 0, 0, 'Sergeant Kerrisk - Still awaiting word'),
(22, 1, 255408, 0, 0, 9, 0, 255091, 0, 0, 0, 'Sergeant Kerrisk - Recheck the speaker'),
(15, 184343, 1, 0, 0, 9, 0, 255091, 0, 0, 0, 'Wynefrede Marten - Campaign conversation'),
(15, 184343, 1, 0, 0, 48, 0, 255091, 1, 0, 0, 'Wynefrede Marten - Has not heard the order'),
(22, 1, 255406, 0, 0, 48, 0, 255091, 1, 0, 0, 'Wynefrede Marten - Still awaiting word'),
(22, 1, 255406, 0, 0, 9, 0, 255091, 0, 0, 0, 'Wynefrede Marten - Recheck the speaker'),
(15, 184340, 1, 0, 0, 9, 0, 255091, 0, 0, 0, 'Innkeeper Sindony - Campaign conversation'),
(15, 184340, 1, 0, 0, 48, 0, 255091, 2, 0, 0, 'Innkeeper Sindony - Has not heard the order'),
(22, 1, 255344, 0, 0, 48, 0, 255091, 2, 0, 0, 'Innkeeper Sindony - Still awaiting word'),
(22, 1, 255344, 0, 0, 9, 0, 255091, 0, 0, 0, 'Innkeeper Sindony - Recheck the speaker'),
(15, 1843410, 1, 0, 0, 9, 0, 255091, 0, 0, 0, 'Smith Galwell - Campaign conversation'),
(15, 1843410, 1, 0, 0, 48, 0, 255091, 3, 0, 0, 'Smith Galwell - Has not heard the order'),
(22, 1, 255416, 0, 0, 48, 0, 255091, 3, 0, 0, 'Smith Galwell - Still awaiting word'),
(22, 1, 255416, 0, 0, 9, 0, 255091, 0, 0, 0, 'Smith Galwell - Recheck the speaker'),
(15, 184346, 1, 0, 0, 9, 0, 255092, 0, 0, 0, 'Subdued Hammerfall Grunt - Campaign conversation'),
(22, 1, 255409, 0, 0, 9, 0, 255092, 0, 0, 0, 'Subdued Hammerfall Grunt - Recheck the speaker'),
(15, 184347, 1, 0, 0, 9, 0, 255092, 0, 0, 0, 'Subdued Hammerfall Grunt - Campaign conversation'),
(22, 1, 255410, 0, 0, 9, 0, 255092, 0, 0, 0, 'Subdued Hammerfall Grunt - Recheck the speaker'),
(17, 0, 355633, 0, 0, 9, 0, 255092, 0, 0, 0, 'Mace of Mercy - Interrogate the attackers'),
(17, 0, 355633, 0, 0, 31, 1, 3, 2619, 0, 0, 'Mace of Mercy - Hammerfall Grunt'),
(17, 0, 355633, 0, 0, 38, 1, 35, 2, 0, 0, 'Mace of Mercy - Below thirty-five percent health'),
(17, 0, 355640, 0, 0, 9, 0, 255095, 0, 0, 0, 'Trol''kalar - Resisting Queen Sybell'),
(13, 2, 355640, 0, 0, 31, 0, 3, 255388, 0, 0, 'Trol''kalar - Stun only the Queen'),
(13, 1, 355647, 0, 0, 9, 0, 255095, 0, 0, 0, 'Shadow Crash - Only affect challengers'),
(22, 91, 2619, 0, 0, 31, 1, 3, 2619, 11453, 1, 'Hammerfall Grunt - Other sentries have no information'),
(22, 93, 2619, 0, 0, 31, 1, 3, 2619, 11453, 0, 'Hammerfall Grunt - Patrols and informed sentries know of Zengu'),
(22, 91, 2619, 0, 0, 31, 1, 3, 2619, 14778, 1, 'Hammerfall Grunt - Other sentries have no information'),
(22, 93, 2619, 0, 1, 31, 1, 3, 2619, 14778, 0, 'Hammerfall Grunt - Patrols and informed sentries know of Zengu'),
(22, 91, 2619, 0, 0, 31, 1, 3, 2619, 11435, 1, 'Hammerfall Grunt - Other sentries have no information'),
(22, 93, 2619, 0, 2, 31, 1, 3, 2619, 11435, 0, 'Hammerfall Grunt - Patrols and informed sentries know of Zengu'),
(22, 91, 2619, 0, 0, 31, 1, 3, 2619, 12004, 1, 'Hammerfall Grunt - Other sentries have no information'),
(22, 93, 2619, 0, 3, 31, 1, 3, 2619, 12004, 0, 'Hammerfall Grunt - Patrols and informed sentries know of Zengu'),
(22, 91, 2619, 0, 0, 31, 1, 3, 2619, 11439, 1, 'Hammerfall Grunt - Other sentries have no information'),
(22, 93, 2619, 0, 4, 31, 1, 3, 2619, 11439, 0, 'Hammerfall Grunt - Patrols and informed sentries know of Zengu'),
(22, 91, 2619, 0, 0, 31, 1, 3, 2619, 11524, 1, 'Hammerfall Grunt - Other sentries have no information'),
(22, 93, 2619, 0, 5, 31, 1, 3, 2619, 11524, 0, 'Hammerfall Grunt - Patrols and informed sentries know of Zengu'),
(22, 91, 2619, 0, 0, 31, 1, 3, 2619, 12000, 1, 'Hammerfall Grunt - Other sentries have no information'),
(22, 93, 2619, 0, 6, 31, 1, 3, 2619, 12000, 0, 'Hammerfall Grunt - Patrols and informed sentries know of Zengu'),
(22, 91, 2619, 0, 0, 31, 1, 3, 2619, 11457, 1, 'Hammerfall Grunt - Other sentries have no information'),
(22, 93, 2619, 0, 7, 31, 1, 3, 2619, 11457, 0, 'Hammerfall Grunt - Patrols and informed sentries know of Zengu'),
(15, 184348, 1, 0, 0, 9, 0, 255096, 0, 0, 0, 'Lionel Valorcall - Resume an unfinished walk'),
(15, 184348, 1, 0, 0, 2, 0, 355134, 1, 0, 1, 'Lionel Valorcall - Still needs the letter'),
(22, 1, 255414, 0, 0, 104, 1, 1843441, 0, 0, 0, 'Lionel Valorcall - The regent is still at his post'),
(22, 3, 255414, 0, 0, 104, 1, 1843441, 0, 0, 0, 'Lionel Valorcall - The regent is still at his post'),
(22, 3, 255414, 0, 0, 9, 0, 255096, 0, 0, 0, 'Lionel Valorcall - Resume unfinished escort'),
(22, 3, 255414, 0, 0, 2, 0, 355134, 1, 0, 1, 'Lionel Valorcall - Still needs the letter'),
(17, 0, 1843441, 0, 0, 31, 0, 3, 255414, 0, 0, 'Lionel Valorcall - Only Lionel hands over the letter'),
(17, 0, 1843441, 0, 0, 9, 1, 255096, 0, 0, 0, 'Lionel Valorcall - Accepted the walk'),
(17, 0, 1843441, 0, 0, 36, 1, 0, 0, 0, 0, 'Lionel Valorcall - Recipient must be alive'),
(17, 0, 1843441, 0, 0, 35, 1, 0, 15, 4, 0, 'Lionel Valorcall - Companion within reach in the crypt'),
(17, 0, 1843441, 0, 0, 2, 1, 355134, 1, 1, 1, 'Lionel Valorcall - No earlier letter'),
(30, 1, 255046, 0, 0, 9, 0, 255084, 0, 0, 0, 'Chalice of Opal Voices - Collecting for Stromgarde'),
(30, 1, 255047, 0, 0, 9, 0, 255084, 0, 0, 0, 'Ring of the Mad Queen - Collecting for Stromgarde'),
(30, 1, 255048, 0, 0, 9, 0, 255085, 0, 0, 0, 'Syndicate Spellbook - Collecting for Stromgarde');

-- Mace of Mercy still uses its original explicit enemy, melee range, health limit and visual.
-- The native melee check can always miss with untrained weapon skill. Copy the 355633 DBC row
-- and add only AttributesEx3 ALWAYS_HIT. Retain any existing server fields on reapplication.
INSERT IGNORE INTO `spell_dbc` (`ID`, `Attributes`, `AttributesEx2`, `AttributesEx3`, `FacingCasterFlags`,
  `TargetAuraState`, `CastingTimeIndex`, `InterruptFlags`, `AuraInterruptFlags`, `ProcChance`, `MaxLevel`,
  `BaseLevel`, `SpellLevel`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `EffectDieSides_1`,
  `EffectBasePoints_1`, `ImplicitTargetA_1`, `SpellVisualID_1`, `SpellIconID`, `SpellPriority`, `Name_Lang_enUS`,
  `Name_Lang_Mask`, `NameSubtext_Lang_Mask`, `Description_Lang_enUS`, `Description_Lang_Mask`,
  `AuraDescription_Lang_enUS`, `AuraDescription_Lang_Mask`, `DefenseType`, `PreventionType`,
  `EffectChainAmplitude_1`, `EffectChainAmplitude_2`, `EffectChainAmplitude_3`, `SchoolMask`,
  `EffectBonusMultiplier_1`) VALUES
(355633, 262160, 4, 262144, 1, 13, 1, 14, 524288, 101, 83, 1, 1, 2, -1, 3, 1, 149, 6, 1165, 559, 50, 'Mace of Mercy', 16712190, 16712190, 'Incapacitates an injured Hammerfall Grunt.\r\n\r\nOnly usable on creatures below 35% Health.', 16712190, 'Incapacitates an injured Hammerfall Grunt.\r\n\r\nOnly usable on creatures below 35% Health.', 16712190, 2, 2, 1, 1, 1, 1, 1);

UPDATE `spell_dbc` SET `AttributesEx3` = `AttributesEx3` | 262144 WHERE `ID` = 355633 AND (`AttributesEx3` & 262144) = 0;

-- Stromgarde Worldforged pickups. Keep each existing spawn, script and loot table.
START TRANSACTION;

-- Rest the staff along the candlelit ledge in the crypt.
UPDATE `gameobject`
SET `position_x` = -1574.65, `position_y` = -1907.825, `position_z` = 48.629893, `orientation` = 0.23,
    `rotation0` = 0.001074026, `rotation1` = -0.009298146, `rotation2` = 0.114741662, `rotation3` = 0.993351268
WHERE `guid` = 6940218 AND `id` = 95840 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 1573.5) < 0.001 AND ABS(`position_y` + 1911.8) < 0.001
  AND (ABS(`position_z` - 48.625) < 0.001 OR ABS(`position_z` - 47.338) < 0.001) AND ABS(`orientation` - 2.19928) < 0.001;

-- Lean the buckler against the wardrobe next to the hearth.
UPDATE `gameobject`
SET `position_x` = -1550.586816, `position_y` = -1658.026265, `position_z` = 74.096942, `orientation` = 3.021568,
    `rotation0` = -0.520742015, `rotation1` = -0.378564409, `rotation2` = -0.725384883, `rotation3` = 0.243584717
WHERE `guid` = 6941170 AND `id` = 95839 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 1548.8) < 0.001 AND ABS(`position_y` + 1661.2) < 0.001
  AND ABS(`position_z` - 75.404) < 0.001 AND ABS(`orientation` - 1.24076) < 0.001;

-- Keep the stash at its recorded XY and follow the ground slope.
UPDATE `gameobject`
SET `position_x` = -1693, `position_y` = -1838, `position_z` = 81.856615, `orientation` = 4.23686,
    `rotation0` = 0.050891922, `rotation1` = 0.036349411, `rotation2` = -0.851940074, `rotation3` = 0.519891183
WHERE `guid` = 6940779 AND `id` = 95844 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 1693) < 0.001 AND ABS(`position_y` + 1838) < 0.001
  AND ABS(`position_z` - 81.07) < 0.001 AND ABS(`orientation` - 4.23686) < 0.001;

-- Lay the tome on the intact half of the sloping bench.
UPDATE `gameobject`
SET `position_x` = -1596.602318, `position_y` = -1834.451551, `position_z` = 69.32077, `orientation` = 2.115181,
    `rotation0` = 0.327088255, `rotation1` = 0.631481496, `rotation2` = 0.599597686, `rotation3` = 0.367051779
WHERE `guid` = 6941171 AND `id` = 95838 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 1596.5) < 0.001 AND ABS(`position_y` + 1833.7) < 0.001
  AND ABS(`position_z` - 69.347) < 0.001 AND ABS(`orientation` - 0.89954) < 0.001;

COMMIT;

-- Stromgarde. Keep the existing scripts, phases, quest credit and patrol types.
START TRANSACTION;

-- Barracks. Keep the Vindicator on the rug and clear of the beds.
UPDATE `creature`
SET `position_x` = -1547.07256, `position_y` = -1662.137742, `position_z` = 73.482954, `orientation` = 4.431234, `wander_distance` = 1.25
WHERE `guid` = 11410 AND `id` = 2585 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 5
  AND ABS(`position_x` + 1544.1) < 0.001 AND ABS(`position_y` + 1660.66) < 0.001
  AND ABS(`position_z` - 73.5835) < 0.001 AND ABS(`orientation` - 0.45344) < 0.001;

-- Inn. Keep the Troll Hunter in the side aisle and off the hearth.
UPDATE `creature`
SET `position_x` = -1607.692607, `position_y` = -1651.242443, `position_z` = 68.238498, `orientation` = 5.902622, `wander_distance` = 1
WHERE `guid` = 14612 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` + 1608.8) < 0.001 AND ABS(`position_y` + 1651.05) < 0.001
  AND ABS(`position_z` - 68.1707) < 0.001 AND ABS(`orientation` - 3.14862) < 0.001;

-- Inn kitchen. Stand beside the chopping block.
UPDATE `creature`
SET `position_x` = -1589.415973, `position_y` = -1630.122321, `position_z` = 68.222445, `orientation` = 5.402622
WHERE `guid` = 14611 AND `id` = 2585 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1586.1) < 0.001 AND ABS(`position_y` + 1628.74) < 0.001
  AND ABS(`position_z` - 68.7233) < 0.001 AND ABS(`orientation` - 5.60115) < 0.001;

-- Smithy. Move the Troll Hunter to the weapon rack opposite the furnace.
UPDATE `creature`
SET `position_x` = -1639.12182, `position_y` = -1658.208566, `position_z` = 69.662993, `orientation` = 2.836408
WHERE `guid` = 14608 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1645.01) < 0.001 AND ABS(`position_y` + 1660.96) < 0.001
  AND ABS(`position_z` - 69.0798) < 0.001 AND ABS(`orientation` - 4.98349) < 0.001;

-- Smithy. Use the same floor beside the furnace in both phases.
UPDATE `creature`
SET `position_x` = -1645.959626, `position_y` = -1659.948023, `position_z` = 69.676277, `orientation` = 0.616408
WHERE `guid` = 12834001 AND `id` = 255347 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1640.28) < 0.001 AND ABS(`position_y` + 1660.76) < 0.001
  AND ABS(`position_z` - 69.642) < 0.001 AND ABS(`orientation` - 2.18) < 0.001;
UPDATE `creature`
SET `position_x` = -1645.959626, `position_y` = -1659.948023, `position_z` = 69.676277, `orientation` = 0.616408
WHERE `guid` = 12834038 AND `id` = 255416 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1640.28) < 0.001 AND ABS(`position_y` + 1660.76) < 0.001
  AND ABS(`position_z` - 69.642) < 0.001 AND ABS(`orientation` - 2.18) < 0.001;

-- Longhouse. Guard the aisle between the wardrobes and bunks.
UPDATE `creature`
SET `position_x` = -1504.1627, `position_y` = -1724.596227, `position_z` = 68.626884, `orientation` = 3.932388
WHERE `guid` = 14620 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1504.05) < 0.001 AND ABS(`position_y` + 1722.82) < 0.001
  AND ABS(`position_z` - 69.0807) < 0.001 AND ABS(`orientation` - 5.71604) < 0.001;

-- Keep the two outdoor patrols clear of the longhouse walls.
UPDATE `creature`
SET `position_z` = 67.019121, `wander_distance` = 3.75
WHERE `guid` = 14622 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` + 1522.76) < 0.001 AND ABS(`position_y` + 1760.03) < 0.001
  AND ABS(`position_z` - 67.1573) < 0.001 AND ABS(`orientation` - 0.486498) < 0.001;
UPDATE `creature`
SET `position_z` = 67.956035, `wander_distance` = 1.5
WHERE `guid` = 14626 AND `id` = 2585 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 3
  AND ABS(`position_x` + 1504.84) < 0.001 AND ABS(`position_y` + 1762.03) < 0.001
  AND ABS(`position_z` - 68.7862) < 0.001 AND ABS(`orientation` - 4.02844) < 0.001;

-- Set the remaining raised or sunken posts on the local walking surface.
UPDATE `creature`
SET `position_z` = 69.261001
WHERE `guid` = 14610 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1649.05) < 0.001 AND ABS(`position_y` + 1706.52) < 0.001
  AND ABS(`position_z` - 69.1256) < 0.001 AND ABS(`orientation` - 5.74404) < 0.001;
UPDATE `creature`
SET `position_z` = 68.109565
WHERE `guid` = 14614 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1651.96) < 0.001 AND ABS(`position_y` + 1628.02) < 0.001
  AND ABS(`position_z` - 68.8343) < 0.001 AND ABS(`orientation` - 2.47161) < 0.001;
UPDATE `creature`
SET `position_z` = 67.138241
WHERE `guid` = 14617 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1563.03) < 0.001 AND ABS(`position_y` + 1714.86) < 0.001
  AND ABS(`position_z` - 67.3969) < 0.001 AND ABS(`orientation` - 3.92116) < 0.001;
UPDATE `creature`
SET `position_z` = 67.895679
WHERE `guid` = 14618 AND `id` = 2585 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1528.26) < 0.001 AND ABS(`position_y` + 1689.72) < 0.001
  AND ABS(`position_z` - 68.897) < 0.001 AND ABS(`orientation` - 4.81189) < 0.001;
UPDATE `creature`
SET `position_z` = 68.086693
WHERE `guid` = 14623 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1545.08) < 0.001 AND ABS(`position_y` + 1744.71) < 0.001
  AND ABS(`position_z` - 68.4095) < 0.001 AND ABS(`orientation` - 5.65337) < 0.001;
UPDATE `creature`
SET `position_z` = 68.565853
WHERE `guid` = 14630 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 3
  AND ABS(`position_x` + 1542.16) < 0.001 AND ABS(`position_y` + 1773.03) < 0.001
  AND ABS(`position_z` - 68.7674) < 0.001 AND ABS(`orientation` - 4.79417) < 0.001;

-- Crypt. Weston looks across the chamber, Alaric watches the stairs and Nevlin turns toward Alaric.
UPDATE `creature`
SET `orientation` = 5.88
WHERE `guid` = 11527 AND `id` = 2781 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1578.81) < 0.001 AND ABS(`position_y` + 1913.16) < 0.001
  AND ABS(`position_z` - 47.4377) < 0.001 AND ABS(`orientation` - 3.47247) < 0.001;
UPDATE `creature`
SET `orientation` = 4.87
WHERE `guid` = 11531 AND `id` = 2782 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1565.7) < 0.001 AND ABS(`position_y` + 1909.84) < 0.001
  AND ABS(`position_z` - 47.4377) < 0.001 AND ABS(`orientation` - 3.34318) < 0.001;
UPDATE `creature`
SET `orientation` = 2.52
WHERE `guid` = 11532 AND `id` = 2780 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1560.81) < 0.001 AND ABS(`position_y` + 1918.54) < 0.001
  AND ABS(`position_z` - 47.1491) < 0.001 AND ABS(`orientation` - 2.87929) < 0.001;

-- Alaric after his return to the crypt. Leave the fallen actors alone.
UPDATE `creature`
SET `orientation` = 4.65
WHERE `guid` = 12834021 AND `id` = 255396 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1564.03) < 0.001 AND ABS(`position_y` + 1910.75) < 0.001
  AND ABS(`position_z` - 47.338) < 0.001 AND ABS(`orientation` - 2.72) < 0.001;

-- Stromgarde Has Fallen. Keep the fourth informant pin with the smith.
UPDATE `quest_poi_points` SET `X` = -1646, `Y` = -1660
WHERE `QuestID` = 255091 AND `Idx1` = 4 AND `Idx2` = 0 AND `X` = -1640 AND `Y` = -1661;

-- Two adjoining sets of burning logs on the soot patch. These stock cooking fires have no damage script.
DELETE FROM `gameobject`
WHERE `map` = 0 AND `Comment` = 'Stromgarde inn - Main hearth'
  AND (`guid`, `id`) IN ((12834011, 3797), (12834012, 3798));
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`,
 `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12834011, 3797, 0, 45, 324, -1606.151187, -1642.573485, 68.233509, 4.002622, -0.908751092, 0.417338535, 900, 100, 1, 'Stromgarde inn - Main hearth'),
(12834012, 3798, 0, 45, 324, -1607.177074, -1643.353265, 68.216787, 0.861029, 0.417338535, 0.908751092, 900, 100, 1, 'Stromgarde inn - Main hearth');

COMMIT;

-- Can You Hear the Shadows? Reconstructed from a player's recollection.
-- Keep the personal death scene and visit credit. No kill objective or shared spawn.
START TRANSACTION;

INSERT INTO `creature_template`
(`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `type`, `flags_extra`, `AIName`) VALUES
(1843403, 'Shadow Elemental', 37, 37, 7, 1, 2000, 2000, 4, 64, 'SmartAI')
ON DUPLICATE KEY UPDATE `entry` = IF(`name` = 'Shadow Elemental' AND `AIName` = 'SmartAI', 1843403, NULL);

-- Match the four lens apparitions seen during the search.
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1843403 AND `Idx` = 0 AND `CreatureDisplayID` IN (1130, 4629);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(1843403, 0, 4629, 1, 1);

-- Summon at Stephana's position. Flags 3 give each visitor their own attacker.
-- The elemental only targets its summoner, after a beat for the fall. Remove
-- it on death or after eight seconds outside combat if the visitor leaves.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (255382, 1843403);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255382, 0, 0, 1, 62, 0, 100, 0, 184341, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - On selection - Close the conversation'),
(255382, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 355654, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - Linked - Stephana Death Anim'),
(255382, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843420, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - Linked - Credit the visitor and change the scene'),
(255382, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 1843403, 2, 8000, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - After visit credit - Summon a personal shadow'),
(1843403, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadow Elemental - On summon - Do not seek nearby targets'),
(1843403, 0, 1, 0, 60, 0, 100, 1, 1300, 1300, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadow Elemental - After Stephana falls - Attack the visitor');

COMMIT;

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

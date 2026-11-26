-- Loch Modan docks and the Thelsamar Ferry: ferrymen, two rowboat ferries (vehicle 548), the fishing quay,
-- Boatripper, Old Scuttles and quests 18174/18175. Needs npc_coa_thelsamar_ferry, spell_coa_ride_ferry and
-- spell_coa_leave_ferry (AscensionThelsamarFerry.cpp). Sources and grades: plan folder NOTES.md.
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
VALUES
(255397, 0, 0, 0, 0, 0, 'Thelsamar Ferry', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 768, 2048, 0, 0, 10, 1048576, 0, 0, 0, 0, 548, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 999, 1, 0, 0, 'npc_coa_thelsamar_ferry', 0),
(255398, 0, 0, 0, 0, 0, 'Thelsamar Ferry', NULL, NULL, 0, 1, 1, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 768, 2048, 0, 0, 10, 1048576, 0, 0, 0, 0, 548, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 999, 1, 0, 0, 'npc_coa_thelsamar_ferry', 0),
(483936, 0, 0, 0, 0, 0, 'Brinna Steelrow', 'Loch Ferryman', NULL, 48393600, 15, 15, 0, 55, 1, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.264, 1.1, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(483937, 0, 0, 0, 0, 0, 'Thurdan Steelrow', 'Loch Ferryman', NULL, 48393700, 15, 15, 0, 55, 1, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.264, 1.1, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(41700, 0, 0, 0, 0, 0, 'Kazrik Deepdelve', NULL, NULL, 0, 15, 15, 0, 55, 2, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 0.96, 1.0, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(41701, 0, 0, 0, 0, 0, 'Kara Deepdelve', NULL, NULL, 0, 15, 15, 0, 55, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 0.96, 1.0, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(41698, 0, 0, 0, 0, 0, 'Thragan Lureforge', 'Fishing Supplies', NULL, 0, 15, 15, 0, 55, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 0.96, 1.0, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(483933, 0, 0, 0, 0, 0, 'Thelsamar Fisher', NULL, NULL, 0, 15, 15, 0, 55, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.21344, 1.1, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(483934, 0, 0, 0, 0, 0, 'Enraged Fisherman', NULL, NULL, 0, 15, 15, 0, 55, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.21344, 1.1, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(483935, 0, 0, 0, 0, 0, 'Belgrim Timberforge', NULL, NULL, 0, 15, 15, 0, 55, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.264, 1.1, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(764621, 0, 0, 0, 0, 0, 'Borin Deephook', 'Fisherman', NULL, 76462100, 15, 15, 0, 55, 1, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 999, 1, 0, 2, '', 0),
(255449, 0, 0, 0, 0, 0, 'Boatripper', 'Terror of the Loch', NULL, 0, 22, 22, 0, 14, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 4, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 0, 2048, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 3.0, 1.0, 1.0, 1.0, 0, 999, 1, 0, 0, '', 0)
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = VALUES(`difficulty_entry_1`), `difficulty_entry_2` = VALUES(`difficulty_entry_2`), `difficulty_entry_3` = VALUES(`difficulty_entry_3`), `KillCredit1` = VALUES(`KillCredit1`), `KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`), `subname` = VALUES(`subname`), `IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `speed_swim` = VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`), `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`), `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` = VALUES(`pickpocketloot`), `skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`), `VehicleId` = VALUES(`VehicleId`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`), `RacialLeader` = VALUES(`RacialLeader`), `movementId` = VALUES(`movementId`), `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`), `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
UPDATE `creature_template` SET `minlevel` = 20, `maxlevel` = 20, `faction` = 14, `BaseAttackTime` = 2000, `RangeAttackTime` = 2000 WHERE `entry` = 71830;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (255397, 255398, 255449, 764621, 483936, 483937, 41700, 41701, 41698, 483935, 483933, 483934);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(255397, 0, 404329, 1.0, 1.0, 0),
(255398, 0, 404329, 1.0, 1.0, 0),
(255449, 0, 32322, 1.0, 1.0, 0),
(764621, 0, 1848, 1.0, 1.0, 0),
(483936, 0, 54, 1.0, 1.0, 0),
(483937, 0, 53, 1.0, 1.0, 0),
(41700, 0, 53, 1.0, 1.0, 0),
(41701, 0, 54, 1.0, 1.0, 0),
(41698, 0, 53, 1.0, 1.0, 0),
(483935, 0, 53, 1.0, 1.0, 0),
(483933, 0, 53, 1.0, 1.0, 0),
(483934, 0, 53, 1.0, 1.0, 0);
DELETE FROM `creature_display_preset` WHERE (`entry`, `display_id`) IN ((483936, 54), (483937, 53), (41700, 53), (41701, 54), (41698, 53), (483935, 53), (483933, 53), (483934, 53));
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(483936, 54, 3, 1, 1, 25, 8, 12, 1, 4, 0, 0, 0, 0, 144238, 9472, 9413, 6663, 0, 0, 0, 0),
(483937, 53, 3, 0, 1, 3, 6, 4, 4, 6, 0, 167384, 0, 5202, 14483, 6635, 3778, 154492, 0, 577, 0, 0),
(41700, 53, 3, 0, 1, 0, 9, 5, 7, 5, 0, 12928, 0, 0, 7777, 11053, 9399, 11072, 0, 0, 0, 0),
(41701, 54, 3, 1, 1, 1, 5, 9, 3, 3, 0, 0, 0, 590, 142376, 0, 3775, 11071, 2161, 0, 0, 0),
(41698, 53, 3, 0, 1, 2, 4, 3, 2, 7, 0, 0, 0, 1249, 142392, 0, 4208, 11015, 0, 2955, 0, 0),
(483935, 53, 3, 0, 1, 7, 10, 6, 0, 1, 0, 0, 0, 744, 10999, 6635, 3778, 154492, 0, 670, 0, 0),
(483933, 53, 3, 0, 1, 8, 3, 10, 6, 0, 0, 167379, 0, 590, 13227, 0, 11166, 11072, 0, 0, 0, 0),
(483934, 53, 3, 0, 1, 27, 15, 15, 16, 9, 0, 0, 0, 0, 11212, 11143, 1233, 6663, 0, 10735, 0, 0);
DELETE FROM `creature_display_preset_variety` WHERE `entry` = 483933;
INSERT INTO `creature_display_preset_variety` (`entry`, `gender`, `skins`, `faces`, `hair_styles`, `hair_colors`, `facial_hairs`) VALUES
(483933, 0, '0-8', '0-20', '0-15', '0-9', '0-10');
DELETE FROM `creature_model_info` WHERE `DisplayID` = 404329;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(404329, 1.0, 0.0, 2, 0, 0);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (255397, 255398, 255449);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(255397, 0, 1, 1, 0, 0, 0, NULL),
(255398, 0, 1, 1, 0, 0, 0, NULL),
(255449, 0, 1, 0, 0, 0, 0, NULL);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (41700, 483933, 483934, 764621);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(41700, 1, 6365, 0, 0, 0),
(483933, 1, 6256, 0, 0, 0),
(483934, 1, 6256, 0, 0, 0),
(764621, 1, 6256, 0, 0, 0);
DELETE FROM `creature` WHERE `guid` BETWEEN 12142400 AND 12142414;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142400, 483936, 0, 38, 144, 1, 1, 0, -5164.0, -3167.0, 303.268, 1.571, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Brinna Steelrow, Thelsamar ferry pier'),
(12142401, 483937, 0, 38, 556, 1, 1, 0, -5458.0, -3692.5, 300.096, 4.712, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thurdan Steelrow, east-shore ferry pier'),
(12142402, 255397, 0, 38, 144, 1, 1, 0, -5160.0, -3176.0, 297.2, 4.712, 60, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thelsamar Ferry, moored at the Thelsamar pier'),
(12142403, 255398, 0, 38, 556, 1, 1, 0, -5457.0, -3686.6, 297.2, 0.437, 60, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thelsamar Ferry, moored at the east-shore pier'),
(12142404, 255449, 0, 38, 556, 1, 1, 0, -5425.0, -3395.0, 291.0, 0.0, 18000, 20.0, 0, 0, 0, 1, 0, 0, 0, '', 0, 0, 'Boatripper, deep water off the ferry lanes'),
(12142405, 41700, 0, 38, 144, 1, 1, 1, -5343.31, -3174.2, 303.32, 4.712, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Kazrik Deepdelve, quay chair'),
(12142406, 41701, 0, 38, 144, 1, 1, 0, -5339.5, -3171.5, 303.123, 3.758, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Kara Deepdelve, fishing quay'),
(12142407, 41698, 0, 38, 144, 1, 1, 0, -5316.8, -3168.8, 303.139, 4.712, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thragan Lureforge, fish stall awning'),
(12142408, 483933, 0, 38, 144, 1, 1, 1, -5300.0, -3183.3, 303.433, 4.712, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thelsamar Fisher, quay edge'),
(12142409, 483933, 0, 38, 144, 1, 1, 1, -5280.0, -3181.0, 303.343, 4.712, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thelsamar Fisher, quay edge'),
(12142410, 483933, 0, 38, 144, 1, 1, 1, -5325.0, -3181.0, 303.169, 4.712, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thelsamar Fisher, quay edge'),
(12142411, 483934, 0, 38, 144, 1, 1, 1, -5177.0, -3150.0, 303.359, 3.142, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Enraged Fisherman, Thelsamar ferry pier'),
(12142412, 483935, 0, 38, 144, 1, 1, 0, -5176.5, -3120.5, 302.046, 4.712, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Belgrim Timberforge, ferry pier shore'),
(12142413, 764621, 0, 38, 144, 1, 1, 1, -5279.2, -3137.0, 301.417, 4.712, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Borin Deephook, mini jetty'),
(12142414, 71830, 0, 38, 38, 1, 1, 0, -5489.11, -3514.18, 242.211, 5.7, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Old Scuttles, underwater cave');
DELETE FROM `creature_addon` WHERE `guid` IN (12142405, 12142408, 12142409, 12142410, 12142413);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142405, 0, 0, 5, 1, 0, 0, NULL),
(12142408, 0, 0, 0, 1, 379, 0, NULL),
(12142409, 0, 0, 0, 1, 379, 0, NULL),
(12142410, 0, 0, 0, 1, 379, 0, NULL),
(12142413, 0, 0, 0, 1, 379, 0, NULL);
DELETE FROM `waypoint_data` WHERE `id` IN (25539700, 25539800);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(25539700, 1, -5166.8, -3189.2, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 2, -5173.7, -3202.3, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 3, -5180.5, -3215.5, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 4, -5187.3, -3228.7, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 5, -5194.2, -3241.8, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 6, -5201.0, -3255.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 7, -5210.3, -3266.6, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 8, -5219.6, -3278.3, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 9, -5228.9, -3289.9, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 10, -5238.2, -3301.6, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 11, -5247.5, -3313.2, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 12, -5256.8, -3324.9, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 13, -5266.1, -3336.5, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 14, -5275.4, -3348.2, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 15, -5284.6, -3359.8, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 16, -5293.9, -3371.5, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 17, -5303.2, -3383.1, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 18, -5312.5, -3394.8, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 19, -5321.8, -3406.4, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 20, -5331.1, -3418.1, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 21, -5340.4, -3429.7, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 22, -5349.7, -3441.4, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 23, -5359.0, -3453.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 24, -5359.0, -3465.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 25, -5359.0, -3477.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 26, -5362.0, -3490.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 27, -5365.0, -3503.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 28, -5368.0, -3516.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 29, -5371.0, -3529.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 30, -5374.0, -3542.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 31, -5377.0, -3555.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 32, -5377.8, -3569.4, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 33, -5378.6, -3583.8, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 34, -5379.4, -3598.2, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 35, -5380.2, -3612.6, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 36, -5381.0, -3627.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 37, -5377.0, -3633.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 38, -5377.0, -3647.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 39, -5377.0, -3661.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 40, -5387.0, -3671.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 41, -5393.0, -3676.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 42, -5399.0, -3681.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 43, -5412.0, -3680.5, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 44, -5425.0, -3680.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 45, -5438.0, -3679.5, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 46, -5451.0, -3679.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 47, -5457.0, -3677.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 48, -5463.0, -3679.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539700, 49, -5472.0, -3678.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 1, -5445.0, -3681.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 2, -5433.0, -3681.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 3, -5421.0, -3681.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 4, -5409.0, -3681.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 5, -5397.0, -3681.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 6, -5391.0, -3675.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 7, -5385.0, -3669.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 8, -5380.0, -3663.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 9, -5375.0, -3657.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 10, -5377.0, -3643.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 11, -5379.0, -3629.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 12, -5380.0, -3620.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 13, -5381.0, -3611.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 14, -5379.0, -3601.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 15, -5377.0, -3591.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 16, -5377.0, -3579.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 17, -5377.0, -3567.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 18, -5377.0, -3555.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 19, -5377.0, -3543.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 20, -5371.3, -3530.3, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 21, -5365.7, -3517.7, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 22, -5360.0, -3505.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 23, -5354.3, -3492.3, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 24, -5348.7, -3479.7, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 25, -5343.0, -3467.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 26, -5337.3, -3454.3, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 27, -5331.7, -3441.7, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 28, -5326.0, -3429.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 29, -5320.3, -3416.3, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 30, -5314.7, -3403.7, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 31, -5309.0, -3391.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 32, -5300.4, -3380.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 33, -5291.9, -3369.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 34, -5283.3, -3358.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 35, -5274.7, -3347.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 36, -5266.1, -3336.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 37, -5257.6, -3325.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 38, -5249.0, -3314.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 39, -5240.4, -3303.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 40, -5231.9, -3292.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 41, -5223.3, -3281.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 42, -5214.7, -3270.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 43, -5206.1, -3259.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 44, -5197.6, -3248.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 45, -5189.0, -3237.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 46, -5184.5, -3224.5, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 47, -5180.0, -3212.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 48, -5175.5, -3199.5, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0),
(25539800, 49, -5171.0, -3187.0, 297.2, NULL, 8.0, 0, 1, 1, 0, 100, 0);
DELETE FROM `npc_text` WHERE `ID` IN (58503, 58504, 115694);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `em0_1`, `VerifiedBuild`) VALUES
(58503, 'Lookin'' fer passage across the Loch? This here ferry''s the best ye''ll get!', 'Lookin'' fer passage across the Loch? This here ferry''s the best ye''ll get!', 0, 0, 1.0, 0, 0, 0),
(58504, 'Ready ta head back to Thelsamar? It be a long walk, but only a short ferry ride.', 'Ready ta head back to Thelsamar? It be a long walk, but only a short ferry ride.', 0, 0, 1.0, 0, 0, 0),
(115694, 'These Loch Frenzy are the most vicious little biters in all the Eastern Kingdoms! Regular bobbers just can''t handle their aggressive strikes... lost three this morning alone.    Took me years to craft this special bobber. Reinforced with elemental water and a bit of truesilver. Only thing I''ve found that can withstand a Frenzy''s bite without snapping clean off. Haven''t seen another like it anywhere.', 'These Loch Frenzy are the most vicious little biters in all the Eastern Kingdoms! Regular bobbers just can''t handle their aggressive strikes... lost three this morning alone.    Took me years to craft this special bobber. Reinforced with elemental water and a bit of truesilver. Only thing I''ve found that can withstand a Frenzy''s bite without snapping clean off. Haven''t seen another like it anywhere.', 0, 0, 1.0, 0, 0, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (48393600, 48393700, 76462100);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(48393600, 58503),
(48393700, 58504),
(76462100, 115694);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (48393600, 48393700);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(48393600, 0, 0, '', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(48393700, 0, 0, '', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (48393600, 48393700);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 48393600, 0, 0, 0, 29, 0, 255397, 30, 0, 0, 0, 0, '', 'Brinna Steelrow ferry option: moored ferry 255397 within 30 yd'),
(15, 48393700, 0, 0, 0, 29, 0, 255398, 30, 0, 0, 0, 0, '', 'Thurdan Steelrow ferry option: moored ferry 255398 within 30 yd');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (355631, 355632);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 355631, 0, 0, 31, 0, 3, 255397, 0, 0, 0, 0, '', 'Ride Ferry targets the Thelsamar ferry 255397'),
(13, 1, 355632, 0, 0, 31, 0, 3, 255398, 0, 0, 0, 0, '', 'Ride Ferry targets the east-shore ferry 255398');
DELETE FROM `smart_scripts` WHERE `entryorguid` = -12142400 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-12142400, 0, 0, 1, 62, 0, 100, 0, 48393600, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Brinna Steelrow - On Gossip Option 0 Selected - Close Gossip'),
(-12142400, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 355631, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Brinna Steelrow - Linked - Invoker Cast ''Ride Ferry'' (Triggered)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = -12142401 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-12142401, 0, 0, 1, 62, 0, 100, 0, 48393700, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Thurdan Steelrow - On Gossip Option 0 Selected - Close Gossip'),
(-12142401, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 355632, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Thurdan Steelrow - Linked - Invoker Cast ''Ride Ferry'' (Triggered)');
DELETE FROM `spell_script_names` WHERE `spell_id` IN (355631, 355632, 355658);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(355631, 'spell_coa_ride_ferry'),
(355632, 'spell_coa_ride_ferry'),
(355658, 'spell_coa_leave_ferry');
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `Flags`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardFactionID1`, `RewardFactionValue1`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`, `VerifiedBuild`)
VALUES
(18174, 2, 19, 13, 38, 0, 0, 5, 0, 630, 8, 375250, 100, 1397885, 1, 0, -5500, -3480, 0, 47, 5, 'Lake Monsters', 'Kazrik Deepdelve wants you to cull the Young Threshadons in the Loch. Slay 8 Young Threshadons.', 'The threshadons in the Loch are gnawin'' holes through the nets and scarin'' off the good fish. If we don''t thin the young ones, there won''t be any catch worth braggin'' about.$B$BHead down to the water and cull the Young Threshadons before they grow too big to handle. Bring word back once it''s done.', '', 'Return to Kazrik Deepdelve at The Loch in Loch Modan.', 1224, 8, 'Young Threshadons slain', 0),
(18175, 2, 19, 13, 38, 1, 3, 6, 0, 720, 8, 375250, 150, 1397885, 1, 0, -5365, -3461, 0, 47, 6, 'The One That Scuttled Away', 'Warg Deepwater wants you to hunt down Old Scuttles in the Loch. Gather a small group and defeat Old Scuttles.', 'That blasted conniving crustacean!$B$BOld Scuttles has been snapping lines, and stealing bait for weeks now! We can scarce make a day’s catch with that overgrown crab lurkin’ in the shallows. The lads are at their wits’ end, and so am I.$B$BDo us a favor, will ye? Gather a few stout lads and put an end to Old Scuttles and his bait-nabbin’ mischief.', '', 'Return to Warg Deepwater at The Loch in Loch Modan.', 71830, 1, 'Old Scuttles slain', 0)
ON DUPLICATE KEY UPDATE `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`), `MinLevel` = VALUES(`MinLevel`), `QuestSortID` = VALUES(`QuestSortID`), `QuestInfoID` = VALUES(`QuestInfoID`), `SuggestedGroupNum` = VALUES(`SuggestedGroupNum`), `RewardXPDifficulty` = VALUES(`RewardXPDifficulty`), `RewardMoney` = VALUES(`RewardMoney`), `RewardMoneyDifficulty` = VALUES(`RewardMoneyDifficulty`), `Flags` = VALUES(`Flags`), `RewardItem1` = VALUES(`RewardItem1`), `RewardAmount1` = VALUES(`RewardAmount1`), `RewardItem2` = VALUES(`RewardItem2`), `RewardAmount2` = VALUES(`RewardAmount2`), `POIContinent` = VALUES(`POIContinent`), `POIx` = VALUES(`POIx`), `POIy` = VALUES(`POIy`), `POIPriority` = VALUES(`POIPriority`), `RewardFactionID1` = VALUES(`RewardFactionID1`), `RewardFactionValue1` = VALUES(`RewardFactionValue1`), `LogTitle` = VALUES(`LogTitle`), `LogDescription` = VALUES(`LogDescription`), `QuestDescription` = VALUES(`QuestDescription`), `AreaDescription` = VALUES(`AreaDescription`), `QuestCompletionLog` = VALUES(`QuestCompletionLog`), `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`), `ObjectiveText1` = VALUES(`ObjectiveText1`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
DELETE FROM `quest_request_items` WHERE `ID` IN (18174, 18175);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(18174, 0, 0, 'Those threshadons still chompin'' our lines? Push ''em back a bit so we can keep fishin''!', 0),
(18175, 0, 0, 'Old Scuttles still out there? I need that line-thief gone so we can fish in peace!', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (18174, 18175);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(18174, 0, 0, 0, 0, 0, 0, 0, 0, 'Good work!$B$BThe catch will hold for a while longer with those beasties thinned out.$B$BHere''s your share, and if the nets stay whole, maybe we''ll have real profit yet.', 0),
(18175, 0, 0, 0, 0, 0, 0, 0, 0, 'Ha! That crusty thief won''t be causin'' us any more grief, Many thanks!', 0);
DELETE FROM `creature_queststarter` WHERE `quest` = 18174;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(41700, 18174);
DELETE FROM `creature_questender` WHERE `quest` = 18174;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(41700, 18174);
DELETE FROM `quest_poi` WHERE `QuestID` IN (18174, 18175);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(18174, 0, 0, 0, 35, 0, 0, 1, 0),
(18174, 1, -1, 0, 35, 0, 0, 1, 0),
(18175, 0, 0, 0, 35, 0, 0, 1, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (18174, 18175);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(18174, 0, 0, -5552, -3380, 0),
(18174, 0, 1, -5494, -3609, 0),
(18174, 0, 2, -5411, -3644, 0),
(18174, 0, 3, -5351, -3619, 0),
(18174, 0, 4, -5294, -3582, 0),
(18174, 0, 5, -5108, -3339, 0),
(18174, 0, 6, -5220, -3230, 0),
(18174, 0, 7, -5417, -3250, 0),
(18174, 1, 0, -5343, -3175, 0),
(18175, 0, 0, -5489, -3514, 0);

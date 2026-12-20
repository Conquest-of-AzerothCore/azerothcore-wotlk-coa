-- Azshara. The missing groundskeeper, Trapped in Darkness and the Legash encampments.
-- The returned Dalenian and High Priestess are supplied by the companion Thel'dralor posts.
-- Duties of the Devout credits the rescue on 85008 hand-in at Aerithel, never at the cave mouth.

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags`, `unit_flags2`, `flags_extra`, `type`, `family`, `type_flags`, `rank`, `AIName`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `ExperienceModifier`, `lootid`, `mingold`, `maxgold`) VALUES
(916192, 'Groundskeeper Dalenian', 'Caretaker of the Fading Light', 50, 50, 35, 2, 2, 2000, 2000, 0, 2048, 0, 7, 0, 0, 0, 'SmartAI', 2.5, 1.0, 1, 0, 0, 0, 0),
(916200, 'Torturer Xorthal', '', 53, 53, 90, 0, 2, 2000, 2000, 0, 2048, 0, 3, 134, 1, 0, 'SmartAI', 2.0, 3.0, 1.1, 1, 916200, 180, 255),
(916201, 'Servant of Xorthal', '', 51, 52, 90, 0, 1, 2000, 2000, 0, 2048, 0, 3, 134, 1, 0, 'SmartAI', 1.0, 1.0, 1, 1, 916201, 91, 124),
(916202, 'Tortured Spirit', '', 51, 52, 21, 0, 2, 2000, 2000, 0, 2048, 0, 6, 229, 1, 0, 'SmartAI', 1.0, 1.0, 1, 1, 916202, 91, 124),
(916377, 'Summoned Treant', 'Dalenian''s Protector', 50, 50, 250, 0, 1, 2000, 2000, 0, 2048, 0, 7, 0, 0, 0, 'SmartAI', 1.312, 1.0, 1, 0, 0, 0, 0),
(765353, 'Quest Credit Dummy', 'Sinstalis / Bruce', 1, 1, 35, 0, 1, 2000, 2000, 33555202, 2048, 128, 10, 0, 0, 0, 'SmartAI', 1000.0, 1000.0, 0, 0, 0, 0, 0) AS incoming
ON DUPLICATE KEY UPDATE
  `name` = incoming.`name`,
  `subname` = incoming.`subname`,
  `minlevel` = incoming.`minlevel`,
  `maxlevel` = incoming.`maxlevel`,
  `faction` = incoming.`faction`,
  `npcflag` = incoming.`npcflag`,
  `unit_class` = incoming.`unit_class`,
  `BaseAttackTime` = incoming.`BaseAttackTime`,
  `RangeAttackTime` = incoming.`RangeAttackTime`,
  `unit_flags` = incoming.`unit_flags`,
  `unit_flags2` = incoming.`unit_flags2`,
  `flags_extra` = incoming.`flags_extra`,
  `type` = incoming.`type`,
  `family` = incoming.`family`,
  `type_flags` = incoming.`type_flags`,
  `rank` = incoming.`rank`,
  `AIName` = incoming.`AIName`,
  `HealthModifier` = incoming.`HealthModifier`,
  `ManaModifier` = incoming.`ManaModifier`,
  `DamageModifier` = incoming.`DamageModifier`,
  `ExperienceModifier` = incoming.`ExperienceModifier`,
  `lootid` = incoming.`lootid`,
  `mingold` = incoming.`mingold`,
  `maxgold` = incoming.`maxgold`;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (765353, 916192, 916200, 916201, 916202, 916377);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(916192, 0, 55, 1, 1.0),
(916200, 0, 2687, 1, 1.0),
(916201, 0, 2878, 1, 1.0),
(916202, 0, 10701, 1, 0.25),
(916202, 1, 10702, 1, 0.25),
(916202, 2, 146, 1, 0.25),
(916202, 3, 11423, 1, 0.25),
(916377, 0, 15485, 1, 1.0),
(765353, 0, 4629, 1, 1.0);

-- The captive and the groundskeeper at his post wear the same clothes and have the same face.
DELETE FROM `creature_display_preset` WHERE `entry` IN (916192);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(916192, 55, 4, 0, 11, 2, 3, 4, 6, 3, 0, 0, 0, 5260, 165955, 8590, 165879, 3797, 14382, 157891, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (916200, 916201);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(916200, 1, 5285, 0, 0),
(916201, 1, 14874, 14874, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (916192, 916200, 916201);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `auras`) VALUES
(916192, 8, 1, ''),
(916200, 0, 1, ''),
(916201, 0, 1, '');

-- Stock level references and local cloth, demonic and undead materials. Spirit sigils require an active objective.
DELETE FROM `creature_questitem` WHERE `CreatureEntry` IN (916202);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(916202, 0, 355003);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (916200, 916201, 916202);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(916200, 1, 1000153, 100, 0, 1, 0, 1, 1, 'Torturer Xorthal - World Loot Level 53'),
(916200, 14047, 0, 24.692, 0, 1, 0, 1, 2, 'Torturer Xorthal - Runecloth'),
(916200, 12662, 0, 4.0834, 0, 1, 0, 1, 1, 'Torturer Xorthal - Demonic Rune'),
(916200, 14256, 0, 3.7603, 0, 1, 0, 1, 1, 'Torturer Xorthal - Felcloth'),
(916201, 1, 1000151, 0, 0, 1, 5, 1, 1, 'Servant of Xorthal - World Loot Level 51'),
(916201, 2, 1000152, 0, 0, 1, 5, 1, 1, 'Servant of Xorthal - World Loot Level 52'),
(916201, 14047, 0, 24.692, 0, 1, 0, 1, 2, 'Servant of Xorthal - Runecloth'),
(916201, 12662, 0, 4.0834, 0, 1, 0, 1, 1, 'Servant of Xorthal - Demonic Rune'),
(916201, 14256, 0, 3.7603, 0, 1, 0, 1, 1, 'Servant of Xorthal - Felcloth'),
(916202, 1, 1000151, 0, 0, 1, 5, 1, 1, 'Tortured Spirit - World Loot Level 51'),
(916202, 2, 1000152, 0, 0, 1, 5, 1, 1, 'Tortured Spirit - World Loot Level 52'),
(916202, 14047, 0, 23.2236, 0, 1, 0, 1, 2, 'Tortured Spirit - Runecloth'),
(916202, 7972, 0, 5.465, 0, 1, 0, 1, 1, 'Tortured Spirit - Ichor of Undeath'),
(916202, 355003, 0, 100, 1, 1, 0, 1, 1, 'Tortured Spirit - Sigil of Thel''dralor');

-- Xorthal and the prisoner stand at the two recorded markers in the final chamber.
DELETE FROM `creature` WHERE `guid` IN (12841000, 12841001, 12841002, 12841010, 12841011, 12841012, 12841013, 12841014, 12841015, 12841016, 12841017, 12841018, 12841019, 12841020, 12841021, 12841022, 12841023, 12841024, 12841025, 12841026, 12841027);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `Comment`) VALUES
(12841000, 916192, 1, 0, 4999.31, -6932.33, 95.22, 1.439, 45, 'The captive at the ritual circle'),
(12841001, 916200, 1, 1, 5000.6, -6922.57, 95.155, 4.581, 180, 'Torturer Xorthal overlooks the circle'),
(12841002, 765353, 1, 0, 4895.16, -7008.36, 104.924, 1.33, 60, 'Find the cave entrance'),
(12841010, 916201, 1, 1, 4900.0, -6984.0, 103.361, 4.18, 420, 'Servant of Xorthal in the cave'),
(12841011, 916202, 1, 0, 4916.0, -6961.0, 105.483, 2.44, 420, 'Tortured Spirit in the cave'),
(12841012, 916201, 1, 1, 4933.007, -6943.206, 101.262, 4.47, 420, 'Servant of Xorthal in the cave'),
(12841013, 916202, 1, 0, 4934.489, -6918.261, 97.044, 5.6, 420, 'Tortured Spirit in the cave'),
(12841014, 916202, 1, 0, 4939.489, -6899.261, 97.071, 3.8, 420, 'Tortured Spirit in the cave'),
(12841015, 916201, 1, 1, 4943.04, -6878.44, 97.223, 4.14, 420, 'Servant of Xorthal in the cave'),
(12841016, 916202, 1, 0, 4965.093, -6873.08, 94.126, 2.45, 420, 'Tortured Spirit in the cave'),
(12841017, 916201, 1, 1, 4989.0, -6858.0, 87.021, 3.89, 420, 'Servant of Xorthal in the cave'),
(12841018, 916202, 1, 0, 4985.0, -6832.0, 83.124, 4.85, 420, 'Tortured Spirit in the cave'),
(12841019, 916201, 1, 1, 4964.0, -6847.0, 79.011, 1.26, 420, 'Servant of Xorthal in the cave'),
(12841020, 916202, 1, 0, 4965.435, -6867.481, 78.24, 5.82, 420, 'Tortured Spirit in the cave'),
(12841021, 916202, 1, 0, 4964.811, -6891.948, 78.117, 1.5, 420, 'Tortured Spirit in the cave'),
(12841022, 916201, 1, 1, 4958.0, -6919.0, 78.102, 1.72, 420, 'Servant of Xorthal in the cave'),
(12841023, 916202, 1, 0, 4974.0, -6918.0, 81.262, 3.86, 420, 'Tortured Spirit in the cave'),
(12841024, 916202, 1, 0, 4982.811, -6891.948, 89.812, 5.4, 420, 'Tortured Spirit in the cave'),
(12841025, 916201, 1, 1, 4997.0, -6907.0, 94.345, 2.24, 420, 'Servant of Xorthal in the cave'),
(12841026, 916202, 1, 0, 4923.0, -6897.0, 104.938, 1.07, 420, 'Tortured Spirit in the cave'),
(12841027, 916201, 1, 1, 4916.0, -6916.0, 105.973, 1.37, 420, 'Servant of Xorthal in the cave');

-- Worn Diary Data1 is the client quest-list field. The queststarter relation binds it to 85007.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data8`) VALUES
(10190, 2, 6619, 'Worn Diary', 1, 0, 85008, 1, 0, 1),
(955152, 3, 406, 'Stolen Thel''dralor Offering', 2, 57, 955152, 0, 1, 85015) AS incoming
ON DUPLICATE KEY UPDATE
  `type` = incoming.`type`,
  `displayId` = incoming.`displayId`,
  `name` = incoming.`name`,
  `size` = incoming.`size`,
  `Data0` = incoming.`Data0`,
  `Data1` = incoming.`Data1`,
  `Data2` = incoming.`Data2`,
  `Data3` = incoming.`Data3`,
  `Data8` = incoming.`Data8`;

DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` IN (955152);
INSERT INTO `gameobject_questitem` (`GameObjectEntry`, `Idx`, `ItemId`) VALUES
(955152, 0, 916011);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (955152);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(955152, 916011, 0, 100, 1, 1, 0, 1, 1, 'Stolen Thel''dralor Offering - Demonic Thieves');

-- The journal rests beside bottles on the stone table. The small relics follow the slope of each campsite.
DELETE FROM `gameobject` WHERE `guid` IN (12841000, 12841010, 12841011, 12841012, 12841013, 12841014, 12841015, 12841016, 12841017, 12841018, 12841019, 12841020, 12841021, 12841022, 12841023);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12841000, 10190, 1, 4844.01, -6951.1, 107.177, 2.87, 0, 0, 0.99079384, 0.13537935, 60, 255, 1, 'Groundskeeper Dalenian''s Worn Diary'),
(12841010, 955152, 1, 4750.52, -6630.45, 115.468, 2.23, 0.12591099, 0.04398538, 0.89380245, 0.42816924, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841011, 955152, 1, 4741.372, -6621.169, 117.2, 3.82, 0.09428472, 0.0112461, 0.93940049, -0.32940951, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841012, 955152, 1, 4768.719, -6620.446, 111.709, 3.05, 0.00339443, 0.0037204, 0.99893943, 0.04576728, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841013, 955152, 1, 4763.421, -6644.887, 112.044, 1.15, 0.0410108, 0.03441421, 0.54276115, 0.83817905, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841014, 955152, 1, 4773.7, -6641.7, 111.698, 5.41, 0.00014569, -0.00042326, 0.42285406, -0.90619768, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841015, 955152, 1, 4779.996, -6638.63, 111.712, 4.07, 0.00355434, 0.00582652, 0.89414817, -0.44771918, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841016, 955152, 1, 4782.6, -6626.1, 112.371, 0.68, 0.01936992, -0.0865926, 0.33128629, 0.93934867, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841017, 955152, 1, 4517.97, -6387.77, 128.115, 1.15, 0.09314197, -0.00432693, 0.54492962, 0.8332812, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841018, 955152, 1, 4510.4, -6397.4, 127.176, 2.63, 0.03615959, -0.09145043, 0.96159007, 0.25626908, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841019, 955152, 1, 4504.63, -6397.162, 127.283, 1.05, 0.04013484, -0.01643058, 0.50152913, 0.8640531, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841020, 955152, 1, 4493.339, -6399.649, 126.57, 4.45, -0.03446913, 0.01935942, 0.79325689, -0.60760234, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841021, 955152, 1, 4494.34, -6366.575, 125.283, 2.42, -0.09649889, -0.00612016, 0.9324699, 0.34806666, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841022, 955152, 1, 4522.679, -6366.349, 128.571, 3.8, 0.05716445, 0.05838475, 0.94226204, -0.32475482, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841023, 955152, 1, 4521.431, -6377.587, 129.011, 5.89, -0.03573297, -0.05367706, 0.19636115, -0.97840903, 60, 255, 1, 'Stolen offering at the central Legash encampment');

DELETE FROM `gameobject_queststarter` WHERE `quest` IN (85007);
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(10190, 85007);

DELETE FROM `creature_queststarter` WHERE `quest` IN (85008, 85013, 85014, 85015, 85016);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916192, 85008),
(916188, 85013),
(916177, 85014),
(916177, 85015),
(916177, 85016);

DELETE FROM `creature_questender` WHERE `quest` IN (85007, 85008, 85013, 85014, 85015, 85016);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916192, 85007),
(916188, 85008),
(916177, 85013),
(916177, 85014),
(916177, 85015),
(916188, 85016);

-- Follow the winding lower gallery under the upper ramp and emerge on safe outdoor terrain.
DELETE FROM `waypoints` WHERE `entry` IN (1844100);
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(1844100, 1, 5000.179, -6926.503, 95.219, 'Groundskeeper Dalenian'),
(1844100, 2, 5001, -6921, 95.148, 'Groundskeeper Dalenian'),
(1844100, 3, 4999.725, -6915.688, 94.944, 'Groundskeeper Dalenian'),
(1844100, 4, 4998.6, -6911, 94.72, 'Groundskeeper Dalenian'),
(1844100, 5, 4996.184, -6906.079, 94.293, 'Groundskeeper Dalenian'),
(1844100, 6, 4994.556, -6902.763, 93.468, 'Groundskeeper Dalenian'),
(1844100, 7, 4993.2, -6900, 92.541, 'Groundskeeper Dalenian'),
(1844100, 8, 4992.413, -6897.412, 91.254, 'Groundskeeper Dalenian'),
(1844100, 9, 4991.8, -6895.4, 90.501, 'Groundskeeper Dalenian'),
(1844100, 10, 4988, -6894, 90.105, 'Groundskeeper Dalenian'),
(1844100, 11, 4986.0, -6895.0, 90.101, 'Groundskeeper Dalenian'),
(1844100, 12, 4982, -6897, 88.756, 'Groundskeeper Dalenian'),
(1844100, 13, 4981, -6905, 86.5, 'Groundskeeper Dalenian'),
(1844100, 14, 4980, -6913, 82.93, 'Groundskeeper Dalenian'),
(1844100, 15, 4976.897, -6916.621, 81.55, 'Groundskeeper Dalenian'),
(1844100, 16, 4974, -6920, 80.569, 'Groundskeeper Dalenian'),
(1844100, 17, 4969.778, -6924.222, 79.128, 'Groundskeeper Dalenian'),
(1844100, 18, 4968, -6926, 78.981, 'Groundskeeper Dalenian'),
(1844100, 19, 4964.4, -6924.8, 78.227, 'Groundskeeper Dalenian'),
(1844100, 20, 4962, -6924, 78.141, 'Groundskeeper Dalenian'),
(1844100, 21, 4957, -6918, 78.228, 'Groundskeeper Dalenian'),
(1844100, 22, 4958.032, -6912.839, 78.252, 'Groundskeeper Dalenian'),
(1844100, 23, 4959, -6908, 78.29, 'Groundskeeper Dalenian'),
(1844100, 24, 4962.073, -6901.854, 78.145, 'Groundskeeper Dalenian'),
(1844100, 25, 4965, -6896, 78.192, 'Groundskeeper Dalenian'),
(1844100, 26, 4965, -6888, 78.1, 'Groundskeeper Dalenian'),
(1844100, 27, 4964.478, -6880.174, 78.25, 'Groundskeeper Dalenian'),
(1844100, 28, 4964, -6873, 78.223, 'Groundskeeper Dalenian'),
(1844100, 29, 4963.771, -6867.743, 78.11, 'Groundskeeper Dalenian'),
(1844100, 30, 4963.571, -6863.143, 78.148, 'Groundskeeper Dalenian'),
(1844100, 31, 4963.357, -6858.214, 78.171, 'Groundskeeper Dalenian'),
(1844100, 32, 4963.171, -6853.943, 78.192, 'Groundskeeper Dalenian'),
(1844100, 33, 4963, -6850, 78.585, 'Groundskeeper Dalenian'),
(1844100, 34, 4965.111, -6844.194, 79.565, 'Groundskeeper Dalenian'),
(1844100, 35, 4967, -6839, 80.525, 'Groundskeeper Dalenian'),
(1844100, 36, 4969.0, -6837.0, 81.421, 'Groundskeeper Dalenian'),
(1844100, 37, 4973, -6833, 82.549, 'Groundskeeper Dalenian'),
(1844100, 38, 4976.871, -6832.613, 83.441, 'Groundskeeper Dalenian'),
(1844100, 39, 4983, -6832, 83.186, 'Groundskeeper Dalenian'),
(1844100, 40, 4987.148, -6834.963, 83.372, 'Groundskeeper Dalenian'),
(1844100, 41, 4990, -6837, 83.895, 'Groundskeeper Dalenian'),
(1844100, 42, 4990.516, -6842.161, 84.561, 'Groundskeeper Dalenian'),
(1844100, 43, 4991, -6847, 85.433, 'Groundskeeper Dalenian'),
(1844100, 44, 4990.471, -6852.824, 86.14, 'Groundskeeper Dalenian'),
(1844100, 45, 4990, -6858, 86.93, 'Groundskeeper Dalenian'),
(1844100, 46, 4986, -6865, 88.165, 'Groundskeeper Dalenian'),
(1844100, 47, 4981, -6869, 89.237, 'Groundskeeper Dalenian'),
(1844100, 48, 4973, -6872, 91.489, 'Groundskeeper Dalenian'),
(1844100, 49, 4965.66, -6872.0, 93.662, 'Groundskeeper Dalenian'),
(1844100, 50, 4958, -6872, 95.178, 'Groundskeeper Dalenian'),
(1844100, 51, 4953.757, -6873.273, 95.902, 'Groundskeeper Dalenian'),
(1844100, 52, 4950.121, -6874.364, 97.032, 'Groundskeeper Dalenian'),
(1844100, 53, 4948, -6875, 97.116, 'Groundskeeper Dalenian'),
(1844100, 54, 4944.786, -6878.75, 97.107, 'Groundskeeper Dalenian'),
(1844100, 55, 4942, -6882, 97.216, 'Groundskeeper Dalenian'),
(1844100, 56, 4940.968, -6887.161, 97.069, 'Groundskeeper Dalenian'),
(1844100, 57, 4940, -6892, 96.914, 'Groundskeeper Dalenian'),
(1844100, 58, 4939.15, -6897.525, 96.892, 'Groundskeeper Dalenian'),
(1844100, 59, 4938, -6905, 97.783, 'Groundskeeper Dalenian'),
(1844100, 60, 4936.816, -6909.737, 98.154, 'Groundskeeper Dalenian'),
(1844100, 61, 4935.947, -6913.211, 97.959, 'Groundskeeper Dalenian'),
(1844100, 62, 4935, -6917, 97.201, 'Groundskeeper Dalenian'),
(1844100, 63, 4935.326, -6921.558, 97.06, 'Groundskeeper Dalenian'),
(1844100, 64, 4935.675, -6926.442, 97.621, 'Groundskeeper Dalenian'),
(1844100, 65, 4936, -6931, 98.144, 'Groundskeeper Dalenian'),
(1844100, 66, 4936.0, -6936.053, 99.113, 'Groundskeeper Dalenian'),
(1844100, 67, 4936.0, -6940.474, 100.081, 'Groundskeeper Dalenian'),
(1844100, 68, 4936, -6943, 100.94, 'Groundskeeper Dalenian'),
(1844100, 69, 4932.316, -6948.263, 102.44, 'Groundskeeper Dalenian'),
(1844100, 70, 4929, -6953, 103.581, 'Groundskeeper Dalenian'),
(1844100, 71, 4922.939, -6955.424, 104.106, 'Groundskeeper Dalenian'),
(1844100, 72, 4919, -6957, 104.936, 'Groundskeeper Dalenian'),
(1844100, 73, 4917.545, -6958.273, 105.353, 'Groundskeeper Dalenian'),
(1844100, 74, 4911, -6964, 105.805, 'Groundskeeper Dalenian'),
(1844100, 75, 4909.0, -6966.571, 106.008, 'Groundskeeper Dalenian'),
(1844100, 76, 4904, -6973, 104.057, 'Groundskeeper Dalenian'),
(1844100, 77, 4903.314, -6975.514, 103.471, 'Groundskeeper Dalenian'),
(1844100, 78, 4901, -6984, 103.486, 'Groundskeeper Dalenian'),
(1844100, 79, 4898.867, -6988.8, 103.193, 'Groundskeeper Dalenian'),
(1844100, 80, 4897.8, -6991.2, 103.032, 'Groundskeeper Dalenian'),
(1844100, 81, 4897, -6993, 103.301, 'Groundskeeper Dalenian'),
(1844100, 82, 4895.571, -6995.857, 104.196, 'Groundskeeper Dalenian'),
(1844100, 83, 4893, -7001, 104.201, 'Groundskeeper Dalenian'),
(1844100, 84, 4890.7, -7007, 103.75, 'Groundskeeper Dalenian'),
(1844100, 85, 4890.784, -7009.24, 103.322, 'Groundskeeper Dalenian'),
(1844100, 86, 4890.856, -7011.16, 103.326, 'Groundskeeper Dalenian'),
(1844100, 87, 4891, -7015, 102.802, 'Groundskeeper Dalenian');

-- Trapped in Darkness uses SmartAI escort 53. The walking aura protects an ongoing rescue.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (765353, 916192, 916200, 916201, 916202, 916377);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(765353, 0, 0, 0, 10, 0, 100, 0, 2, 9, 0, 0, 1, 33, 765353, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Quest Credit Dummy - On seeing an investigating player at the mouth - Recognize the cave'),
(916201, 0, 0, 0, 9, 0, 100, 0, 0, 5, 4300, 7100, 0, 11, 355436, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Servant of Xorthal - In melee - Sinister Strike'),
(916201, 0, 1, 0, 0, 0, 100, 0, 6100, 9100, 16400, 20400, 0, 11, 355437, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Servant of Xorthal - In combat - Rend'),
(916202, 0, 0, 0, 0, 0, 100, 0, 1400, 3700, 5900, 8900, 0, 11, 355440, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tortured Spirit - In combat - Arcane Bolt'),
(916202, 0, 1, 0, 2, 0, 100, 1, 1, 40, 0, 0, 0, 11, 355432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tortured Spirit - At low health - Discordant Wail'),
(916200, 0, 0, 0, 0, 0, 100, 0, 1000, 1300, 3600, 4500, 0, 11, 355430, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Torturer Xorthal - In combat - Shadow Bolt'),
(916200, 0, 1, 0, 0, 0, 100, 0, 4300, 6000, 20400, 26200, 0, 11, 355434, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Torturer Xorthal - In combat - Curse of Weakness'),
(916200, 0, 2, 0, 2, 0, 100, 0, 1, 60, 14100, 19900, 0, 11, 355435, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Torturer Xorthal - Below sixty percent health - Drain Life'),
(916200, 0, 3, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12841000, 916192, 0, 0, 0, 0, 0, 'Torturer Xorthal - On death - Release the captive'),
(916200, 0, 4, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 45, 1, 2, 0, 0, 0, 0, 10, 12841000, 916192, 0, 0, 0, 0, 0, 'Torturer Xorthal - On respawn - Restore the shackle if Dalenian is still here'),
(916192, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 0, 28, 355471, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Reset the escort aura'),
(916192, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 75, 355445, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Wounded'),
(916192, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Remain passive in the circle'),
(916192, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Kneel'),
(916192, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Cannot help while shackled'),
(916192, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 75, 993749, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Xorthal''s Shackle'),
(916192, 0, 6, 7, 38, 0, 100, 0, 1, 1, 0, 0, 0, 28, 993749, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On release - Remove Xorthal''s Shackle'),
(916192, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 993747, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On release - Play the broken shackle visual'),
(916192, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 82, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On release - Offer the rescue'),
(916192, 0, 9, 10, 38, 0, 100, 0, 1, 2, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - When Xorthal returns - Lock the captive'),
(916192, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 75, 993749, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - When Xorthal returns - Xorthal''s Shackle'),
(916192, 0, 11, 0, 1, 0, 100, 0, 2000, 2000, 5000, 5000, 0, 45, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - If the captive respawns without Xorthal - Free him'),
(916192, 0, 12, 0, 1, 0, 100, 0, 2500, 2500, 5000, 5000, 0, 45, 1, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - If Xorthal is present after a delayed grid load - Bind him'),
(916192, 0, 13, 14, 19, 0, 100, 0, 85008, 0, 0, 0, 0, 75, 355471, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Protect from the freeing trigger'),
(916192, 0, 14, 15, 61, 0, 100, 0, 0, 0, 0, 0, 0, 91, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Rise'),
(916192, 0, 15, 16, 61, 0, 100, 0, 0, 0, 0, 0, 0, 2, 250, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Join the rescue party'),
(916192, 0, 16, 17, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 916377, 2, 420000, 0, 0, 0, 1, 0, 0, 0, -1.92, 0.36, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Summon a protector'),
(916192, 0, 17, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 53, 1, 1844100, 0, 85008, 5200, 1, 7, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Walk the cave route with the player'),
(916192, 0, 18, 19, 58, 0, 100, 0, 0, 1844100, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - At safety - Close the cave quest menu'),
(916192, 0, 19, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 5, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - At safety - Bow in thanks'),
(916377, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 29, 1, 135, 765353, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Summoned Treant - On summon - Guard Dalenian to the cave mouth'),
(916377, 0, 1, 0, 60, 0, 100, 0, 3300, 3300, 3000, 3000, 0, 41, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Summoned Treant - If the groundskeeper dies or despawns - Depart');

DELETE FROM `conditions` WHERE `SourceId` = 0 AND ((`SourceTypeOrReferenceId` = 22 AND `SourceEntry` IN (765353, 916192, 916377)) OR (`SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 0 AND `SourceEntry` IN (916177, 916192)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(30, 0, 916177, 0, 0, 8, 0, 85008, 0, 0, 'Dalenian is back at his post after the rescue is reported'),
(30, 0, 916177, 0, 0, 47, 0, 85031, 1, 0, 'Dalenian leaves his post for the farewell and stays away'),
(30, 0, 916192, 0, 0, 8, 0, 85008, 0, 1, 'Only the returning Dalenian remains after the rescue is reported'),
(22, 1, 765353, 0, 0, 9, 0, 85007, 0, 0, 'The visitor is looking for Dalenian'),
(22, 7, 916192, 0, 0, 1, 1, 355471, 0, 1, 'Dalenian is not already on the escort'),
(22, 7, 916192, 0, 0, 1, 1, 993749, 0, 0, 'Dalenian is still bound'),
(22, 10, 916192, 0, 0, 1, 1, 355471, 0, 1, 'Dalenian is not already on the escort'),
(22, 10, 916192, 0, 0, 1, 1, 993749, 0, 1, 'Dalenian is not bound yet'),
(22, 12, 916192, 0, 0, 1, 1, 355471, 0, 1, 'Dalenian is not already on the escort'),
(22, 12, 916192, 0, 0, 1, 1, 993749, 0, 0, 'Dalenian has the shackle'),
(22, 12, 916192, 0, 0, 29, 1, 916200, 85, 1, 'Xorthal is no longer alive in the cave'),
(22, 13, 916192, 0, 0, 1, 1, 355471, 0, 1, 'Dalenian is not already on the escort'),
(22, 13, 916192, 0, 0, 1, 1, 993749, 0, 1, 'Dalenian is unbound'),
(22, 13, 916192, 0, 0, 29, 1, 916200, 85, 0, 'Xorthal is alive in the cave'),
(22, 2, 916377, 0, 0, 29, 1, 916192, 35, 1, 'The treant has lost its summoner');

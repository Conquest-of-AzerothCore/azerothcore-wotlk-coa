-- Alestone Estate and the Blazing Hills. The seven quest records and POIs are in the cache import.
-- Preserve the captured health, mana, family, quest credits and two Witherbark model variants.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`,
 `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `HealthModifier`, `ManaModifier`,
 `DamageModifier`, `speed_run`, `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`,
 `pickpocketloot`, `skinloot`, `PetSpellDataId`, `mingold`, `maxgold`) VALUES
(100201, 'Farmer Roy', NULL, 184260, 35, 35, 35, 3, 0, 1, 512, 2048, 0, 7, 0, 1.275, 1.0, 1, 1.14286, 2000, 2000, 2,
 '', 0, 0, 0, 0, 0, 0),
(100202, 'Farmer Sal', NULL, 184261, 35, 35, 35, 3, 0, 1, 512, 2048, 0, 7, 0, 1.38, 1.0, 1, 1.14286, 2000, 2000, 2,
 '', 0, 0, 0, 0, 0, 0),
(100203, 'Arathi Farmer', NULL, 0, 35, 35, 35, 0, 0, 1, 512, 2048, 0, 7, 0, 1.37, 1.0, 1, 1.14286, 2000, 2000, 2, '',
 0, 0, 0, 0, 0, 0),
(100204, 'Farmer Kurt', NULL, 184262, 35, 35, 35, 3, 0, 1, 512, 2048, 0, 7, 0, 1.4, 1.0, 1, 1.14286, 2000, 2000, 2,
 '', 0, 0, 0, 0, 0, 0),
(100205, 'Injured Farmer', NULL, 0, 35, 35, 35, 0, 0, 2, 512, 2048, 0, 7, 0, 0.02, 3.0, 1, 1.14286, 2000, 2000, 2, '',
 0, 0, 0, 0, 0, 0),
(255320, 'Rul''han', 'Witherbark High Shaman', 0, 40, 40, 654, 0, 0, 2, 32768, 2048, 0, 7, 134217728, 2.4, 3.0, 1,
 1.14286, 2000, 2000, 0, 'SmartAI', 255320, 2555, 0, 0, 50, 330),
(255322, 'Witherbark Champion', NULL, 0, 35, 36, 654, 0, 0, 1, 32768, 2048, 0, 7, 0, 1.128, 1.0, 1, 1.14286, 2000,
 2000, 0, 'SmartAI', 255322, 2554, 0, 0, 37, 245),
(255323, 'Witherbark Brewer', NULL, 0, 34, 35, 654, 0, 0, 2, 32768, 2048, 0, 7, 0, 1.128, 1.2, 1, 1.14286, 2000, 2000,
 0, 'SmartAI', 255323, 2555, 0, 0, 35, 222),
(255324, 'Witherbark Skinripper', NULL, 0, 34, 35, 654, 0, 0, 1, 32768, 2048, 0, 7, 0, 1.128, 1.0, 1, 1.14286, 2000,
 2000, 0, 'SmartAI', 255324, 2556, 0, 0, 37, 245),
(255326, 'Rumbling Elemental', NULL, 0, 35, 36, 91, 0, 0, 1, 0, 2048, 302, 4, 1, 1.192, 1.0, 1, 1.14286, 2000, 2000,
 0, 'SmartAI', 255326, 0, 0, 0, 0, 0),
(255327, 'Burning Elemental', NULL, 0, 35, 36, 16, 0, 0, 1, 0, 2048, 303, 4, 1, 1.192, 1.0, 1, 1.14286, 2000, 2000, 0,
 'SmartAI', 255327, 0, 0, 0, 0, 0),
(255328, 'Cresting Elemental', NULL, 0, 35, 36, 16, 0, 0, 2, 0, 2048, 304, 4, 1, 1.192, 1.0, 1, 1.28968, 2000, 2000,
 0, 'SmartAI', 255328, 0, 0, 0, 0, 0),
(255329, 'Thundering Elemental', NULL, 0, 35, 36, 16, 0, 0, 2, 0, 2048, 301, 4, 1, 1.192, 1.25, 1, 1.14286, 2000,
 2000, 0, 'SmartAI', 255329, 0, 0, 0, 0, 0),
(255332, 'Ferocious Gray Bear', NULL, 0, 34, 35, 14, 0, 0, 1, 0, 2048, 4, 1, 1, 1.36, 1.0, 1, 1.14286, 2000, 2000, 0,
 'SmartAI', 255332, 0, 100011, 5806, 0, 0),
(255333, 'Vicious Mountain Lion', NULL, 0, 34, 35, 14, 0, 0, 1, 0, 2048, 2, 1, 1, 1.128, 1.0, 1, 1.42857, 2000, 2000,
 0, 'SmartAI', 255333, 0, 100011, 5525, 0, 0),
(449392, 'Rul''han', NULL, 184263, 35, 35, 35, 3, 0, 2, 512, 2048, 0, 7, 134217728, 1.328, 1.0, 1, 1.14286, 2000,
 2000, 2, 'SmartAI', 0, 0, 0, 0, 0, 0),
(449395, 'Everflame Abomination', NULL, 0, 36, 36, 14, 0, 1, 1, 0, 2048, 230, 4, 1, 3.0, 1.0, 1.5, 1.14286, 2000,
 2000, 0, 'SmartAI', 449395, 0, 0, 0, 0, 0)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `subname` = VALUES(`subname`),
    `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
    `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`),
    `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
    `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
    `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `DamageModifier` = VALUES(`DamageModifier`), `speed_run` = VALUES(`speed_run`),
    `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
    `flags_extra` = VALUES(`flags_extra`), `AIName` = VALUES(`AIName`), `lootid` = VALUES(`lootid`),
    `pickpocketloot` = VALUES(`pickpocketloot`), `skinloot` = VALUES(`skinloot`),
    `PetSpellDataId` = VALUES(`PetSpellDataId`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`);

DELETE FROM `creature_model_info` WHERE `DisplayID` = 141882;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`) VALUES
(141882, 0.352, 1.725, 2);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN
(100201, 100202, 100203, 100204, 100205, 255320, 255322, 255323, 255324, 255326, 255327, 255328, 255329, 255332, 255333, 449392, 449395);
INSERT INTO `creature_template_model`
(`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(100201, 0, 53, 1, 1, 0),
(100202, 0, 53, 1, 1, 0),
(100203, 0, 53, 1, 1, 0),
(100204, 0, 53, 1, 1, 0),
(100205, 0, 53, 1, 1, 0),
(255320, 0, 1479, 1, 1, 0),
(255322, 0, 3992, 1, 1, 0),
(255322, 1, 28223, 1, 1, 0),
(255323, 0, 3996, 1, 1, 0),
(255323, 1, 28237, 1, 1, 0),
(255324, 0, 3998, 1, 1, 0),
(255324, 1, 28226, 1, 1, 0),
(255326, 0, 9587, 1, 1, 0),
(255327, 0, 2172, 1, 1, 0),
(255328, 0, 5561, 1, 1, 0),
(255329, 0, 5490, 1, 1, 0),
(255332, 0, 3201, 1, 1, 0),
(255333, 0, 1058, 1, 1, 0),
(449392, 0, 1479, 1, 1, 0),
(449395, 0, 141882, 1, 1, 0);

-- The streamed farmer and shaman displays are absent from the local DBC. Match her white hair and luminous green necklace.
DELETE FROM `creature_display_preset` WHERE `entry` IN (100201, 100202, 100203, 100204, 100205, 255320, 449392);
INSERT INTO `creature_display_preset`
(`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`,
 `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`,
 `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(100204, 53, 3, 0, 1, 1, 3, 1, 7, 4, 0, 0, 0, 1419, 19645, 2264, 5011, 22367, 0, 2160, 0, 0),
(100202, 53, 3, 0, 1, 0, 0, 1, 2, 2, 0, 0, 0, 4617, 6805, 2264, 5011, 2162, 0, 2160, 0, 0),
(100201, 53, 3, 0, 1, 2, 5, 5, 2, 0, 0, 0, 0, 1419, 19645, 2264, 5011, 3351, 0, 156908, 0, 0),
(100205, 53, 3, 0, 1, 2, 5, 3, 2, 6, 0, 0, 0, 1419, 6805, 2264, 12128, 2162, 0, 2160, 0, 0),
(100203, 53, 3, 0, 1, 1, 6, 3, 3, 6, 0, 0, 0, 1419, 19645, 2264, 23110, 2162, 0, 2160, 0, 0),
(449392, 1479, 8, 1, 7, 19, 2, 1, 15, 2, 0, 0, 67616, 0, 67615, 67612, 67611, 67610, 67614, 67613, 0, 0),
(255320, 1479, 8, 1, 7, 19, 2, 1, 15, 2, 0, 0, 67616, 0, 67615, 67612, 67611, 67610, 67614, 67613, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (100202, 255320, 255322, 255323, 255324) AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(100202, 1, 3367, 0, 0),
(255320, 1, 9482, 0, 0),
(255322, 1, 1905, 1905, 5856),
(255323, 1, 1908, 0, 0),
(255324, 1, 2827, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (255320, 255322, 255323, 255324, 449392, 449395);
INSERT INTO `creature_template_addon` (`entry`, `bytes2`, `auras`) VALUES
(449392, 1, NULL),
(255320, 1, NULL),
(255322, 1, NULL),
(255323, 1, NULL),
(255324, 1, NULL),
(449395, 1, NULL);

-- Two hostile Ironforge farmers occupy the quest bed and the path into the fields.
-- Use the estate residents on just those spawns. Keep the bed pose, patrol and the Ironforge template intact.
UPDATE `creature` SET `id` = 100203
WHERE `guid` = 285020 AND `id` = 12998 AND `map` = 0;

UPDATE `creature` SET `id` = 100205
WHERE `guid` = 285021 AND `id` = 12998 AND `map` = 0;

DELETE FROM `creature` WHERE `guid` BETWEEN 12826000 AND 12826115;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`,
 `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(12826000, 100201, 0, 45, 5020, 0, -1850.71, -4100.09, 9.075, 1.145, 120, 0, 0),
(12826001, 100202, 0, 45, 5020, 1, -1848.542, -4092.026, 9.075, 4.903, 120, 0, 0),
(12826002, 100204, 0, 45, 5020, 0, -1847.81, -4095.82, 9.075, 1.761, 120, 0, 0),
(12826003, 449392, 0, 45, 5021, 0, -2101.21, -3713.95, 154.703, 0.121, 120, 0, 0),
(12826004, 449395, 0, 45, 5021, 0, -1986.51, -3794.07, 116.859, 4.339, 120, 0, 0),
(12826005, 255320, 0, 45, 45, 1, -2175.15, -3230.74, 147.437, 2.937, 65, 0, 0),
(12826006, 255323, 0, 45, 5019, 1, -2162.6, -3235.66, 148.03, 3.358, 105, 0, 0),
(12826010, 255322, 0, 45, 5019, 1, -2072.884, -3536.503, 125.483, 4.482, 105, 0, 0),
(12826011, 255322, 0, 45, 5019, 1, -2115.422, -3541.332, 119.236, 3.664, 105, 3, 1),
(12826012, 255322, 0, 45, 5019, 1, -2128.942, -3553.513, 116.064, 1.915, 105, 0, 0),
(12826013, 255322, 0, 45, 5019, 1, -2131.502, -3492.613, 123.641, 3.463, 105, 0, 0),
(12826014, 255322, 0, 45, 5019, 1, -2175.693, -3496.322, 127.118, 3.037, 105, 3, 1),
(12826015, 255322, 0, 45, 5019, 1, -2149.379, -3460.602, 126.185, 1.985, 105, 0, 0),
(12826016, 255322, 0, 45, 5019, 1, -2168.451, -3436.095, 131.743, 6.046, 105, 3, 1),
(12826017, 255322, 0, 45, 5019, 1, -2144.727, -3402.167, 133.647, 1.736, 105, 0, 0),
(12826018, 255322, 0, 45, 5019, 1, -2165.607, -3379.909, 137.336, 1.264, 105, 3, 1),
(12826019, 255322, 0, 45, 5019, 1, -2167.889, -3395.757, 134.095, 4.623, 105, 0, 0),
(12826020, 255323, 0, 45, 5019, 1, -2092.852, -3551.144, 123.135, 0.524, 105, 0, 0),
(12826021, 255323, 0, 45, 5019, 1, -2142.068, -3542.708, 117.522, 0.337, 105, 0, 0),
(12826022, 255323, 0, 45, 5019, 1, -2158.262, -3517.372, 123.944, 0.214, 105, 0, 0),
(12826023, 255323, 0, 45, 5019, 1, -2121.849, -3510.215, 122.379, 2.943, 105, 0, 0),
(12826024, 255323, 0, 45, 5019, 1, -2163.795, -3481.888, 126.223, 1.921, 105, 0, 0),
(12826025, 255323, 0, 45, 5019, 1, -2145.66, -3433.61, 129.296, 0.524, 105, 0, 0),
(12826026, 255323, 0, 45, 5019, 1, -2158.954, -3409.694, 132.21, 1.364, 105, 0, 0),
(12826027, 255323, 0, 45, 5019, 1, -2150.541, -3380.121, 136.395, 3.365, 105, 0, 0),
(12826028, 255323, 0, 45, 5019, 1, -2150, -3319, 143.867, 4.824, 105, 0, 0),
(12826029, 255323, 0, 45, 5019, 1, -2088.749, -3530.536, 124.175, 0.746, 105, 0, 0),
(12826030, 255324, 0, 45, 5019, 1, -2053.738, -3549.488, 130.113, 2.206, 105, 0, 0),
(12826031, 255324, 0, 45, 5019, 1, -2108.642, -3518.362, 123.696, 5.261, 105, 3, 1),
(12826032, 255324, 0, 45, 5019, 1, -2110.862, -3566.032, 117.998, 6.258, 105, 0, 0),
(12826033, 255324, 0, 45, 5019, 1, -2154.892, -3554.401, 117.401, 1.346, 105, 0, 0),
(12826034, 255324, 0, 45, 5019, 1, -2140.716, -3516.181, 121.438, 2.895, 105, 3, 1),
(12826035, 255324, 0, 45, 5019, 1, -2166.535, -3462.578, 127.44, 1.019, 105, 0, 0),
(12826036, 255324, 0, 45, 5019, 1, -2149.242, -3478.408, 124.663, 1.088, 105, 3, 1),
(12826037, 255324, 0, 45, 5019, 1, -2145.862, -3416.422, 131.08, 2.758, 105, 0, 0),
(12826038, 255324, 0, 45, 5019, 1, -2156.593, -3346.665, 144.394, 4.303, 105, 3, 1),
(12826039, 255324, 0, 45, 5019, 1, -2122, -3293, 143.323, 3.875, 105, 0, 0),
(12826040, 255333, 0, 45, 5019, 0, -1929.354, -3690.157, 113.251, 3.549, 90, 5, 1),
(12826041, 255333, 0, 45, 5019, 0, -1909.799, -3787.476, 115.512, 4.465, 90, 6, 1),
(12826042, 255333, 0, 45, 5019, 0, -1909.043, -3856.407, 133.838, 5.578, 90, 7, 1),
(12826043, 255333, 0, 45, 5019, 0, -1835.676, -3901.99, 106.622, 0.904, 90, 4, 1),
(12826044, 255333, 0, 45, 5019, 0, -1771.124, -3798.678, 104.785, 0.806, 90, 6, 1),
(12826045, 255333, 0, 45, 5019, 0, -1734.13, -3885.311, 143.066, 5.684, 90, 4, 1),
(12826046, 255333, 0, 45, 5019, 0, -1706.23, -3720.264, 133.296, 2.784, 90, 4, 1),
(12826047, 255333, 0, 45, 5019, 0, -1650.194, -3771.244, 98.911, 4.119, 90, 6, 1),
(12826048, 255333, 0, 45, 5019, 0, -1587.817, -3711.436, 94.037, 3.654, 90, 7, 1),
(12826049, 255333, 0, 45, 5019, 0, -1568.613, -3664.558, 142.411, 3.548, 90, 4, 1),
(12826050, 255333, 0, 45, 5019, 0, -1504.118, -3764.764, 113.513, 1.317, 90, 4, 1),
(12826051, 255333, 0, 45, 5019, 0, -1488.868, -3623.277, 96.022, 5.037, 90, 7, 1),
(12826052, 255333, 0, 45, 5019, 0, -1391.261, -3775.976, 92.552, 4.536, 90, 4, 1),
(12826053, 255333, 0, 45, 5019, 0, -1558.699, -3963.873, 136.766, 4.709, 90, 4, 1),
(12826060, 255332, 0, 45, 5019, 0, -1952.922, -3730.544, 120.995, 2.132, 90, 5, 1),
(12826061, 255332, 0, 45, 5019, 0, -1865.268, -3743.482, 111.594, 5.794, 90, 4, 1),
(12826062, 255332, 0, 45, 5019, 0, -1824.069, -3798.525, 108.204, 5.261, 90, 7, 1),
(12826063, 255332, 0, 45, 5019, 0, -1789.348, -3981.493, 142.817, 3.947, 90, 4, 1),
(12826064, 255332, 0, 45, 5019, 0, -1744.024, -3924.76, 137.711, 0.148, 90, 4, 1),
(12826065, 255332, 0, 45, 5019, 0, -1701.117, -3943.896, 146.374, 2.435, 90, 4, 1),
(12826066, 255332, 0, 45, 5019, 0, -1673.473, -3835.539, 102.588, 3.37, 90, 4, 1),
(12826067, 255332, 0, 45, 5019, 0, -1639.319, -3903.507, 149.124, 5.164, 90, 4, 1),
(12826068, 255332, 0, 45, 5019, 0, -1581.112, -3824.359, 96.124, 4.502, 90, 4, 1),
(12826069, 255332, 0, 45, 5019, 0, -1637.253, -3678.125, 139.99, 3.107, 90, 5, 1),
(12826070, 255332, 0, 45, 5019, 0, -1448.597, -3759.018, 119.613, 3.545, 90, 4, 1),
(12826071, 255332, 0, 45, 5019, 0, -1456.145, -3962.57, 94.89, 5.106, 90, 4, 1),
(12826072, 255332, 0, 45, 5019, 0, -1442.371, -4012.045, 96.969, 5.087, 90, 4, 1),
(12826073, 255332, 0, 45, 5019, 0, -1352.402, -3916.053, 97.305, 5.429, 90, 4, 1),
(12826074, 255332, 0, 45, 5019, 0, -1289.132, -3864.378, 94.716, 0.531, 90, 7, 1),
(12826080, 255327, 0, 45, 5019, 0, -1506.564, -3852.69, 148.604, 4.485, 90, 0, 0),
(12826081, 255327, 0, 45, 5019, 0, -1479.171, -3870.96, 152.249, 5.361, 90, 4, 1),
(12826082, 255327, 0, 45, 5019, 0, -1518.848, -3835.405, 146.692, 4.367, 90, 4, 1),
(12826083, 255327, 0, 45, 5019, 0, -1492.079, -3819.957, 142.9, 0.452, 90, 4, 1),
(12826090, 255328, 0, 45, 5019, 0, -1177.978, -3934.967, 105.98, 1.082, 90, 4, 1),
(12826091, 255328, 0, 45, 5019, 0, -1219.287, -3950.734, 106.211, 0.679, 90, 4, 1),
(12826092, 255328, 0, 45, 5019, 0, -1261.345, -3980.299, 107.197, 0.914, 90, 4, 1),
(12826093, 255328, 0, 45, 5019, 0, -1305.323, -3994.052, 104.858, 3.099, 90, 0, 0),
(12826094, 255328, 0, 45, 5019, 0, -1284.625, -3964.662, 108.068, 5.43, 90, 0, 0),
(12826100, 255329, 0, 45, 5019, 0, -1180.838, -3844.804, 161.39, 5.604, 90, 0, 0),
(12826101, 255329, 0, 45, 5019, 0, -1153.839, -3863.874, 161.459, 1.522, 90, 4, 1),
(12826102, 255329, 0, 45, 5019, 0, -1135.196, -3837.2, 172.744, 5.664, 90, 4, 1),
(12826103, 255329, 0, 45, 5019, 0, -1160.05, -3836.825, 164.825, 2.808, 90, 4, 1),
(12826104, 255329, 0, 45, 5019, 0, -1133.417, -3892.942, 165.168, 3.498, 90, 4, 1),
(12826110, 255326, 0, 45, 5019, 0, -1834.687, -3640.421, 130.486, 0.094, 90, 4, 1),
(12826111, 255326, 0, 45, 5019, 0, -1792.221, -3646.728, 126.165, 2.485, 90, 0, 0),
(12826112, 255326, 0, 45, 5019, 0, -1877.124, -3657.79, 131.774, 2.616, 90, 4, 1),
(12826113, 255326, 0, 45, 5019, 0, -1837.965, -3683.869, 130.491, 4.683, 90, 4, 1),
(12826114, 255326, 0, 45, 5019, 0, -1811.566, -3615.302, 130.815, 0.236, 90, 4, 1),
(12826115, 255326, 0, 45, 5019, 0, -1858.946, -3645.827, 131.967, 3.223, 90, 4, 1);

-- The two lower fields use the cached Harvesting chest. The iridescent fragment is taken by gossip.
-- Spell 355601 summons the necklace at the spot where the High Shaman dies.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data8`, `AIName`) VALUES
(255041, 2, 1017935, 'Rul''han''s Necklace', '', 0.75, 0, 255041, 0, 1, ''),
(255042, 2, 1687, 'Iridescent Shards', '', 0.5, 0, 255042, 58273, 0, 'SmartGameObjectAI'),
(255044, 3, 3051, 'Alestone Crops', 'Harvesting', 0.3, 43, 255044, 1, 255045, '')
ON DUPLICATE KEY UPDATE
    `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
    `castBarCaption` = VALUES(`castBarCaption`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`),
    `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`), `Data8` = VALUES(`Data8`), `AIName` = VALUES(`AIName`);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (255041, 255042, 255044);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(255041, 35, 4),
(255042, 35, 4),
(255044, 0, 4);

-- The two field markers each cover more than a full harvest. All crops stand on the cultivated terrain layer.
-- The embers, cave campfire and brewers' cauldrons reuse inert local scenery.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12826700 AND 12826738;
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`,
 `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(12826700, 255042, 0, 45, 5019, -1836.44, -3612.62, 131.048, 0.588, 0.2897829, 0.9570924, 120, 255, 1),
(12826701, 255044, 0, 45, 5020, -1914.986, -4109.422, 2.037, 5.379, 0.4368489, -0.8995349, 45, 255, 1),
(12826702, 255044, 0, 45, 5020, -1911.255, -4121.191, 2.037, 0.529, 0.2614267, 0.9652233, 45, 255, 1),
(12826703, 255044, 0, 45, 5020, -1903.631, -4137.37, 2.037, 0.878, 0.4250345, 0.9051772, 45, 255, 1),
(12826704, 255044, 0, 45, 5020, -1915.92, -4151.541, 2.037, 0.025, 0.0124997, 0.9999219, 45, 255, 1),
(12826705, 255044, 0, 45, 5020, -1920.923, -4095.627, 2.037, 4.483, 0.7833845, -0.6215374, 45, 255, 1),
(12826706, 255044, 0, 45, 5020, -1923.616, -4115.807, 2.037, 5.761, 0.2581363, -0.9661085, 45, 255, 1),
(12826707, 255044, 0, 45, 5020, -1928.448, -4138.693, 2.037, 1.069, 0.5094108, 0.8605234, 45, 255, 1),
(12826708, 255044, 0, 45, 5020, -1935.2, -4085.585, 2.037, 2.099, 0.8671743, 0.4980047, 45, 255, 1),
(12826709, 255044, 0, 45, 5020, -1938.754, -4103.637, 2.037, 2.502, 0.9492995, 0.3143732, 45, 255, 1),
(12826710, 255044, 0, 45, 5020, -1942.921, -4134.019, 2.037, 3.707, 0.9603048, -0.278953, 45, 255, 1),
(12826711, 255044, 0, 45, 5020, -1949.827, -4091.47, 2.037, 5.9, 0.1904226, -0.9817022, 45, 255, 1),
(12826712, 255044, 0, 45, 5020, -1951.396, -4113.489, 2.037, 1.709, 0.7542427, 0.6565957, 45, 255, 1),
(12826713, 255044, 0, 45, 5020, -1960.781, -4137.16, 2.015, 5.44, 0.4092142, -0.9124384, 45, 255, 1),
(12826714, 255044, 0, 45, 5020, -1967.267, -4122.363, 1.997, 2.173, 0.8850028, 0.4655857, 45, 255, 1),
(12826715, 255044, 0, 45, 5020, -1972.745, -4097.242, 2.029, 1.082, 0.5149934, 0.8571941, 45, 255, 1),
(12826716, 255044, 0, 45, 5020, -1977.094, -4111.454, 1.997, 1.766, 0.7726469, 0.6348361, 45, 255, 1),
(12826717, 255044, 0, 45, 5020, -1666.275, -4224.767, 1.997, 2.091, 0.8651754, 0.5014694, 45, 255, 1),
(12826718, 255044, 0, 45, 5020, -1677.591, -4205.083, 1.997, 6.263, 0.0100925, -0.9999491, 45, 255, 1),
(12826719, 255044, 0, 45, 5020, -1684.111, -4236.412, 1.997, 2.182, 0.887089, 0.4615985, 45, 255, 1),
(12826720, 255044, 0, 45, 5020, -1689.073, -4254.052, 1.997, 3.025, 0.9983013, 0.0582633, 45, 255, 1),
(12826721, 255044, 0, 45, 5020, -1694.008, -4195.527, 1.997, 5.32, 0.4631913, -0.8862583, 45, 255, 1),
(12826722, 255044, 0, 45, 5020, -1702.626, -4211.331, 1.997, 1.722, 0.7584946, 0.6516793, 45, 255, 1),
(12826723, 255044, 0, 45, 5020, -1702.614, -4242.788, 1.997, 2.23, 0.8979108, 0.4401775, 45, 255, 1),
(12826724, 255044, 0, 45, 5020, -1717.846, -4259.539, 1.997, 5.585, 0.3420453, -0.9396835, 45, 255, 1),
(12826725, 255044, 0, 45, 5020, -1724.27, -4201.451, 1.997, 4.137, 0.8786812, -0.4774091, 45, 255, 1),
(12826726, 255044, 0, 45, 5020, -1721.184, -4222.69, 1.997, 2.359, 0.9244154, 0.3813871, 45, 255, 1),
(12826727, 255044, 0, 45, 5020, -1732.361, -4239.804, 1.997, 2.662, 0.9713864, 0.2375048, 45, 255, 1),
(12826728, 255044, 0, 45, 5020, -1737.681, -4254.597, 1.997, 2.605, 0.9642239, 0.2650891, 45, 255, 1),
(12826729, 255044, 0, 45, 5020, -1751.659, -4231.492, 1.997, 2.002, 0.8420109, 0.5394606, 45, 255, 1),
(12826730, 255044, 0, 45, 5020, -1747.101, -4189.468, 1.997, 0.597, 0.2940869, 0.9557787, 45, 255, 1),
(12826731, 255044, 0, 45, 5020, -1755.168, -4207.901, 1.997, 0.629, 0.309341, 0.9509512, 45, 255, 1),
(12826732, 255044, 0, 45, 5020, -1762.124, -4219.508, 1.997, 2.982, 0.996818, 0.0797117, 45, 255, 1),
(12826733, 182059, 0, 45, 5019, -2175.51, -3233.92, 147.403, 5.143, 0.5397101, -0.841851, 120, 255, 1),
(12826734, 9000003, 0, 45, 45, -2174.1, -3225.3, 147.837, 0.374, 0.185912, 0.9825664, 120, 255, 1),
(12826735, 188716, 0, 45, 5019, -1511.7, -3845, 147.671, 1.51, 0.6852887, 0.7282715, 120, 255, 1),
(12826736, 9000003, 0, 45, 5019, -2090.875, -3550, 123.304, 1.125, 0.5333027, 0.8459245, 120, 255, 1),
(12826737, 9000003, 0, 45, 5019, -2143.685, -3432.47, 129.313, 5.38, 0.4363991, -0.8997532, 120, 255, 1),
(12826738, 188716, 0, 45, 5019, -1495.5, -3828.4, 143.892, 3.312, 0.9963724, -0.0851006, 120, 255, 1);

DELETE FROM `creature_queststarter` WHERE `id` IN (100201, 100202, 100204, 449392)
    AND `quest` IN (255038, 255039, 255043, 255044, 255045, 255046, 255047);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(100201, 255043),
(100202, 255044),
(100204, 255045),
(449392, 255046),
(449392, 255038),
(449392, 255047),
(449392, 255039);

DELETE FROM `creature_questender` WHERE `id` IN (100201, 100202, 100204, 449392)
    AND `quest` IN (255038, 255039, 255043, 255044, 255045, 255046, 255047);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(100201, 255043),
(100202, 255044),
(100204, 255045),
(449392, 255046),
(449392, 255038),
(449392, 255047);

DELETE FROM `gameobject_questender` WHERE `id` = 255041 AND `quest` = 255039;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(255041, 255039);

DELETE FROM `creature_questitem` WHERE `CreatureEntry` IN (255326, 255327, 255328, 255329, 255332, 255333);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(255326, 0, 355095, 0),
(255327, 0, 355092, 0),
(255328, 0, 355093, 0),
(255329, 0, 355094, 0),
(255332, 0, 355098, 0),
(255333, 0, 355096, 0);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 255044;
INSERT INTO `gameobject_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
 `Comment`) VALUES
(255044, 355100, 0, 100, 1, 1, 0, 1, 1, 'Alestone Crops - Alestone Crops');

-- Ordinary drops follow the matching Arathi exiles, Witherbark, Elder Gray Bears and Mountain Lions.
-- Use world drops for the actual levels here. Keep quest drops exclusive to the relevant quest.
DELETE FROM `creature_loot_template` WHERE `Entry` IN
(255320, 255322, 255323, 255324, 255326, 255327, 255328, 255329, 255332, 255333, 449395);
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
 `Comment`) VALUES
(255320, 1, 1000140, 100, 0, 1, 0, 1, 1, 'Rul''han - World Loot Level 40'),
(255320, 4306, 0, 29.5, 0, 1, 0, 1, 2, 'Rul''han - Silk Cloth'),
(255320, 4338, 0, 7, 0, 1, 0, 1, 1, 'Rul''han - Mageweave Cloth'),
(255320, 2592, 0, 4, 0, 1, 0, 1, 3, 'Rul''han - Wool Cloth'),
(255320, 3771, 0, 4.6, 0, 1, 0, 1, 1, 'Rul''han - Wild Hog Shank'),
(255320, 1708, 0, 2.4, 0, 1, 0, 1, 1, 'Rul''han - Sweet Nectar'),
(255322, 1, 1000135, 0, 0, 1, 5, 1, 1, 'Witherbark Champion - World Loot Level 35'),
(255322, 2, 1000136, 0, 0, 1, 5, 1, 1, 'Witherbark Champion - World Loot Level 36'),
(255322, 4306, 0, 29.5, 0, 1, 0, 1, 2, 'Witherbark Champion - Silk Cloth'),
(255322, 4338, 0, 1.5, 0, 1, 0, 1, 1, 'Witherbark Champion - Mageweave Cloth'),
(255322, 2592, 0, 4, 0, 1, 0, 1, 3, 'Witherbark Champion - Wool Cloth'),
(255322, 3771, 0, 4.6, 0, 1, 0, 1, 1, 'Witherbark Champion - Wild Hog Shank'),
(255322, 1708, 0, 2.4, 0, 1, 0, 1, 1, 'Witherbark Champion - Sweet Nectar'),
(255323, 1, 1000134, 0, 0, 1, 5, 1, 1, 'Witherbark Brewer - World Loot Level 34'),
(255323, 2, 1000135, 0, 0, 1, 5, 1, 1, 'Witherbark Brewer - World Loot Level 35'),
(255323, 4306, 0, 29.5, 0, 1, 0, 1, 2, 'Witherbark Brewer - Silk Cloth'),
(255323, 4338, 0, 1.5, 0, 1, 0, 1, 1, 'Witherbark Brewer - Mageweave Cloth'),
(255323, 2592, 0, 4, 0, 1, 0, 1, 3, 'Witherbark Brewer - Wool Cloth'),
(255323, 3771, 0, 4.6, 0, 1, 0, 1, 1, 'Witherbark Brewer - Wild Hog Shank'),
(255323, 1708, 0, 2.4, 0, 1, 0, 1, 1, 'Witherbark Brewer - Sweet Nectar'),
(255324, 1, 1000134, 0, 0, 1, 5, 1, 1, 'Witherbark Skinripper - World Loot Level 34'),
(255324, 2, 1000135, 0, 0, 1, 5, 1, 1, 'Witherbark Skinripper - World Loot Level 35'),
(255324, 4306, 0, 29.5, 0, 1, 0, 1, 2, 'Witherbark Skinripper - Silk Cloth'),
(255324, 4338, 0, 1.5, 0, 1, 0, 1, 1, 'Witherbark Skinripper - Mageweave Cloth'),
(255324, 2592, 0, 4, 0, 1, 0, 1, 3, 'Witherbark Skinripper - Wool Cloth'),
(255324, 3771, 0, 4.6, 0, 1, 0, 1, 1, 'Witherbark Skinripper - Wild Hog Shank'),
(255324, 1708, 0, 2.4, 0, 1, 0, 1, 1, 'Witherbark Skinripper - Sweet Nectar'),
(255326, 1, 1000035, 0, 0, 1, 5, 1, 1, 'Rumbling Elemental - World Loot Level 35'),
(255326, 2, 1000036, 0, 0, 1, 5, 1, 1, 'Rumbling Elemental - World Loot Level 36'),
(255326, 4552, 0, 15.7086, 0, 1, 0, 1, 1, 'Rumbling Elemental - Smooth Stone Chip'),
(255326, 4553, 0, 36.6024, 0, 1, 0, 1, 1, 'Rumbling Elemental - Jagged Piece of Stone'),
(255326, 4784, 0, 58.3961, 0, 1, 0, 1, 1, 'Rumbling Elemental - Lifeless Stone'),
(255326, 7067, 0, 11.0989, 0, 1, 0, 1, 1, 'Rumbling Elemental - Elemental Earth'),
(255326, 8150, 0, 22.6079, 0, 1, 0, 1, 1, 'Rumbling Elemental - Deeprock Salt'),
(255326, 355095, 0, 100, 1, 1, 0, 1, 1, 'Rumbling Elemental - Rumbling Core'),
(255327, 1, 1000035, 0, 0, 1, 5, 1, 1, 'Burning Elemental - World Loot Level 35'),
(255327, 2, 1000036, 0, 0, 1, 5, 1, 1, 'Burning Elemental - World Loot Level 36'),
(255327, 3857, 0, 17.9959, 0, 1, 0, 1, 1, 'Burning Elemental - Coal'),
(255327, 4787, 0, 48.5339, 0, 1, 0, 1, 1, 'Burning Elemental - Burning Pitch'),
(255327, 7068, 0, 15.9068, 0, 1, 0, 1, 1, 'Burning Elemental - Elemental Fire'),
(255327, 355092, 0, 100, 1, 1, 0, 1, 1, 'Burning Elemental - Burning Core'),
(255328, 1, 1000035, 0, 0, 1, 5, 1, 1, 'Cresting Elemental - World Loot Level 35'),
(255328, 2, 1000036, 0, 0, 1, 5, 1, 1, 'Cresting Elemental - World Loot Level 36'),
(255328, 4791, 0, 58.1853, 0, 1, 0, 1, 5, 'Cresting Elemental - Enchanted Water'),
(255328, 7070, 0, 16.9191, 0, 1, 0, 1, 1, 'Cresting Elemental - Elemental Water'),
(255328, 355093, 0, 100, 1, 1, 0, 1, 1, 'Cresting Elemental - Cresting Core'),
(255329, 1, 1000035, 0, 0, 1, 5, 1, 1, 'Thundering Elemental - World Loot Level 35'),
(255329, 2, 1000036, 0, 0, 1, 5, 1, 1, 'Thundering Elemental - World Loot Level 36'),
(255329, 7069, 0, 26.4327, 0, 1, 0, 1, 1, 'Thundering Elemental - Elemental Air'),
(255329, 355094, 0, 100, 1, 1, 0, 1, 1, 'Thundering Elemental - Thundering Core'),
(255332, 1, 1000034, 0, 0, 1, 5, 1, 1, 'Ferocious Gray Bear - World Loot Level 34'),
(255332, 2, 1000035, 0, 0, 1, 5, 1, 1, 'Ferocious Gray Bear - World Loot Level 35'),
(255332, 2940, 0, 31.7756, 0, 1, 0, 1, 1, 'Ferocious Gray Bear - Bloody Bear Paw'),
(255332, 3702, 0, 18.9723, 0, 1, 0, 1, 1, 'Ferocious Gray Bear - Bear Gall Bladder'),
(255332, 3730, 0, 41.981, 0, 1, 0, 1, 1, 'Ferocious Gray Bear - Big Bear Meat'),
(255332, 5635, 0, 5.0741, 0, 1, 0, 1, 1, 'Ferocious Gray Bear - Sharp Claw'),
(255332, 11406, 0, 31.3319, 0, 1, 0, 1, 1, 'Ferocious Gray Bear - Rotting Bear Carcass'),
(255332, 11407, 0, 18.5214, 0, 1, 0, 1, 1, 'Ferocious Gray Bear - Torn Bear Pelt'),
(255332, 355098, 0, 100, 1, 1, 0, 1, 1, 'Ferocious Gray Bear - Gray Bear Fur'),
(255333, 1, 1000034, 0, 0, 1, 5, 1, 1, 'Vicious Mountain Lion - World Loot Level 34'),
(255333, 2, 1000035, 0, 0, 1, 5, 1, 1, 'Vicious Mountain Lion - World Loot Level 35'),
(255333, 1686, 0, 31.2287, 0, 1, 0, 1, 1, 'Vicious Mountain Lion - Bristly Whisker'),
(255333, 1687, 0, 8.4668, 0, 1, 0, 1, 1, 'Vicious Mountain Lion - Retractable Claw'),
(255333, 3731, 0, 67.2289, 0, 1, 0, 1, 1, 'Vicious Mountain Lion - Lion Meat'),
(255333, 5637, 0, 4.6272, 0, 1, 0, 1, 1, 'Vicious Mountain Lion - Large Fang'),
(255333, 355096, 0, 100, 1, 1, 0, 1, 1, 'Vicious Mountain Lion - Mountain Lion Fang'),
(449395, 1, 1000036, 100, 0, 1, 0, 1, 1, 'Everflame Abomination - World Loot Level 36'),
(449395, 3857, 0, 17.9959, 0, 1, 0, 1, 1, 'Everflame Abomination - Coal'),
(449395, 4787, 0, 48.5339, 0, 1, 0, 1, 1, 'Everflame Abomination - Burning Pitch'),
(449395, 7068, 0, 15.9068, 0, 1, 0, 1, 1, 'Everflame Abomination - Elemental Fire');

-- 58273 is the shard's captured greeting. Short greetings for the four quest givers are reconstructed.
DELETE FROM `npc_text` WHERE `ID` IN (58273, 184260, 184261, 184262, 184263);
INSERT INTO `npc_text` (`ID`, `text0_0`, `Probability0`) VALUES
(58273, '<The shards hum with a dormant power.>', 1),
(184260, 'Keep yer voice down, will ye? Took us half the night ta get him off ta sleep.', 1),
(184261, 'Leave those rifles where they are. We''ll be needin'' ''em again soon enough.', 1),
(184262, 'Half a loaf. That''s supper fer the lot of us.', 1),
(184263, 'You climb all de way up here to talk to me, mon?', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (58273, 184260, 184261, 184262, 184263);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(58273, 58273),
(184260, 184260),
(184261, 184261),
(184262, 184262),
(184263, 184263);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 58273 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option`
(`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`) VALUES
(58273, 0, 0, '<Break off a small fragment.>', 1, 1);

-- The fragment is personal. Check both the menu and the actual click to protect against stale selections.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 58273 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = -12826700 AND `SourceId` = 1;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
 `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(15, 58273, 0, 0, 0, 9, 0, 255047, 0, 0, 'Iridescent Shards - Require Iridescent Cage'),
(15, 58273, 0, 0, 0, 2, 0, 355099, 1, 1, 'Iridescent Shards - Require no fragment in bags'),
(22, 1, -12826700, 1, 0, 9, 0, 255047, 0, 0, 'Iridescent Shards - Require Iridescent Cage'),
(22, 1, -12826700, 1, 0, 2, 0, 355099, 1, 1, 'Iridescent Shards - Require no fragment in bags');

DELETE FROM `creature_text` WHERE `CreatureID` = 255320 AND `GroupID` IN (0, 1);
INSERT INTO `creature_text`
(`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(255320, 0, 0, 'I told ya we''d face de leader of de Witherbark, mon!', 12, 0, 100, 0, 'Rul''han - Reveal'),
(255320, 1, 0, 'De necklace... give it back...', 12, 0, 100, 0, 'Rul''han - Death');

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN
(255320, 255322, 255323, 255324, 255326, 255327, 255328, 255329, 255332, 255333, 449395);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(255320, 0, 355586, 0),
(255320, 1, 355587, 0),
(255320, 2, 355588, 0),
(255320, 3, 355589, 0),
(255322, 0, 10277, 0),
(255322, 1, 11971, 0),
(255322, 2, 7160, 0),
(255323, 0, 25811, 0),
(255323, 1, 29690, 0),
(255323, 2, 441, 0),
(255324, 0, 13445, 0),
(255324, 1, 6533, 0),
(255326, 0, 6524, 0),
(255327, 0, 11970, 0),
(255328, 0, 12544, 0),
(255328, 1, 865, 0),
(255329, 0, 9532, 0),
(255329, 1, 11824, 0),
(255332, 0, 15793, 0),
(255332, 1, 31279, 0),
(255333, 0, 51772, 0),
(449395, 0, 11962, 0),
(449395, 1, 11970, 0),
(449395, 2, 11350, 0);

-- The player rides out from the hut. Rul'han casts her apparent protection on the accepting player.
-- The death cast creates an unowned quest giver for 60 seconds. Its quest reward is checked per player.
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` = -12826700;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN
(-12826005, -12826004, -12826003, 255322, 255323, 255324, 255326, 255327, 255328, 255329, 255332, 255333);
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `event_flags`, `event_param1`,
 `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`,
 `target_type`, `comment`) VALUES
(-12826700, 1, 0, 1, 62, 100, 0, 58273, 0, 0, 0, 56, 355099, 1, 7, 'Iridescent Shards - On selection - Give fragment'),
(-12826700, 1, 1, 0, 61, 100, 0, 0, 0, 0, 0, 72, 0, 0, 7, 'Iridescent Shards - After pickup - Close gossip'),
(-12826003, 0, 0, 0, 19, 100, 0, 255039, 0, 0, 0, 11, 355594, 0, 7, 'Rul''han - Accept Plan - Protective Spell?'),
(-12826005, 0, 0, 0, 4, 100, 0, 0, 0, 0, 0, 1, 0, 0, 1, 'Rul''han - Aggro - Reveal'),
(-12826005, 0, 1, 0, 0, 100, 0, 0, 200, 4800, 6900, 11, 355586, 64, 2, 'Rul''han - Combat - Lightning Bolt'),
(-12826005, 0, 2, 0, 0, 100, 0, 5500, 7800, 13100, 15500, 11, 355588, 0, 2, 'Rul''han - Combat - Lava Burst'),
(-12826005, 0, 3, 0, 0, 100, 0, 3300, 5000, 10100, 11900, 11, 355587, 0, 2, 'Rul''han - Combat - Earth Shock'),
(-12826005, 0, 4, 0, 2, 100, 1, 0, 31, 0, 0, 11, 355589, 1, 1, 'Rul''han - Low health - Healing Wave'),
(-12826005, 0, 5, 6, 6, 100, 0, 0, 0, 0, 0, 11, 355601, 2, 1, 'Rul''han - Death - Drop the necklace'),
(-12826005, 0, 6, 0, 61, 100, 0, 0, 0, 0, 0, 1, 1, 0, 1, 'Rul''han - Death - Last words'),
(-12826004, 0, 0, 0, 0, 100, 0, 1500, 2400, 12000, 15500, 11, 11962, 2, 2, 'Everflame - Combat - Immolate'),
(-12826004, 0, 1, 0, 0, 100, 0, 4800, 6200, 9300, 12400, 11, 11970, 0, 1, 'Everflame - Combat - Fire Nova'),
(-12826004, 0, 2, 0, 2, 100, 1, 0, 50, 0, 0, 11, 11350, 0, 1, 'Everflame - Half health - Fire Shield'),
(255322, 0, 0, 0, 4, 100, 0, 0, 0, 0, 0, 11, 10277, 0, 2, 'Witherbark Champion - Aggro - Throw'),
(255322, 0, 1, 0, 0, 100, 0, 2700, 4200, 7800, 10900, 11, 11971, 0, 2, 'Witherbark Champion - Combat - Sunder Armor'),
(255322, 0, 2, 0, 12, 100, 1, 0, 20, 0, 0, 11, 7160, 0, 2, 'Witherbark Champion - Low target health - Execute'),
(255323, 0, 0, 0, 0, 100, 0, 750, 1700, 9500, 12700, 11, 25811, 0, 2, 'Witherbark Brewer - Combat - Poison Bolt'),
(255323, 0, 1, 0, 0, 100, 1, 4100, 6600, 0, 0, 11, 29690, 0, 2, 'Witherbark Brewer - Combat - Throw Bottle'),
(255323, 0, 2, 0, 2, 100, 1, 0, 29, 0, 0, 11, 441, 0, 1, 'Witherbark Brewer - Low health - Healing Potion'),
(255324, 0, 0, 0, 0, 100, 0, 2300, 3500, 14000, 17000, 11, 13445, 0, 2, 'Witherbark Skinripper - Combat - Rend'),
(255324, 0, 1, 0, 0, 100, 1, 6300, 8800, 0, 0, 11, 6533, 0, 2, 'Witherbark Skinripper - Combat - Net'),
(255326, 0, 0, 0, 0, 100, 0, 3800, 6600, 13000, 18000, 11, 6524, 0, 1, 'Rumbling Elemental - Combat - Ground Tremor'),
(255327, 0, 0, 0, 0, 100, 0, 2800, 4200, 9300, 11300, 11, 11970, 0, 1, 'Burning Elemental - Combat - Fire Nova'),
(255328, 0, 0, 0, 1, 100, 0, 1000, 1500, 1800000, 1800000, 11, 12544, 32, 1,
 'Cresting Elemental - Out of combat - Frost Armor'),
(255328, 0, 1, 0, 0, 100, 0, 3700, 5900, 18900, 22100, 11, 865, 0, 1, 'Cresting Elemental - Combat - Frost Nova'),
(255329, 0, 0, 0, 0, 100, 0, 0, 500, 4200, 5200, 11, 9532, 64, 2, 'Thundering Elemental - Combat - Lightning Bolt'),
(255329, 0, 1, 0, 0, 100, 0, 3200, 4900, 13500, 16200, 11, 11824, 0, 2, 'Thundering Elemental - Combat - Shock'),
(255332, 0, 0, 0, 0, 100, 0, 1600, 2400, 7600, 10800, 11, 15793, 0, 2, 'Ferocious Gray Bear - Combat - Maul'),
(255332, 0, 1, 0, 0, 100, 0, 5600, 7900, 12100, 15300, 11, 31279, 0, 2, 'Ferocious Gray Bear - Combat - Swipe'),
(255333, 0, 0, 0, 0, 100, 0, 2300, 2700, 8700, 9700, 11, 51772, 0, 2, 'Vicious Mountain Lion - Combat - Claw');

-- Iridescent Cage (255047) asks for an item. The shards have a gossip menu
-- but no quest of their own to activate GO_FLAG_INTERACT_COND.
-- Menu 58273 and its SmartAI selection still require the quest and no fragment.
UPDATE `gameobject_template_addon` AS `a`
JOIN `gameobject_template` AS `g` ON `g`.`entry` = `a`.`entry`
SET `a`.`flags` = 0
WHERE `a`.`entry` = 255042 AND `a`.`flags` = 4 AND `g`.`type` = 2
  AND `g`.`Data3` = 58273 AND `g`.`AIName` = 'SmartGameObjectAI';

-- Rul'han's Plan (255039). Keep the original accept cast, kill objective and
-- clickable necklace. The hut scene and additional combat lines are reconstructed.
START TRANSACTION;

-- Three empty passages in cave 152963. Use the camp's existing equipment and AI.
DELETE FROM `creature` WHERE (`guid`, `id`) IN ((12826007, 255324), (12826008, 255323), (12826009, 255322));
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`,
 `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(12826007, 255324, 0, 45, 5019, 1, -2131, -3254, 141.824, 2.30, 105, 0, 0),
(12826008, 255323, 0, 45, 45,   1, -2114, -3206, 154.336, 4.24, 105, 0, 0),
(12826009, 255322, 0, 45, 45,   1, -2179, -3178, 145.909, 4.73, 105, 0, 0);
UPDATE `creature` SET `spawntimesecs` = 150 WHERE `guid` = 12826005 AND `id` = 255320 AND `spawntimesecs` = 65;

DELETE FROM `creature_text` WHERE (`CreatureID`, `GroupID`, `ID`) IN ((449392, 0, 0), (255320, 2, 0), (255320, 3, 0));
INSERT INTO `creature_text`
(`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(449392, 0, 0, 'Kill de High Shaman? Mon, ya just made me a necklace!', 12, 0, 100, 0, 'Rul''han - At the hut - Betrayal'),
(255320, 2, 0, 'How ya like dat burnin'' core now?', 12, 0, 100, 0, 'Rul''han - Combat - Core Power'),
(255320, 3, 0, 'Ya want de necklace? Come take it!', 12, 0, 100, 0, 'Rul''han - Combat - Challenge');

-- Invisible, non-selectable quest ender. The normal reward status is per player.
-- The item on the ground remains the only interaction target. Use the helper as
-- its timed owner so looting the boss cannot remove either early.
INSERT INTO `creature_template`
(`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags`, `type`, `flags_extra`, `AIName`) VALUES
(1842600, 'Rul''han''s Necklace', 1, 1, 35, 2, 1, 2000, 2000, 33555202, 10, 2, 'SmartAI')
ON DUPLICATE KEY UPDATE `entry` = IF(`name` = 'Rul''han''s Necklace' AND `AIName` = 'SmartAI', 1842600, NULL);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1842600 AND `Idx` = 0 AND `CreatureDisplayID` = 11686;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(1842600, 0, 11686, 1, 1);
DELETE FROM `creature_questender` WHERE `id` = 1842600 AND `quest` = 255039;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (1842600, 255039);
-- Style 1 for this single-purpose helper also sends the status reset after reward.
DELETE FROM `ascension_quest_marker_style` WHERE `CreatureEntry` = 1842600 AND `QuestId` = 0;
INSERT INTO `ascension_quest_marker_style` (`CreatureEntry`, `QuestId`, `Style`, `Priority`) VALUES (1842600, 0, 1, 0);

-- Start the walk only after the hex lands. Allow 1.6 seconds for the reveal
-- and 7.4 for a 16 yard walk through the doorway and down the ramp.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (-12826003, -12826005, 1842600);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-12826005, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Aggro - Reveal'),
(-12826005, 0, 1, 0, 0, 0, 100, 0, 0, 200, 4800, 6900, 0, 0, 11, 355586, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Lightning Bolt'),
(-12826005, 0, 2, 0, 0, 0, 100, 0, 5500, 7800, 13100, 15500, 0, 0, 11, 355588, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Lava Burst'),
(-12826005, 0, 3, 0, 0, 0, 100, 0, 3300, 5000, 10100, 11900, 0, 0, 11, 355587, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Earth Shock'),
(-12826005, 0, 4, 0, 2, 0, 100, 1, 0, 31, 0, 0, 0, 0, 11, 355589, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Low health - Healing Wave'),
(-12826005, 0, 5, 6, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 1842600, 3, 120000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Death - Drop the necklace'),
(-12826005, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Death - Last words'),
(-12826005, 0, 7, 0, 0, 0, 100, 1, 7000, 7000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Burning Core once'),
(-12826005, 0, 8, 0, 0, 0, 100, 1, 15500, 15500, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Challenge once'),
(-12826003, 0, 0, 0, 19, 0, 100, 0, 255039, 0, 0, 0, 0, 0, 11, 355594, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Accept Plan - Protective Spell?'),
(-12826003, 0, 1, 2, 31, 0, 100, 0, 355594, 0, 0, 0, 0, 0, 83, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Hex lands - Close hut interactions during departure'),
(-12826003, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1600, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Hex lands - Reveal betrayal'),
(-12826003, 0, 3, 4, 52, 0, 100, 0, 0, 449392, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - After reveal - Walk'),
(-12826003, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, -2087.58, -3707.7, 150.85, 0.43, 'Rul\'han - Walk out of the hut and down the ramp'),
(-12826003, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 7400, 15, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Leave before the hex expires - Return after 15 seconds'),
(1842600, 0, 0, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 50, 255041, 120, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han\'s Necklace - Summoned - Place the quest object for two minutes');

-- Replace the fixed 60-second drop from 355601. Keep the link to her last words.

COMMIT;

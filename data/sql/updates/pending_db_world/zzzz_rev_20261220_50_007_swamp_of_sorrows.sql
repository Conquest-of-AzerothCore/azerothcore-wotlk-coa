-- Swamp of Sorrows | Fel Engineering, Ja'kani's Escape, They Had the Technology.
-- The player cache identifies two Gan'arg workers. The summoned one gives no experience or loot.
-- Ja'kani uses separate questgiver entries at Stonard and the Harborage. See the visibility conditions below.
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `HealthModifier`, `ManaModifier`, `ExperienceModifier`)
VALUES
(255351, 'Gan''arg Worker', 42, 43, 90, 0, 0, 0.83, 2000, 2000, 1, 0, 2048, 124, 3, 1, 255351, 218, 1107, 'SmartAI', 1.104, 1, 1),
(255352, 'Fel Cannon Prototype', 43, 43, 90, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 9, 0, 255352, 0, 0, 'SmartAI', 0.8, 1, 1),
(255353, 'Vir''Ishar', 43, 43, 90, 0, 1, 1.4, 2000, 2000, 2, 0, 2048, 146, 3, 1, 255353, 300, 856, 'SmartAI', 8, 10, 1),
(255355, 'Ja''kani', 43, 43, 35, 2, 0, 1, 2000, 2000, 1, 256, 2048, 0, 7, 134217728, 0, 0, 0, 'SmartAI', 1, 1, 1),
(255356, 'Gan''arg Worker', 43, 43, 90, 0, 0, 0.83, 2000, 2000, 1, 0, 2048, 124, 3, 1, 0, 0, 0, 'SmartAI', 1.104, 1, 0),
(1842201, 'Ja''kani', 43, 43, 1604, 2, 0, 1, 2000, 2000, 1, 4096, 2048, 0, 7, 134217728, 0, 0, 0, '', 1, 1, 1),
(1842202, 'Ja''kani', 43, 43, 1694, 2, 0, 1, 2000, 2000, 1, 4096, 2048, 0, 7, 134217728, 0, 0, 0, '', 1, 1, 1)
ON DUPLICATE KEY UPDATE
`name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`),
`npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
`RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
`family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`),
`mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`),
`ManaModifier` = VALUES(`ManaModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`);

-- The installed client lacks 449650 and 449460. Use a purple-armored Eredar at room scale and a dressed male troll.
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (255351, 255352, 255353, 255355, 255356, 1842201, 1842202);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(255351, 0, 18288, 1, 1),
(255352, 0, 18505, 1, 1),
(255353, 0, 19274, 0.5, 1),
(255355, 0, 1478, 1, 1),
(255356, 0, 18288, 1, 1),
(1842201, 0, 1478, 1, 1),
(1842202, 0, 1478, 1, 1);

DELETE FROM `creature_display_preset` WHERE `entry` IN (255355, 1842201, 1842202);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(255355, 1478, 8, 0, 1, 22, 0, 1, 9, 5, 0, 0, 0, 0, 20424, 0, 0, 0, 0, 0, 0, 0),
(1842201, 1478, 8, 0, 1, 22, 0, 1, 9, 5, 0, 0, 0, 0, 20424, 0, 0, 0, 0, 0, 0, 0),
(1842202, 1478, 8, 0, 1, 22, 0, 1, 9, 5, 0, 0, 0, 0, 20424, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_movement` WHERE `CreatureId` = 255352;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`) VALUES
(255352, 1, 1, 0, 1, 0, 0);

-- Tools used by the Gan'arg Servants and Technicians. The mo'arg model already has a mechanical left arm.
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (255351, 255356);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(255351, 1, 1903, 0, 0),
(255351, 2, 1911, 0, 0),
(255356, 1, 1903, 0, 0);

-- Y58NG-yQBjs at 2:47:12-16 shows silk and silver on workers. The cannon loot window at 2:48:20 shows a Felshade Shiv.
-- Use local level 42-43 world loot and the cloth rates from 12217 / 11790. The shiv rate is estimated.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (255351, 255352, 255353);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(255351, 1, 1000042, 0, 0, 1, 5, 1, 1, 'Gan''arg Worker - World Loot Level 42'),
(255351, 2, 1000043, 0, 0, 1, 5, 1, 1, 'Gan''arg Worker - World Loot Level 43'),
(255351, 4306, 0, 10.5959, 0, 1, 0, 1, 2, 'Gan''arg Worker - Silk Cloth'),
(255351, 4338, 0, 24.9174, 0, 1, 0, 1, 2, 'Gan''arg Worker - Mageweave Cloth'),
(255352, 1, 1000043, 0, 0, 1, 5, 1, 1, 'Fel Cannon Prototype - World Loot Level 43'),
(255352, 2075068, 0, 0.4, 0, 1, 0, 1, 1, 'Fel Cannon Prototype - Felshade Shiv'),
(255353, 1, 1000343, 0, 0, 1, 5, 1, 1, 'Vir''Ishar - Elite World Loot Level 43'),
(255353, 4306, 0, 14.271, 0, 1, 0, 1, 4, 'Vir''Ishar - Silk Cloth'),
(255353, 4338, 0, 16.9519, 0, 1, 0, 1, 4, 'Vir''Ishar - Mageweave Cloth');

-- The camp, tents, explosives, unfinished reaver, cave and goblin lab are part of the client terrain.
-- Keep the sentries on the tunnel flanks and the central approach clear.
DELETE FROM `creature` WHERE `guid` BETWEEN 12822000 AND 12822003 OR `guid` BETWEEN 12822010 AND 12822031 OR `guid` BETWEEN 12822040 AND 12822045;
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(12822000, 255355, 0, 0, -9724.6, -3512.8, 124.695, 4.851, 60, 0, 0),
(12822001, 255353, 0, 0, -9758.1, -3641.38, 126.604, 5.131, 300, 0, 0),
(12822002, 1842201, 0, 0, -10452.3, -3324.76, 20.965, 2.759, 120, 0, 0),
(12822003, 1842202, 0, 0, -10117.2, -2788.97, 27.946, 4.609, 120, 0, 0),
(12822010, 255351, 0, 2, -9721.18, -3520.67, 123.625, 1.26994, 300, 0, 0),
(12822011, 255351, 0, 1, -9736.22, -3546.28, 122.232, 5.74446, 300, 0, 0),
(12822012, 255351, 0, 1, -9754.12, -3532.84, 123.894, 0.23386, 300, 5, 1),
(12822013, 255351, 0, 1, -9770.73, -3515.12, 113.071, 1.77541, 300, 0, 0),
(12822014, 255351, 0, 2, -9771.43, -3489.86, 113.069, 3.96326, 300, 0, 0),
(12822015, 255351, 0, 1, -9780.2, -3503.13, 112.965, 2.89152, 300, 0, 0),
(12822016, 255351, 0, 2, -9784.26, -3535.47, 114.821, 3.36481, 300, 4, 1),
(12822017, 255351, 0, 1, -9788.33, -3488.78, 112.938, 0.09337, 300, 0, 0),
(12822018, 255351, 0, 2, -9794.6, -3552.7, 115.181, 0.94531, 300, 0, 0),
(12822019, 255351, 0, 1, -9798.1, -3465.05, 113.656, 5.07054, 300, 0, 0),
(12822020, 255351, 0, 2, -9806.28, -3508.25, 112.951, 2.50258, 300, 0, 0),
(12822021, 255351, 0, 1, -9814.52, -3495.84, 112.927, 0.79615, 300, 0, 0),
(12822022, 255351, 0, 1, -9820.53, -3507.71, 112.933, 3.33839, 300, 0, 0),
(12822023, 255351, 0, 2, -9829.27, -3477.23, 112.911, 5.66222, 300, 0, 0),
(12822024, 255351, 0, 1, -9673.22, -3680.8, 118.266, 5.80398, 300, 0, 0),
(12822025, 255351, 0, 1, -9686.02, -3672.24, 123.04, 5.90907, 300, 3, 1),
(12822026, 255351, 0, 2, -9678.33, -3658.8, 123.641, 0.68235, 300, 2, 1),
(12822027, 255351, 0, 1, -9701.58, -3682.73, 123.902, 1.05924, 300, 0, 0),
(12822028, 255351, 0, 2, -9719.28, -3663.91, 125.062, 1.27802, 300, 0, 0),
(12822029, 255351, 0, 2, -9729, -3658.13, 125.873, 3.89341, 300, 0, 0),
(12822030, 255351, 0, 1, -9740.38, -3645.07, 125.804, 3.61405, 300, 0, 0),
(12822031, 255351, 0, 1, -9708.86, -3635.84, 128.553, 3.9294, 300, 4, 1),
(12822040, 255352, 0, 0, -9740.3, -3525.4, 122.597, 5.77111, 300, 0, 0),
(12822041, 255352, 0, 0, -9776.65, -3548.82, 115.643, 0.51321, 300, 0, 0),
(12822042, 255352, 0, 0, -9794.15, -3518.05, 113.305, 4.85072, 300, 0, 0),
(12822043, 255352, 0, 0, -9816.43, -3531.93, 114.665, 0.33451, 300, 0, 0),
(12822044, 255352, 0, 0, -9654.07, -3624.24, 121.273, 4.40264, 300, 0, 0),
(12822045, 255352, 0, 0, -9663.95, -3635.5, 120.11, 5.02151, 300, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 12822010 AND 12822031;
INSERT INTO `creature_addon` (`guid`, `bytes2`, `emote`) VALUES
(12822010, 1, 233),
(12822011, 1, 233),
(12822012, 1, 0),
(12822013, 1, 233),
(12822014, 1, 0),
(12822015, 1, 233),
(12822016, 1, 0),
(12822017, 1, 233),
(12822018, 1, 233),
(12822019, 1, 0),
(12822020, 1, 233),
(12822021, 1, 233),
(12822022, 1, 233),
(12822023, 1, 0),
(12822024, 1, 0),
(12822025, 1, 0),
(12822026, 1, 0),
(12822027, 1, 0),
(12822028, 1, 233),
(12822029, 1, 233),
(12822030, 1, 0),
(12822031, 1, 0);

DELETE FROM `creature_queststarter` WHERE `quest` IN (255060, 255061, 255062, 255064, 255065, 255066);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(17109, 255064),
(255355, 255065),
(1842201, 255066),
(17127, 255060),
(255355, 255062),
(1842202, 255061);

DELETE FROM `creature_questender` WHERE `quest` IN (255060, 255061, 255062, 255064, 255065, 255066);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(17109, 255064),
(1842201, 255065),
(1842201, 255066),
(17127, 255060),
(1842202, 255062),
(1842202, 255061);

-- Quest state 66 covers completed objectives and rewarded quests. Keep the prisoner visible through his parting line.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 0 AND `SourceEntry` IN (255355, 1842201, 1842202) AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(30, 0, 1842201, 0, 0, 47, 0, 255065, 66, 0, 'Ja''kani appears in Stonard after escaping with a Horde player'),
(30, 0, 1842202, 0, 0, 47, 0, 255062, 66, 0, 'Ja''kani appears at the Harborage after escaping with an Alliance player'),
(30, 0, 255355, 0, 0, 8, 0, 255065, 0, 1, 'Ja''kani is absent from the yard after Horde turn-in'),
(30, 0, 255355, 0, 0, 8, 0, 255062, 0, 1, 'Ja''kani is absent from the yard after Alliance turn-in');

-- Reconstructed farewell. The recorded quest text gives the two destinations.
DELETE FROM `creature_text` WHERE `CreatureID` = 255355 AND `GroupID` IN (0, 1);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(255355, 0, 0, 'I know de way from here, mon. Come find me in Stonard.', 12, 0, 100, 3, 'Ja''kani - Stonard'),
(255355, 1, 0, 'I know de way from here, mon. Come find me at de Harborage.', 12, 0, 100, 3, 'Ja''kani - Harborage');

-- Walk through Md_Cavetunnel01, pass between the prototypes and descend the torch-lined approach.
-- The two paths end at their respective player-recorded exit points and select different farewells.
DELETE FROM `waypoints` WHERE `entry` IN (255065, 255062);
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(255065, 1, -9725.0, -3520.0, 123.701, 'Ja''kani - Stonard'),
(255065, 2, -9723.5, -3523.5, 123.079, 'Ja''kani - Stonard'),
(255065, 3, -9722.0, -3527.0, 121.91, 'Ja''kani - Stonard'),
(255065, 4, -9721.692, -3527.923, 121.62, 'Ja''kani - Stonard'),
(255065, 5, -9720.0, -3533.0, 121.922, 'Ja''kani - Stonard'),
(255065, 6, -9716.0, -3539.0, 122.154, 'Ja''kani - Stonard'),
(255065, 7, -9714.846, -3539.923, 122.119, 'Ja''kani - Stonard'),
(255065, 8, -9711.0, -3543.0, 120.519, 'Ja''kani - Stonard'),
(255065, 9, -9708.0, -3546.0, 120.637, 'Ja''kani - Stonard'),
(255065, 10, -9707.0, -3547.0, 121.164, 'Ja''kani - Stonard'),
(255065, 11, -9700.0, -3549.0, 121.85, 'Ja''kani - Stonard'),
(255065, 12, -9697.778, -3553.444, 121.907, 'Ja''kani - Stonard'),
(255065, 13, -9695.111, -3558.778, 120.903, 'Ja''kani - Stonard'),
(255065, 14, -9694.0, -3561.0, 120.868, 'Ja''kani - Stonard'),
(255065, 15, -9690.0, -3570.0, 120.574, 'Ja''kani - Stonard'),
(255065, 16, -9690.0, -3575.5, 121.64, 'Ja''kani - Stonard'),
(255065, 17, -9690.0, -3580.0, 121.886, 'Ja''kani - Stonard'),
(255065, 18, -9689.412, -3584.706, 122.278, 'Ja''kani - Stonard'),
(255065, 19, -9689.0, -3588.0, 121.484, 'Ja''kani - Stonard'),
(255065, 20, -9685.842, -3593.053, 119.98, 'Ja''kani - Stonard'),
(255065, 21, -9684.0, -3596.0, 120.2, 'Ja''kani - Stonard'),
(255065, 22, -9678.88, -3601.76, 121.093, 'Ja''kani - Stonard'),
(255065, 23, -9676.0, -3605.0, 120.85, 'Ja''kani - Stonard'),
(255065, 24, -9674.875, -3605.938, 120.853, 'Ja''kani - Stonard'),
(255065, 25, -9671.5, -3608.75, 122.242, 'Ja''kani - Stonard'),
(255065, 26, -9670.0, -3610.0, 122.364, 'Ja''kani - Stonard'),
(255065, 27, -9666.3, -3617.5, 121.938, 'Ja''kani - Stonard'),
(255065, 28, -9666.5, -3621.347, 121.653, 'Ja''kani - Stonard'),
(255065, 29, -9666.6, -3623.27, 120.619, 'Ja''kani - Stonard'),
(255065, 30, -9661.0, -3629.6, 120.09, 'Ja''kani - Stonard'),
(255065, 31, -9660.238, -3631.39, 119.869, 'Ja''kani - Stonard'),
(255065, 32, -9657.0, -3639.0, 119.598, 'Ja''kani - Stonard'),
(255065, 33, -9657.0, -3643.0, 119.561, 'Ja''kani - Stonard'),
(255065, 34, -9657.0, -3650.0, 120.213, 'Ja''kani - Stonard'),
(255065, 35, -9657.0, -3654.0, 120.373, 'Ja''kani - Stonard'),
(255065, 36, -9658.135, -3660.811, 120.375, 'Ja''kani - Stonard'),
(255065, 37, -9659.27, -3667.622, 120.499, 'Ja''kani - Stonard'),
(255065, 38, -9660.0, -3672.0, 119.776, 'Ja''kani - Stonard'),
(255065, 39, -9663.0, -3681.0, 116.502, 'Ja''kani - Stonard'),
(255065, 40, -9664.0, -3686.0, 114.01, 'Ja''kani - Stonard'),
(255065, 41, -9662.0, -3691.0, 111.312, 'Ja''kani - Stonard'),
(255065, 42, -9657.0, -3696.0, 108.887, 'Ja''kani - Stonard'),
(255065, 43, -9651.0, -3702.0, 106.842, 'Ja''kani - Stonard'),
(255065, 44, -9646.238, -3703.429, 105.808, 'Ja''kani - Stonard'),
(255065, 45, -9641.0, -3705.0, 104.57, 'Ja''kani - Stonard'),
(255065, 46, -9637.16, -3705.96, 103.603, 'Ja''kani - Stonard'),
(255065, 47, -9629.0, -3708.0, 100.715, 'Ja''kani - Stonard'),
(255065, 48, -9624.0, -3712.0, 98.784, 'Ja''kani - Stonard'),
(255065, 49, -9619.0, -3716.0, 97.792, 'Ja''kani - Stonard'),
(255065, 50, -9614.636, -3722.545, 94.839, 'Ja''kani - Stonard'),
(255065, 51, -9613.0, -3725.0, 94.635, 'Ja''kani - Stonard'),
(255065, 52, -9610.053, -3726.842, 94.423, 'Ja''kani - Stonard'),
(255065, 53, -9605.0, -3730.0, 91.873, 'Ja''kani - Stonard'),
(255065, 54, -9602.565, -3733.13, 90.691, 'Ja''kani - Stonard'),
(255065, 55, -9598.0, -3739.0, 88.051, 'Ja''kani - Stonard'),
(255065, 56, -9595.0, -3748.0, 86.87, 'Ja''kani - Stonard'),
(255065, 57, -9593.631, -3751.539, 86.838, 'Ja''kani - Stonard'),
(255065, 58, -9592.09, -3755.52, 86.18, 'Ja''kani - Stonard'),
(255062, 1, -9725.0, -3520.0, 123.701, 'Ja''kani - Harborage'),
(255062, 2, -9723.5, -3523.5, 123.079, 'Ja''kani - Harborage'),
(255062, 3, -9722.0, -3527.0, 121.91, 'Ja''kani - Harborage'),
(255062, 4, -9721.692, -3527.923, 121.62, 'Ja''kani - Harborage'),
(255062, 5, -9720.0, -3533.0, 121.922, 'Ja''kani - Harborage'),
(255062, 6, -9716.0, -3539.0, 122.154, 'Ja''kani - Harborage'),
(255062, 7, -9714.846, -3539.923, 122.119, 'Ja''kani - Harborage'),
(255062, 8, -9711.0, -3543.0, 120.519, 'Ja''kani - Harborage'),
(255062, 9, -9708.0, -3546.0, 120.637, 'Ja''kani - Harborage'),
(255062, 10, -9707.0, -3547.0, 121.164, 'Ja''kani - Harborage'),
(255062, 11, -9700.0, -3549.0, 121.85, 'Ja''kani - Harborage'),
(255062, 12, -9697.778, -3553.444, 121.907, 'Ja''kani - Harborage'),
(255062, 13, -9695.111, -3558.778, 120.903, 'Ja''kani - Harborage'),
(255062, 14, -9694.0, -3561.0, 120.868, 'Ja''kani - Harborage'),
(255062, 15, -9690.0, -3570.0, 120.574, 'Ja''kani - Harborage'),
(255062, 16, -9690.0, -3575.5, 121.64, 'Ja''kani - Harborage'),
(255062, 17, -9690.0, -3580.0, 121.886, 'Ja''kani - Harborage'),
(255062, 18, -9689.412, -3584.706, 122.278, 'Ja''kani - Harborage'),
(255062, 19, -9689.0, -3588.0, 121.484, 'Ja''kani - Harborage'),
(255062, 20, -9685.842, -3593.053, 119.98, 'Ja''kani - Harborage'),
(255062, 21, -9684.0, -3596.0, 120.2, 'Ja''kani - Harborage'),
(255062, 22, -9678.88, -3601.76, 121.093, 'Ja''kani - Harborage'),
(255062, 23, -9676.0, -3605.0, 120.85, 'Ja''kani - Harborage'),
(255062, 24, -9674.875, -3605.938, 120.853, 'Ja''kani - Harborage'),
(255062, 25, -9671.5, -3608.75, 122.242, 'Ja''kani - Harborage'),
(255062, 26, -9670.0, -3610.0, 122.364, 'Ja''kani - Harborage'),
(255062, 27, -9666.3, -3617.5, 121.938, 'Ja''kani - Harborage'),
(255062, 28, -9666.5, -3621.347, 121.653, 'Ja''kani - Harborage'),
(255062, 29, -9666.6, -3623.27, 120.619, 'Ja''kani - Harborage'),
(255062, 30, -9661.0, -3629.6, 120.09, 'Ja''kani - Harborage'),
(255062, 31, -9660.238, -3631.39, 119.869, 'Ja''kani - Harborage'),
(255062, 32, -9657.0, -3639.0, 119.598, 'Ja''kani - Harborage'),
(255062, 33, -9657.0, -3643.0, 119.561, 'Ja''kani - Harborage'),
(255062, 34, -9657.0, -3650.0, 120.213, 'Ja''kani - Harborage'),
(255062, 35, -9657.0, -3654.0, 120.373, 'Ja''kani - Harborage'),
(255062, 36, -9658.135, -3660.811, 120.375, 'Ja''kani - Harborage'),
(255062, 37, -9659.27, -3667.622, 120.499, 'Ja''kani - Harborage'),
(255062, 38, -9660.0, -3672.0, 119.776, 'Ja''kani - Harborage'),
(255062, 39, -9663.0, -3681.0, 116.502, 'Ja''kani - Harborage'),
(255062, 40, -9664.0, -3686.0, 114.01, 'Ja''kani - Harborage'),
(255062, 41, -9662.0, -3691.0, 111.312, 'Ja''kani - Harborage'),
(255062, 42, -9657.0, -3696.0, 108.887, 'Ja''kani - Harborage'),
(255062, 43, -9651.0, -3702.0, 106.842, 'Ja''kani - Harborage'),
(255062, 44, -9646.238, -3703.429, 105.808, 'Ja''kani - Harborage'),
(255062, 45, -9641.0, -3705.0, 104.57, 'Ja''kani - Harborage'),
(255062, 46, -9637.16, -3705.96, 103.603, 'Ja''kani - Harborage'),
(255062, 47, -9629.0, -3708.0, 100.715, 'Ja''kani - Harborage'),
(255062, 48, -9624.0, -3712.0, 98.784, 'Ja''kani - Harborage'),
(255062, 49, -9619.0, -3716.0, 97.792, 'Ja''kani - Harborage'),
(255062, 50, -9614.636, -3722.545, 94.839, 'Ja''kani - Harborage'),
(255062, 51, -9613.0, -3725.0, 94.635, 'Ja''kani - Harborage'),
(255062, 52, -9610.053, -3726.842, 94.423, 'Ja''kani - Harborage'),
(255062, 53, -9605.0, -3730.0, 91.873, 'Ja''kani - Harborage'),
(255062, 54, -9602.565, -3733.13, 90.691, 'Ja''kani - Harborage'),
(255062, 55, -9598.0, -3739.0, 88.051, 'Ja''kani - Harborage'),
(255062, 56, -9595.0, -3748.0, 86.87, 'Ja''kani - Harborage'),
(255062, 57, -9592.17, -3753.29, 86.479, 'Ja''kani - Harborage');

-- The summoner and prisoner each have a single spawn. The captive starts friendly to everyone.
-- Action 53 with invoker target stores the escort player in SMART_ESCORT_TARGETS (16777215).
-- SmartAI handles group credit on arrival and failure on death or separation.
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (255351, 255352, 255356, -12822001, -12822000) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `comment`) VALUES
(255351, 0, 0, 0, 0, 0, 100, 0, 5000, 10000, 15000, 20000, 11, 355608, 32, 0, 0, 0, 0, 2, 0, 'Gan''arg Worker - In combat - Power Burn'),
(255351, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 'Gan''arg Worker - On aggro - Stop working'),
(255352, 0, 0, 1, 25, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 'Fel Cannon Prototype - On reset - Disable combat movement'),
(255352, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 'Fel Cannon Prototype - On link - Disable melee'),
(255352, 0, 2, 0, 0, 0, 100, 0, 0, 1000, 2500, 2500, 11, 355610, 1, 0, 0, 0, 0, 2, 0, 'Fel Cannon Prototype - In combat - Fel Cannon Blast'),
(-12822001, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 11, 355621, 34, 0, 0, 0, 0, 1, 0, 'Vir''Ishar - On reset - Fel Armor'),
(-12822001, 0, 1, 0, 0, 0, 100, 0, 500, 1500, 3500, 5000, 11, 355614, 64, 0, 0, 0, 0, 2, 0, 'Vir''Ishar - In combat - Fel Fireball'),
(-12822001, 0, 2, 0, 0, 0, 100, 0, 8000, 11000, 14000, 18000, 11, 355615, 0, 0, 0, 0, 0, 5, 0, 'Vir''Ishar - In combat - Fel Meteor on a random attacker'),
(-12822001, 0, 3, 0, 2, 0, 100, 1, 0, 60, 0, 0, 12, 255356, 4, 15000, 1, 0, 0, 2, 0, 'Vir''Ishar - At 60% health - Summon a Gan''arg Worker'),
(255356, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 15000, 20000, 11, 355608, 32, 0, 0, 0, 0, 2, 0, 'Gan''arg Worker (summon) - In combat - Power Burn'),
(-12822000, 0, 0, 0, 19, 0, 100, 0, 255065, 0, 0, 0, 53, 1, 255065, 0, 255065, 5000, 1, 7, 0, 'Ja''kani - On quest 255065 accepted - Escort the Horde player'),
(-12822000, 0, 1, 0, 19, 0, 100, 0, 255062, 0, 0, 0, 53, 1, 255062, 0, 255062, 5000, 1, 7, 0, 'Ja''kani - On quest 255062 accepted - Escort the Alliance player'),
(-12822000, 0, 2, 0, 39, 0, 100, 0, 0, 0, 0, 0, 2, 250, 0, 0, 0, 0, 0, 1, 0, 'Ja''kani - On escort start - Defend against the Legion'),
(-12822000, 0, 3, 0, 58, 0, 100, 0, 0, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 'Ja''kani - On successful escape - Stop offering quests'),
(-12822000, 0, 4, 0, 58, 0, 100, 0, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 12, 16777215, 'Ja''kani - On successful escape - Face the player'),
(-12822000, 0, 5, 0, 58, 0, 100, 0, 0, 255065, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 'Ja''kani - On Horde escape - Say farewell'),
(-12822000, 0, 6, 0, 58, 0, 100, 0, 0, 255062, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 'Ja''kani - On Alliance escape - Say farewell');

-- Gan'arg Workers at the Swamp of Sorrows. Video Y58NG-yQBjs at 2:46:39 and 2:48:40.
-- Display 18288 has a built-in scale of 1.5. Keep its other uses and shared model info unchanged.
-- The worker at the obelisk watches the approach, empty-handed. Only the captive copy of Ja'kani turns.
START TRANSACTION;

SELECT (
    EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 255351 AND `name` = 'Gan''arg Worker' AND `lootid` = 255351)
    AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 255356 AND `name` = 'Gan''arg Worker' AND `lootid` = 0)
    AND EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 255351 AND `Idx` = 0 AND `CreatureDisplayID` = 18288 AND `DisplayScale` = 1)
    AND EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 255356 AND `Idx` = 0 AND `CreatureDisplayID` = 18288 AND `DisplayScale` = 1)
    AND NOT EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` IN (255351, 255356) AND `Idx` <> 0)
) INTO @ganarg_models;

SELECT (
    @ganarg_models = 1
    AND EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 12822010 AND `id` = 255351 AND `map` = 0 AND `MovementType` = 0
        AND `position_x` BETWEEN -9721.183 AND -9721.177 AND `position_y` BETWEEN -3520.673 AND -3520.667
        AND `position_z` BETWEEN 123.6230 AND 123.6270 AND `orientation` BETWEEN 1.26992 AND 1.26996 AND `equipment_id` = 2)
    AND EXISTS (SELECT 1 FROM `creature_addon` WHERE `guid` = 12822010 AND `emote` = 233 AND `path_id` = 0)
    AND EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 12822000 AND `id` = 255355 AND `map` = 0 AND `MovementType` = 0
        AND `position_x` BETWEEN -9724.603 AND -9724.597 AND `position_y` BETWEEN -3512.803 AND -3512.797
        AND `position_z` BETWEEN 124.693 AND 124.697 AND `orientation` BETWEEN 4.85098 AND 4.85102)
) INTO @ganarg_guard;

UPDATE `creature_template_model` SET `DisplayScale` = 0.5
WHERE @ganarg_models = 1 AND `CreatureID` IN (255351, 255356) AND `Idx` = 0 AND `CreatureDisplayID` = 18288;

UPDATE `creature` SET `position_x` = -9721.25, `position_y` = -3517.55, `position_z` = 124.0642, `orientation` = 3.78, `equipment_id` = 0
WHERE @ganarg_guard = 1 AND `guid` = 12822010 AND `id` = 255351 AND `map` = 0;

UPDATE `creature_addon` SET `emote` = 0 WHERE @ganarg_guard = 1 AND `guid` = 12822010;

UPDATE `creature` SET `orientation` = 3.88 WHERE @ganarg_guard = 1 AND `guid` = 12822000 AND `id` = 255355 AND `map` = 0;

COMMIT;

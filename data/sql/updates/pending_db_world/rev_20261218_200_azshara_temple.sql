-- Remnants of Thel'dralor and the Temple of Arkkoran. Static caretakers are placed separately.
-- The quest migration owns objectives, prerequisite checks, source items, dialogue, rewards and map markers.
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((916188, 85011), (916188, 85012), (916188, 85017), (916183, 85018), (916183, 85019), (916183, 85020));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916188, 85011),
(916188, 85012),
(916188, 85017),
(916183, 85018),
(916183, 85019),
(916183, 85020);

DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((916188, 85011), (916188, 85012), (916183, 85017), (916183, 85018), (916183, 85019), (916188, 85020));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916188, 85011),
(916188, 85012),
(916183, 85017),
(916183, 85018),
(916183, 85019),
(916188, 85020);

-- The four spirits appear only when a player polishes the corresponding memorial.
-- Creature cache supplies their identities, families, types, health and mana. Use ordinary level 52 combat.
-- Each body has a single matching equipment set for summons. The permanent visual is the local Ghost Visual.
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`,
  `lootid`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HealthModifier`, `ManaModifier`, `DamageModifier`,
  `movementId`) VALUES
(97524, 'Forgotten Champion', 52, 52, 21, 0, 0, 2000, 2000, 1, 0, 2048, 204, 1, 0, 97524, 102, 665, 'SmartAI', 0, 1.44, 1.0, 1.0, 999),
(97525, 'Forgotten Noble', 52, 52, 21, 0, 0, 2000, 2000, 8, 0, 2048, 204, 6, 1, 97525, 102, 665, 'SmartAI', 0, 1.44, 1.0, 1.0, 999),
(97526, 'Forgotten Sentinel', 52, 52, 21, 0, 0, 2000, 2000, 1, 0, 2048, 204, 6, 1, 97526, 102, 665, 'SmartAI', 0, 1.44, 1.0, 1.0, 999),
(97527, 'Forgotten Ranger', 52, 52, 21, 0, 0, 2000, 2000, 1, 0, 2048, 204, 6, 1, 97527, 102, 665, 'SmartAI', 0, 1.44, 1.0, 1.0, 999)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
  `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
  `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
  `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HealthModifier` = VALUES(`HealthModifier`),
  `ManaModifier` = VALUES(`ManaModifier`), `DamageModifier` = VALUES(`DamageModifier`),
  `movementId` = VALUES(`movementId`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (97524, 97525, 97526, 97527) AND `Idx` = 0;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
  `VerifiedBuild`) VALUES
(97524, 0, 11256, 1, 1, 0),
(97525, 0, 15476, 1, 1, 0),
(97526, 0, 2306, 1, 1, 0),
(97527, 0, 15475, 1, 1, 0);

-- Displays 590092 and 113850 have no local rows. The Noble shares his missing display with
-- Kaleidormu. Use the trainer's high elf robes and a Highborne staff. The bow, cloak and high elf
-- body of the Ranger follow her statue. Preserve both available native displays unchanged.
DELETE FROM `creature_display_preset` WHERE (`entry`, `display_id`) IN ((97525, 15476), (97527, 15475));
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`,
  `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`,
  `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(97525, 15476, 10, 0, 8, 22, 3, 10, 22, 0, 0, 0, 135970, 53683, 50870, 140543, 0, 135967, 0, 136011, 0, 0),
(97527, 15475, 10, 1, 3, 22, 2, 9, 10, 0, 0, 0, 0, 0, 42415, 40246, 40760, 50054, 0, 41477, 37447, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (97524, 97525, 97526, 97527) AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(97524, 1, 7960, 0, 0, 0),
(97525, 1, 13061, 0, 0, 0),
(97526, 1, 5598, 0, 57454, 0),
(97527, 1, 0, 0, 14105, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (97524, 97525, 97526, 97527);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `auras`) VALUES
(97524, 0, 1, '22650'),
(97525, 0, 1, '22650'),
(97526, 0, 2, '22650'),
(97527, 0, 2, '22650');

-- Use ordinary Suffering Highborne loot without Frozen Ectoplasm or that enemy's named vellum.
-- The only quest item listed on all four spirits is the Sigil, offered solely for a quest that requires it.
DELETE FROM `creature_questitem` WHERE `CreatureEntry` IN (97524, 97525, 97526, 97527) AND `Idx` = 0;
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(97524, 0, 355003, 0),
(97525, 0, 355003, 0),
(97526, 0, 355003, 0),
(97527, 0, 355003, 0);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (97524, 97525, 97526, 97527);
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `c`.`entry`, `l`.`Item`, `l`.`Reference`, `l`.`Chance`, 0, `l`.`LootMode`, `l`.`GroupId`, `l`.`MinCount`, `l`.`MaxCount`,
    CONCAT(`c`.`name`, ' - ', SUBSTRING_INDEX(`l`.`Comment`, ' - ', -1))
FROM `creature_template` AS `c` CROSS JOIN `creature_loot_template` AS `l`
WHERE `c`.`entry` BETWEEN 97524 AND 97527 AND `l`.`Entry` = 7523 AND `l`.`QuestRequired` = 0
    AND `l`.`Item` NOT IN (87861, 355003)
UNION ALL
SELECT `entry`, 355003, 0, 100, 1, 1, 0, 1, 1,
    CONCAT(`name`, ' - Sigil of Thel''dralor')
FROM `creature_template` WHERE `entry` BETWEEN 97524 AND 97527;

-- Only the Ranger's complete memorial text survived in pagetextcache. The other three are short
-- reconstructions based on their carvings, with no assumed names. Use the recorded page numbers and materials.
DELETE FROM `page_text` WHERE `ID` IN (10186, 10187, 10188, 10189);
INSERT INTO `page_text` (`ID`, `Text`, `NextPageID`, `VerifiedBuild`) VALUES
(10186, 'In memory of the Champion of Thel''dralor.$B$BYour sword is still drawn, old friend. We are safe now. Lay it down and rest.', 0, 0),
(10187, 'In memory of the Noble of Thel''dralor.$B$BWhat remains of our city lies at your feet. We shall care for it as you did, my friend.', 0, 0),
(10188, 'In memory of Relina Swiftfoot, Ranger of Thel''dralor.$B$BFleet of foot, sharp of eye, and clever beyond compare, she walked unseen where danger lurked.$B$BHer laughter carried as swiftly as her stride, a lightness in dark places, a guide in shadow.$B$BNo trap could bind her, no foe outwit her — she was the quiet step that turned the tide.$B$BMay her memory move like the wind, untethered and free.', 0, 0),
(10189, 'In memory of the Sentinel of Thel''dralor.$B$BLower your bow, sister. We will keep the watch tonight.', 0, 0);

-- Lock 3801 accepts the recorded cloth with Polish Shrine. Lock 5001 accepts the Barnacle Scraper,
-- which has no use spell in the cache. Give this one item the standard reusable key action. It checks the
-- cast item against the lock, reaches five yards and leaves the scraper in the bag for the hand-in.
UPDATE `item_template` SET `spellid_1` = 6658
WHERE `entry` = 850190 AND `spellid_1` = 0 AND `spelltrigger_1` = 0 AND `spellcharges_1` = 0;

-- Only the two barnacles use display 62717 here. Its DBC contains a placeholder 96-yard box,
-- which otherwise permits scraping across the room. Keep the loaded filename by passing an empty
-- ModelName. Use the M2's actual unscaled vertex bounds for GameObject::IsAtInteractDistance.
INSERT IGNORE INTO `gameobjectdisplayinfo_dbc`
(`ID`, `ModelName`, `GeoBoxMinX`, `GeoBoxMinY`, `GeoBoxMinZ`, `GeoBoxMaxX`, `GeoBoxMaxY`, `GeoBoxMaxZ`)
SELECT 62717, '', -0.08954428881, -0.07499358803, -0.008130323142, 0.06156802922, 0.08210810274, 0.06459286809
FROM `item_template`
WHERE `entry` = 850190 AND NOT EXISTS (
    SELECT 1 FROM `gameobject_template` WHERE `displayId` = 62717 AND `entry` NOT IN (255014, 1000030)
);

-- The temples, four statues, stone mounts, candles and the first silver plate are part of the map.
-- Set the readable plates on the carved faces. The invisible polishing targets sit at their upper edges.
-- Only the full-sized Hardened Barnacle counts for Ruins of Faith. The smaller shells beside it are scenery.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`,
  `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `AIName`, `VerifiedBuild`) VALUES
(10186, 9, 66377, 'Shrine of the Champion', '', 2.31543, 10186, 2, 3, 0, 0, 0, '', 12340),
(10187, 9, 66377, 'Shrine of the Noble', '', 1.25, 10187, 2, 3, 0, 0, 0, '', 12340),
(10188, 9, 66377, 'Shrine of the Ranger', '', 1.25, 10188, 2, 3, 0, 0, 0, '', 12340),
(10189, 9, 66377, 'Shrine of the Sentinel', '', 2.31543, 10189, 2, 3, 0, 0, 0, '', 12340),
(255014, 10, 62717, 'Hardened Barnacle', '', 5.0, 5001, 85019, 0, 5000, 0, 1, '', 12340),
(1000030, 10, 62717, 'Barnacle', 'Removing', 2.0, 57, 0, 0, 1, 0, 1, '', 12340),
(1000216, 10, 980926, 'Polish Shrine', 'Polishing', 2.0, 3801, 85012, 0, 0, 0, 1, 'SmartGameObjectAI', 12340),
(1000217, 10, 980926, 'Polish Shrine', 'Polishing', 2.0, 3801, 85012, 0, 0, 0, 1, 'SmartGameObjectAI', 12340),
(1000218, 10, 980926, 'Polish Statue', 'Polishing', 2.0, 3801, 85012, 0, 0, 0, 1, 'SmartGameObjectAI', 12340),
(1000219, 10, 980926, 'Polish Shrine', 'Polishing', 1.5, 3801, 85012, 0, 0, 0, 1, 'SmartGameObjectAI', 12340)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
  `castBarCaption` = VALUES(`castBarCaption`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`),
  `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`), `Data4` = VALUES(`Data4`),
  `Data5` = VALUES(`Data5`), `AIName` = VALUES(`AIName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 1000030;
INSERT INTO `gameobject_template_addon` (`entry`, `flags`) VALUES
(1000030, 16);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12842000 AND 12842066 AND `id` IN (10186, 10187, 10188, 10189, 255014, 1000030, 1000216, 1000217, 1000218, 1000219);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`,
  `state`, `Comment`) VALUES
(12842000, 10186, 1, 16, 1, 1, 4619.5255, -6861.4006, 139.6078, 0.19305042, 0.03480379, -0.35946956, 0.08986992, 0.92816686, 60, 255, 1, 'Shrine of the Champion - Memorial inscription'),
(12842001, 1000216, 1, 16, 1, 1, 4618.9227, -6861.5184, 140.5194, 0.19305042, 0.0, 0.0, 0.09637539, 0.99534506, 60, 255, 1, 'Shrine of the Champion - Polishing Cloth'),
(12842002, 10187, 1, 16, 1, 1, 4504.408, -6812.0808, 135.7649, 5.78779063, -0.14640057, -0.50558833, -0.21922624, 0.82151517, 60, 255, 1, 'Shrine of the Noble - Memorial inscription'),
(12842003, 1000217, 1, 16, 1, 1, 4503.9802, -6811.819, 136.1934, 5.78779063, 0.0, 0.0, -0.24517223, 0.96947954, 60, 255, 1, 'Shrine of the Noble - Polishing Cloth'),
(12842004, 10189, 1, 16, 1, 1, 4379.6132, -7078.8084, 151.6872, 3.15370949, -0.53027181, 0.00300865, -0.84782144, 0.00124556, 60, 255, 1, 'Shrine of the Sentinel - Memorial inscription'),
(12842005, 1000219, 1, 16, 1, 1, 4380.521, -7078.8133, 152.307, 3.15370949, -0.0, -0.0, -0.99998165, 0.00605838, 60, 255, 1, 'Shrine of the Sentinel - Polishing Cloth'),
(12842006, 10188, 1, 16, 1, 1, 4300.7093, -6837.492, 93.9622, 1.47949459, 0.36671777, -0.38333202, 0.57716497, 0.62085041, 60, 255, 1, 'Shrine of the Ranger - Memorial inscription'),
(12842007, 1000218, 1, 16, 1, 1, 4300.682, -6837.9969, 94.3858, 1.47949459, 0.0, 0.0, 0.67410128, 0.73863893, 60, 255, 1, 'Shrine of the Ranger - Polishing Cloth'),
(12842008, 255014, 1, 16, 1, 1, 3902.7529, -7199.9436, 27.2926, 4.4585722, -0.08026309, -0.64930969, -0.35559528, 0.66746293, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842009, 255014, 1, 16, 1, 1, 3900.1042, -7203.7815, 27.5626, 1.59559572, -0.63984348, 0.13654873, 0.6959152, 0.2960689, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842010, 255014, 1, 16, 1, 1, 3895.7556, -7209.9519, 27.6749, 0.18361766, -0.26421579, -0.54224191, -0.13820514, 0.78553362, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842011, 255014, 1, 16, 1, 1, 3886.5704, -7216.493, 27.2048, 3.85140157, 0.03827709, -0.60418902, -0.69187777, 0.39344077, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842012, 255014, 1, 16, 1, 1, 3882.7005, -7219.1495, 27.5648, 3.55024249, 0.3308318, -0.50701124, -0.7959189, 0.00173643, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842013, 255014, 1, 16, 1, 1, 3870.517, -7224.0961, 27.5642, 5.12099066, -0.40722203, -0.46639644, -0.4848076, 0.6177428, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842014, 255014, 1, 16, 1, 1, 3855.5177, -7226.58, 27.2037, 1.1191651, -0.40975331, 0.47755928, 0.47452814, 0.61551799, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842015, 255014, 1, 16, 1, 1, 3851.7374, -7225.84, 27.4137, 2.82650551, -0.08899002, 0.62292971, 0.73093055, 0.26415882, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842016, 255014, 1, 16, 1, 1, 3834.1673, -7221.5279, 27.414, 2.55167713, 0.19422179, 0.59352287, 0.75032233, 0.21685228, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842017, 255014, 1, 16, 1, 1, 3827.0257, -7216.7081, 27.564, 5.11700053, -0.59263498, -0.19691441, -0.62062701, 0.47416307, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842018, 255014, 1, 16, 1, 1, 3820.6833, -7212.4375, 27.4097, 2.58973624, -0.12474297, 0.70176772, 0.51363313, 0.4776424, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842019, 255014, 1, 16, 1, 1, 3812.3691, -7202.023, 27.5631, 1.36959231, -0.12942182, 0.62909983, 0.28246915, 0.71252689, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842020, 255014, 1, 16, 1, 1, 3810.8826, -7199.5961, 27.0732, 4.09825167, -0.62076637, -0.16192602, -0.72694054, 0.24492148, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842021, 255014, 1, 16, 1, 1, 3805.7551, -7189.4232, 27.6763, 2.30398119, 0.53423029, 0.19841323, 0.81015666, 0.13739129, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842022, 255014, 1, 16, 1, 1, 3803.8478, -7179.1564, 27.5663, 1.70920605, 0.33194723, 0.46323193, 0.59482077, 0.56693515, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842023, 255014, 1, 16, 1, 1, 3803.6336, -7167.866, 27.5721, 0.59595703, 0.16148561, 0.37120645, 0.18213881, 0.8960768, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842024, 255014, 1, 16, 1, 1, 3804.1244, -7165.0818, 27.6821, 2.85398918, 0.40355427, -0.03183428, 0.90655717, 0.1195183, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842025, 255014, 1, 16, 1, 1, 3816.0109, -7138.0811, 27.3005, 1.36560966, 0.44869816, 0.08324571, 0.63476211, 0.62355207, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842026, 255014, 1, 16, 1, 1, 3820.0326, -7132.8999, 27.081, 0.66901065, 0.42982212, 0.0969348, 0.31744317, 0.83969424, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842027, 255014, 1, 16, 1, 1, 3831.5265, -7124.8861, 27.5706, 5.35214449, 0.22293983, 0.39605856, -0.40957772, 0.79100034, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842028, 255014, 1, 16, 1, 1, 3843.618, -7120.0691, 27.6819, 3.94761718, 0.12760741, 0.38983909, -0.7986149, 0.44040444, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842029, 255014, 1, 16, 1, 1, 3850.0758, -7119.2673, 27.2119, 4.2873975, 0.18702062, 0.36507733, -0.7198882, 0.55991323, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842030, 255014, 1, 16, 1, 1, 3854.6362, -7118.2119, 27.4219, 0.56697436, 0.40380472, -0.07211043, 0.32497274, 0.85213529, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842031, 255014, 1, 16, 1, 1, 3873.9785, -7120.7126, 27.2952, 5.83885396, 0.5776235, 0.14530231, -0.35061758, 0.72270716, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842032, 255014, 1, 16, 1, 1, 3884.829, -7126.0309, 27.2952, 5.82632288, 0.5151913, -0.29888808, -0.05771358, 0.80119472, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842033, 255014, 1, 16, 1, 1, 3894.8205, -7132.9153, 27.0752, 6.10071928, 0.41767455, -0.42696379, 0.15811369, 0.78628872, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842034, 255014, 1, 16, 1, 1, 3897.7821, -7136.5489, 27.2052, 1.86232727, -0.05523461, -0.59364094, 0.50179311, 0.62669231, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842035, 255014, 1, 16, 1, 1, 3907.6198, -7152.3582, 27.2049, 2.11140447, -0.5547779, -0.23864255, 0.77746374, 0.17556011, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842036, 255014, 1, 16, 1, 1, 3909.4776, -7161.5098, 27.6756, 1.36429291, -0.13304871, -0.57061497, 0.32799061, 0.74102548, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842037, 255014, 1, 16, 1, 1, 3911.3989, -7171.6294, 27.6756, 4.98378893, 0.39866135, -0.42938621, -0.43092795, 0.68629273, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842038, 255014, 1, 16, 1, 1, 3910.7519, -7175.3528, 27.2958, 4.37954355, 0.46939787, -0.34620278, -0.72637603, 0.36357551, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842039, 255014, 1, 16, 1, 1, 3909.2392, -7183.5871, 27.2928, 1.25648325, -0.33443917, -0.5577567, 0.26046696, 0.71359293, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842040, 1000030, 1, 16, 1, 1, 3902.0796, -7200.8568, 27.0239, 4.04104783, 0.40803637, -0.51142111, -0.72579724, 0.21253972, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842041, 1000030, 1, 16, 1, 1, 3895.0494, -7210.762, 27.2881, 3.97697957, 0.37021348, -0.4762124, -0.7660016, 0.22227298, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842042, 1000030, 1, 16, 1, 1, 3896.0501, -7209.4037, 27.3322, 4.20724945, 0.15474056, -0.58300226, -0.61828364, 0.50387406, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842043, 1000030, 1, 16, 1, 1, 3881.7114, -7219.8412, 27.6466, 6.03015545, -0.34889755, -0.49475305, -0.29246431, 0.74023952, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842044, 1000030, 1, 16, 1, 1, 3854.8381, -7226.4427, 27.1596, 1.86789563, -0.3687301, 0.50990074, 0.52394723, 0.57403715, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842045, 1000030, 1, 16, 1, 1, 3856.1069, -7226.806, 27.6181, 5.75668079, -0.57864192, -0.24725327, -0.44441309, 0.63760204, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842046, 1000030, 1, 16, 1, 1, 3850.7316, -7225.5467, 26.9632, 6.1935573, -0.58972518, 0.21951051, 0.11724804, 0.76830479, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842047, 1000030, 1, 16, 1, 1, 3826.5465, -7216.3904, 27.5358, 3.09794667, -0.49431244, -0.38163688, -0.74242413, 0.24251786, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842048, 1000030, 1, 16, 1, 1, 3827.4889, -7217.0644, 27.655, 2.66117001, 0.32344772, 0.53420321, 0.77992701, 0.04150128, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842049, 1000030, 1, 16, 1, 1, 3811.718, -7201.0221, 27.4646, 2.32280512, 0.49734162, 0.40640856, 0.76226972, 0.08017651, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842050, 1000030, 1, 16, 1, 1, 3805.5775, -7188.8848, 27.8371, 2.24472642, 0.52784395, 0.21482687, 0.8055242, 0.16236053, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842051, 1000030, 1, 16, 1, 1, 3805.8915, -7190.0141, 27.5756, 2.49159366, 0.54779295, 0.1571391, 0.81826887, 0.07527446, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842052, 1000030, 1, 16, 1, 1, 3803.6547, -7178.4954, 27.7068, 4.7464521, -0.50452631, 0.26500185, -0.64343749, 0.51109237, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842053, 1000030, 1, 16, 1, 1, 3804.4426, -7164.5789, 27.4353, 5.83883623, 0.0102267, 0.40467874, -0.16778538, 0.8988763, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842054, 1000030, 1, 16, 1, 1, 3804.1007, -7165.6398, 27.5603, 4.72570553, -0.20034735, 0.35175334, -0.60811248, 0.6828834, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842055, 1000030, 1, 16, 1, 1, 3820.446, -7132.4472, 27.254, 5.06808561, 0.18103917, 0.40170665, -0.47998063, 0.75860081, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842056, 1000030, 1, 16, 1, 1, 3844.7885, -7119.7819, 27.7344, 2.64702395, 0.20975304, -0.35250791, 0.856977, 0.31198119, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842057, 1000030, 1, 16, 1, 1, 3842.8466, -7120.0978, 27.7928, 1.97741346, 0.29593689, -0.28404141, 0.74316502, 0.52862803, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842058, 1000030, 1, 16, 1, 1, 3851.0182, -7118.6657, 27.6606, 0.43569044, 0.40858657, -0.03626542, 0.24865873, 0.87744554, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842059, 1000030, 1, 16, 1, 1, 3874.714, -7120.9118, 27.1016, 0.19281419, 0.4963189, -0.32928592, 0.29833809, 0.74581011, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842060, 1000030, 1, 16, 1, 1, 3873.2777, -7120.5051, 27.449, 4.42795007, 0.45773642, 0.38110241, -0.6289951, 0.49960333, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842061, 1000030, 1, 16, 1, 1, 3895.3877, -7133.294, 27.0509, 2.50692005, -0.1391979, -0.58083909, 0.74983912, 0.28458952, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842062, 1000030, 1, 16, 1, 1, 3907.7215, -7153.0955, 27.0322, 5.17359381, 0.27475495, -0.53780899, -0.22651463, 0.76417428, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842063, 1000030, 1, 16, 1, 1, 3907.5247, -7151.5936, 27.3223, 1.61795642, -0.26687012, -0.54176483, 0.47717046, 0.63841958, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842064, 1000030, 1, 16, 1, 1, 3909.6506, -7162.2632, 27.7232, 5.36083051, 0.21479768, -0.54512875, -0.15123615, 0.79613079, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842065, 1000030, 1, 16, 1, 1, 3910.6023, -7175.98, 27.1353, 4.75762269, 0.22614759, -0.53763183, -0.43804704, 0.68404976, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842066, 1000030, 1, 16, 1, 1, 3910.9024, -7174.6947, 27.3619, 4.30488757, 0.49770308, -0.30410913, -0.75521886, 0.2990882, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster');

-- The watcher must be targeted with /pray. Use a hidden, personal kill credit for each prayer.
-- Group credit would complete the ritual for companions who never prayed. Spell effect 90 is personal.
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 1844200 AND 1844202;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`,
  `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844200, 384, 1, 1, -1, 90, 1, 916180, 1, 'Well-Watcher Karania - Personal credit', 16712190),
(1844201, 384, 1, 1, -1, 90, 1, 916179, 1, 'Well-Watcher Delvanna - Personal credit', 16712190),
(1844202, 384, 1, 1, -1, 90, 1, 916178, 1, 'Well-Watcher Nerielle - Personal credit', 16712190);

-- Each completed cloth cast can raise a single spirit if its objective is still open.
-- Allow ordinary combat credit and loot. The spirit expires after 40 seconds out of combat.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (97524, 97525, 97526, 97527, 916178, 916179, 916180);
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (1000216, 1000217, 1000218, 1000219);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
  `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
  `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
  `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
  `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(916180, 0, 0, 0, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844200, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Karania - Receive /pray - Credit only this visitor'),
(916179, 0, 0, 0, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844201, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Delvanna - Receive /pray - Credit only this visitor'),
(916178, 0, 0, 0, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844202, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Nerielle - Receive /pray - Credit only this visitor'),
(1000216, 1, 0, 0, 8, 0, 100, 0, 355407, 0, 1500, 1500, 0, 0, 12, 97524, 4, 40000, 1, 0, 0, 8, 0, 0, 0, 0, 4622.45, -6862.09, 139.104, 0.18884463, 'Polish Shrine - Polished - Awaken the Forgotten Champion'),
(1000217, 1, 0, 0, 8, 0, 100, 0, 355407, 0, 1500, 1500, 0, 0, 12, 97525, 4, 40000, 1, 0, 0, 8, 0, 0, 0, 0, 4506.09, -6812.66, 135.674, -0.61051617, 'Polish Shrine - Polished - Awaken the Forgotten Noble'),
(1000219, 1, 0, 0, 8, 0, 100, 0, 355407, 0, 1500, 1500, 0, 0, 12, 97526, 4, 40000, 1, 0, 0, 8, 0, 0, 0, 0, 4377.98, -7079.14, 151.312, 3.01854694, 'Polish Shrine - Polished - Awaken the Forgotten Sentinel'),
(1000218, 1, 0, 0, 8, 0, 100, 0, 355407, 0, 1500, 1500, 0, 0, 12, 97527, 4, 40000, 1, 0, 0, 8, 0, 0, 0, 0, 4300.45, -6836.15, 93.822, 1.6236798, 'Polish Statue - Polished - Awaken the Forgotten Ranger'),
(97524, 0, 0, 0, 0, 0, 100, 0, 1600, 2600, 4100, 6400, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - In combat - Strike'),
(97524, 0, 1, 0, 0, 0, 100, 0, 4800, 6300, 9100, 12500, 0, 0, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - In combat - Cleave'),
(97525, 0, 0, 0, 0, 0, 100, 0, 450, 1250, 3300, 4700, 0, 0, 11, 20829, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - In combat - Arcane Bolt'),
(97525, 0, 1, 0, 0, 0, 100, 0, 4200, 6600, 9900, 14400, 0, 0, 11, 13339, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - In combat - Fire Blast'),
(97526, 0, 0, 0, 0, 0, 100, 0, 1400, 2400, 4800, 7200, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - In combat - Strike'),
(97526, 0, 1, 0, 9, 0, 100, 0, 0, 0, 2600, 3300, 6, 28, 11, 15620, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - At range - Shoot'),
(97526, 0, 2, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 2306, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - On spawn - Wear the recorded appearance'),
(97527, 0, 0, 0, 9, 0, 100, 0, 0, 0, 2600, 3400, 6, 28, 11, 15620, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - At range - Shoot'),
(97527, 0, 1, 0, 9, 0, 100, 0, 2500, 4500, 10200, 14400, 6, 28, 11, 12551, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - At range - Frost Shot'),
(97527, 0, 2, 0, 9, 0, 100, 0, 1500, 2600, 6100, 8400, 0, 5, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - Close combat - Strike');

-- All four inscriptions remain readable. A player only sees a polishing target with its cloth
-- and an outstanding objective. Hardened clusters require the scraper and an active assignment.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceGroup` = 1 AND `SourceEntry` IN (916178, 916179, 916180);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 1 AND `SourceGroup` = 1 AND `SourceEntry` IN (1000216, 1000217, 1000218, 1000219);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND `SourceId` = 0 AND `SourceGroup` = 1 AND `SourceEntry` IN (255014, 1000216, 1000217, 1000218, 1000219);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `Comment`) VALUES
(22, 1, 916180, 0, 0, 47, 0, 85011, 8, 0, 0, 'Well-Watcher Karania - During Words for the Goddess'),
(22, 1, 916180, 0, 0, 48, 0, 85011, 0, 0, 0, 'Well-Watcher Karania - First prayer at this well'),
(22, 1, 916180, 0, 0, 35, 0, 1, 6, 4, 0, 'Well-Watcher Karania - Pray at the moonwell'),
(22, 1, 916179, 0, 0, 47, 0, 85011, 8, 0, 0, 'Well-Watcher Delvanna - During Words for the Goddess'),
(22, 1, 916179, 0, 0, 48, 0, 85011, 1, 0, 0, 'Well-Watcher Delvanna - First prayer at this well'),
(22, 1, 916179, 0, 0, 35, 0, 1, 6, 4, 0, 'Well-Watcher Delvanna - Pray at the moonwell'),
(22, 1, 916178, 0, 0, 47, 0, 85011, 8, 0, 0, 'Well-Watcher Nerielle - During Words for the Goddess'),
(22, 1, 916178, 0, 0, 48, 0, 85011, 2, 0, 0, 'Well-Watcher Nerielle - First prayer at this well'),
(22, 1, 916178, 0, 0, 35, 0, 1, 6, 4, 0, 'Well-Watcher Nerielle - Pray at the moonwell'),
(30, 1, 1000216, 0, 0, 47, 0, 85012, 8, 0, 0, 'Polish Shrine - While on the quest'),
(30, 1, 1000216, 0, 0, 2, 0, 916010, 1, 0, 0, 'Polish Shrine - With the tool in your bag'),
(30, 1, 1000216, 0, 0, 48, 0, 85012, 0, 0, 0, 'Polish Shrine - Before this spirit has fallen'),
(22, 1, 1000216, 1, 0, 47, 0, 85012, 8, 0, 0, 'Shrine of the Champion - Honoring the Departed is active'),
(22, 1, 1000216, 1, 0, 2, 0, 916010, 1, 0, 0, 'Shrine of the Champion - Use the Polishing Cloth'),
(22, 1, 1000216, 1, 0, 48, 0, 85012, 0, 0, 0, 'Shrine of the Champion - Still needs this statue'),
(22, 1, 1000216, 1, 0, 29, 0, 97524, 90, 0, 1, 'Shrine of the Champion - Only one living defender of this memorial'),
(30, 1, 1000217, 0, 0, 47, 0, 85012, 8, 0, 0, 'Polish Shrine - While on the quest'),
(30, 1, 1000217, 0, 0, 2, 0, 916010, 1, 0, 0, 'Polish Shrine - With the tool in your bag'),
(30, 1, 1000217, 0, 0, 48, 0, 85012, 1, 0, 0, 'Polish Shrine - Before this spirit has fallen'),
(22, 1, 1000217, 1, 0, 47, 0, 85012, 8, 0, 0, 'Shrine of the Noble - Honoring the Departed is active'),
(22, 1, 1000217, 1, 0, 2, 0, 916010, 1, 0, 0, 'Shrine of the Noble - Use the Polishing Cloth'),
(22, 1, 1000217, 1, 0, 48, 0, 85012, 1, 0, 0, 'Shrine of the Noble - Still needs this statue'),
(22, 1, 1000217, 1, 0, 29, 0, 97525, 90, 0, 1, 'Shrine of the Noble - Only one living defender of this memorial'),
(30, 1, 1000219, 0, 0, 47, 0, 85012, 8, 0, 0, 'Polish Shrine - While on the quest'),
(30, 1, 1000219, 0, 0, 2, 0, 916010, 1, 0, 0, 'Polish Shrine - With the tool in your bag'),
(30, 1, 1000219, 0, 0, 48, 0, 85012, 3, 0, 0, 'Polish Shrine - Before this spirit has fallen'),
(22, 1, 1000219, 1, 0, 47, 0, 85012, 8, 0, 0, 'Shrine of the Sentinel - Honoring the Departed is active'),
(22, 1, 1000219, 1, 0, 2, 0, 916010, 1, 0, 0, 'Shrine of the Sentinel - Use the Polishing Cloth'),
(22, 1, 1000219, 1, 0, 48, 0, 85012, 3, 0, 0, 'Shrine of the Sentinel - Still needs this statue'),
(22, 1, 1000219, 1, 0, 29, 0, 97526, 90, 0, 1, 'Shrine of the Sentinel - Only one living defender of this memorial'),
(30, 1, 1000218, 0, 0, 47, 0, 85012, 8, 0, 0, 'Polish Statue - While on the quest'),
(30, 1, 1000218, 0, 0, 2, 0, 916010, 1, 0, 0, 'Polish Statue - With the tool in your bag'),
(30, 1, 1000218, 0, 0, 48, 0, 85012, 2, 0, 0, 'Polish Statue - Before this spirit has fallen'),
(22, 1, 1000218, 1, 0, 47, 0, 85012, 8, 0, 0, 'Shrine of the Ranger - Honoring the Departed is active'),
(22, 1, 1000218, 1, 0, 2, 0, 916010, 1, 0, 0, 'Shrine of the Ranger - Use the Polishing Cloth'),
(22, 1, 1000218, 1, 0, 48, 0, 85012, 2, 0, 0, 'Shrine of the Ranger - Still needs this statue'),
(22, 1, 1000218, 1, 0, 29, 0, 97527, 90, 0, 1, 'Shrine of the Ranger - Only one living defender of this memorial'),
(30, 1, 255014, 0, 0, 47, 0, 85019, 8, 0, 0, 'Hardened Barnacle - While on the quest'),
(30, 1, 255014, 0, 0, 2, 0, 850190, 1, 0, 0, 'Hardened Barnacle - With the tool in your bag');

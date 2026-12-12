SET @has_despawn := (SELECT COUNT(*) FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE()
    AND TABLE_NAME = 'coa_ctf_battleground_object' AND COLUMN_NAME = 'DespawnAfterSeconds');
SET @add_despawn := IF(@has_despawn = 0,
    'ALTER TABLE `coa_ctf_battleground_object` ADD COLUMN `DespawnAfterSeconds` SMALLINT UNSIGNED NOT NULL DEFAULT 15',
    'DO 0');
PREPARE add_despawn FROM @add_despawn;
EXECUTE add_despawn;
DEALLOCATE PREPARE add_despawn;

CREATE TABLE IF NOT EXISTS `coa_battleground_season` (
  `TypeId` int unsigned NOT NULL,
  `ReplacesTypeId` int unsigned NOT NULL,
  `GameEventId` smallint unsigned NOT NULL,
  `Enabled` tinyint unsigned NOT NULL DEFAULT 1,
  PRIMARY KEY (`TypeId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

SET @has_enabled := (SELECT COUNT(*) FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE()
    AND TABLE_NAME = 'coa_battleground_season' AND COLUMN_NAME = 'Enabled');
SET @add_enabled := IF(@has_enabled = 0,
    'ALTER TABLE `coa_battleground_season` ADD COLUMN `Enabled` TINYINT UNSIGNED NOT NULL DEFAULT 1',
    'DO 0');
PREPARE add_enabled FROM @add_enabled;
EXECUTE add_enabled;
DEALLOCATE PREPARE add_enabled;

DELETE FROM `coa_battleground_season` WHERE `TypeId` IN (34, 35);
INSERT INTO `coa_battleground_season` (`TypeId`, `ReplacesTypeId`, `GameEventId`, `Enabled`) VALUES
(34, 3, 2, 1),
(35, 2, 2, 1);

DELETE FROM `game_graveyard` WHERE `ID` IN (5821, 5822, 5967, 5968, 5969, 5970, 5971, 5972, 5973, 5974, 5975, 5976, 5977);
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(5821, 1681, 1313.9, 1310.74, -9.0104, 'Arathi Basin (Winter) - Alliance Entrance'),
(5822, 1681, 684.014, 681.22, -12.9159, 'Arathi Basin (Winter) - Horde Entrance'),
(5967, 1681, 772.756, 1214.47, 16.7508, 'Arathi Basin (Winter) - Graveyard, Lumber Mill'),
(5968, 1681, 1211.52, 781.557, -82.7095, 'Arathi Basin (Winter) - Graveyard, Gold Mine'),
(5969, 1681, 1201.87, 1163.13, -56.286, 'Arathi Basin (Winter) - Graveyard, Stables'),
(5970, 1681, 834.726, 784.979, -57.0819, 'Arathi Basin (Winter) - Graveyard, Farm'),
(5971, 1681, 1016.59, 955.185, -42.8287, 'Arathi Basin (Winter) - Graveyard, Blacksmith'),
(5972, 1681, 713.71, 638.364, -10.5999, 'Arathi Basin (Winter) - Graveyard, Defiler''s Den'),
(5973, 1681, 1354.7, 1270.27, -11.1291, 'Arathi Basin (Winter) - Graveyard, Trollbane Hall'),
(5974, 1682, 1523.8101, 1481.76, 352.008, 'Warsong Gulch (Winter) - Alliance Enter Loc'),
(5975, 1682, 933.331, 1433.72, 345.536, 'Warsong Gulch (Winter) - Horde Enter Loc'),
(5976, 1682, 1415.33, 1554.79, 343.156, 'Warsong Gulch (Winter) - Alliance Rez Loc'),
(5977, 1682, 1029.14, 1387.49, 340.836, 'Warsong Gulch (Winter) - Horde Rez Loc');

DELETE FROM `battleground_template` WHERE `ID` IN (34, 35);
INSERT INTO `battleground_template` (`ID`, `MinPlayersPerTeam`, `MaxPlayersPerTeam`, `MinLvl`, `MaxLvl`,
    `AllianceStartLoc`, `AllianceStartO`, `HordeStartLoc`, `HordeStartO`, `StartMaxDist`, `Weight`, `ScriptName`,
    `Comment`) VALUES
(34, 1, 15, 20, 80, 5821, 3.91571, 5822, 0.813671, 75, 1, '', 'Arathi Basin (Winter) (battleground)'),
(35, 1, 10, 10, 80, 5974, 3.14159, 5975, 0.151581, 75, 1, '', 'Warsong Gulch (Winter) (battleground)');

DELETE FROM `coa_ctf_battleground` WHERE `BattlemasterListId` = 35;
INSERT INTO `coa_ctf_battleground` (`BattlemasterListId`, `Enabled`, `InRandom`, `RandomWeight`, `AllianceFlagX`,
    `AllianceFlagY`, `AllianceFlagZ`, `AllianceFlagO`, `HordeFlagX`, `HordeFlagY`, `HordeFlagZ`, `HordeFlagO`,
    `CaptureRadius`, `CapturesToWin`, `FlagReturnAfterCaptureSeconds`, `AllianceRezLoc`, `HordeRezLoc`,
    `StartTextOneMinute`, `StartTextHalfMinute`, `Comment`) VALUES
(35, 1, 0, 1, 1540.423, 1481.325, 351.8284, 3.089233, 916.0226, 1434.405, 345.413, 0.01745329, 5, 3, 23, 5976, 5977,
    10015, 10016, 'Warsong Gulch (Winter)');

DELETE FROM `coa_ctf_battleground_object` WHERE `BattlemasterListId` = 35;
INSERT INTO `coa_ctf_battleground_object` (`BattlemasterListId`, `Slot`, `Kind`, `Entry`, `Team`, `X`, `Y`, `Z`, `O`,
    `Rotation0`, `Rotation1`, `Rotation2`, `Rotation3`, `DespawnAfterSeconds`) VALUES
(35, 0, 0, 179918, 0, 1503.335, 1493.466, 352.1888, 3.115414, 0, 0, 0.9999143, 0.01308903, 5),
(35, 1, 0, 179919, 0, 1492.478, 1457.912, 342.9689, 3.115414, 0, 0, 0.9999143, 0.01308903, 5),
(35, 2, 0, 179920, 0, 1468.503, 1494.357, 351.8618, 3.115414, 0, 0, 0.9999143, 0.01308903, 5),
(35, 3, 0, 179921, 0, 1471.555, 1458.778, 362.6332, 3.115414, 0, 0, 0.9999143, 0.01308903, 5),
(35, 4, 0, 180322, 0, 1492.347, 1458.34, 342.3712, -0.03490669, 0, 0, 0.01745246, -0.9998477, 0),
(35, 5, 0, 180322, 0, 1503.466, 1493.367, 351.7352, -0.03490669, 0, 0, 0.01745246, -0.9998477, 0),
(35, 6, 0, 179916, 1, 949.1663, 1423.772, 345.6241, -0.5756807, -0.01673368, -0.004956111, -0.2839723, 0.9586737, 5),
(35, 7, 0, 179917, 1, 953.0507, 1459.842, 340.6526, -1.99662, -0.1971825, 0.1575096, -0.8239487, 0.5073641, 5),
(35, 8, 0, 180322, 1, 949.9523, 1422.751, 344.9273, 0, 0, 0, 0, 1, 0),
(35, 9, 0, 180322, 1, 950.7952, 1459.583, 342.1523, 0.05235988, 0, 0, 0.02617695, 0.9996573, 0),
(35, 10, 1, 179871, 2, 1449.93, 1470.71, 342.6346, -1.64061, 0, 0, 0.7313537, -0.6819983, 15),
(35, 11, 1, 179871, 2, 1005.171, 1447.946, 335.9032, 1.64061, 0, 0, 0.7313537, 0.6819984, 15),
(35, 12, 1, 179904, 2, 1317.506, 1550.851, 313.2344, -0.2617996, 0, 0, 0.1305263, -0.9914448, 15),
(35, 13, 1, 179904, 2, 1110.451, 1353.656, 316.5181, -0.6806787, 0, 0, 0.333807, -0.9426414, 15),
(35, 14, 1, 179905, 2, 1320.09, 1378.79, 314.7532, 1.186824, 0, 0, 0.5591929, 0.8290376, 15),
(35, 15, 1, 179905, 2, 1139.688, 1560.288, 306.8432, -2.443461, 0, 0, 0.9396926, -0.3420201, 15);

DELETE FROM `areatable_dbc` WHERE `ID` = 8508;
INSERT INTO `areatable_dbc` (`ID`, `ContinentID`, `ParentAreaID`, `AreaBit`, `Flags`, `SoundProviderPref`,
    `SoundProviderPrefUnderwater`, `AmbienceID`, `ZoneMusic`, `IntroSound`, `ExplorationLevel`, `AreaName_Lang_enUS`,
    `AreaName_Lang_enGB`, `AreaName_Lang_koKR`, `AreaName_Lang_frFR`, `AreaName_Lang_deDE`, `AreaName_Lang_enCN`,
    `AreaName_Lang_zhCN`, `AreaName_Lang_enTW`, `AreaName_Lang_zhTW`, `AreaName_Lang_esES`, `AreaName_Lang_esMX`,
    `AreaName_Lang_ruRU`, `AreaName_Lang_ptPT`, `AreaName_Lang_ptBR`, `AreaName_Lang_itIT`, `AreaName_Lang_Unk`,
    `AreaName_Lang_Mask`, `FactionGroupMask`, `LiquidTypeID_1`, `LiquidTypeID_2`, `LiquidTypeID_3`, `LiquidTypeID_4`,
    `MinElevation`, `Ambient_Multiplier`, `Lightid`) VALUES
(8508, 1681, 3358, 1044, 1073758208, 0, 1, 37, 219, 0, 0, 'Arathi Basin', '', '', '', '', '', '', '', '', '', '', '', '',
    '', '', '', 16712190, 0, 0, 0, 0, 0, -500, 0, 0);

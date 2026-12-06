CREATE TABLE IF NOT EXISTS `coa_ctf_battleground` (
  `BattlemasterListId` int unsigned NOT NULL,
  `Enabled` tinyint unsigned NOT NULL DEFAULT 0,
  `InRandom` tinyint unsigned NOT NULL DEFAULT 0,
  `RandomWeight` tinyint unsigned NOT NULL DEFAULT 1,
  `AllianceFlagX` float NOT NULL DEFAULT 0,
  `AllianceFlagY` float NOT NULL DEFAULT 0,
  `AllianceFlagZ` float NOT NULL DEFAULT 0,
  `AllianceFlagO` float NOT NULL DEFAULT 0,
  `HordeFlagX` float NOT NULL DEFAULT 0,
  `HordeFlagY` float NOT NULL DEFAULT 0,
  `HordeFlagZ` float NOT NULL DEFAULT 0,
  `HordeFlagO` float NOT NULL DEFAULT 0,
  `CaptureRadius` float NOT NULL DEFAULT 5,
  `CapturesToWin` tinyint unsigned NOT NULL DEFAULT 3,
  `FlagReturnAfterCaptureSeconds` smallint unsigned NOT NULL DEFAULT 23,
  `AllianceRezLoc` int unsigned NOT NULL DEFAULT 0,
  `HordeRezLoc` int unsigned NOT NULL DEFAULT 0,
  `StartTextOneMinute` int unsigned NOT NULL DEFAULT 0,
  `StartTextHalfMinute` int unsigned NOT NULL DEFAULT 0,
  `Comment` varchar(255) DEFAULT NULL,
  PRIMARY KEY (`BattlemasterListId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `coa_ctf_battleground_object` (
  `BattlemasterListId` int unsigned NOT NULL,
  `Slot` tinyint unsigned NOT NULL,
  `Kind` tinyint unsigned NOT NULL DEFAULT 0 COMMENT '0 gate, 1 buff',
  `Entry` int unsigned NOT NULL DEFAULT 0,
  `Team` tinyint unsigned NOT NULL DEFAULT 2 COMMENT '0 Alliance, 1 Horde, 2 none',
  `X` float NOT NULL DEFAULT 0,
  `Y` float NOT NULL DEFAULT 0,
  `Z` float NOT NULL DEFAULT 0,
  `O` float NOT NULL DEFAULT 0,
  `Rotation0` float NOT NULL DEFAULT 0,
  `Rotation1` float NOT NULL DEFAULT 0,
  `Rotation2` float NOT NULL DEFAULT 0,
  `Rotation3` float NOT NULL DEFAULT 1,
  PRIMARY KEY (`BattlemasterListId`, `Slot`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DELETE FROM `game_graveyard` WHERE `ID` IN (7100, 7101, 7102, 7103);
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(7100, 1911, 3982.68, 1783.84, 11.4799, 'Akhen City Ruins - Alliance Enter Loc'),
(7101, 1911, 4414.74, 1783.81, 11.3565, 'Akhen City Ruins - Horde Enter Loc'),
(7102, 1911, 4060.53, 1667.02, 7.31506, 'Akhen City Ruins - Alliance Rez Loc'),
(7103, 1911, 4359.59, 1899.27, 7.84714, 'Akhen City Ruins - Horde Rez Loc');

DELETE FROM `battleground_template` WHERE `ID` = 836;
INSERT INTO `battleground_template` (`ID`, `MinPlayersPerTeam`, `MaxPlayersPerTeam`, `MinLvl`, `MaxLvl`,
    `AllianceStartLoc`, `AllianceStartO`, `HordeStartLoc`, `HordeStartO`, `StartMaxDist`, `Weight`, `ScriptName`,
    `Comment`) VALUES
(836, 1, 5, 10, 80, 7100, 0, 7101, 3.14159, 75, 1, '', 'Akhen City Ruins (battleground)');

DELETE FROM `broadcast_text` WHERE `ID` IN (9991911, 9991912);
INSERT INTO `broadcast_text` (`ID`, `LanguageID`, `MaleText`, `FemaleText`, `EmoteID1`, `EmoteID2`, `EmoteID3`,
    `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `SoundEntriesId`, `EmotesID`, `Flags`, `VerifiedBuild`) VALUES
(9991911, 0, 'The battle for Akhen City Ruins begins in 1 minute.', '', 0, 0, 0, 0, 0, 0, 0, 0, 1, 0),
(9991912, 0, 'The battle for Akhen City Ruins begins in 30 seconds.  Prepare yourselves!', '', 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0);

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(9991911, 0, 1011943, 'Akhen City Ruins Gate', 1.1, 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `size` = VALUES(`size`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
DELETE FROM `gameobject_template_addon` WHERE `entry` = 9991911;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(9991911, 114, 48);

DELETE FROM `command` WHERE `name` IN ('ctfbattleground enable', 'ctfbattleground disable', 'ctfbattleground list');
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('ctfbattleground enable', 3, 'Syntax: .ctfbattleground enable $battlemasterListId\nLets players queue for that data-defined capture-the-flag battleground (and puts it in Random when its row says so) until the next restart.'),
('ctfbattleground disable', 3, 'Syntax: .ctfbattleground disable $battlemasterListId\nStops new queues for that data-defined capture-the-flag battleground and takes it out of Random until the next restart.'),
('ctfbattleground list', 3, 'Syntax: .ctfbattleground list\nLists the data-defined capture-the-flag battlegrounds and whether each is enabled.');

DELETE FROM `coa_ctf_battleground` WHERE `BattlemasterListId` = 836;
INSERT INTO `coa_ctf_battleground` (`BattlemasterListId`, `Enabled`, `InRandom`, `RandomWeight`, `AllianceFlagX`,
    `AllianceFlagY`, `AllianceFlagZ`, `AllianceFlagO`, `HordeFlagX`, `HordeFlagY`, `HordeFlagZ`, `HordeFlagO`,
    `CaptureRadius`, `CapturesToWin`, `FlagReturnAfterCaptureSeconds`, `AllianceRezLoc`, `HordeRezLoc`,
    `StartTextOneMinute`, `StartTextHalfMinute`, `Comment`) VALUES
(836, 0, 1, 13, 4048.165, 1783.2023, 6.113423, 3.178061, 4352.7866, 1783.2495, 6.44887, 3.1191788, 5, 3, 10, 7102,
    7103, 9991911, 9991912, 'Akhen City Ruins');

DELETE FROM `coa_ctf_battleground_object` WHERE `BattlemasterListId` = 836;
INSERT INTO `coa_ctf_battleground_object` (`BattlemasterListId`, `Slot`, `Kind`, `Entry`, `Team`, `X`, `Y`, `Z`, `O`,
    `Rotation0`, `Rotation1`, `Rotation2`, `Rotation3`) VALUES
(836, 0, 0, 9991911, 0, 4023.04053, 1784.27551, 5.829556, 3.123085, 0, 0, 0.9999572, 0.00925356),
(836, 1, 0, 9991911, 1, 4377.64893, 1783.74182, 6.521254, 6.268581, 0, 0, 0.00730213, -0.99997336),
(836, 2, 1, 179871, 2, 4105.93799, 1781.14514, -1.417654, 6.280355, 0, 0, 0.00141493, -0.99999899),
(836, 3, 1, 179871, 2, 4294.12549, 1781.48047, -1.419513, 3.130911, 0, 0, 0.99998575, 0.00534063),
(836, 4, 1, 179871, 2, 4202.91357, 1946.70789, -0.113616, 4.72526, 0, 0, 0.70254165, -0.71164262),
(836, 5, 1, 179871, 2, 4171.47021, 1947.62573, -0.11465, 4.693839, 0, 0, 0.71363485, -0.70051789),
(836, 6, 1, 179904, 2, 4283.39502, 1608.66431, 4.954978, 1.575819, 0, 0, 0.70888019, 0.70532888),
(836, 7, 1, 179904, 2, 4127.32275, 1613.04236, 7.851969, 1.540473, 0, 0, 0.69630486, 0.7177462),
(836, 8, 1, 179904, 2, 4272.42188, 1920.60095, 7.879946, 4.740945, 0, 0, 0.69693905, -0.71713042),
(836, 9, 1, 179904, 2, 4059.28564, 1937.62781, 5.431645, 4.693823, 0, 0, 0.71364015, -0.70051247),
(836, 10, 1, 179905, 2, 4062.33496, 1613.41235, 7.389462, 1.878196, 0, 0, 0.80702567, 0.59051639),
(836, 11, 1, 179905, 2, 4378.02197, 1923.60938, 7.88211, 4.418937, 0, 0, 0.8028881, -0.59612978);

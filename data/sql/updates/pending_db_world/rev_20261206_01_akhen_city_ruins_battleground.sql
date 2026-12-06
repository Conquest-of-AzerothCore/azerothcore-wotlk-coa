-- Akhen City Ruins (BattlemasterList 836, map 1911): battleground template, graveyards and game object templates.
-- Levels 10-80 come from BattlemasterList 836; the team size 5 from BattlemasterList.MaxGroupSize and Map.MaxPlayers.
-- MinPlayersPerTeam, StartMaxDist and Weight copy Warsong Gulch (battleground_template 2).
-- Start facings are the bearing from each start point to the other.
-- Graveyards 7100-7103 copy the client's WorldSafeLocs rows.
-- Game objects 400100-400103 copy the client caches (gameobjectcache.wdb, Rexxar realm; AscensionDB capture of
-- 2026-09-04; SUB dump of 2026-10-04).
-- The flag stand factions copy Warsong's 179830/179831, because the caches do not hold factions.
-- BattlegroundAkhenCityRuins spawns the gates, stands and spirit guides itself, at offline estimates.
DELETE FROM `battleground_template` WHERE `ID` = 836;
INSERT INTO `battleground_template` (`ID`, `MinPlayersPerTeam`, `MaxPlayersPerTeam`, `MinLvl`, `MaxLvl`, `AllianceStartLoc`, `AllianceStartO`, `HordeStartLoc`, `HordeStartO`, `StartMaxDist`, `Weight`, `ScriptName`, `Comment`) VALUES
(836, 1, 5, 10, 80, 7100, 6.283116, 7101, 3.141523, 75, 1, '', 'Akhen City Ruins (battleground)');

DELETE FROM `game_graveyard` WHERE `ID` BETWEEN 7100 AND 7103;
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(7100, 1911, 3982.68, 1783.84, 11.48, 'Akhen City Ruins - Alliance Enter Loc'),
(7101, 1911, 4414.74, 1783.81, 11.36, 'Akhen City Ruins - Horde Enter Loc'),
(7102, 1911, 4060.53, 1667.02, 7.32, 'Akhen City Ruins - Alliance Rez Loc'),
(7103, 1911, 4359.59, 1899.27, 7.85, 'Akhen City Ruins - Horde Rez Loc');

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`)
VALUES
(400100, 0, 300050, 'ACR Alliance Gate', '', '', '', 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(400101, 0, 300050, 'ACR Horde Gate', '', '', '', 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(400102, 24, 5912, 'Alliance Flag', '', '', '', 2.5, 0, 61265, 11, 23333, 23390, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(400103, 24, 5913, 'Horde Flag', '', '', '', 2.5, 0, 61266, 11, 23335, 23389, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `unk1` = VALUES(`unk1`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`), `Data4` = VALUES(`Data4`), `Data5` = VALUES(`Data5`), `Data6` = VALUES(`Data6`), `Data7` = VALUES(`Data7`), `Data8` = VALUES(`Data8`), `Data9` = VALUES(`Data9`), `Data10` = VALUES(`Data10`), `Data11` = VALUES(`Data11`), `Data12` = VALUES(`Data12`), `Data13` = VALUES(`Data13`), `Data14` = VALUES(`Data14`), `Data15` = VALUES(`Data15`), `Data16` = VALUES(`Data16`), `Data17` = VALUES(`Data17`), `Data18` = VALUES(`Data18`), `Data19` = VALUES(`Data19`), `Data20` = VALUES(`Data20`), `Data21` = VALUES(`Data21`), `Data22` = VALUES(`Data22`), `Data23` = VALUES(`Data23`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (400102, 400103);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(400102, 1995, 0, 0, 0, 0, 0, 0, 0),
(400103, 1997, 0, 0, 0, 0, 0, 0, 0);

-- Kobold Treasure: the chest in the Darkcandle Galleries of Vaults of the Inquisition that holds Darkandle Spare
-- Epaulettes (559363) for the achievement 90008 (#16720). The name, model, place and loot come from footage of the
-- Ascension dungeon (https://www.youtube.com/watch?v=-WJiCgcPV48, 1:48); the entry is our own.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
  `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
  `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
  `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(9360001, 3, 259, 'Kobold Treasure', '', 'Opening', '', 1,
  57, 9360001, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 12340)
ON DUPLICATE KEY UPDATE `type` = 3, `displayId` = 259, `name` = 'Kobold Treasure', `castBarCaption` = 'Opening',
  `size` = 1, `Data0` = 57, `Data1` = 9360001, `Data3` = 1, `Data15` = 1;

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 9360001;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
  `MinCount`, `MaxCount`, `Comment`) VALUES
(9360001, 559363, 0, 100, 0, 1, 0, 1, 1, 'Kobold Treasure - Darkandle Spare Epaulettes');

DELETE FROM `gameobject` WHERE `guid` = 9360053;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`,
  `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9360053, 9360001, 936, 0, 0, 7, 1, -6528.54, -5883.16, 164.779, 0.04632, 0, 0, 0.023158, 0.999732,
  86400, 255, 1, '', NULL, NULL);

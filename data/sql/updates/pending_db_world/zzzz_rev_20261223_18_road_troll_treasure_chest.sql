-- Troll Treasure: the chest in the Underroot Warrens of Road to De Other Side that holds Skullfang Spaulders (559364)
-- for the achievement 90018 (#16720). The name, model and place come from footage of the Ascension dungeon
-- (https://www.youtube.com/watch?v=j5KtTFtnMqg, 4:40); the entry is our own.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
  `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
  `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
  `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(9370002, 3, 1044571, 'Troll Treasure', '', 'Opening', '', 1,
  57, 9370002, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 12340)
ON DUPLICATE KEY UPDATE `type` = 3, `displayId` = 1044571, `name` = 'Troll Treasure', `castBarCaption` = 'Opening',
  `size` = 1, `Data0` = 57, `Data1` = 9370002, `Data3` = 1, `Data15` = 1;

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 9370002;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
  `MinCount`, `MaxCount`, `Comment`) VALUES
(9370002, 559364, 0, 100, 0, 1, 0, 1, 1, 'Troll Treasure - Skullfang Spaulders');

DELETE FROM `gameobject` WHERE `guid` = 9370010;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`,
  `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9370010, 9370002, 937, 0, 0, 7, 1, 165.499, 82.1875, 229.054, 3.89165, 0, 0, 0.930497, -0.366299,
  86400, 255, 1, '', NULL, NULL);

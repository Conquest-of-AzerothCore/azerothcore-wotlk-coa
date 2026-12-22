-- The Sepulcher (#16519): the anvil beside Guillaume Sorouy is a client map doodad without a spell focus, and the forge
-- that realm footage shows next to it (video j5votdz1HJo 19:08, a player smelting copper there) was never spawned.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(2399520, 8, 0, 'Anvil Spell Focus', '', '', '', 1, 1, 10, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`);

-- Two stock chairs stand inside the forge's footprint.
DELETE FROM `gameobject` WHERE (`guid` = 33516 AND `id` = 22534) OR (`guid` = 33852 AND `id` = 22530);

DELETE FROM `gameobject` WHERE `guid` IN (6960218, 12143940);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(6960218, 2399520, 0, 0, 0, 1, 1, 575.5, 1574.2, 132.6, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Anvil spell focus - Sepulcher smithing corner'),
(12143940, 1745, 0, 0, 0, 1, 1, 579.592, 1575.486, 132.618, 0.4179, 0.0170696, 0.00361952, -0.207401, -0.9781, 300, 100, 1, '', 0, 'Forge - Sepulcher smithing corner');

-- Elundrel Moonsinger (449355) spot and three Teldrassil Sentinels (3571) added in game with World Edit
UPDATE `creature` SET `position_x` = 9809.265, `position_y` = 994.299, `position_z` = 1309.3, `orientation` = 5.8322 WHERE `guid` = 9000018 AND `id` = 449355;

DELETE FROM `creature` WHERE `guid` IN (12142426, 12142427, 12142428, 12142429);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142427, 3571, 1, 0, 0, 1, 1, 1, 9858.266, 918.168, 1306.029, 3.915, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Teldrassil Sentinel (World Edit)'),
(12142428, 3571, 1, 0, 0, 1, 1, 1, 9861.918, 918.573, 1306.03, 3.7022, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Teldrassil Sentinel (World Edit)'),
(12142429, 3571, 1, 0, 0, 1, 1, 1, 9859.87, 921.834, 1306.031, 3.7022, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Teldrassil Sentinel (World Edit)');

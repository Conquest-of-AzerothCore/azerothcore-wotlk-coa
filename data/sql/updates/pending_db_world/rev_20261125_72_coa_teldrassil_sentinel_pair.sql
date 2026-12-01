-- Two Teldrassil Sentinels (162938) added in game with World Edit
DELETE FROM `creature` WHERE `guid` IN (12142422, 12142423);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142422, 162938, 1, 0, 0, 1, 1, 1, 9850.942, 787.079, 1309.125, 4.8105, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Teldrassil Sentinel (World Edit)'),
(12142423, 162938, 1, 0, 0, 1, 1, 1, 9859.546, 787.925, 1309.304, 4.8105, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Teldrassil Sentinel (World Edit)');

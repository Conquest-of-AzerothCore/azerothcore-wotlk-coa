-- Two more Teldrassil Sentinels (162938) added in game with World Edit
DELETE FROM `creature` WHERE `guid` IN (12142424, 12142425);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142424, 162938, 1, 0, 0, 1, 1, 1, 9870.566, 860.713, 1306.226, 3.956, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Teldrassil Sentinel (World Edit)'),
(12142425, 162938, 1, 0, 0, 1, 1, 1, 9855.359, 863.159, 1306.757, 4.838, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Teldrassil Sentinel (World Edit)');

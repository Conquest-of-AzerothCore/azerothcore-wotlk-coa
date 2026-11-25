-- Frenzied Vultures (162874) around Theren-Dion placed, added, removed and seated in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` = 9007174;
DELETE FROM `creature` WHERE `guid` = 9007174 AND `id` = 162874;

UPDATE `creature` SET `position_x` = 10163.744, `position_y` = 795.284, `position_z` = 1438.199, `orientation` = 4.0133
WHERE `guid` = 9007172 AND `id` = 162874;
UPDATE `creature` SET `position_x` = 10147.142, `position_y` = 954.287, `position_z` = 1431.765, `orientation` = 5.4569
WHERE `guid` = 9007173 AND `id` = 162874;
UPDATE `creature` SET `position_x` = 10176.228, `position_y` = 758.512, `position_z` = 1436.625, `orientation` = 2.5603
WHERE `guid` = 9007171 AND `id` = 162874;

DELETE FROM `creature` WHERE `guid` IN (12142006, 12142007);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`,
    `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`,
    `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`,
    `Comment`) VALUES
(12142006, 162874, 1, 0, 0, 1, 1, 0, 10081.071, 798.376, 1430.484, 5.7522, 300, 0, 0, 166, 0, 0, 0, 0, 0, '', NULL, 0,
    'CoA Theren-Dion: Frenzied Vulture added in game with World Edit'),
(12142007, 162874, 1, 0, 0, 1, 1, 0, 10190.182, 925.473, 1443.485, 3.4636, 300, 0, 0, 166, 0, 0, 0, 0, 0, '', NULL, 0,
    'CoA Theren-Dion: Frenzied Vulture added in game with World Edit');

DELETE FROM `creature_addon` WHERE `guid` IN (9007171, 9007172, 9007173, 12142006, 12142007);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007171, 0, 0, 1, 0, 0, 0, ''),
(9007172, 0, 0, 1, 0, 0, 0, ''),
(9007173, 0, 0, 1, 0, 0, 0, ''),
(12142006, 0, 0, 1, 0, 0, 0, ''),
(12142007, 0, 0, 1, 0, 0, 0, '');

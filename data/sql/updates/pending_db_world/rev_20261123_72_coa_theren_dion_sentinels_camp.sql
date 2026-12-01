-- More Theren-Dion Sentinels thinned, placed and posed (standing ready, sitting, kneeling), in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` IN (9007112, 9007113, 9007114);
DELETE FROM `creature` WHERE (`guid` = 9007112 AND `id` = 162856) OR (`guid` = 9007113 AND `id` = 162870)
    OR (`guid` = 9007114 AND `id` = 162871);

UPDATE `creature` SET `orientation` = 0.2275 WHERE `guid` = 9007105 AND `id` = 162870;
UPDATE `creature` SET `orientation` = 2.5302 WHERE `guid` = 9007109 AND `id` = 162872;
UPDATE `creature` SET `position_x` = 10122.505, `position_y` = 902.173, `position_z` = 1416.161, `orientation` = 6.0339
WHERE `guid` = 9007107 AND `id` = 162871;
UPDATE `creature` SET `position_x` = 10125.648, `position_y` = 901.301, `position_z` = 1416.258, `orientation` = 2.8114
WHERE `guid` = 9007103 AND `id` = 162856;
UPDATE `creature` SET `position_x` = 10169.507, `position_y` = 842.313, `position_z` = 1404.983, `orientation` = 1.0151
WHERE `guid` = 9007117 AND `id` = 162970;
UPDATE `creature` SET `position_x` = 10174.504, `position_y` = 851.279, `position_z` = 1405.199, `orientation` = 4.2824
WHERE `guid` = 9007110 AND `id` = 162873;

DELETE FROM `creature_addon` WHERE `guid` IN (9007103, 9007109, 9007110, 9007117, 9007118);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007103, 0, 0, 8, 0, 0, 0, ''),
(9007109, 0, 0, 0, 1, 333, 0, ''),
(9007110, 0, 0, 1, 0, 0, 0, ''),
(9007117, 0, 0, 1, 0, 0, 0, ''),
(9007118, 0, 0, 0, 1, 333, 0, '');

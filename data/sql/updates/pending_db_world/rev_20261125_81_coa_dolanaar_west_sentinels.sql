-- Dolanaar west road Sentinels: three Teldrassil Sentinels (3571) moved to ready stances and one extra spawn
-- (162947, guid 9007740) removed, set in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` = 9007740;
DELETE FROM `creature` WHERE `guid` = 9007740 AND `id` = 162947;

UPDATE `creature` SET `position_x` = 9685.412, `position_y` = 1023.864, `position_z` = 1277.511, `orientation` = 6.1535 WHERE `guid` = 9007450 AND `id` = 3571;
UPDATE `creature` SET `position_x` = 9693.235, `position_y` = 1047.356, `position_z` = 1276.569, `orientation` = 5.5794 WHERE `guid` = 9007451 AND `id` = 3571;
UPDATE `creature` SET `position_x` = 9680.977, `position_y` = 1048.257, `position_z` = 1275.54, `orientation` = 5.7247 WHERE `guid` = 9007452 AND `id` = 3571;

DELETE FROM `creature_addon` WHERE `guid` IN (9007450, 9007451, 9007452);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007450, 0, 0, 0, 1, 333, 0, ''),
(9007451, 0, 0, 0, 1, 333, 0, ''),
(9007452, 0, 0, 0, 1, 333, 0, '');

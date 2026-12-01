-- Theren-Dion Sentinels thinned, turned and one seated on a chair, in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` IN (9007108, 9007115, 9007116);
DELETE FROM `creature` WHERE (`guid` IN (9007108, 9007115) AND `id` = 162872) OR (`guid` = 9007116 AND `id` = 162970);

UPDATE `creature` SET `orientation` = 5.807 WHERE `guid` = 9007106 AND `id` = 162871;
UPDATE `creature` SET `orientation` = 6.0041 WHERE `guid` = 9007104 AND `id` = 162870;
UPDATE `creature` SET `position_x` = 10105.933, `position_y` = 829.366, `position_z` = 1416.715, `orientation` = 3.6039
WHERE `guid` = 9007102 AND `id` = 162856;

DELETE FROM `creature_addon` WHERE `guid` = 9007102;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007102, 0, 0, 5, 0, 0, 0, '');

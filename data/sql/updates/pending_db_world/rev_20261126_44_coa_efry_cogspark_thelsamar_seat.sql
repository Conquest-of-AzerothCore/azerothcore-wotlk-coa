-- Efry Cogspark (254001) in Thelsamar: new seat, sitting on a chair, set in game with World Edit
UPDATE `creature` SET `position_x` = -5382.414, `position_y` = -2963.086, `position_z` = 322.061, `orientation` = 5.8166 WHERE `guid` = 12142104 AND `id` = 254001;

DELETE FROM `creature_addon` WHERE `guid` = 12142104;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142104, 0, 0, 5, 1, 0, 0, '');

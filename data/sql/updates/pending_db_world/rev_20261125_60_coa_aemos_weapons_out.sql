-- Aemos Leafshield (503140): weapons drawn, set in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` = 9007724;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007724, 0, 0, 0, 1, 0, 0, '');

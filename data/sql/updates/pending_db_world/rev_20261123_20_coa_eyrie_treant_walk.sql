-- A Fretful Withered Treant (161787, spawn 9007026) walks the Carrion Path loop drawn in game with World Edit,
-- resting 10 s at each end
UPDATE `creature` SET `position_x` = 10645.035, `position_y` = 620.866, `position_z` = 1367.306, `orientation` = 1.9026,
    `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 9007026 AND `id` = 161787;

DELETE FROM `creature_addon` WHERE `guid` = 9007026;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007026, 90070260, 0, 0, 0, 0, 0, '');

DELETE FROM `waypoint_data` WHERE `id` = 90070260;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`,
    `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(90070260, 1, 10645.035, 620.866, 1367.306, 1.9026, 0, 10000, 0, 0, 0, 100, 0),
(90070260, 2, 10639.001, 629.276, 1365.26, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 3, 10639.981, 639.022, 1360.608, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 4, 10647.908, 640.566, 1357.951, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 5, 10657.547, 630.514, 1355.955, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 6, 10662.557, 618.862, 1354.21, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 7, 10654.64, 606.033, 1350.907, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 8, 10645.827, 605.231, 1346.561, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 9, 10631.885, 605.773, 1341.754, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 10, 10619.65, 610.63, 1338.073, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 11, 10603.742, 615.058, 1335.181, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 12, 10593.833, 623.949, 1329.891, NULL, 0, 0, 0, 0, 0, 100, 0),
(90070260, 13, 10588.566, 628.248, 1328.684, 2.5804, 0, 10000, 0, 0, 0, 100, 0);

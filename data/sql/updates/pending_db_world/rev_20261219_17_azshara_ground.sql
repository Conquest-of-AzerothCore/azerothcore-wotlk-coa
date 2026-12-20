-- Thel'dralor and the adjoining coast. Correct older homes where the replacement terrain,
-- collision, shorelines or navmesh cut across the spawn or its roaming area.
-- Grounding and roaming corrections for coursers, oozes and Thunderheads inside the ruins.
-- GUIDs, AI, orientation, loot, respawns and movement types stay intact.
CREATE TEMPORARY TABLE `tmp_azshara_footing` (
    `guid` INT UNSIGNED PRIMARY KEY, `entry` INT UNSIGNED,
    `x0` DOUBLE, `y0` DOUBLE, `z0` DOUBLE, `r0` DOUBLE,
    `x1` DOUBLE, `y1` DOUBLE, `z1` DOUBLE, `r1` DOUBLE
);

REPLACE INTO `tmp_azshara_footing` (`guid`, `entry`, `x0`, `y0`, `z0`, `r0`, `x1`, `y1`, `z1`, `r1`) VALUES
(35682, 8761, 4383.1, -7144.98, 119.559, 10, 4383.1, -7144.98, 119.93, 4),
(35710, 8761, 4285.98, -6975.06, 116.813, 10, 4284.6, -6974.06, 115.9031, 4),
(35754, 8761, 4579.11, -7113.99, 96.359, 10, 4564.02, -7111.47, 98.6936, 10),
(35856, 8766, 4345.18, -6914.16, 99.9526, 10, 4333.4, -6915.85, 100.4587, 2),
(35857, 8766, 4345.43, -6712.21, 96.2752, 3, 4356.53, -6704.35, 96.108, 2),
(35860, 8766, 4481.29, -7172.04, 102.208, 10, 4480.87, -7166.96, 103.5587, 2),
(35861, 8766, 4519.39, -6906.98, 133.26, 10, 4561.41, -6890.89, 125.8381, 3),
(36309, 6379, 4377.24, -6959.85, 113.38, 10, 4371.22, -6956.69, 114.963, 4),
(36316, 6379, 4311.88, -6944.29, 108.64, 10, 4315.74, -6938.69, 108.5427, 2),
(36325, 6379, 4449.21, -6825.27, 116.79, 5, 4448.37, -6815.1, 115.2512, 5),
(36353, 6380, 4519.92, -7023.91, 122.26, 10, 4532.43, -7046.13, 109.8018, 4),
(36354, 6380, 4431.4, -7183.47, 107.79, 10, 4431.4, -7183.47, 107.8029, 3);

UPDATE `creature` AS `c`
INNER JOIN `tmp_azshara_footing` AS `h` ON `h`.`guid` = `c`.`guid` AND `h`.`entry` = `c`.`id`
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `c`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `c`.`guid`
SET `c`.`position_x` = `h`.`x1`, `c`.`position_y` = `h`.`y1`, `c`.`position_z` = `h`.`z1`, `c`.`wander_distance` = `h`.`r1`
WHERE `c`.`map` = 1 AND `c`.`spawnMask` = 1 AND `c`.`phaseMask` = 1
    AND `c`.`MovementType` = 1 AND `c`.`currentwaypoint` = 0 AND `c`.`wander_distance` = `h`.`r0`
    AND ABS(`c`.`position_x` - `h`.`x0`) < 0.0056 AND ABS(`c`.`position_y` - `h`.`y0`) < 0.0056
    AND ABS(`c`.`position_z` - `h`.`z0`) < 0.0006 AND COALESCE(`a`.`path_id`, 0) = 0 AND `m`.`SpawnId` IS NULL;

DROP TEMPORARY TABLE `tmp_azshara_footing`;

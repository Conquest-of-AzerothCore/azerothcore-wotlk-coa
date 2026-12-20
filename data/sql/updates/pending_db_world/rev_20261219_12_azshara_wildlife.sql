-- Thel'dralor and the adjoining coast. Correct older homes where the replacement terrain,
-- collision, shorelines or navmesh cut across the spawn or its roaming area.
-- Move the single Monnos the Elder to the Bitter Reaches. Preserve all 61 ordinary giants outside the ruins.
-- GUIDs, AI, orientation, loot, respawns and movement types stay intact.
-- The two offshore creatures and the shark are placed in open water.
CREATE TEMPORARY TABLE `tmp_azshara_home` (
    `guid` INT UNSIGNED PRIMARY KEY, `entry` INT UNSIGNED,
    `x0` DOUBLE, `y0` DOUBLE, `z0` DOUBLE, `r0` DOUBLE,
    `x1` DOUBLE, `y1` DOUBLE, `z1` DOUBLE, `r1` DOUBLE
);

REPLACE INTO `tmp_azshara_home` (`guid`, `entry`, `x0`, `y0`, `z0`, `r0`, `x1`, `y1`, `z1`, `r1`) VALUES
(35175, 6148, 4920.54, -6734.43, 117.816, 5, 4941.51, -6757.6, 116.4598, 2.5),
(35692, 8761, 4350.96, -6852.76, 118.21, 5, 4362, -6862.92, 119.7838, 2),
(35712, 8761, 4591.56, -6981.39, 107.27, 10, 4589.79, -6986.07, 106.8182, 2),
(35755, 8761, 4451.71, -6743.29, 93.2445, 10, 4452.55, -6733.12, 93.5215, 10),
(35765, 8761, 4318.18, -6877.79, 95.6833, 10, 4309.52, -6911.7, 101.6244, 10),
(35849, 8764, 4437.73, -6882.73, 122.21, 5, 4427.77, -6890.28, 118.2911, 2.5),
(35854, 8766, 4911.64, -7066.33, 95.9828, 5, 4918.24, -7062.76, 95.3738, 3),
(35926, 6348, 4220.84, -6714.37, -10.3509, 10, 4205, -6677, -4.8, 6),
(36059, 6352, 4183.68, -6744.64, -9.27974, 10, 4151, -6707, -2.5, 7),
(36314, 6379, 4344.72, -7114.71, 125.665, 5, 4352.51, -7123.7, 126.0681, 3),
(36315, 6379, 4785.11, -7187.06, 85.2539, 5, 4784.26, -7164.98, 86.3725, 3),
(36326, 6379, 4505.94, -7240.23, 100.657, 10, 4501.96, -7252.08, 99.6594, 3),
(36327, 6379, 4484.07, -6792.42, 122.38, 10, 4464.14, -6807.52, 120.289, 2.5),
(36335, 6380, 4452.51, -7149, 116.944, 5, 4434.11, -7152.34, 118.3095, 4),
(36336, 6380, 4651.23, -6908.66, 129.39, 10, 4637.66, -6909.5, 128.0713, 3),
(36339, 6380, 4382.75, -6826.05, 95.745, 5, 4385.54, -6821.78, 96.6892, 3),
(36341, 6380, 4259.48, -6945.37, 96.2022, 10, 4256.12, -6925.25, 96.047, 6),
(36342, 6380, 4419.16, -7175.88, 110.595, 10, 4415.3, -7170.28, 111.8677, 3),
(36344, 6380, 4765.74, -6899.47, 98.2043, 10, 4765.21, -6901.09, 99.3592, 3),
(36345, 6380, 4287.56, -6922.32, 99.6699, 10, 4284.26, -6921.51, 100.0063, 10),
(36357, 6380, 4368.95, -6983.95, 119.362, 10, 4367.74, -6987.13, 121.1135, 3),
(36361, 6380, 4317.43, -6827.14, 92.0794, 5, 4322.03, -6810.78, 92.902, 3),
(36362, 6380, 4543.4, -6685.34, 102.429, 5, 4543.4, -6685.34, 101.9133, 5),
(36364, 6380, 4425.56, -6976.66, 108.08, 10, 4400.64, -6953.53, 109.9492, 3),
(36443, 6135, 4274.66, -7285.48, 12.0445, 5, 4247.25, -7276.31, 10.0329, 3),
(36478, 6137, 4256.19, -7298.26, 8.90849, 10, 4242.37, -7313.27, 7.4181, 3),
(1976945, 12125, 4146.76, -6796.36, -12.8561, 10, 4137, -6797, -9.85, 7);

UPDATE `creature` AS `c`
INNER JOIN `tmp_azshara_home` AS `h` ON `h`.`guid` = `c`.`guid` AND `h`.`entry` = `c`.`id`
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `c`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `c`.`guid`
SET `c`.`position_x` = `h`.`x1`, `c`.`position_y` = `h`.`y1`, `c`.`position_z` = `h`.`z1`, `c`.`wander_distance` = `h`.`r1`
WHERE `c`.`map` = 1 AND `c`.`spawnMask` = 1 AND `c`.`phaseMask` = 1
    AND `c`.`MovementType` = 1 AND `c`.`currentwaypoint` = 0 AND `c`.`wander_distance` = `h`.`r0`
    AND ABS(`c`.`position_x` - `h`.`x0`) < 0.0056 AND ABS(`c`.`position_y` - `h`.`y0`) < 0.0056
    AND ABS(`c`.`position_z` - `h`.`z0`) < 0.0006 AND COALESCE(`a`.`path_id`, 0) = 0 AND `m`.`SpawnId` IS NULL;

DROP TEMPORARY TABLE `tmp_azshara_home`;

-- No grid registration for a zero spawn mask. Retain the original homes and addon rows for rollback.
-- The Love Potion (4201) still has 17 Breakers, 21 Thunderers and 23 Walkers for Giant Silver Veins.
UPDATE `creature` AS `c`
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `c`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `c`.`guid`
SET `c`.`spawnMask` = 0
WHERE `c`.`map` = 1 AND `c`.`spawnMask` = 1 AND `c`.`phaseMask` = 1
    AND `c`.`MovementType` = 1 AND `c`.`currentwaypoint` = 0 AND COALESCE(`a`.`path_id`, 0) = 0
    AND `m`.`SpawnId` IS NULL AND (
        (`c`.`guid` = 35110 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4779.32) < 0.0056 AND ABS(`c`.`position_y` + 6981.46) < 0.0056 AND ABS(`c`.`position_z` - 96.0951) < 0.0006 AND `c`.`wander_distance` = 10)
        OR (`c`.`guid` = 35111 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4655.88) < 0.0056 AND ABS(`c`.`position_y` + 7123.48) < 0.0056 AND ABS(`c`.`position_z` - 99.5417) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35116 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4793.03) < 0.0056 AND ABS(`c`.`position_y` + 7113.05) < 0.0056 AND ABS(`c`.`position_z` - 93.3701) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35117 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4431.58) < 0.0056 AND ABS(`c`.`position_y` + 7059.42) < 0.0056 AND ABS(`c`.`position_z` - 162.62) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35118 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4856.27) < 0.0056 AND ABS(`c`.`position_y` + 7023.75) < 0.0056 AND ABS(`c`.`position_z` - 100.45) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35121 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4714.61) < 0.0056 AND ABS(`c`.`position_y` + 7050.92) < 0.0056 AND ABS(`c`.`position_z` - 103.23) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35128 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4714.57) < 0.0056 AND ABS(`c`.`position_y` + 7192.86) < 0.0056 AND ABS(`c`.`position_z` - 86.8969) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35131 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4657.74) < 0.0056 AND ABS(`c`.`position_y` + 6970.29) < 0.0056 AND ABS(`c`.`position_z` - 108.299) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35134 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4871.07) < 0.0056 AND ABS(`c`.`position_y` + 7087.96) < 0.0056 AND ABS(`c`.`position_z` - 107.956) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35135 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4920.03) < 0.0056 AND ABS(`c`.`position_y` + 6854.17) < 0.0056 AND ABS(`c`.`position_z` - 103.275) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35140 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4644.14) < 0.0056 AND ABS(`c`.`position_y` + 6889.65) < 0.0056 AND ABS(`c`.`position_z` - 137.863) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35145 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4706.55) < 0.0056 AND ABS(`c`.`position_y` + 6917.1) < 0.0056 AND ABS(`c`.`position_z` - 110.863) < 0.0006 AND `c`.`wander_distance` = 10)
        OR (`c`.`guid` = 35147 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4841.36) < 0.0056 AND ABS(`c`.`position_y` + 7197.41) < 0.0056 AND ABS(`c`.`position_z` - 99.9027) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35155 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4923.96) < 0.0056 AND ABS(`c`.`position_y` + 6928.36) < 0.0056 AND ABS(`c`.`position_z` - 134.68) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35156 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4486.49) < 0.0056 AND ABS(`c`.`position_y` + 6844.93) < 0.0056 AND ABS(`c`.`position_z` - 138.299) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35166 AND `c`.`id` = 6148 AND ABS(`c`.`position_x` - 4595.43) < 0.0056 AND ABS(`c`.`position_y` + 7162.85) < 0.0056 AND ABS(`c`.`position_z` - 121.56) < 0.0006 AND `c`.`wander_distance` = 3)
        OR (`c`.`guid` = 35169 AND `c`.`id` = 6148 AND ABS(`c`.`position_x` - 4830.12) < 0.0056 AND ABS(`c`.`position_y` + 6922.74) < 0.0056 AND ABS(`c`.`position_z` - 93.41) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35183 AND `c`.`id` = 6148 AND ABS(`c`.`position_x` - 4586.81) < 0.0056 AND ABS(`c`.`position_y` + 7025.36) < 0.0056 AND ABS(`c`.`position_z` - 103.963) < 0.0006 AND `c`.`wander_distance` = 10)
        OR (`c`.`guid` = 35184 AND `c`.`id` = 6148 AND ABS(`c`.`position_x` - 4528.15) < 0.0056 AND ABS(`c`.`position_y` + 6987.72) < 0.0056 AND ABS(`c`.`position_z` - 110.1) < 0.0006 AND `c`.`wander_distance` = 10)
    );

UPDATE `creature` SET `position_x` = 4482.87, `position_y` = -7272.63, `position_z` = 99.6713
WHERE `guid` = 51862 AND `id` = 6646 AND `map` = 1 AND `spawnMask` = 1 AND `phaseMask` = 1
    AND `MovementType` = 0 AND `wander_distance` = 0 AND `spawntimesecs` = 43200
    AND ABS(`position_x` - 4483.47) < 0.0056 AND ABS(`position_y` + 7141.17) < 0.0056 AND ABS(`position_z` - 108.877) < 0.0006;

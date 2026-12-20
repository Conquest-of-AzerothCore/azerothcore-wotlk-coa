-- Demonic Thieves (85015). Place stolen offerings among the Legashi supplies, tents, totems and cages.
-- Preserve seven sites in each camp, the opening lock, loot and respawn timers.
-- Apply only to the intact set. Skip an edited spawn, a repurposed template or any new use elsewhere.
CREATE TEMPORARY TABLE `tmp_azshara_offerings` (
    `guid` INT UNSIGNED PRIMARY KEY,
    `x0` DOUBLE, `y0` DOUBLE, `z0` DOUBLE, `o0` DOUBLE, `qx0` DOUBLE, `qy0` DOUBLE, `qz0` DOUBLE, `qw0` DOUBLE,
    `x1` DOUBLE, `y1` DOUBLE, `z1` DOUBLE, `o1` DOUBLE, `qx1` DOUBLE, `qy1` DOUBLE, `qz1` DOUBLE, `qw1` DOUBLE
);

REPLACE INTO `tmp_azshara_offerings` (`guid`, `x0`, `y0`, `z0`, `o0`, `qx0`, `qy0`, `qz0`, `qw0`, `x1`, `y1`, `z1`, `o1`, `qx1`, `qy1`, `qz1`, `qw1`) VALUES
(12841010, 4750.52, -6630.45, 115.468, 2.23, 0.12591099, 0.04398538, 0.89380245, 0.42816924, 4768.31, -6634.54, 112.0337, 2.23, 0.04353437, 0.00696306, 0.89744075, 0.43892639),
(12841011, 4741.372, -6621.169, 117.2, 3.82, 0.09428472, 0.0112461, 0.93940049, -0.32940951, 4742.54, -6621.07, 116.9648, 3.82, 0.14340753, 0.02124618, 0.93437469, -0.32546399),
(12841012, 4768.719, -6620.446, 111.709, 3.05, 0.00339443, 0.0037204, 0.99893943, 0.04576728, 4769.91, -6625.0, 111.7739, 3.05, 0.0136782, 0.0126464, 0.99878612, 0.04559903),
(12841013, 4763.421, -6644.887, 112.044, 1.15, 0.0410108, 0.03441421, 0.54276115, 0.83817905, 4766.67, -6648.16, 111.7663, 0.25, 0.00885666, 0.01400659, 0.12452388, 0.99207821),
(12841014, 4773.7, -6641.7, 111.698, 5.41, 0.00014569, -0.00042326, 0.42285406, -0.90619768, 4770.68, -6641.71, 111.7493, 5.41, 0.00048662, -0.01563764, 0.42271317, -0.90612847),
(12841015, 4779.996, -6638.63, 111.712, 4.07, 0.00355434, 0.00582652, 0.89414817, -0.44771918, 4783.08, -6637.34, 111.8137, 4.07, -0.01322256, 0.00856361, 0.89411598, -0.44755832),
(12841016, 4782.6, -6626.1, 112.371, 0.68, 0.01936992, -0.0865926, 0.33128629, 0.93934867, 4783.16, -6627.77, 112.3402, 0.68, 0.01852892, -0.08425002, 0.33138288, 0.93954457),
(12841017, 4517.97, -6387.77, 128.115, 1.15, 0.09314197, -0.00432693, 0.54492962, 0.8332812, 4509.01, -6386.98, 128.2999, 1.15, -0.00121771, -0.04027908, 0.54275476, 0.83892394),
(12841018, 4510.4, -6397.4, 127.176, 2.63, 0.03615959, -0.09145043, 0.96159007, 0.25626908, 4509.9, -6398.09, 127.1241, 2.63, 0.05261081, -0.06588128, 0.96314667, 0.2554217),
(12841019, 4504.63, -6397.162, 127.283, 1.05, 0.04013484, -0.01643058, 0.50152913, 0.8640531, 4500.97, -6395.05, 127.2081, 0.23, 0.0228522, -0.05013778, 0.11545637, 0.99178315),
(12841020, 4493.339, -6399.649, 126.57, 4.45, -0.03446913, 0.01935942, 0.79325689, -0.60760234, 4492.14, -6400.49, 126.5115, 4.45, -0.03108976, 0.02055901, 0.79324219, -0.60776441),
(12841021, 4494.34, -6366.575, 125.283, 2.42, -0.09649889, -0.00612016, 0.9324699, 0.34806666, 4490.72, -6366.87, 124.7732, 2.42, -0.02800048, -0.01143241, 0.93534898, 0.35243093),
(12841022, 4522.679, -6366.349, 128.571, 3.8, 0.05716445, 0.05838475, 0.94226204, -0.32475482, 4520.95, -6367.0, 128.8233, 3.8, 0.04655138, 0.04479519, 0.9438036, -0.32413134),
(12841023, 4521.431, -6377.587, 129.011, 5.89, -0.03573297, -0.05367706, 0.19636115, -0.97840903, 4523.04, -6376.72, 128.9716, 1.7, 0.06619256, 0.01637088, 0.75097164, 0.65680448);

START TRANSACTION;

SELECT (
    EXISTS (
        SELECT 1 FROM `gameobject` WHERE `id` = 955152
        HAVING COUNT(*) = 14
    )
    AND EXISTS (
        SELECT 1 FROM `gameobject_template`
        WHERE `entry` = 955152 AND `type` = 3 AND `displayId` = 406 AND `name` = 'Stolen Thel''dralor Offering'
            AND ABS(`size` - 2) < 0.00001 AND `Data0` = 57 AND `Data1` = 955152 AND `Data3` = 1 AND `Data8` = 85015
    )
    AND EXISTS (
        SELECT 1 FROM `gameobject` AS `g`
        INNER JOIN `tmp_azshara_offerings` AS `p` ON `p`.`guid` = `g`.`guid`
        WHERE `g`.`id` = 955152 AND `g`.`map` = 1 AND `g`.`spawnMask` = 1 AND `g`.`phaseMask` = 1
            AND `g`.`spawntimesecs` = 60 AND `g`.`animprogress` = 255 AND `g`.`state` = 1
            AND ABS(`g`.`position_x` - `p`.`x0`) < 0.0056 AND ABS(`g`.`position_y` - `p`.`y0`) < 0.0056
            AND ABS(`g`.`position_z` - `p`.`z0`) < 0.0006 AND ABS(`g`.`orientation` - `p`.`o0`) < 0.000006
            AND ABS(`g`.`rotation0` - `p`.`qx0`) < 0.000001 AND ABS(`g`.`rotation1` - `p`.`qy0`) < 0.000001
            AND ABS(`g`.`rotation2` - `p`.`qz0`) < 0.000001 AND ABS(`g`.`rotation3` - `p`.`qw0`) < 0.000001
        HAVING COUNT(*) = 14
    )
) INTO @azshara_offerings;

UPDATE `gameobject` AS `g`
INNER JOIN `tmp_azshara_offerings` AS `p` ON `p`.`guid` = `g`.`guid`
SET `g`.`position_x` = `p`.`x1`, `g`.`position_y` = `p`.`y1`, `g`.`position_z` = `p`.`z1`, `g`.`orientation` = `p`.`o1`,
    `g`.`rotation0` = `p`.`qx1`, `g`.`rotation1` = `p`.`qy1`, `g`.`rotation2` = `p`.`qz1`, `g`.`rotation3` = `p`.`qw1`
WHERE @azshara_offerings = 1 AND `g`.`id` = 955152 AND `g`.`map` = 1;

UPDATE `gameobject_template` SET `size` = 1.65 WHERE @azshara_offerings = 1 AND `entry` = 955152;

COMMIT;
DROP TEMPORARY TABLE `tmp_azshara_offerings`;

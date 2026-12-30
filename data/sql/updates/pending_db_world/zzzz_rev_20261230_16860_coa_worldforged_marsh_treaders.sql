-- #16860: Worldforged Failed Delivery (95922, holds Marsh Treaders) floated on the water in Un'Goro Crater at z
-- -273.421. It now lies on the bottom, 1.8 yd under the surface, and follows the slope.
UPDATE `gameobject` SET `position_x` = -7662.1001, `position_y` = -1800.7, `position_z` = -275.4045,
    `orientation` = 2.0569, `rotation0` = -0.196505, `rotation1` = -0.157983, `rotation2` = 0.839597,
    `rotation3` = 0.481149
WHERE `guid` = 6941954 AND `id` = 95922 AND `map` = 1;

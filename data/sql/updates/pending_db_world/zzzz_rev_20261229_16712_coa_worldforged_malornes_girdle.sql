-- #16712: Worldforged Gift of Malorne (96241, holds Malorne's Girdle) was under the terrain of the Ashenvale garden
-- at (2558.3, -1240.7, 141.29). It now stands on the ground.
UPDATE `gameobject` SET `position_x` = 2550.5762, `position_y` = -1248.4427, `position_z` = 148.5502,
    `orientation` = 3.1844, `rotation0` = -0.000187, `rotation1` = 0.008725, `rotation2` = -0.999733,
    `rotation3` = 0.021405
WHERE `guid` = 6941946 AND `id` = 96241 AND `map` = 1;

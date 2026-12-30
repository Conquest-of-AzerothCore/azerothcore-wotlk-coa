-- #17011: Worldforged Waterlogged Rifle (95700, holds Waterlogged Musket) stood on the hill above Thelgen Rock in the
-- Wetlands, at (-3801.2, -2457, 167.902). It now lies on the floor of the cave below, in the pool of water.
UPDATE `gameobject` SET `position_x` = -3792.3768, `position_y` = -2458.0872, `position_z` = 24.2706,
    `orientation` = 2.0357, `rotation0` = 0.366605, `rotation1` = 0.602843, `rotation2` = 0.600607,
    `rotation3` = 0.376101
WHERE `guid` = 6941328 AND `id` = 95700 AND `map` = 0;

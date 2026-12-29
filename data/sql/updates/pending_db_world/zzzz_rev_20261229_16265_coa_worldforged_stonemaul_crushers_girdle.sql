-- #16265: Worldforged Ogre Supply Crate (515944, holds Stonemaul Crusher's Girdle) floated 0.9 yd above the Stonemaul
-- Ruins hill at z 45.922. It now stands on the ground.
UPDATE `gameobject` SET `position_x` = -4378, `position_y` = -3284.3999, `position_z` = 45.0153,
    `orientation` = 2.0366, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.851217,
    `rotation3` = 0.524814
WHERE `guid` = 6942245 AND `id` = 515944 AND `map` = 1;

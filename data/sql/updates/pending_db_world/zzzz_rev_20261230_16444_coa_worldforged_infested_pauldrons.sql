-- #16444: Worldforged Infested Pauldrons (686871) floated 1.3 yd above the ground in Silithus at z 17.816. It is now on
-- the ground.
UPDATE `gameobject` SET `position_x` = -6275.1222, `position_y` = 538.1211, `position_z` = 16.7918,
    `orientation` = 2.121, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.87261,
    `rotation3` = 0.488418
WHERE `guid` = 6941866 AND `id` = 686871 AND `map` = 1;

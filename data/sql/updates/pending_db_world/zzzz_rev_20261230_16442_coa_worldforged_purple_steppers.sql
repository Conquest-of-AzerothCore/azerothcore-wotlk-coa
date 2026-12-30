-- #16442: Worldforged Twilight Post Supplies (356432, holds Purple Steppers) floated 1.1 yd above the ground in
-- Silithus at z 8.183. It now stands on the ground.
UPDATE `gameobject` SET `position_x` = -6678.1001, `position_y` = 1527.2, `position_z` = 7.1003,
    `orientation` = 0.5775, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.284778,
    `rotation3` = 0.958594
WHERE `guid` = 6942047 AND `id` = 356432 AND `map` = 1;

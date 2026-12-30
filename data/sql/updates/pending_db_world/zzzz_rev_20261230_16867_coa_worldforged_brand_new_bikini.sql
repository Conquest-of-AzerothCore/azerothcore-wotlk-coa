-- #16867: Worldforged Beach Bag (96213, holds Brand New Bikini) floated 0.3 yd above the ground in Un'Goro Crater at z
-- -272.518. It now stands on the ground.
UPDATE `gameobject` SET `position_x` = -7215, `position_y` = -422.1, `position_z` = -272.8141,
    `orientation` = 5.3333, `rotation0` = 0.07502, `rotation1` = 0.103302, `rotation2` = -0.455756,
    `rotation3` = 0.880901
WHERE `guid` = 6941491 AND `id` = 96213 AND `map` = 1;

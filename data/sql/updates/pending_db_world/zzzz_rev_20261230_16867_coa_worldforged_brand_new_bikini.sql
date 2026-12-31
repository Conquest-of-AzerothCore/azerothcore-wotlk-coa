-- #16867: Worldforged Beach Bag (96213, holds Brand New Bikini) floated 0.3 yd above the ground in Un'Goro Crater at
-- (-7215, -422.1, -272.518). That height belongs to its recorded position 5.3 yd away, where it now stands on the
-- ground.
UPDATE `gameobject` SET `position_x` = -7212.4, `position_y` = -417.514, `position_z` = -272.518,
    `orientation` = 5.3333, `rotation0` = 0.07502, `rotation1` = 0.103302, `rotation2` = -0.455756,
    `rotation3` = 0.880901
WHERE `guid` = 6941491 AND `id` = 96213 AND `map` = 1;

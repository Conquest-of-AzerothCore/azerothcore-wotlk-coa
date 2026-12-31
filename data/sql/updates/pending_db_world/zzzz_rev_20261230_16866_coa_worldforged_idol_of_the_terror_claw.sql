-- #16866: Worldforged Ancient Earth Idol (96181, holds Idol of the Terror Claw) floated 1 yd above the ground in
-- Un'Goro Crater at (-7386.3, -225.3, -216.922). It now stands on the ground against a rock pillar.
UPDATE `gameobject` SET `position_x` = -7382.6404, `position_y` = -221.2466, `position_z` = -217.4629,
    `orientation` = 3.6862, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.96315,
    `rotation3` = 0.268966
WHERE `guid` = 6941862 AND `id` = 96181 AND `map` = 1;

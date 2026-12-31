-- #16563: Worldforged Glinting Metal (686902, holds Ashenpeak Band) floated 0.6 yd above the ground in the Burning
-- Steppes at z 133.328. It now lies on the ground.
UPDATE `gameobject` SET `position_x` = -8084.7002, `position_y` = -1645, `position_z` = 132.7231,
    `orientation` = 3.2001, `rotation0` = -0.450932, `rotation1` = -0.038491, `rotation2` = -0.89088,
    `rotation3` = 0.038874
WHERE `guid` = 6940085 AND `id` = 686902 AND `map` = 0;

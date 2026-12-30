-- #16856: Worldforged Shallow Grave (515830, holds Wave Wraps) stood on a steep slope in Tanaris at (-7853, -4910,
-- 30.252) and hung in the air on one side. It now lies on the flat ground below.
UPDATE `gameobject` SET `position_x` = -7837.3877, `position_y` = -4931.9474, `position_z` = 11.5142,
    `orientation` = 1.7701, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.773947,
    `rotation3` = 0.63325
WHERE `guid` = 6942414 AND `id` = 515830 AND `map` = 1;

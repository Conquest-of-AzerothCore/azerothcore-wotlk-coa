-- #16864: Worldforged Spring Blade (95925, holds Spring Shard) was clipped into the ground in Un'Goro Crater at z
-- -271.611. It is now raised slightly and turned.
UPDATE `gameobject` SET `position_x` = -7188.98, `position_y` = -977.456, `position_z` = -271.5766,
    `orientation` = 5.928, `rotation0` = 0.641697, `rotation1` = -0.136932, `rotation2` = -0.114978,
    `rotation3` = 0.745825
WHERE `guid` = 6942229 AND `id` = 95925 AND `map` = 1;

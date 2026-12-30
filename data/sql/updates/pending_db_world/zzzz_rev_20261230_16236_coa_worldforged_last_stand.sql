-- #16236: Worldforged Last Stand (515782) was clipped into the hive floor of The Gaping Chasm in Tanaris at z -37.457.
-- It is now raised and turned.
UPDATE `gameobject` SET `position_x` = -9210, `position_y` = -3985.3999, `position_z` = -37.3821,
    `orientation` = 1.5734, `rotation0` = -0.438317, `rotation1` = -0.497299, `rotation2` = 0.503996,
    `rotation3` = 0.553678
WHERE `guid` = 6941902 AND `id` = 515782 AND `map` = 1;

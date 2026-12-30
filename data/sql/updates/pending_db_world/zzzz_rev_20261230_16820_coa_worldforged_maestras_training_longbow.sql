-- #16820: Worldforged Maestra's Training Longbow (90380) floated beside the tower at Maestra's Post in Ashenvale, 38 yd
-- up, at (3089.8, 150.7, 64.464). It is back at its recorded position on a ledge in the tower, 10 yd away, and curves
-- around the pillar there.
UPDATE `gameobject` SET `position_x` = 3096.2, `position_y` = 157.846, `position_z` = 64.464,
    `orientation` = 3.751431, `rotation0` = 0.184774, `rotation1` = -0.539316, `rotation2` = -0.786612,
    `rotation3` = 0.237145
WHERE `guid` = 6941940 AND `id` = 90380 AND `map` = 1;

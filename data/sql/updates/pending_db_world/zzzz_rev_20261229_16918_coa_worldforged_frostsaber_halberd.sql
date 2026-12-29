-- #16918: Worldforged Frostsaber Halberd (518568, holds Frostsaber Halberd) was clipped into the Winterspring ground
-- at (8064, -3866, 689.006). It is raised and turned so it is visible.
UPDATE `gameobject` SET `position_x` = 8064.1975, `position_y` = -3865.839, `position_z` = 689.1095,
    `orientation` = 2.9252, `rotation0` = -0.181592, `rotation1` = -0.585892, `rotation2` = -0.789767,
    `rotation3` = 0.004729
WHERE `guid` = 6941756 AND `id` = 518568 AND `map` = 1;

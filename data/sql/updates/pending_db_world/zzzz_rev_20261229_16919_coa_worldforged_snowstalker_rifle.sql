-- #16919: Worldforged Dwarven Rifle (518567, holds Snowstalker Rifle) was clipped into the Winterspring ground at z
-- 696.565. It is raised and turned so the rifle is visible.
UPDATE `gameobject` SET `position_x` = 7691, `position_y` = -3920.7, `position_z` = 696.7504,
    `orientation` = 0.1752, `rotation0` = 0.617519, `rotation1` = 0.018075, `rotation2` = 0.096929,
    `rotation3` = 0.780352
WHERE `guid` = 6942209 AND `id` = 518567 AND `map` = 1;

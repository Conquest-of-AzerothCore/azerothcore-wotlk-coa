-- #15681: Worldforged Hivemother's Carapace (96139, holds Silithid Husk Shield) was on the surface above the Feralas
-- hive at (-5281.25, -47.32, 179.858). It now stands inside the hive.
UPDATE `gameobject` SET `position_x` = -5269.7885, `position_y` = -45.8776, `position_z` = 6.2988,
    `orientation` = 0, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0,
    `rotation3` = 1
WHERE `guid` = 6942178 AND `id` = 96139 AND `map` = 1;

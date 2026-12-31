-- #16920: Worldforged Heavy Fur (518175, holds Wintergale Cloak) was too large for the Starfall Village building and
-- clipped into its wall. Halve its size and move it clear of the wall.
UPDATE `gameobject` SET `position_x` = 7247.3931, `position_y` = -4054.5854, `position_z` = 715.237,
    `orientation` = 5.4929, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.384938,
    `rotation3` = 0.922942
WHERE `guid` = 6942437 AND `id` = 518175 AND `map` = 1;
UPDATE `gameobject_template` SET `size` = 0.5 WHERE `entry` = 518175;

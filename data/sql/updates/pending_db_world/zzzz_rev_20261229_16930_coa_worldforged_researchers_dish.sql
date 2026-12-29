-- #16930: Worldforged Expedition Satchel (375003, holds Researcher's Dish) floated in Winterspring at (6309.9,
-- -2440.3, 554.605), 8 yd from the table. It now stands on the table.
UPDATE `gameobject` SET `position_x` = 6309.8934, `position_y` = -2431.9012, `position_z` = 553.5995,
    `orientation` = 0.8339, `rotation0` = -0.018151, `rotation1` = 0.008661, `rotation2` = 0.405083,
    `rotation3` = 0.914059
WHERE `guid` = 6942077 AND `id` = 375003 AND `map` = 1;

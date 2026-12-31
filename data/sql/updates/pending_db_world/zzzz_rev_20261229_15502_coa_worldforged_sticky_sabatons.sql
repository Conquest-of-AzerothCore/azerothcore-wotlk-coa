-- #15502, #16955: Worldforged Sticky Sabatons (300028, holds Sticky Sabatons) floated near the Felstone Field
-- outhouse at (1793.7, -1233.1, 60.277). It now stands on the ground beside the outhouse.
UPDATE `gameobject` SET `position_x` = 1793.2341, `position_y` = -1236.5115, `position_z` = 60.0474,
    `orientation` = 0.933, `rotation0` = 0.032382, `rotation1` = -0.073973, `rotation2` = 0.447983,
    `rotation3` = 0.890388
WHERE `guid` = 6941145 AND `id` = 300028 AND `map` = 0;

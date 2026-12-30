-- #16681: Worldforged Ritual Chest (96220, holds Silithid Ritual Robe) floated 0.7 yd above the ground in Un'Goro
-- Crater at z -261.784. It now stands on the ground.
UPDATE `gameobject` SET `position_x` = -7796.5, `position_y` = -1103.8, `position_z` = -262.4536,
    `orientation` = 4.0619, `rotation0` = -0.039082, `rotation1` = -0.019371, `rotation2` = -0.895129,
    `rotation3` = 0.443669
WHERE `guid` = 6942180 AND `id` = 96220 AND `map` = 1;

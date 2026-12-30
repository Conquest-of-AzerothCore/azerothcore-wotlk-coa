-- #16681: Worldforged Ritual Chest (96220, holds Silithid Ritual Robe) floated 0.7 yd above the ground in Un'Goro
-- Crater at (-7796.5, -1103.8, -261.784). That height belongs to its recorded position 7.5 yd away, where it now stands
-- on the ground.
UPDATE `gameobject` SET `position_x` = -7801.97, `position_y` = -1108.97, `position_z` = -261.784,
    `orientation` = 4.0619, `rotation0` = -0.039082, `rotation1` = -0.019371, `rotation2` = -0.895129,
    `rotation3` = 0.443669
WHERE `guid` = 6942180 AND `id` = 96220 AND `map` = 1;

-- #16528: Worldforged Dropped Polearm (96151, holds Crokolisk Hunter) floated 0.5 yd above the ground in Dustwallow
-- Marsh at (-3230.4, -2767.7, 35.617). It now leans against the brazier.
UPDATE `gameobject` SET `position_x` = -3223.7565, `position_y` = -2767.8916, `position_z` = 37.9863,
    `orientation` = 2.9046, `rotation0` = -0.606486, `rotation1` = 0.108569, `rotation2` = 0.778286,
    `rotation3` = 0.121067
WHERE `guid` = 6941588 AND `id` = 96151 AND `map` = 1;

-- #16701: Worldforged Well Used Trident (95720, holds Naga Throwing Trident) floated 1.2 yd above the ground at
-- Nek'mani Wellspring in Stranglethorn Vale at z 101.107. It is now on the ground.
UPDATE `gameobject` SET `position_x` = -13918.2002, `position_y` = 417.7, `position_z` = 99.9324,
    `orientation` = 5.0574, `rotation0` = -0.630063, `rotation1` = 0.46627, `rotation2` = -0.337366,
    `rotation3` = 0.521342
WHERE `guid` = 6940794 AND `id` = 95720 AND `map` = 0;

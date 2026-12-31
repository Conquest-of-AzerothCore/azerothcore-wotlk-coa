-- #16689: Worldforged Improvised Lever (96189, holds Goblin Plant Slicer) floated 0.6 yd above the ground in Un'Goro
-- Crater at z -272.22. It is now on the ground.
UPDATE `gameobject` SET `position_x` = -6767.4979, `position_y` = -1686.4, `position_z` = -272.829,
    `orientation` = 2.3879, `rotation0` = -0.271614, `rotation1` = -0.682243, `rotation2` = 0.631752,
    `rotation3` = 0.248315
WHERE `guid` = 6941782 AND `id` = 96189 AND `map` = 1;

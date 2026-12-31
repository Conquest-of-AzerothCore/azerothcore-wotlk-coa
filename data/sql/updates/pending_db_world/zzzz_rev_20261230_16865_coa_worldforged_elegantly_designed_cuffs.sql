-- #16865, #16682: Worldforged Beautifully Crafted Bracelets (96214, holds Elegantly Designed Cuffs) stood upright 0.25
-- yd above the ground in Un'Goro Crater at z -270.7. It now lies flat on the ground.
UPDATE `gameobject` SET `position_x` = -7227.6001, `position_y` = -834.9, `position_z` = -270.8904,
    `orientation` = 3.5554, `rotation0` = -0.672126, `rotation1` = -0.141078, `rotation2` = -0.711371,
    `rotation3` = 0.149315
WHERE `guid` = 6941679 AND `id` = 96214 AND `map` = 1;

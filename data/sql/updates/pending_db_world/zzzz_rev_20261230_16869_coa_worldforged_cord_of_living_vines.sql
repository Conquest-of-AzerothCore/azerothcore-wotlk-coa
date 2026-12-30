-- #16869, #16649: Worldforged Bert's Box of Success (96219, holds Cord of Living Vines) floated 0.7 yd above the ground
-- in Un'Goro Crater, clipped into a hollow tree stump at (-6962.7, -658.4, -268.59). It now stands on the ground inside
-- the stump.
UPDATE `gameobject` SET `position_x` = -6958.7183, `position_y` = -658.0732, `position_z` = -268.9533,
    `orientation` = 5.5365, `rotation0` = -0.000796, `rotation1` = -0.002031, `rotation2` = -0.364709,
    `rotation3` = 0.931119
WHERE `guid` = 6941583 AND `id` = 96219 AND `map` = 1;

-- #16869, #16649: Worldforged Bert's Box of Success (96219, holds Cord of Living Vines) floated 0.7 yd above the ground
-- in Un'Goro Crater, clipped into a hollow tree stump at (-6962.7, -658.4, -268.59). It is back at its recorded
-- position on the ground between two trees, 19 yd away.
UPDATE `gameobject` SET `position_x` = -6970.18, `position_y` = -641.104, `position_z` = -270.602,
    `orientation` = 5.5365, `rotation0` = -0.000796, `rotation1` = -0.002031, `rotation2` = -0.364709,
    `rotation3` = 0.931119
WHERE `guid` = 6941583 AND `id` = 96219 AND `map` = 1;

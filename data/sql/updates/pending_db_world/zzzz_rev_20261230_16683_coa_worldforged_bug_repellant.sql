-- #16683: Worldforged Strongly Scented Bottle (95915, holds Bug Repellant) floated 0.6 yd above the ground in Un'Goro
-- Crater at (-7590.8, -900.4, -270.947), 8 yd from the table. It is now on the table.
UPDATE `gameobject` SET `position_x` = -7589.4358, `position_y` = -892.658, `position_z` = -270.6978,
    `orientation` = 5.0065, `rotation0` = -0.411121, `rotation1` = -0.55407, `rotation2` = -0.43134,
    `rotation3` = 0.581319
WHERE `guid` = 6941507 AND `id` = 95915 AND `map` = 1;

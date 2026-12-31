-- #16859: Worldforged Well Loved Bow (96175, holds Marsh Shooter) floated, stuck in the side of a platform in Un'Goro
-- Crater at (-7793.6, -2129.5, -240.572). It now lies on top of the platform.
UPDATE `gameobject` SET `position_x` = -7797.229, `position_y` = -2129.5, `position_z` = -238.5929,
    `orientation` = 2.9616, `rotation0` = -0.021953, `rotation1` = -0.378173, `rotation2` = 0.921273,
    `rotation3` = 0.088089
WHERE `guid` = 6941952 AND `id` = 96175 AND `map` = 1;

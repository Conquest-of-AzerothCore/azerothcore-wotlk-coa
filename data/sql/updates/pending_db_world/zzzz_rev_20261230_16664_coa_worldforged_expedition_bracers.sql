-- #16664: Worldforged Slime-Covered Bracers (96211, holds Expedition Bracers) floated 1.4 yd above the ground in
-- Un'Goro Crater at (-6804.8, -872.6, -265.227). It is now on the ground 3 yd away.
UPDATE `gameobject` SET `position_x` = -6804.7998, `position_y` = -869.7329, `position_z` = -265.4067,
    `orientation` = 3.8218, `rotation0` = -0.639924, `rotation1` = -0.226425, `rotation2` = -0.692265,
    `rotation3` = 0.244945
WHERE `guid` = 6941712 AND `id` = 96211 AND `map` = 1;

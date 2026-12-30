-- #16820: Worldforged Maestra's Training Longbow (90380) floated beside the tower at Maestra's Post in Ashenvale, 38 yd
-- up, at (3089.8, 150.7, 64.464). It is now on the tower floor by the weapon rack.
UPDATE `gameobject` SET `position_x` = 3094.9481, `position_y` = 146.2027, `position_z` = 63.663,
    `orientation` = 5.4479, `rotation0` = 0.52674, `rotation1` = -0.218055, `rotation2` = -0.342311,
    `rotation3` = 0.746873
WHERE `guid` = 6941940 AND `id` = 90380 AND `map` = 1;

-- #14347: Restore Overlook Cache (254312) in Desolace to catalog sighting 6900101.
UPDATE `gameobject` SET `position_x` = 52.268, `position_y` = 2133.827, `position_z` = 133.805
WHERE `guid` = 6942090 AND `id` = 254312 AND `map` = 1
  AND `position_x` BETWEEN 62.3 AND 62.5 AND `position_y` BETWEEN 2120.2 AND 2120.4
  AND `position_z` BETWEEN 129.9 AND 130.0;

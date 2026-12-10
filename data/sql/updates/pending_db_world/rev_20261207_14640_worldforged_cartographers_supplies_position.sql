-- Worldforged Cartographer's Supplies (object 254390, guid 6940221), Swamp of Sorrows (#14640): 2026_09_23_05
-- moved it 8.8 yd to the realm-map marker and kept the observed height, so it hovered about 1.35 yd above a
-- rock. Restore the first-pass observed spot.
UPDATE `gameobject` SET `position_x` = -10375.525, `position_y` = -3362.396, `position_z` = 23.273
WHERE `guid` = 6940221 AND `id` = 254390 AND `map` = 0
  AND `position_x` BETWEEN -10369.75 AND -10369.65
  AND `position_y` BETWEEN -3369.05 AND -3368.95
  AND `position_z` BETWEEN 23.26 AND 23.28;

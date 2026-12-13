-- Worldforged Warsong Timbercleaver (object 90392, guid 6942404), The Barrens (#14084): 2026_09_23_05 moved it 40.5 yd
-- up the cliff to a whole-percent realm-map marker. Restore the first-pass observed spot (6900943).
UPDATE `gameobject` SET `position_x` = 1049.730, `position_y` = -2104.750, `position_z` = 124.552
WHERE `guid` = 6942404 AND `id` = 90392 AND `map` = 1
  AND `position_x` BETWEEN 1069.550 AND 1069.650
  AND `position_y` BETWEEN -2140.050 AND -2139.950
  AND `position_z` BETWEEN 137.740 AND 137.750;

-- Worldforged Zun'watha Cleaver (object 95882, guid 6941375), Zun'watha, The Hinterlands (#14925): 2026_09_23_05
-- moved it 11.5 yd off the table to the realm-map marker and kept the table-top height, so it floated about 1.06 yd
-- above the ground. Restore the first-pass observed spot on the table (6901284).
UPDATE `gameobject` SET `position_x` = -38.816, `position_y` = -2466.729, `position_z` = 121.777
WHERE `guid` = 6941375 AND `id` = 95882 AND `map` = 0
  AND `position_x` BETWEEN -35.65 AND -35.55
  AND `position_y` BETWEEN -2477.85 AND -2477.75
  AND `position_z` BETWEEN 121.77 AND 121.78;

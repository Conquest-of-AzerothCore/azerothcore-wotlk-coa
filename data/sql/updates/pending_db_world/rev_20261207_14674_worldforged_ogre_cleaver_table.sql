-- Worldforged Ogre Cleaver (object 96106, guid 6941999), Gordunni Outpost, Feralas (#14674): 2026_09_23_05 moved it
-- 10.4 yd off the butcher's table to a rounded map marker and kept the table-top height, so it floated about 1.6 yd
-- over the terrain. Restore the first-pass realm-dump spot on the table (6901351).
UPDATE `gameobject` SET `position_x` = -3732.300, `position_y` = 248.090, `position_z` = 122.781
WHERE `guid` = 6941999 AND `id` = 96106 AND `map` = 1
  AND `position_x` BETWEEN -3728.95 AND -3728.85
  AND `position_y` BETWEEN 238.25 AND 238.35
  AND `position_z` BETWEEN 122.77 AND 122.79;

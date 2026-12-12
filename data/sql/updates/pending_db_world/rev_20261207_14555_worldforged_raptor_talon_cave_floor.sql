-- Worldforged Raptor Talon (object 515920, Bloodfen Talon, guid 6942056), Bloodfen Burrow, Dustwallow Marsh (#14555):
-- rev_20261026_00 restored the 2026_09_23_05 marker XY with the height of the realm object 1.45 yd away, so the knife
-- lay 0.32 yd under the sloping cave floor. Restore the first-pass realm-dump spot (6900567).
UPDATE `gameobject` SET `position_x` = -4335.930, `position_y` = -2603.250, `position_z` = 39.623
WHERE `guid` = 6942056 AND `id` = 515920 AND `map` = 1
  AND `position_x` BETWEEN -4336.05 AND -4335.95
  AND `position_y` BETWEEN -2601.85 AND -2601.75
  AND `position_z` BETWEEN 39.61 AND 39.63;

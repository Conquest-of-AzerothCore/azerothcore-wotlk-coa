-- Worldforged Bloodscalp Tribute Chest (object 97130, guid 6940153), Stranglethorn Vale (#14541): 2026_09_23_05
-- moved it 3.3 yd to the realm-map marker and kept the observed height, so it floated about 0.55 yd above the
-- slope. Restore the first-pass observed spot.
UPDATE `gameobject` SET `position_x` = -11848.100, `position_y` = 47.535, `position_z` = 15.962
WHERE `guid` = 6940153 AND `id` = 97130 AND `map` = 0
  AND `position_x` BETWEEN -11848.65 AND -11848.55
  AND `position_y` BETWEEN 50.75 AND 50.85
  AND `position_z` BETWEEN 15.95 AND 15.97;

-- Worldforged Overwatch Longrifle (95883, guid 6940861), The Hinterlands (#15592): it lay at the ADT height of the
-- realm map marker on a slope, so one end was under the terrain. Restore the realm dump spot (row 6901285).
UPDATE `gameobject` SET `position_x` = 207.914, `position_y` = -2669.87, `position_z` = 167.4
WHERE `guid` = 6940861 AND `id` = 95883 AND `map` = 0
  AND `position_x` BETWEEN 206.05 AND 206.15
  AND `position_y` BETWEEN -2663.05 AND -2662.95
  AND `position_z` BETWEEN 163.026 AND 163.126;

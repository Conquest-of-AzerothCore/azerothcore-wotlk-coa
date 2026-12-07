-- Worldforged Failed Parachute (object 515502 Tattered Remains, guid 6941718), Thousand Needles (#14002, #14116):
-- 2026_09_23_05 moved it 3.4 yd to the map marker but kept the realm-dump height -56.299, 0.29 yd under the terrain
-- there; the parachute_01 model (size 0.65, box z -0.418 .. 0.142) was buried whole. Restore the first-pass realm-dump
-- spot (6900454) and rest the model's bottom on the highest terrain under its footprint (-56.294).
UPDATE `gameobject` SET `position_x` = -4692.195, `position_y` = -1822.631, `position_z` = -55.870
WHERE `guid` = 6941718 AND `id` = 515502 AND `map` = 1
  AND `position_x` BETWEEN -4695.15 AND -4695.05
  AND `position_y` BETWEEN -1824.35 AND -1824.25
  AND `position_z` BETWEEN -56.30 AND -56.29;

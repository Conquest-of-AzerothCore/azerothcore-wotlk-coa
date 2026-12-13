-- Worldforged Crude Effigy (515384, guid 6940778), Hillsbrad Foothills (#15704): 2026_09_23_05 moved it 18.7 yd to the
-- realm map marker and kept the realm dump height, so it floated 0.94 yd over the field. Restore the realm dump spot
-- (first pass 6900413).
UPDATE `gameobject` SET `position_x` = -905.912, `position_y` = -947.689, `position_z` = 31.290
WHERE `guid` = 6940778 AND `id` = 515384 AND `map` = 0
  AND `position_x` BETWEEN -911.85 AND -911.75
  AND `position_y` BETWEEN -965.45 AND -965.35
  AND `position_z` BETWEEN 31.28 AND 31.30;

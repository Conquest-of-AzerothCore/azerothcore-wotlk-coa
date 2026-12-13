-- Worldforged Apprentice Staff (95670, guid 6940065), Deathknell (#15151): 2026_09_23_05 moved it 2.3 yd to a
-- map marker and kept the old spot's height, 0.19 yd under the slope. Restore the realm dump row (6903385).
UPDATE `gameobject` SET `position_x` = 2007.390, `position_y` = 1782.010, `position_z` = 112.628
WHERE `guid` = 6940065 AND `id` = 95670 AND `map` = 0
  AND `position_x` BETWEEN 2004.6 AND 2005.6 AND `position_y` BETWEEN 1781.0 AND 1782.0
  AND ABS(`position_z` - 112.447) < 0.01;

-- Worldforged Adventurer's Corpse (Windstamp Gloves) (object 90578, guid 6942431), Mulgore (#14099): 2026_09_23_05
-- moved it 2.1 yd up a slope and kept its height, about 0.8 yd under the ground. Restore the first-pass realm-dump
-- spot (6900994).
UPDATE `gameobject` SET `position_x` = -2710.894, `position_y` = -1170.575
WHERE `guid` = 6942431 AND `id` = 90578 AND `map` = 1
  AND `position_x` BETWEEN -2713.050 AND -2712.950
  AND `position_y` BETWEEN -1170.250 AND -1170.150
  AND `position_z` BETWEEN 17.318 AND 17.328;

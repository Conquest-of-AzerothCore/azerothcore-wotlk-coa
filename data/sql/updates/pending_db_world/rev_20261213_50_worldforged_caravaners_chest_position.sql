-- Worldforged Caravaner's Chest (Caravaner's Bracers) (object 515518, guid 6941540), Thousand Needles (#14125):
-- 2026_09_23_05 kept the realm-dump height, about 0.32 yd under the ground at this spot. Set it on the ground at the
-- same spot (terrain height from the map tile).
UPDATE `gameobject` SET `position_z` = -50.328
WHERE `guid` = 6941540 AND `id` = 515518 AND `map` = 1
  AND `position_x` BETWEEN -4699.550 AND -4699.450
  AND `position_y` BETWEEN -1445.050 AND -1444.950
  AND `position_z` BETWEEN -50.654 AND -50.644;

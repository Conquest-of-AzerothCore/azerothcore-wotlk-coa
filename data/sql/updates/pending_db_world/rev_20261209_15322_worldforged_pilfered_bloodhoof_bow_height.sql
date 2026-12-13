-- Worldforged Pilfered Bloodhoof Bow (object 1345106, guid 6941669), Bael'dun Digsite, Mulgore (#15322):
-- 2026_09_23_05 moved it to the realm-map marker and kept the old ground height, 0.76 yd under the terrain.
UPDATE `gameobject` SET `position_z` = 106.271
WHERE `guid` = 6941669 AND `id` = 1345106 AND `map` = 1
  AND `position_x` BETWEEN -1897.65 AND -1897.55
  AND `position_y` BETWEEN 349.25 AND 349.35
  AND `position_z` BETWEEN 105.50 AND 105.51;

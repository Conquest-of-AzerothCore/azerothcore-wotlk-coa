-- Worldforged Dark Iron Corpse (Dark Iron Slippers) (object 68376, guid 6940306), Blackchar Cave, Searing Gorge
-- (#13935): 2026_09_23_05 moved it 23.6 yd from the realm-dump spot at the rock pile to a community map pin. Restore
-- the first-pass realm-dump spot at the rock pile (6900759), where the LootCollector pin points.
UPDATE `gameobject` SET `position_x` = -7291.980, `position_y` = -785.875
WHERE `guid` = 6940306 AND `id` = 68376 AND `map` = 0
  AND `position_x` BETWEEN -7274.750 AND -7274.650
  AND `position_y` BETWEEN -801.950 AND -801.850
  AND `position_z` BETWEEN 296.771 AND 296.781;

-- Worldforged Owlbeast Corpse (Horror Horns) (object 518572, guid 6941842), Moon Horror Den, Winterspring (#13757):
-- 2026_09_23_05 moved it 23.4 yd from the realm-dump spot inside the den onto the rock over the den mouth. Restore the
-- first-pass realm-dump spot inside the den (6900710), which the catalogue and the LootCollector pin share.
UPDATE `gameobject` SET `position_x` = 7117.630, `position_y` = -4666.490, `position_z` = 640.851
WHERE `guid` = 6941842 AND `id` = 518572 AND `map` = 1
  AND `position_x` BETWEEN 7113.050 AND 7113.150
  AND `position_y` BETWEEN -4647.050 AND -4646.950
  AND `position_z` BETWEEN 652.996 AND 653.006;

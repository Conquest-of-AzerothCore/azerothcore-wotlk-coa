-- Worldforged Tattered Goblin Cargo Sack (object 97131, guid 6941095), Stranglethorn Vale (#14544): 2026_09_23_05
-- moved the hanging bag 23.3 yd onto a single-record pin with its origin on the terrain, so the bag was buried
-- and its rope hung in the air. Restore the first-pass observed spot hanging at the crashed zeppelin.
UPDATE `gameobject` SET `position_x` = -11720.200, `position_y` = 218.934, `position_z` = 47.007
WHERE `guid` = 6941095 AND `id` = 97131 AND `map` = 0
  AND `position_x` BETWEEN -11721.05 AND -11720.95
  AND `position_y` BETWEEN 242.15 AND 242.25
  AND `position_z` BETWEEN 41.00 AND 41.02;

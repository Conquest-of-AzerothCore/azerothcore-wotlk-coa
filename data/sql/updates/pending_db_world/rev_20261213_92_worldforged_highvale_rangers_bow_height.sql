-- Worldforged Highvale Ranger's Bow (95887, guid 6940629), The Hinterlands (#15593): it kept the realm dump height at
-- the realm map marker and floated 1.59 yd. Set the terrain height 121.799 plus the model's 0.192 yd below its origin.
UPDATE `gameobject` SET `position_z` = 121.991
WHERE `guid` = 6940629 AND `id` = 95887 AND `map` = 0
  AND `position_x` BETWEEN 362.55 AND 362.65
  AND `position_y` BETWEEN -2807.05 AND -2806.95
  AND `position_z` BETWEEN 123.529 AND 123.629;

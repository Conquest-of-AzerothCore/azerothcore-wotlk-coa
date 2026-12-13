-- Worldforged Empty Ogre Loot Sack (object 686919, guid 6940433), Dreadmaul Rock, Burning Steppes (#13926):
-- 2026_09_23_05 moved it 3.9 yd and kept its height, about 1 yd under the ground there. Restore the first-pass realm-
-- dump spot (6900797).
UPDATE `gameobject` SET `position_x` = -7975.230, `position_y` = -2737.640
WHERE `guid` = 6940433 AND `id` = 686919 AND `map` = 0
  AND `position_x` BETWEEN -7978.950 AND -7978.850
  AND `position_y` BETWEEN -2736.350 AND -2736.250
  AND `position_z` BETWEEN 165.813 AND 165.823;

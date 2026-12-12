-- Worldforged Abandoned Supplies (object 95872, Versatile Fishing Blanket, guid 6941299), Arathi Highlands
-- (#14525): 2026_09_23_05 moved it 19.3 yd to a realm-map marker in the pond and rev_20261006_65 dropped it to the
-- pond bottom, 5.4 yd under water. Restore the first-pass realm-dump spot on the bank.
UPDATE `gameobject` SET `position_x` = -1418.014, `position_y` = -1925.891, `position_z` = 44.943, `rotation2` = 0.115229
WHERE `guid` = 6941299 AND `id` = 95872 AND `map` = 0
  AND `position_x` BETWEEN -1429.05 AND -1428.95
  AND `position_y` BETWEEN -1910.05 AND -1909.95
  AND `position_z` BETWEEN 39.09 AND 39.11;

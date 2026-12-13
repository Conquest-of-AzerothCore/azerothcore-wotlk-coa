-- Worldforged Corrupted Flower (Terrified Braids) (object 9900032, guid 6970034), The Barrens (#14089):
-- rev_20261014_95 placed it about 0.34 yd above the flat ground. Set it on the ground at the same spot (terrain height
-- from the map tile).
UPDATE `gameobject` SET `position_z` = 91.827
WHERE `guid` = 6970034 AND `id` = 9900032 AND `map` = 1
  AND `position_x` BETWEEN -993.230 AND -993.130
  AND `position_y` BETWEEN -2641.290 AND -2641.190
  AND `position_z` BETWEEN 92.159 AND 92.169;

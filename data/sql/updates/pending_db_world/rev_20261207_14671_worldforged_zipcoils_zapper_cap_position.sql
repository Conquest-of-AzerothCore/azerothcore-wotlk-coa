-- Worldforged Zipcoil's Zapper Cap (object 1345183, guid 6941367), The Hinterlands (#14671): 2026_09_23_05 put
-- it on a realm-map marker at the ADT height, on the steep hillside 10 yd from and 7 yd above the realm object
-- 95888 on the gnome machinery. Move it to the realm object's spot.
UPDATE `gameobject` SET `position_x` = 485.291, `position_y` = -2892.320, `position_z` = 166.792
WHERE `guid` = 6941367 AND `id` = 1345183 AND `map` = 0
  AND `position_x` BETWEEN 490.85 AND 490.95
  AND `position_y` BETWEEN -2884.05 AND -2883.95
  AND `position_z` BETWEEN 173.98 AND 174.00;

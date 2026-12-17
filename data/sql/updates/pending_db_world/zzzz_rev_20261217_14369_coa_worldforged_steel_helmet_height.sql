-- #14369: Raise Steel Helmet (96218) in Un'Goro so the lowest vertex of its centred item model rests on the terrain.
UPDATE `gameobject` SET `position_z` = -269.234
WHERE `guid` = 6942081 AND `id` = 96218 AND `map` = 1
  AND `position_x` BETWEEN -8081.3 AND -8081.1 AND `position_y` BETWEEN -1315.1 AND -1314.9
  AND `position_z` BETWEEN -269.57 AND -269.55;

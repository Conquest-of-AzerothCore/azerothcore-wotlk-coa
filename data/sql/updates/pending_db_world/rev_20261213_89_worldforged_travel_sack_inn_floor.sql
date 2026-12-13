-- Worldforged Travel Sack (9900024, guid 6970050), Sentinel Hill inn, Westfall (#15687): the spawn kept the terrain
-- height 33.05, under the inn's raised floor (Prisonlonghouse.wmo, top 34.30), out of reach. Raise it onto the floor.
UPDATE `gameobject` SET `position_z` = 34.31
WHERE `guid` = 6970050 AND `id` = 9900024 AND `map` = 0
  AND `position_x` BETWEEN -10644.25 AND -10644.15
  AND `position_y` BETWEEN 1171.10 AND 1171.20
  AND ABS(`position_z` - 33.05) < 0.01;

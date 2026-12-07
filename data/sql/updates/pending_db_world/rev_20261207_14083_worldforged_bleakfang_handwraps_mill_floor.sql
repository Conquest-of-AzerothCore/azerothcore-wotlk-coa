-- Worldforged Bleakfang Handwraps (object 90620, guid 6940133), Browman Mill (#14083): the open-world float-height pass
-- set the terrain height under the mill (73.6125), 2.5 yd below the mill floor. Restore the realm dump height 76.114
-- (first-pass row 6901013, kept by the realm-map pin); x/y stay at the pin, on the same floor.
UPDATE `gameobject` SET `position_z` = 76.114
WHERE `guid` = 6940133 AND `id` = 90620 AND `map` = 0
  AND `position_x` BETWEEN 2495.15 AND 2495.25
  AND `position_y` BETWEEN -5191.35 AND -5191.25
  AND `position_z` BETWEEN 73.60 AND 73.62;

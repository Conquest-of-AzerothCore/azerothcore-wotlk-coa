-- Worldforged Runed Quill Plume (95534, guid 6940438), Alterac Mountains (#15698): its origin was on the terrain, but
-- the quill model hangs 0.249 yd below its origin and was in the ground. Raise it by that drop.
UPDATE `gameobject` SET `position_z` = 42.518
WHERE `guid` = 6940438 AND `id` = 95534 AND `map` = 0
  AND `position_x` BETWEEN 117.85 AND 117.95
  AND `position_y` BETWEEN 254.25 AND 254.35
  AND `position_z` BETWEEN 42.219 AND 42.319;

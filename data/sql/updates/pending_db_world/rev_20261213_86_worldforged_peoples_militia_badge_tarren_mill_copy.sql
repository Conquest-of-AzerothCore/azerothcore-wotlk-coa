-- Worldforged People's Militia Stolen Badge (90250), #15232: 2026_09_23_05 placed a Tarren Mill copy from a
-- Hillsbrad pin that carries the Jangolode Mine find's map coordinates. Jangolode Mine (6940879) stays.
DELETE FROM `gameobject`
WHERE `guid` = 6940881 AND `id` = 90250 AND `map` = 0
  AND `position_x` BETWEEN -91.100 AND -90.100
  AND `position_y` BETWEEN -821.900 AND -820.900;

-- Worldforged Pack Kodo Satchel (object 515519), Thousand Needles (#14140): rev_20261014_95 moved guid 6942019 (the
-- 2026_09_23_05 realm-map Teldrassil row) onto a single-record LootCollector pin at (-5161.31, -1617.48), a second
-- copy next to guid 6942018 at the realm's campsite spot. Remove the duplicate spawn.
DELETE FROM `gameobject`
WHERE `guid` = 6942019 AND `id` = 515519 AND `map` = 1
  AND `position_x` BETWEEN -5161.36 AND -5161.26
  AND `position_y` BETWEEN -1617.53 AND -1617.43;

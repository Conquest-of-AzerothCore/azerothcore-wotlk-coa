-- Worldforged Loded Ring (object 1345086), The Barrens (#14034): 2026_09_23_05 gave the ring two pickups, 6941471 at
-- the end of Boulder Lode Mine, where every archive records it, and 6941916 on the mountain above. Each spawn is a
-- separate claim, so one character could loot the ring twice. Remove the surface duplicate.
DELETE FROM `gameobject`
WHERE `guid` = 6941916 AND `id` = 1345086 AND `map` = 1
  AND `position_x` BETWEEN 1405.810 AND 1406.810
  AND `position_y` BETWEEN -3443.520 AND -3442.520;

-- Worldforged Stolen Crossroads Shipment (Grunt's Chain Leggings) (object 95832, guid 6941805), The Barrens (#14086):
-- 2026_09_23_05 moved it 16.5 yd onto a slope, where it hung over the ground. Restore the first-pass realm-dump spot
-- on flat ground (6901239).
UPDATE `gameobject` SET `position_x` = 863.278, `position_y` = -1347.240, `position_z` = 91.671
WHERE `guid` = 6941805 AND `id` = 95832 AND `map` = 1
  AND `position_x` BETWEEN 868.250 AND 868.350
  AND `position_y` BETWEEN -1331.550 AND -1331.450
  AND `position_z` BETWEEN 98.234 AND 98.244;

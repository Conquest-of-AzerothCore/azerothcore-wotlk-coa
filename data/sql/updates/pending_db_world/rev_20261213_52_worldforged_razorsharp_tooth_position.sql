-- Worldforged Razorsharp Tooth (Sharpened Raptor Tooth) (object 95723, guid 6941065), Stranglethorn Vale (#14226):
-- 2026_09_23_05 moved it 14.6 yd to the realm-map marker and kept the carcass height, about 0.5 yd above the sand.
-- Restore the first-pass realm-dump spot on the thresher carcass (6901146), seen 4 times in the catalogue.
UPDATE `gameobject` SET `position_x` = -13263.521, `position_y` = 762.231
WHERE `guid` = 6941065 AND `id` = 95723 AND `map` = 0
  AND `position_x` BETWEEN -13252.550 AND -13252.450
  AND `position_y` BETWEEN 752.550 AND 752.650
  AND `position_z` BETWEEN 3.895 AND 3.905;

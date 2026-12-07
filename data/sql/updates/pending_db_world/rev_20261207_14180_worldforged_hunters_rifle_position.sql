-- Worldforged Hunter's Rifle (object 515039, guid 6941199), Azurelode Mine camp, Hillsbrad (#14180): the realm-map
-- pin lies 8.2 yd from the realm sighting and the float-height pass dropped it to bare terrain. Restore first-pass
-- row 6900392 (2026_09_16_00, the sighting on the camp table).
UPDATE `gameobject` SET `position_x` = -1006.300, `position_y` = 50.404, `position_z` = 52.638
WHERE `guid` = 6941199 AND `id` = 515039 AND `map` = 0
  AND `position_x` BETWEEN -1007.85 AND -1007.75
  AND `position_y` BETWEEN 42.25 AND 42.35
  AND `position_z` BETWEEN 50.28 AND 50.30;

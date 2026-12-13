-- Worldforged Lost Ring (Sailor's Ring) (object 95512, guid 6940998), Helm's Bed Lake, Dun Morogh (#13946):
-- 2026_09_23_05 moved it 24.5 yd from the realm-dump spot to a community map pin. Restore the first-pass realm-dump
-- spot (6901032), 3.4 yd from the LootCollector pin.
UPDATE `gameobject` SET `position_x` = -5602.290, `position_y` = -2011.130
WHERE `guid` = 6940998 AND `id` = 95512 AND `map` = 0
  AND `position_x` BETWEEN -5590.750 AND -5590.650
  AND `position_y` BETWEEN -1989.550 AND -1989.450
  AND `position_z` BETWEEN 396.074 AND 396.084;

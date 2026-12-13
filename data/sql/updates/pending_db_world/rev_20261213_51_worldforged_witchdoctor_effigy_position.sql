-- Worldforged Witchdoctor Effigy (Mosh'Ogg Stave) (object 95728, guid 6940768), Stranglethorn Vale (#14208):
-- 2026_09_23_05 moved it 4.2 yd to the realm-map marker and kept its height, against the ruin block. Restore the
-- first-pass realm-dump spot (6901151), the catalogue sighting.
UPDATE `gameobject` SET `position_x` = -12485.883, `position_y` = -154.307
WHERE `guid` = 6940768 AND `id` = 95728 AND `map` = 0
  AND `position_x` BETWEEN -12486.750 AND -12486.650
  AND `position_y` BETWEEN -150.250 AND -150.150
  AND `position_z` BETWEEN 15.090 AND 15.100;

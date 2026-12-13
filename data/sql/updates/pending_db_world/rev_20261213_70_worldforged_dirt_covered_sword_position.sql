-- Worldforged Dirt Covered Sword (object 95820, guid 6940202), Westfall (#14888): rev_20261014_95 moved it 8.4 yd
-- from the graves onto the bare ground. Restore the realm-dump object row at the coffin (first pass 6901229).
UPDATE `gameobject` SET `position_x` = -11279.217, `position_y` = 1020.719, `position_z` = 95.322,
    `orientation` = 2.92758, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.99428, `rotation3` = 0.1068
WHERE `guid` = 6940202 AND `id` = 95820 AND `map` = 0
  AND `position_x` BETWEEN -11270.05 AND -11269.95
  AND `position_y` BETWEEN 1020.56 AND 1020.66
  AND `position_z` BETWEEN 94.09 AND 94.11;

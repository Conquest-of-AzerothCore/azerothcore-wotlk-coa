-- Stromgarde Worldforged pickups. Keep each existing spawn, script and loot table.
START TRANSACTION;

-- Rest the staff along the candlelit ledge in the crypt.
UPDATE `gameobject`
SET `position_x` = -1574.65, `position_y` = -1907.825, `position_z` = 48.629893, `orientation` = 0.23,
    `rotation0` = 0.001074026, `rotation1` = -0.009298146, `rotation2` = 0.114741662, `rotation3` = 0.993351268
WHERE `guid` = 6940218 AND `id` = 95840 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 1573.5) < 0.001 AND ABS(`position_y` + 1911.8) < 0.001
  AND ABS(`position_z` - 48.625) < 0.001 AND ABS(`orientation` - 2.19928) < 0.001;

-- Lean the buckler against the wardrobe next to the hearth.
UPDATE `gameobject`
SET `position_x` = -1550.586816, `position_y` = -1658.026265, `position_z` = 74.096942, `orientation` = 3.021568,
    `rotation0` = -0.520742015, `rotation1` = -0.378564409, `rotation2` = -0.725384883, `rotation3` = 0.243584717
WHERE `guid` = 6941170 AND `id` = 95839 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 1548.8) < 0.001 AND ABS(`position_y` + 1661.2) < 0.001
  AND ABS(`position_z` - 75.404) < 0.001 AND ABS(`orientation` - 1.24076) < 0.001;

-- Keep the stash at its recorded XY and follow the ground slope.
UPDATE `gameobject`
SET `position_x` = -1693, `position_y` = -1838, `position_z` = 81.856615, `orientation` = 4.23686,
    `rotation0` = 0.050891922, `rotation1` = 0.036349411, `rotation2` = -0.851940074, `rotation3` = 0.519891183
WHERE `guid` = 6940779 AND `id` = 95844 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 1693) < 0.001 AND ABS(`position_y` + 1838) < 0.001
  AND ABS(`position_z` - 81.07) < 0.001 AND ABS(`orientation` - 4.23686) < 0.001;

-- Lay the tome on the intact half of the sloping bench.
UPDATE `gameobject`
SET `position_x` = -1596.602318, `position_y` = -1834.451551, `position_z` = 69.32077, `orientation` = 2.115181,
    `rotation0` = 0.327088255, `rotation1` = 0.631481496, `rotation2` = 0.599597686, `rotation3` = 0.367051779
WHERE `guid` = 6941171 AND `id` = 95838 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 1596.5) < 0.001 AND ABS(`position_y` + 1833.7) < 0.001
  AND ABS(`position_z` - 69.347) < 0.001 AND ABS(`orientation` - 0.89954) < 0.001;

COMMIT;

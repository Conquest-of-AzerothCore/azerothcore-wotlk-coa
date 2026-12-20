-- Lay the Spare Bow on its side along the Charstone Keep ridge on CoA terrain.
-- Preserve the recorded Worldforged map coordinates and the pickup script.
UPDATE `gameobject`
SET `position_z` = 230.877772, `orientation` = 0,
    `rotation0` = 0.809096531, `rotation1` = 0.051034437, `rotation2` = -0.071054568, `rotation3` = 0.581127815
WHERE `guid` = 6940084 AND `id` = 254676 AND `map` = 0 AND `ScriptName` = 'worldforged_pickup'
  AND ABS(`position_x` + 7480.5) < 0.001 AND ABS(`position_y` + 2866.7) < 0.001
  AND ABS(`position_z` - 231.656) < 0.001 AND ABS(`orientation` - 1.1674) < 0.001;

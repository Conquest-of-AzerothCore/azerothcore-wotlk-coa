-- Dragonbreaker Konym, Battle at the Bridge. Face the approach from the center of the bridge (Azeroth 36,39, WMO 1171983).
UPDATE `creature`
SET `orientation` = 5.29543452
WHERE `guid` = 12829023 AND `id` = 255256 AND `map` = 0
  AND ABS(`position_x` + 3939.25) < 0.01 AND ABS(`position_y` + 2278.69) < 0.01
  AND ABS(`orientation` - 0.92000000) < 0.0001;

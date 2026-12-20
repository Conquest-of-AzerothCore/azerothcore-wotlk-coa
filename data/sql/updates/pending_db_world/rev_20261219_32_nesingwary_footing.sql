-- Nesingwary's Expedition. Keep the original positions and facings.
-- Jaquilina Dramet
UPDATE `creature`
SET `position_z` = 11.255
WHERE `guid` = 529 AND `id` = 2483 AND `map` = 0
  AND ABS(`position_x` + 11622.1) < 0.001 AND ABS(`position_y` + 60.6165) < 0.001
  AND ABS(`position_z` - 11.038) < 0.001;
-- Hemet Nesingwary Jr.
UPDATE `creature`
SET `position_z` = 11.2602
WHERE `guid` = 532 AND `id` = 715 AND `map` = 0
  AND ABS(`position_x` + 11646.3) < 0.001 AND ABS(`position_y` + 44.67) < 0.001
  AND ABS(`position_z` - 11.02) < 0.001;

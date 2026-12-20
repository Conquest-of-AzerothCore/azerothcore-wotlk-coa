-- Sir S. J. Erlgadin at Nesingwary's Expedition. The ground under the
-- center is 11.154 and slopes up to 11.165 at the forward boot.
UPDATE `creature`
SET `position_z` = 11.165
WHERE `guid` = 533 AND `id` = 718 AND `map` = 0
  AND ABS(`position_x` + 11617.4) < 0.001
  AND ABS(`position_y` + 48.0135) < 0.001
  AND ABS(`position_z` - 11.0552) < 0.001;

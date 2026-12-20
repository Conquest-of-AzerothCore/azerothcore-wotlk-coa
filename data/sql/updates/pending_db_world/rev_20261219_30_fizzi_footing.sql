-- Move Fizzi out of the ferns, onto the open ground by the rocket sign.
UPDATE `creature`
SET `position_x` = -7461.22, `position_y` = -1795.55, `position_z` = -270.124
WHERE `guid` = 12845001 AND `id` = 611000 AND `map` = 1
  AND ABS(`position_x` + 7459.8) < 0.001
  AND ABS(`position_y` + 1795) < 0.001
  AND ABS(`position_z` + 270.034) < 0.001;

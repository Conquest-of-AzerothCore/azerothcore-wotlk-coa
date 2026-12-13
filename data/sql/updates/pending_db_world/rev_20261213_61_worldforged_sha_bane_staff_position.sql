-- Worldforged Sha-Bane Staff (#14351): back to the realm spot where the recorded height meets the ground
UPDATE `gameobject` SET `position_x` = -10364.8, `position_y` = -2723.76
WHERE `guid` = 6941051 AND `id` = 254377 AND `map` = 0
  AND `position_x` BETWEEN -10364.5 AND -10363.5 AND `position_y` BETWEEN -2725.6 AND -2724.6
  AND ABS(`position_z` - 22.034) < 0.01;

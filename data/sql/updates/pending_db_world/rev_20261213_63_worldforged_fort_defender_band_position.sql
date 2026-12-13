-- Worldforged Fort Defender Band (#14370): back to the realm spot inside the outpost, beside the table
UPDATE `gameobject` SET `position_x` = 335.617, `position_y` = -4128.07
WHERE `guid` = 6940504 AND `id` = 95790 AND `map` = 0
  AND `position_x` BETWEEN 329.3 AND 330.3 AND `position_y` BETWEEN -4131.9 AND -4130.9
  AND ABS(`position_z` - 122.468) < 0.01;

-- Worldforged Flayer's Edge (#14364): the live weapon rack is not spawned; lay the sword on the ground at the realm spot
UPDATE `gameobject` SET `position_x` = -262.314, `position_y` = -3907.523, `position_z` = 215.862
WHERE `guid` = 6940484 AND `id` = 95910 AND `map` = 0
  AND `position_x` BETWEEN -266.0 AND -265.0 AND `position_y` BETWEEN -3909.8 AND -3908.8
  AND ABS(`position_z` - 216.982) < 0.01;

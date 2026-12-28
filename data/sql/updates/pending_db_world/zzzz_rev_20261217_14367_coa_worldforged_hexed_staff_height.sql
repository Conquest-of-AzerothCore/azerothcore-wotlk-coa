-- #14367: Raise Hexed Staff (254484) in Un'Goro so the lowest vertex of its centred item model rests on the terrain.
UPDATE `gameobject` SET `position_z` = -265.988
WHERE `guid` = 6941822 AND `id` = 254484 AND `map` = 1
  AND `position_x` BETWEEN -7856.0 AND -7855.9 AND `position_y` BETWEEN -1497.1 AND -1496.9
  AND `position_z` BETWEEN -266.12 AND -266.11;

-- Worldforged Carefully Folded Cloak (#14372): back onto the inn table at the realm spot
UPDATE `gameobject` SET `position_x` = 455.111, `position_y` = -3623.52, `position_z` = 120.626
WHERE `guid` = 6941113 AND `id` = 95898 AND `map` = 0
  AND `position_x` BETWEEN 464.8 AND 465.8 AND `position_y` BETWEEN -3616.0 AND -3615.0
  AND ABS(`position_z` - 118.683) < 0.01;

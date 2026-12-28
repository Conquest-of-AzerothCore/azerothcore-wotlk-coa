-- #14359: Raise Executioner's Axe (90492) in Gadgetzan so the lowest vertex of its centred item model rests on the terrain.
UPDATE `gameobject` SET `position_z` = 8.715
WHERE `guid` = 6941710 AND `id` = 90492 AND `map` = 1
  AND `position_x` BETWEEN -7182.9 AND -7182.7 AND `position_y` BETWEEN -3975.1 AND -3974.9
  AND `position_z` BETWEEN 8.43 AND 8.44;

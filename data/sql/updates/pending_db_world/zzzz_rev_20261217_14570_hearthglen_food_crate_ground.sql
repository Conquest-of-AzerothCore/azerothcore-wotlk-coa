-- #14570: the Hearthglen Food Crate (guid 45487) stood 0.6 yd above the flat ground; rest it on the terrain
UPDATE `gameobject` SET `position_z` = 145.746
WHERE `guid` = 45487 AND `id` = 153471 AND `map` = 0
    AND `position_x` BETWEEN 2833.17 AND 2833.19
    AND `position_y` BETWEEN -1430.74 AND -1430.72
    AND `position_z` BETWEEN 146.337 AND 146.357;

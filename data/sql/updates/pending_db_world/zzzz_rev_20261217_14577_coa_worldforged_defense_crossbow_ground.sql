-- #14577: the Defense Crossbow (guid 6941013) sank into the slope after #11963; rest its model on the ground
UPDATE `gameobject` SET `position_z` = 77.887
WHERE `guid` = 6941013 AND `id` = 90498 AND `map` = 0
    AND `position_x` BETWEEN 1669.65 AND 1669.75
    AND `position_y` BETWEEN -5156.35 AND -5156.25
    AND `position_z` BETWEEN 77.393 AND 77.413;

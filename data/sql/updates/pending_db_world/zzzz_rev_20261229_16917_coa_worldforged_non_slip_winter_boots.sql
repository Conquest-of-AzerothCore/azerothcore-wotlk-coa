-- #16917: Worldforged Gnomish Chest (96228, holds Non-Slip Winter Boots) was clipped into the wall and off the edge
-- at (7491.7, -4434, 671.092). It now stands on the platform with the other gnomish equipment.
UPDATE `gameobject` SET `position_x` = 7484.1336, `position_y` = -4420.6702, `position_z` = 679.0538,
    `orientation` = 2.6309, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.967574,
    `rotation3` = 0.252586
WHERE `guid` = 6941992 AND `id` = 96228 AND `map` = 1;

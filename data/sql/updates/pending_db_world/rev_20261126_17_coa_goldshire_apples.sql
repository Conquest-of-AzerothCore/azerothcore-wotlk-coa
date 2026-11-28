-- Goldshire Apples (2300549): eighteen spawns removed and two moved, set in game with World Edit
DELETE FROM `gameobject_addon` WHERE `guid` IN (7911080, 7911081, 7911085, 7911086, 7911087, 7911088, 7911089, 7911090, 7911091, 7911092, 7911093, 7911094, 7911097, 7911098, 7911099, 7911100, 7911101, 7911103);
DELETE FROM `gameobject` WHERE `id` = 2300549 AND `guid` IN (7911080, 7911081, 7911085, 7911086, 7911087, 7911088, 7911089, 7911090, 7911091, 7911092, 7911093, 7911094, 7911097, 7911098, 7911099, 7911100, 7911101, 7911103);

UPDATE `gameobject` SET `position_x` = -9443.835, `position_y` = -34.321, `position_z` = 61.291, `orientation` = 4.3204, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.831272, `rotation3` = 0.555866 WHERE `guid` = 12142146 AND `id` = 2300549;
UPDATE `gameobject` SET `position_x` = -9447.469, `position_y` = -45.375, `position_z` = 61.188, `orientation` = 4.2466, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.851213, `rotation3` = 0.52482 WHERE `guid` = 12142150 AND `id` = 2300549;

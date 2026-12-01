-- Twelve of the thirteen Baby Night Elf objects (2300526) near the Eyrie removed and the last one moved, in game
-- with World Edit
DELETE FROM `gameobject_addon` WHERE `guid` IN (7913050, 7913052, 7913053, 7913054, 7913055, 7913056, 7913057, 7913058,
    7913059, 7913060, 7913061, 7913062);
DELETE FROM `gameobject` WHERE `id` = 2300526 AND `guid` IN (7913050, 7913052, 7913053, 7913054, 7913055, 7913056,
    7913057, 7913058, 7913059, 7913060, 7913061, 7913062);

UPDATE `gameobject` SET `position_x` = 10825.79, `position_y` = 431.236, `position_z` = 1386.863, `orientation` = 1,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.479426, `rotation3` = 0.877583
WHERE `guid` = 7913051 AND `id` = 2300526;

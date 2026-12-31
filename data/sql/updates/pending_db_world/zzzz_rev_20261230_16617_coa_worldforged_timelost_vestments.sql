-- #16617: Worldforged Heavy Chest (96166, holds Timelost Vestments) was stuck in a steep slope at Morlos'Aran in
-- Felwood at (3836.6, -1635.9, 242.275). It now stands on the ground beside the night elf ruins.
UPDATE `gameobject` SET `position_x` = 3816.9289, `position_y` = -1619.0011, `position_z` = 223.0181,
    `orientation` = 4.8418, `rotation0` = -0.023428, `rotation1` = -0.115419, `rotation2` = -0.650763,
    `rotation3` = 0.750092
WHERE `guid` = 6942338 AND `id` = 96166 AND `map` = 1;

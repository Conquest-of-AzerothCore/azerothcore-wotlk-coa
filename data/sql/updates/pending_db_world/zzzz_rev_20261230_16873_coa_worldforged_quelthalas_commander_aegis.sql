-- #16873, #16561: Worldforged Quel'thalas Relic (90531, holds Quel'thalas Commander Aegis) lay partly in the floor of
-- Quel'Lithien Lodge in the Eastern Plaguelands at z 159.12. It now hangs on the lodge wall, 3.4 yd above the floor.
UPDATE `gameobject` SET `position_x` = 3330.3272, `position_y` = -4223.5613, `position_z` = 162.4854,
    `orientation` = 2.7863, `rotation0` = 0.608539, `rotation1` = -0.028372, `rotation2` = 0.788984,
    `rotation3` = 0.079872
WHERE `guid` = 6940920 AND `id` = 90531 AND `map` = 0;

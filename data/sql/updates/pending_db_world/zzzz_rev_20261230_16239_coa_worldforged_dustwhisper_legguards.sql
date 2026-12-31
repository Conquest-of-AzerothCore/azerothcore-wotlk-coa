-- #16239: Worldforged Disturbed Sand (515747, holds Dustwhisper Legguards) stood on top of the ground in Tanaris at z
-- 30.791 and looked like it floated. It now sits 0.4 yd in the ground.
UPDATE `gameobject` SET `position_x` = -8635, `position_y` = -2564, `position_z` = 30.382,
    `orientation` = 1.5223, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.689769,
    `rotation3` = 0.724029
WHERE `guid` = 6941668 AND `id` = 515747 AND `map` = 1;

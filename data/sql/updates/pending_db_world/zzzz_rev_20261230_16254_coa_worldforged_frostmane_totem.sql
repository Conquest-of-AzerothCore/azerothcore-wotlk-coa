-- #16254: Worldforged Frostmane Totem (95676) floated 0.2 yd above the cave floor in Dun Morogh at z 444.92. It now
-- stands on the floor.
UPDATE `gameobject` SET `position_x` = -5031.1328, `position_y` = -203.1, `position_z` = 444.7094,
    `orientation` = 1.2657, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.591453,
    `rotation3` = 0.80634
WHERE `guid` = 6940512 AND `id` = 95676 AND `map` = 0;

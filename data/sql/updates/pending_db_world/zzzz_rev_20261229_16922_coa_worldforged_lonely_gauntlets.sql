-- #16922: Worldforged Night Elf Crate (518566, holds Lonely Gauntlets) floated 0.7 yd above the barrow den floor
-- under Starfall Village at z 735.169. It now stands on the floor.
UPDATE `gameobject` SET `position_x` = 7097.1699, `position_y` = -3817.95, `position_z` = 734.4516,
    `orientation` = 3.4989, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.984087,
    `rotation3` = 0.177685
WHERE `guid` = 6941919 AND `id` = 518566 AND `map` = 1;

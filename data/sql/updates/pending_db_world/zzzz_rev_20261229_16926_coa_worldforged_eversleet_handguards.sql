-- #16926: Worldforged Dun Mandarr Crate (518579, holds Eversleet Handguards) floated 0.5 yd above the ground in
-- Winterspring at z 764.689. It now stands on the ground.
UPDATE `gameobject` SET `position_x` = 5693.2002, `position_y` = -4505, `position_z` = 764.1774,
    `orientation` = 2.6595, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.971085,
    `rotation3` = 0.238733
WHERE `guid` = 6941706 AND `id` = 518579 AND `map` = 1;

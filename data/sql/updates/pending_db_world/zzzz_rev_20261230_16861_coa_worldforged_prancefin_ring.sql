-- #16861: Worldforged Prancefin (735924, holds Prancefin Ring) stood twice in Un'Goro Crater. Remove spawn 6942039 at
-- (-8006.9, -1364.2, -273.17). Spawn 6942038 stood on the ground under its tree since #9271, because nobody could reach
-- it. Fizzi Rocketsprocket now lends a rocket pack to fetch the toy from the branches, so it stands on the plank at the
-- top of the tree again.
DELETE FROM `gameobject` WHERE `guid` = 6942039 AND `id` = 735924 AND `map` = 1;
UPDATE `gameobject` SET `position_x` = -7495.2656, `position_y` = -1808.3455, `position_z` = -189.60791,
    `orientation` = 4.088261, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.890053,
    `rotation3` = -0.455856
WHERE `guid` = 6942038 AND `id` = 735924 AND `map` = 1;

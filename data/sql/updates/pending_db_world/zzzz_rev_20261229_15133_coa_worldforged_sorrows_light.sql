-- #15133: Worldforged Lantern of Endless Sorrow (254366, holds Sorrow's Light) was 1 yd under the Swamp of Sorrows
-- terrain at z 17.87 and could not be looted. It now stands above the ground.
UPDATE `gameobject` SET `position_x` = -10309, `position_y` = -3961.8, `position_z` = 19.3927,
    `orientation` = 4.8101, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.671731,
    `rotation3` = 0.740795
WHERE `guid` = 6941116 AND `id` = 254366 AND `map` = 0;

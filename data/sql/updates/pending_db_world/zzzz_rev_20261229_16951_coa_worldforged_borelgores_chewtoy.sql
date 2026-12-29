-- #16951: Worldforged Chewed Knuckle (90612, holds Borelgore's Chewtoy) was 2.4 yd under the Eastern Plaguelands
-- terrain at z 75.024. It now lies on the ground.
UPDATE `gameobject` SET `position_x` = 2978.2, `position_y` = -4342.7998, `position_z` = 77.6328,
    `orientation` = 1.0912, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.518927,
    `rotation3` = 0.854819
WHERE `guid` = 6940170 AND `id` = 90612 AND `map` = 0;

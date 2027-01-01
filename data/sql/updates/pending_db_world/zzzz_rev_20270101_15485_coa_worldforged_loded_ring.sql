-- #15485: Worldforged Loded Ring (1345087) was shown 2.5 yd across and stood upright in the house at Light's Hope
-- Chapel. It is now 0.2 size and lies on the floor.
UPDATE `gameobject` SET `position_x` = 2230.3999, `position_y` = -5339.2998, `position_z` = 87.3272,
    `orientation` = 3.1416, `rotation0` = 0, `rotation1` = -0.708649, `rotation2` = 0,
    `rotation3` = 0.705561
WHERE `guid` = 6975012 AND `id` = 1345087 AND `map` = 0;
UPDATE `gameobject_template` SET `size` = 0.2 WHERE `entry` = 1345087;

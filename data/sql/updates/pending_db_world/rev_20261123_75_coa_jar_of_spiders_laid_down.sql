-- Jar of Spiders (3244513): jar-sized instead of player height, and the Teldrassil one laid on its side along the cave
-- floor's 13 degree slope so its open ends face sideways
UPDATE `gameobject_template` SET `size` = 0.06 WHERE `entry` = 3244513;
UPDATE `gameobject` SET `position_x` = 10941.766, `position_y` = 957.844, `position_z` = 1326.018, `orientation` = 0.112,
    `rotation0` = 0.487136, `rotation1` = 0.440773, `rotation2` = 0.600546, `rotation3` = 0.455809
WHERE `guid` = 6941886 AND `id` = 3244513;

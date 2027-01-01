-- #16854: Plaguebloom herb (176587, guid 201021) floated 1.6 yd above the ground in Plaguewood. It now stands on the
-- ground.
UPDATE `gameobject` SET `position_x` = 3082.9399, `position_y` = -3554.52, `position_z` = 131.5786,
    `orientation` = 0.9774, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.469471,
    `rotation3` = 0.882948
WHERE `guid` = 201021 AND `id` = 176587 AND `map` = 0;

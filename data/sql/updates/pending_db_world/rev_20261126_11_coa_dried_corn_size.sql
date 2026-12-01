-- Bundle of Dried Corn (515443): a fifth of its old size, one Teldrassil spawn removed and one moved, set in game with
-- World Edit
UPDATE `gameobject_template` SET `size` = 0.15 WHERE `entry` = 515443;

DELETE FROM `gameobject_addon` WHERE `guid` = 6941623;
DELETE FROM `gameobject` WHERE `guid` = 6941623 AND `id` = 515443;

UPDATE `gameobject` SET `position_x` = 10339.13, `position_y` = 1038.933, `position_z` = 1342.821, `orientation` = 0, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0, `rotation3` = 1 WHERE `guid` = 6941508 AND `id` = 515443;

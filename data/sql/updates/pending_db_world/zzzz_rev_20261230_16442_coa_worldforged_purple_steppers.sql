-- #16442: Worldforged Twilight Post Supplies (356432, holds Purple Steppers) floated 1.1 yd above the ground in
-- Silithus at (-6678.1, 1527.2, 8.183). It is back at its recorded position on the ground between the Twilight Post's
-- crates, 17 yd away.
UPDATE `gameobject` SET `position_x` = -6687.383, `position_y` = 1541.912, `position_z` = 8.183,
    `orientation` = 0.57755, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.284779,
    `rotation3` = 0.958593
WHERE `guid` = 6942047 AND `id` = 356432 AND `map` = 1;

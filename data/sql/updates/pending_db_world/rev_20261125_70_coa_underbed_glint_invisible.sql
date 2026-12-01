-- Underbed Glint (90550): the chest model clipped through the bed when it opened; use the invisible cube display the
-- realm's other worldforged pickups use (e.g. Baby Gorilla Bait 95715), and the spot set in game with World Edit.
UPDATE `gameobject_template` SET `displayId` = 980926 WHERE `entry` = 90550;
UPDATE `gameobject` SET `position_x` = 9892.447, `position_y` = 380.161, `position_z` = 1309.683, `orientation` = 3.3434, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.994914, `rotation3` = 0.100733 WHERE `guid` = 6942098 AND `id` = 90550;

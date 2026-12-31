-- #16212: Worldforged Stylish Racing Hat (515839) was clipped into the sand in Tanaris at (-7027.88, -3532.76, 10.5).
-- It is back at its recorded position on the crashed gnome race car, 19 yd away. It leans like the car, so that its
-- brim lies on the rim of the driver's box.
UPDATE `gameobject` SET `position_x` = -7045.01, `position_y` = -3541.22, `position_z` = 16.15,
    `orientation` = 6.2073, `rotation0` = -0.098401, `rotation1` = 0.181146, `rotation2` = -0.018055,
    `rotation3` = 0.978354
WHERE `guid` = 6942267 AND `id` = 515839 AND `map` = 1;

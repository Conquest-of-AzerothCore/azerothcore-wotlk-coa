-- #16207: Restore Silithid Bug Blaster (515534) to its recorded spot inside the hive, catalog sighting 6900480.
UPDATE `gameobject` SET `position_x` = -6505.910, `position_y` = -3235.180, `position_z` = -112.156
WHERE `guid` = 6942177 AND `id` = 515534 AND `map` = 1;

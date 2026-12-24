-- #16358: Restore Stormwitch Staff (95623) to its recorded spot beside the harpy nest, catalog sighting 6901071.
UPDATE `gameobject` SET `position_x` = 1109.938, `position_y` = -4657.516, `position_z` = 26.845
WHERE `guid` = 6942252 AND `id` = 95623 AND `map` = 1;

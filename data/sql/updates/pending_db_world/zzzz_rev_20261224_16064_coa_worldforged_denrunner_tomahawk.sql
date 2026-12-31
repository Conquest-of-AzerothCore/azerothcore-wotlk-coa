-- #16064: Raise Denrunner Tomahawk (96135) at the Woodpaw den to the terrain; it was 1.32 yd below it.
UPDATE `gameobject` SET `position_z` = 144.496
WHERE `guid` = 6941626 AND `id` = 96135 AND `map` = 1;

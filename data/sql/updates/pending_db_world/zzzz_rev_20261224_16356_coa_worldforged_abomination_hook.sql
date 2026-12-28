-- #16356: Raise Abomination Hook (9900041) east of Darrowmere Lake to the terrain; it was 1.07 yd below it.
UPDATE `gameobject` SET `position_z` = 59.929
WHERE `guid` = 6970047 AND `id` = 9900041 AND `map` = 0;

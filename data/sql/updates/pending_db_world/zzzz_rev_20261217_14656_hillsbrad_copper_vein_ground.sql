-- #14656: the Hillsbrad Fields Copper Vein (guid 202422) floated 2.2 yd above the re-sculpted field; ground it
UPDATE `gameobject` SET `position_z` = 101.246
WHERE `guid` = 202422 AND `id` = 1731 AND `map` = 0
    AND `position_x` BETWEEN -745.176 AND -745.156
    AND `position_y` BETWEEN 577.426 AND 577.446
    AND `position_z` BETWEEN 103.417 AND 103.437;

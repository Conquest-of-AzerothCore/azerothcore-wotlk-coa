-- #14656: the Hillsbrad Fields Copper Vein (guid 202422) floated 2.2 yd above the re-sculpted field; ground it
UPDATE `gameobject` SET `position_z` = 101.246
WHERE `guid` = 202422 AND `id` = 1731 AND `map` = 0 AND `position_z` BETWEEN 103.417 AND 103.437;

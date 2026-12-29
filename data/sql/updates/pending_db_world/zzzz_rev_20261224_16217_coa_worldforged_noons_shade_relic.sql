-- #16217: Lower Noon's Shade Relic (515836) in Tanaris to the floor; it floated 0.41 yd above it.
UPDATE `gameobject` SET `position_z` = 11.109
WHERE `guid` = 6941993 AND `id` = 515836 AND `map` = 1;

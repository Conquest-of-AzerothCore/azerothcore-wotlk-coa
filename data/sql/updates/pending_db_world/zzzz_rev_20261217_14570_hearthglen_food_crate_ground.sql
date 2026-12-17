-- #14570: the Hearthglen Food Crate (guid 45487) stood 0.6 yd above the flat ground; rest it on the terrain
UPDATE `gameobject` SET `position_z` = 145.746
WHERE `guid` = 45487 AND `id` = 153471 AND `map` = 0 AND `position_z` BETWEEN 146.337 AND 146.357;

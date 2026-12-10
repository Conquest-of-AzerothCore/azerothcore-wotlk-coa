-- Three Plant Bundles of Bathran's Hair (17282) in the Ruins of Ordil'Aran stood 0.6 to 1.0 yd under the ground, which
-- hid their quest sparkle. Each moves up to the ground height measured from the server map and the client ADT.
UPDATE `gameobject` SET `position_z` = 7.677 WHERE `guid` = 47995 AND `id` = 17282
  AND `position_z` BETWEEN 6.67 AND 6.68;
UPDATE `gameobject` SET `position_z` = 1.612 WHERE `guid` = 47998 AND `id` = 17282
  AND `position_z` BETWEEN 1.0 AND 1.01;
UPDATE `gameobject` SET `position_z` = 5.272 WHERE `guid` = 47999 AND `id` = 17282
  AND `position_z` BETWEEN 4.67 AND 4.68;

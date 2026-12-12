-- Worldforged Light of the Talondeep Path (object 1345085, guid 6941915), Stonetalon Mountains (#14001):
-- 2026_09_22_03 gave it the ADT terrain height (210.824) above the Talondeep Path tunnel and 2026_09_23_05 kept it,
-- so it stood on the mountain top about 129 yd above the tunnel. Move it to the 18-record loot pin on the tunnel
-- floor (floor 81.175 plus the 0.041 yd of the model below its origin).
UPDATE `gameobject` SET `position_x` = 1609.800, `position_y` = -615.200, `position_z` = 81.220
WHERE `guid` = 6941915 AND `id` = 1345085 AND `map` = 1
  AND `position_x` BETWEEN 1613.95 AND 1614.05
  AND `position_y` BETWEEN -611.85 AND -611.75
  AND `position_z` BETWEEN 210.82 AND 210.83;

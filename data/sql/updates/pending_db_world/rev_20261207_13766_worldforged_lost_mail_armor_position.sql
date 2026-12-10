-- Worldforged Lost Mail Armor (object 158307, guid 6941028), Searing Gorge (#13766): the realm-map pass moved the
-- pickup 2.6 yd onto a slope and kept its height, burying it under the terrain. Restore the x/y of first-pass row
-- 6900010 (2026_09_16_00, the realm dump spot), where that height stands on the ground.
UPDATE `gameobject` SET `position_x` = -6912.311, `position_y` = -1171.072
WHERE `guid` = 6941028 AND `id` = 158307 AND `map` = 0
  AND `position_x` BETWEEN -6914.65 AND -6914.55
  AND `position_y` BETWEEN -1172.45 AND -1172.35
  AND `position_z` BETWEEN 145.95 AND 145.96;

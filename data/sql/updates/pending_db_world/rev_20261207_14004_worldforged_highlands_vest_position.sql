-- Worldforged Highlands Vest (object 515517 Highlands Chest, guid 6941832), Thousand Needles (#14004): 2026_09_23_05
-- put it at a rounded map marker on the ADT terrain (23.429), the mountain slope above the Warmden cave, 18.7 yd from
-- the realm's own object. Restore first-pass realm-dump row 6900468 on the cave floor.
UPDATE `gameobject` SET `position_x` = -5183.520, `position_y` = -2797.560, `position_z` = -7.253,
    `rotation2` = 0.357766, `rotation3` = 0.933811
WHERE `guid` = 6941832 AND `id` = 515517 AND `map` = 1
  AND `position_x` BETWEEN -5198.35 AND -5198.25
  AND `position_y` BETWEEN -2809.05 AND -2808.95
  AND `position_z` BETWEEN 23.42 AND 23.43;

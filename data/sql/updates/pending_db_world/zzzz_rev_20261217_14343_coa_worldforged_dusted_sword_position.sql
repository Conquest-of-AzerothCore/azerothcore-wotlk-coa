-- #14343: Dusted Sword (gameobject 515400, guid 6941399), The Long Wash, Darkshore: 2026_09_23_05 put it on the
-- rounded realm-map pin (30, 48), 4.5 yd under water on a steep slope; restore the first-pass catalogue position
-- (row 6900425, 2026_09_16_00), which the realm dump confirms (z 6.934) on the ruined building floor
UPDATE `gameobject` SET `position_x` = 6244.696, `position_y` = 952.925, `position_z` = 6.934
WHERE `guid` = 6941399 AND `id` = 515400 AND `map` = 1
  AND `position_x` BETWEEN 6236.750 AND 6236.850 AND `position_y` BETWEEN 976.250 AND 976.350
  AND `position_z` BETWEEN -4.554 AND -4.454;

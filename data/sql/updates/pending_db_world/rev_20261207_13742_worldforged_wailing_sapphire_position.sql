-- Worldforged Wailing Sapphire Gem (object 90303, guid 6942394), Wailing Caverns entrance (#13742): the
-- recorded-heights pass gave the realm-map pin (-826.6, -2048.9) the height of the realm dump spot 5.1 yd away, so
-- the crystal floated above the cave face. Restore first-pass row 6900891 (2026_09_16_00, the realm dump spot).
UPDATE `gameobject` SET `position_x` = -824.438, `position_y` = -2044.291, `position_z` = 101.257
WHERE `guid` = 6942394 AND `id` = 90303 AND `map` = 1
  AND `position_x` BETWEEN -826.65 AND -826.55
  AND `position_y` BETWEEN -2048.95 AND -2048.85
  AND `position_z` BETWEEN 101.25 AND 101.26;

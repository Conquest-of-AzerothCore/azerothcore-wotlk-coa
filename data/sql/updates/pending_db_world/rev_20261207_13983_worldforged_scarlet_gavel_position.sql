-- Worldforged Scarlet Gavel (object 90502, guid 6940739), Tyr's Hand cathedral (#13983): the recorded-heights pass
-- gave the realm-map pin (1573.5, -5599.7) the altar height of the realm dump spot 10.9 yd away, so the gavel floated
-- above the nave floor. Restore first-pass row 6900965 (2026_09_16_00, the realm dump spot).
UPDATE `gameobject` SET `position_x` = 1569.189, `position_y` = -5609.766, `position_z` = 115.455
WHERE `guid` = 6940739 AND `id` = 90502 AND `map` = 0
  AND `position_x` BETWEEN 1573.45 AND 1573.55
  AND `position_y` BETWEEN -5599.75 AND -5599.65
  AND `position_z` BETWEEN 115.45 AND 115.46;

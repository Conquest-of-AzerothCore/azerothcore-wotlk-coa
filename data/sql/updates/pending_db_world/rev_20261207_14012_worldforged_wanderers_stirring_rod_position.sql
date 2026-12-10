-- Worldforged The Wanderer's Stirring Rod (object 254401, guid 6941223), Misty Reed Strand (#14012, #14645): the
-- open-world float-height pass set the terrain height under the Jade Dragon shrine (-1.0277), sinking the pickup.
-- Restore first-pass row 6900176 (2026_09_16_00, the realm dump spot on the shrine).
UPDATE `gameobject` SET `position_x` = -9651.380, `position_y` = -3854.580, `position_z` = 4.339
WHERE `guid` = 6941223 AND `id` = 254401 AND `map` = 0
  AND `position_x` BETWEEN -9650.65 AND -9650.55
  AND `position_y` BETWEEN -3854.45 AND -3854.35
  AND `position_z` BETWEEN -1.05 AND -1.00;

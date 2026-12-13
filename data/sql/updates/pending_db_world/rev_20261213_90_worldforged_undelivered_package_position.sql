-- Worldforged Undelivered Package (95796, guid 6941040), The Hinterlands (#15588): it floated 0.58 yd above the
-- terrain at the realm map marker. Restore the realm dump x/y (row 6901208), where its recorded z 8.255 is the ground.
UPDATE `gameobject` SET `position_x` = -347.879, `position_y` = -4600.48
WHERE `guid` = 6941040 AND `id` = 95796 AND `map` = 0
  AND `position_x` BETWEEN -355.95 AND -355.85
  AND `position_y` BETWEEN -4616.55 AND -4616.45
  AND `position_z` BETWEEN 8.205 AND 8.305;

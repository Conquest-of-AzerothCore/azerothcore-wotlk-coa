-- Worldforged Embrace of the Fifth (254318, guid 6940427), Ruins of Alterac (#15693): #12240 put its origin on the
-- basement floor, but the wand model hangs 0.149 yd below its origin and clipped into it. Raise it by that drop.
UPDATE `gameobject` SET `position_z` = 145.516
WHERE `guid` = 6940427 AND `id` = 254318 AND `map` = 0
  AND `position_x` BETWEEN 476.987 AND 477.087
  AND `position_y` BETWEEN -218.972 AND -218.872
  AND `position_z` BETWEEN 145.317 AND 145.417;

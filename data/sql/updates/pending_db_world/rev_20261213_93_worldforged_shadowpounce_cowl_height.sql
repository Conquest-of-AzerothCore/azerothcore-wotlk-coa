-- Worldforged Shadowpounce Cowl (95792, guid 6941058), Shaul'watha (#15598): #11362 put its origin on the floor, but
-- the helm model hangs 0.342 yd below its origin and was inside the stone. Raise it to floor 130.073 plus 0.342.
UPDATE `gameobject` SET `position_z` = 130.415
WHERE `guid` = 6941058 AND `id` = 95792 AND `map` = 0
  AND `position_x` BETWEEN 74.573 AND 74.673
  AND `position_y` BETWEEN -4380.1 AND -4380.0
  AND `position_z` BETWEEN 130.02 AND 130.12;

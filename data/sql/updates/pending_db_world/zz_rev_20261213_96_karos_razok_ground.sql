-- Karos Razok (2226, guid 17626), The Sepulcher (#15667): rev_20262511_03 hand-placed him at z 130.932, where the
-- terrain is 131.318, so he stood 0.39 yd in the ground. Set the terrain height at his spot.
UPDATE `creature` SET `position_z` = 131.318
WHERE `guid` = 17626 AND `id` = 2226 AND `map` = 0
  AND `position_x` BETWEEN 480.30 AND 480.32
  AND `position_y` BETWEEN 1533.24 AND 1533.26
  AND `position_z` BETWEEN 130.93 AND 130.94;

-- Worldforged Whisperwind Heirloom (object 515436, guid 6942419), Rut'theran Village (#14357): 2026_09_23_05 put it on
-- the realm-map marker Teldrassil (56.0, 91.0) on the terrain, 24 yd from the live sightings. Restore first-pass row
-- 6900443 (2026_09_16_00, atlas "Z observed"), the foot of the inn entrance.
UPDATE `gameobject` SET `position_x` = 8736.670, `position_y` = 986.457, `position_z` = 11.670,
    `orientation` = 5.16145, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.531922, `rotation3` = -0.846793
WHERE `guid` = 6942419 AND `id` = 515436 AND `map` = 1
  AND `position_x` BETWEEN 8742.45 AND 8742.55
  AND `position_y` BETWEEN 962.95 AND 963.05
  AND `position_z` BETWEEN 22.18 AND 22.20;

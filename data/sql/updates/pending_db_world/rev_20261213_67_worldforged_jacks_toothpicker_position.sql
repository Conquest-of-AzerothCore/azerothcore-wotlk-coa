-- Jack's Toothpicker (#14622): rev_20261014_95 moved spawn 6940664 15.3 yd off the fallen log to a LootCollector find
-- on open grass and kept the tilt authored for the log edge, so the hatchet stuck into the slope at an odd angle.
-- Restore the in-game authored spot (2026_09_24_20) on the same Elwynnlog02 that holds the live object (AscensionDB
-- catalogue, 11 sightings, 4.1 yd away).
UPDATE `gameobject`
SET `position_x` = -9782.960938, `position_y` = -1571.554688, `position_z` = 42.545628
WHERE `guid` = 6940664 AND `id` = 95694 AND `map` = 0
  AND `position_x` BETWEEN -9789.2 AND -9789.1
  AND `position_y` BETWEEN -1557.75 AND -1557.65
  AND `position_z` BETWEEN 40.62 AND 40.64
  AND `rotation2` BETWEEN -0.8268 AND -0.8267;

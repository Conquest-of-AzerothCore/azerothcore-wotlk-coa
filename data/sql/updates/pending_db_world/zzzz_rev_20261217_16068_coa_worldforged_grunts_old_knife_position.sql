-- Grunt's Old Knife pickup back to its first-pass and AscensionDB catalogue spot (4 sightings) (#16068)
UPDATE `gameobject`
SET `position_x` = -830.656, `position_y` = -4557.715, `position_z` = 50.078, `orientation` = 2.34266,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.921268, `rotation3` = 0.388928
WHERE `guid` = 6941806 AND `id` = 90606 AND `map` = 1
  AND `position_x` BETWEEN -835.5 AND -834.5 AND `position_y` BETWEEN -4553.6 AND -4552.6
  AND `position_z` BETWEEN 50.068 AND 50.088;

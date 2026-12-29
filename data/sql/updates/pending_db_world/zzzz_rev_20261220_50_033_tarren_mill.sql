-- Tarren Mill, Duskwood_Inn.wmo. Keep the quest, mailbox and holiday spawn IDs.
-- Dangerous! (567). The notice rests against the left porch pillar.
UPDATE `gameobject`
SET `position_x` = -13.569173, `position_y` = -921.212714, `position_z` = 57.021156, `orientation` = 2.46568,
    `rotation0` = 0.307152, `rotation1` = -0.107945, `rotation2` = 0.892035, `rotation3` = 0.313496
WHERE `guid` = 17154 AND `id` = 2008 AND `map` = 0
  AND `position_x` BETWEEN -15.408400 AND -15.404400
  AND `position_y` BETWEEN -919.598000 AND -919.594000
  AND `position_z` BETWEEN 56.268000 AND 56.272000
  AND `orientation` BETWEEN 2.567230 AND 2.571230;

-- Move the Midsummer ornament with the mailbox. Leave both alone if either was customized.
UPDATE `gameobject` AS `m`
INNER JOIN `gameobject` AS `f` ON `f`.`map` = `m`.`map`
SET `m`.`position_x` = -18.802333, `m`.`position_y` = -926.681099, `m`.`position_z` = 55.662633, `m`.`orientation` = 2.46568,
    `m`.`rotation0` = 0, `m`.`rotation1` = 0, `m`.`rotation2` = 0.943434, `m`.`rotation3` = 0.33156,
    `f`.`position_x` = -18.898698, `f`.`position_y` = -926.615955, `f`.`position_z` = 57.724233, `f`.`orientation` = 6.279228,
    `f`.`rotation0` = 0, `f`.`rotation1` = 0, `f`.`rotation2` = 0.001979, `f`.`rotation3` = -0.999998
WHERE `m`.`guid` = 17022 AND `m`.`id` = 143988 AND `m`.`map` = 0
  AND `m`.`position_x` BETWEEN -20.395500 AND -20.391500
  AND `m`.`position_y` BETWEEN -929.424000 AND -929.420000
  AND `m`.`position_z` BETWEEN 55.462700 AND 55.466700
  AND `m`.`orientation` BETWEEN 2.642170 AND 2.646170
  AND `f`.`guid` = 52652 AND `f`.`id` = 181388 AND `f`.`map` = 0
  AND `f`.`position_x` BETWEEN -20.501900 AND -20.497900
  AND `f`.`position_y` BETWEEN -929.377000 AND -929.373000
  AND `f`.`position_z` BETWEEN 57.524300 AND 57.528300
  AND `f`.`orientation` BETWEEN 0.172532 AND 0.176532;

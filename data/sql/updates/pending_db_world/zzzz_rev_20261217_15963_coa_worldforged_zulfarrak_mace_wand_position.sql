-- Sandfury Ritual Mace and Zazera's Wand leave their placeholder spots for the AscensionDB catalogue and
-- first-pass positions (4 sightings each) (#15963)
UPDATE `gameobject` SET `position_x` = -7211.2, `position_y` = -2978.26, `position_z` = 9.492, `orientation` = 5.49997,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.381674, `rotation3` = -0.924297
WHERE `guid` = 6970030 AND `id` = 515840 AND `map` = 1
  AND `position_x` BETWEEN -7209.62 AND -7209.60
  AND `position_y` BETWEEN -2967.20 AND -2967.18
  AND `position_z` BETWEEN 8.785 AND 8.805;
UPDATE `gameobject` SET `position_x` = -7193.62, `position_y` = -3004.7, `position_z` = 31.414, `orientation` = 5.2973,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.473222, `rotation3` = -0.880943
WHERE `guid` = 6970033 AND `id` = 254577 AND `map` = 1
  AND `position_x` BETWEEN -7209.01 AND -7208.99
  AND `position_y` BETWEEN -2978.47 AND -2978.45
  AND `position_z` BETWEEN 8.785 AND 8.805;

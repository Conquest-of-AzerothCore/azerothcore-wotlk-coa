-- From Plot to Plate (175030): seven more Kisswind Cow Milk bottles on the Dunshire tavern's shelves
DELETE FROM `gameobject` WHERE `guid` BETWEEN 9920800 AND 9920806 AND `id` = 2300643;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`ScriptName`,`VerifiedBuild`,`Comment`) VALUES
(9920800, 2300643, 0, 0, 0, 1, 1, -7777.083, 600.744, 140.245, 5.58001, 0, 0, 0.344388, -0.938827, 30, 100, 1, '', NULL, 'Kisswind Cow Milk, Dunshire tavern lower shelf'),
(9920801, 2300643, 0, 0, 0, 1, 1, -7776.943, 600.905, 140.247, 5.58001, 0, 0, 0.344388, -0.938827, 30, 100, 1, '', NULL, 'Kisswind Cow Milk, Dunshire tavern lower shelf'),
(9920802, 2300643, 0, 0, 0, 1, 1, -7776.767, 601.065, 140.249, 5.58001, 0, 0, 0.344388, -0.938827, 30, 100, 1, '', NULL, 'Kisswind Cow Milk, Dunshire tavern lower shelf'),
(9920803, 2300643, 0, 0, 0, 1, 1, -7778.257, 599.642, 141.438, 5.58001, 0, 0, 0.344388, -0.938827, 30, 100, 1, '', NULL, 'Kisswind Cow Milk, Dunshire tavern upper shelf'),
(9920804, 2300643, 0, 0, 0, 1, 1, -7778.034, 599.683, 141.439, 5.58001, 0, 0, 0.344388, -0.938827, 30, 100, 1, '', NULL, 'Kisswind Cow Milk, Dunshire tavern upper shelf'),
(9920805, 2300643, 0, 0, 0, 1, 1, -7778.056, 599.898, 141.435, 5.58001, 0, 0, 0.344388, -0.938827, 30, 100, 1, '', NULL, 'Kisswind Cow Milk, Dunshire tavern upper shelf'),
(9920806, 2300643, 0, 0, 0, 1, 1, -7777.747, 599.902, 141.438, 5.58001, 0, 0, 0.344388, -0.938827, 30, 100, 1, '', NULL, 'Kisswind Cow Milk, Dunshire tavern upper shelf');

-- Dunshire Guard: from a bush in Oldmist Forest to Dunshire
UPDATE `creature` SET `position_x` = -7825.4614, `position_y` = 539.9761, `position_z` = 136.43262, `orientation` = 4.095639, `Comment` = 'Dunshire Guard, south-west of Dunshire' WHERE `guid` = 9920421 AND `id` = 164124;

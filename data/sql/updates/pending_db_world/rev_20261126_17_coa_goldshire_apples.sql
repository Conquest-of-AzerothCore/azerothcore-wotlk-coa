-- Goldshire Apples (2300549): eighteen spawns removed and thirteen placed in the orchard, set in game with World Edit
DELETE FROM `gameobject_addon` WHERE `guid` IN (7911080, 7911081, 7911085, 7911086, 7911087, 7911088, 7911089, 7911090, 7911091, 7911092, 7911093, 7911094, 7911097, 7911098, 7911099, 7911100, 7911101, 7911103);
DELETE FROM `gameobject` WHERE `id` = 2300549 AND `guid` IN (7911080, 7911081, 7911085, 7911086, 7911087, 7911088, 7911089, 7911090, 7911091, 7911092, 7911093, 7911094, 7911097, 7911098, 7911099, 7911100, 7911101, 7911103);

DELETE FROM `gameobject` WHERE `id` = 2300549 AND `guid` BETWEEN 12142145 AND 12142157;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
    `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142145, 2300549, 0, 0, 0, 1, 1, -9442.58, -32.6616, 61.3779, 3.95914, 0, 0, 0.917608, -0.397487, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142146, 2300549, 0, 0, 0, 1, 1, -9443.83, -34.321, 61.291, 4.3204, 0, 0, -0.831272, 0.555866, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142147, 2300549, 0, 0, 0, 1, 1, -9449.03, -36.6067, 60.1577, 4.68565, 0, 0, 0.716496, -0.697591, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142148, 2300549, 0, 0, 0, 1, 1, -9444.66, -38.9423, 60.2242, 4.77205, 0, 0, 0.685703, -0.727881, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142149, 2300549, 0, 0, 0, 1, 1, -9446.29, -43.0704, 60.2172, 4.24662, 0, 0, 0.851209, -0.524827, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142150, 2300549, 0, 0, 0, 1, 1, -9447.47, -45.375, 61.188, 4.2466, 0, 0, -0.851213, 0.52482, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142151, 2300549, 0, 0, 0, 1, 1, -9441.31, -42.8124, 60.2344, 0.5474, 0, 0, 0.270296, 0.962777, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142152, 2300549, 0, 0, 0, 1, 1, -9439.56, -36.5367, 60.2331, 0.590597, 0, 0, 0.291025, 0.956715, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142153, 2300549, 0, 0, 0, 1, 1, -9447.76, -47.1503, 60.1999, 0.378538, 0, 0, 0.188141, 0.982142, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142154, 2300549, 0, 0, 0, 1, 1, -9447.07, -48.0617, 60.7846, 0.354975, 0, 0, 0.176557, 0.98429, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142155, 2300549, 0, 0, 0, 1, 1, -9446.87, -48.3763, 60.8024, 0.354975, 0, 0, 0.176557, 0.98429, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142156, 2300549, 0, 0, 0, 1, 1, -9447.85, -40.6575, 60.1888, 0.272509, 0, 0, 0.135833, 0.990732, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit'),
(12142157, 2300549, 0, 0, 0, 1, 1, -9441.84, -26.1005, 60.1408, 5.65013, 0, 0, 0.311269, -0.950322, 300, 0, 1, '', 0, 'CoA Goldshire: Apple, orchard, placed in game with World Edit');

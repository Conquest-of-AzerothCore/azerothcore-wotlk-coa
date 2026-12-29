-- Finding the Good Meat (1660014) needs five corpses: five Fallen Aspirants (2300512) back in the Moonlit Ossuary,
-- three of them along the upper hall, which had none left
DELETE FROM `gameobject` WHERE `guid` IN (15390043, 15390044, 15390045, 15390046, 15390047);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
    `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`,
    `Comment`) VALUES
(15390043, 2300512, 1, 1, 1, 10667.9305, 437.5289, 1394.6857, 5.236, 0, 0, 0.499995, -0.866028, 60, 100, 1, ''),
(15390044, 2300512, 1, 1, 1, 10634.2505, 426.4315, 1391.9764, 1.0472, 0, 0, 0.500001, 0.866025, 60, 100, 1, ''),
(15390045, 2300512, 1, 1, 1, 10624.6246, 425.0829, 1389.9089, 5.4105, 0, 0, 0.422628, -0.906303, 60, 100, 1, ''),
(15390046, 2300512, 1, 1, 1, 10619.044, 417.2319, 1380.4488, 2.7925, 0, 0, 0.984805, 0.173661, 60, 100, 1, ''),
(15390047, 2300512, 1, 1, 1, 10588.5225, 416.9545, 1388.5758, 4.1015, 0, 0, 0.887016, -0.461738, 60, 100, 1, '');

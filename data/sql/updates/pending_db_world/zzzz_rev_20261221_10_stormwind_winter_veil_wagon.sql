DELETE FROM `gameobject` WHERE `guid` IN (15390012, 15390013, 15390028, 15390029);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(15390012, 178666, 0, 1, 1, -8804.5889, 641.0972, 94.5011, 2.0432, 0.017031, -0.010423, 0.852769, 0.521906, 300, 100, 1, ''),
(15390013, 178438, 0, 1, 1, -8805.4517, 643.3722, 97.7162, 2.0469, 0.000000, 0.000000, 0.853902, 0.520434, 300, 100, 1, ''),
(15390028, 178438, 0, 1, 1, -8808.2523, 638.6637, 97.0112, 3.6214, 0.000000, 0.000000, -0.971364, 0.237598, 300, 100, 1, ''),
(15390029, 178437, 0, 1, 1, -8802.4061, 637.6010, 98.6156, 5.1664, 0.000000, 0.000000, -0.529818, 0.848111, 300, 100, 1, '');

DELETE FROM `game_event_gameobject` WHERE `guid` IN (15390012, 15390013, 15390028, 15390029);
INSERT INTO `game_event_gameobject` (`eventEntry`, `guid`) VALUES
(2, 15390012),
(2, 15390013),
(2, 15390028),
(2, 15390029);

UPDATE `gameobject` SET `position_x` = -8808.3087, `position_y` = 645.3001, `position_z` = 94.6400, `orientation` = 4.0317, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.902585, `rotation3` = 0.430512 WHERE `guid` = 40928;
UPDATE `gameobject` SET `position_x` = -8808.8287, `position_y` = 646.3800, `position_z` = 94.6630, `orientation` = 3.8746, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.933580, `rotation3` = 0.358368 WHERE `guid` = 40927;
UPDATE `gameobject` SET `position_x` = -8808.8640, `position_y` = 644.1806, `position_z` = 94.7082, `orientation` = 2.9496, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.995396, `rotation3` = 0.095851 WHERE `guid` = 41520;
UPDATE `gameobject` SET `position_x` = -8807.5750, `position_y` = 644.1733, `position_z` = 94.6210, `orientation` = 3.5605, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.978148, `rotation3` = 0.207912 WHERE `guid` = 40925;
UPDATE `gameobject` SET `position_x` = -8808.2717, `position_y` = 642.8686, `position_z` = 95.1106, `orientation` = 4.1888, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.866025, `rotation3` = 0.500001 WHERE `guid` = 40929;
UPDATE `gameobject` SET `position_x` = -8805.1602, `position_y` = 639.9650, `position_z` = 94.4727, `orientation` = 1.0821, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.515038, `rotation3` = 0.857167 WHERE `guid` = 41519;
UPDATE `gameobject` SET `position_x` = -8803.5703, `position_y` = 636.5410, `position_z` = 94.4242, `orientation` = 4.4855, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.782608, `rotation3` = 0.622515 WHERE `guid` = 40936;
UPDATE `gameobject` SET `position_x` = -8802.8604, `position_y` = 637.1900, `position_z` = 94.3985, `orientation` = 3.5256, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.981627, `rotation3` = 0.190812 WHERE `guid` = 40932;
UPDATE `gameobject` SET `position_x` = -8807.9399, `position_y` = 637.9420, `position_z` = 94.4940, `orientation` = 2.8972, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.992546, `rotation3` = 0.121870 WHERE `guid` = 41666;
UPDATE `gameobject` SET `position_x` = -8802.5510, `position_y` = 644.5720, `position_z` = 94.2849, `orientation` = 0.9250, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.446198, `rotation3` = 0.894934 WHERE `guid` = 41664;

UPDATE `creature` SET `position_x` = -8809.1123, `position_y` = 641.3066, `position_z` = 94.5810, `orientation` = 3.3161 WHERE `guid` = 86166;
UPDATE `creature` SET `position_x` = -8807.7598, `position_y` = 636.6945, `position_z` = 94.5460, `orientation` = 3.5430 WHERE `guid` = 86167;

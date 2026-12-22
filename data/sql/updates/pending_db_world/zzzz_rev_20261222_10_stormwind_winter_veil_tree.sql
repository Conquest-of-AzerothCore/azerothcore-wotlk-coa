DELETE FROM `gameobject` WHERE `guid` IN (15390030, 15390031);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(15390030, 178425, 0, 1, 1, -8836.6533, 635.6444, 94.6908, 2.4850, 0.000000, 0.000000, 0.946594, 0.322429, 300, 100, 1, ''),
(15390031, 180743, 0, 1, 1, -8838.5928, 634.8940, 95.0600, 1.5150, 0.000000, 0.000000, 0.687108, 0.726555, 300, 100, 1, '');

DELETE FROM `game_event_gameobject` WHERE `guid` IN (15390030, 15390031);
INSERT INTO `game_event_gameobject` (`eventEntry`, `guid`) VALUES
(2, 15390030),
(2, 15390031);

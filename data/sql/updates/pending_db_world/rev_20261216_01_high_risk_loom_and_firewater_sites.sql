START TRANSACTION;

UPDATE `gameobject` SET `position_x` = 4930.857, `position_y` = -6955.314, `position_z` = 133.889, `orientation` = 3.033, `rotation0` = -0.730143, `rotation1` = 0.038693, `rotation2` = 0.681126, `rotation3` = 0.038227 WHERE `guid` = 12101009 AND `id` = 395797;

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12101110 AND 12101118;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101110, 395797, 1, 618, 0, 1, 1, 6357.268, -3947.370, 686.581, 2.788, -0.719785, 0.128641, 0.671601, 0.119634, 120, 100, 1, '', 0, 'Moonwoven Loom (High-Risk refinery)'),
(12101111, 395797, 1, 618, 0, 1, 1, 6619.614, -3824.591, 655.099, 4.297, 0.612664, 0.399103, -0.571380, 0.372673, 120, 100, 1, '', 0, 'Moonwoven Loom (High-Risk refinery)'),
(12101112, 395797, 1, 618, 0, 1, 1, 6624.689, -4081.743, 663.254, 1.906, -0.596747, 0.422492, 0.555547, 0.395931, 120, 100, 1, '', 0, 'Moonwoven Loom (High-Risk refinery)'),
(12101113, 395797, 1, 618, 0, 1, 1, 6418.588, -4314.199, 667.147, 0.809, -0.287715, 0.672205, 0.268785, 0.626989, 120, 100, 1, '', 0, 'Moonwoven Loom (High-Risk refinery)'),
(12101114, 395797, 1, 16, 0, 1, 1, 4639.158, -6780.843, 216.011, 2.829, -0.722459, 0.112513, 0.673742, 0.107081, 120, 100, 1, '', 0, 'Moonwoven Loom (High-Risk refinery)'),
(12101115, 395797, 1, 16, 0, 1, 1, 4307.493, -6856.538, 120.906, 6.057, 0.081219, 0.726642, -0.077895, 0.677736, 120, 100, 1, '', 0, 'Moonwoven Loom (High-Risk refinery)'),
(12101116, 395797, 1, 16, 0, 1, 1, 4607.692, -7165.480, 123.207, 1.562, -0.514562, 0.519485, 0.480344, 0.484386, 120, 100, 1, '', 0, 'Moonwoven Loom (High-Risk refinery)'),
(12101117, 395934, 1, 618, 0, 1, 1, 6836.310, -2524.607, 558.467, 3.182122, 0, 0, 0.999795, -0.020263, 120, 100, 1, '', 0, 'Pot of Firewater (High-Risk refinery)'),
(12101118, 395934, 1, 618, 0, 1, 1, 6865.796, -5018.467, 692.486, 0, 0, 0, 0, 1, 120, 100, 1, '', 0, 'Pot of Firewater (High-Risk refinery)');

DELETE FROM `creature` WHERE `guid` IN (12101110, 12101111);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12101110, 997440, 1, 618, 0, 1, 1, 0, 6831.310, -2524.607, 558.368, 0, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Winterfall Brewer (High-Risk elite)'),
(12101111, 997440, 1, 618, 0, 1, 1, 0, 6870.201, -5020.832, 692.491, 2.649, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Winterfall Brewer (High-Risk elite)');

COMMIT;

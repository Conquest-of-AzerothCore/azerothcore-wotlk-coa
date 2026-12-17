START TRANSACTION;

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12101159 AND 12101162;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`,
    `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`,
    `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101159, 395715, 0, 28, 0, 1, 1, 1439.725, -1935.999, 60.350, 0.748711, 0, 0, 0.365673, 0.930743, 120, 100, 1,
    '', 0, 'Altar of Bones (High-Risk refinery)'),
(12101160, 395715, 0, 28, 0, 1, 1, 1754.039, -2334.486, 59.808, 2.369068, 0, 0, 0.926324, 0.376729, 120, 100, 1,
    '', 0, 'Altar of Bones (High-Risk refinery)'),
(12101161, 395715, 0, 28, 0, 1, 1, 1916.332, -1640.077, 60.410, 2.252813, 0, 0, 0.902873, 0.429907, 120, 100, 1,
    '', 0, 'Altar of Bones (High-Risk refinery)'),
(12101162, 395715, 0, 28, 0, 1, 1, 1791.288, -1251.837, 59.842, 2.292416, 0, 0, 0.911208, 0.411946, 120, 100, 1,
    '', 0, 'Altar of Bones (High-Risk refinery)');

DELETE FROM `creature` WHERE `guid` BETWEEN 12101159 AND 12101162;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12101159, 918550, 0, 28, 0, 1, 1, 0, 1443.754, -1932.255, 60.320, 3.890304, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Dark Enchantress (High-Risk elite)'),
(12101160, 918550, 0, 28, 0, 1, 1, 0, 1750.100, -2330.647, 59.780, 5.510661, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Dark Enchantress (High-Risk elite)'),
(12101161, 918550, 0, 28, 0, 1, 1, 0, 1912.865, -1635.807, 60.370, 5.394406, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Dark Enchantress (High-Risk elite)'),
(12101162, 918550, 0, 28, 0, 1, 1, 0, 1788.348, -1249.714, 59.825, 5.563287, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Dark Enchantress (High-Risk elite)');

COMMIT;

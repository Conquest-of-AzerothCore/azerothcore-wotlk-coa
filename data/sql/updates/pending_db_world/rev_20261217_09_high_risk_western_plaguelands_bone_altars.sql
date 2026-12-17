START TRANSACTION;

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12101159 AND 12101162;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`,
    `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`,
    `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101159, 395715, 0, 28, 0, 1, 1, 1439.725, -1935.999, 60.350, 0.748711, 0, 0, 0.365673, 0.930743, 120, 100, 1,
    '', 0, 'Altar of Bones (High-Risk refinery)'),
(12101160, 395715, 0, 28, 0, 1, 1, 1754.300, -2337.450, 59.830, 5.159800, 0, 0, 0.532620, -0.846355, 120, 100, 1,
    '', 0, 'Altar of Bones (High-Risk refinery)'),
(12101161, 395715, 0, 28, 0, 1, 1, 1916.332, -1640.077, 60.410, 2.252813, 0, 0, 0.902873, 0.429907, 120, 100, 1,
    '', 0, 'Altar of Bones (High-Risk refinery)'),
(12101162, 395715, 0, 28, 0, 1, 1, 1754.164, -1234.803, 59.610, 1.499301, 0, 0, 0.681383, 0.731927, 120, 100, 1,
    '', 0, 'Altar of Bones (High-Risk refinery)');

DELETE FROM `creature` WHERE `guid` BETWEEN 12101159 AND 12101162;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12101159, 918550, 0, 28, 0, 1, 1, 0, 1443.754, -1932.255, 60.320, 0.748711, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Dark Enchantress (High-Risk elite)'),
(12101160, 918550, 0, 28, 0, 1, 1, 0, 1756.247, -2341.507, 59.860, 5.159800, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Dark Enchantress (High-Risk elite)'),
(12101161, 918550, 0, 28, 0, 1, 1, 0, 1912.865, -1635.807, 60.370, 2.252813, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Dark Enchantress (High-Risk elite)'),
(12101162, 918550, 0, 28, 0, 1, 1, 0, 1754.557, -1229.317, 59.620, 1.499301, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Dark Enchantress (High-Risk elite)');

COMMIT;

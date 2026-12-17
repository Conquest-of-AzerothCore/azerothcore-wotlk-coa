START TRANSACTION;

UPDATE `gameobject` SET `position_x` = -11356.500, `position_y` = -3487.100, `position_z` = 48.800,
    `orientation` = 2.4, `rotation2` = 0.932039, `rotation3` = 0.362358 WHERE `guid` IN (12101013, 12101101);
UPDATE `gameobject` SET `position_x` = 3857.979, `position_y` = -7172.116, `position_z` = 24.030,
    `orientation` = 5.875916, `rotation2` = 0.20223, `rotation3` = -0.979338 WHERE `guid` = 12101006;
UPDATE `gameobject` SET `position_x` = 5952.319, `position_y` = -4626.054, `position_z` = 718.030,
    `orientation` = 0.8388, `rotation2` = 0.407213, `rotation3` = 0.913333 WHERE `guid` IN (12101007, 12101102);
UPDATE `gameobject` SET `position_x` = -6538.410, `position_y` = 1765.981, `position_z` = 4.867,
    `orientation` = 2.730401, `rotation2` = 0.97894, `rotation3` = 0.20415 WHERE `guid` = 12101008;
UPDATE `gameobject` SET `position_x` = -7880.686, `position_y` = -2681.524, `position_z` = 251.070,
    `orientation` = 2.228964, `rotation2` = 0.897683, `rotation3` = 0.440643 WHERE `guid` = 12101002;
UPDATE `gameobject` SET `position_x` = 6326.311, `position_y` = -2540.991, `position_z` = 533.677,
    `orientation` = 3.943837, `rotation2` = 0.920623, `rotation3` = -0.390452 WHERE `guid` = 12101015;
UPDATE `gameobject` SET `position_x` = 2854.500, `position_y` = -5416.300, `position_z` = 168.620,
    `orientation` = 0, `rotation2` = 0.0, `rotation3` = 1.0 WHERE `guid` = 12101001;
UPDATE `gameobject` SET `position_x` = -7419.900, `position_y` = 1827.600, `position_z` = -34.510,
    `orientation` = 4.712389, `rotation2` = 0.707107, `rotation3` = -0.707107 WHERE `guid` = 12101011;
UPDATE `gameobject` SET `position_x` = 1669.220, `position_y` = -2363.609, `position_z` = 66.413,
    `orientation` = 5.494531, `rotation2` = 0.384187, `rotation3` = -0.923255 WHERE `guid` = 12101005;
UPDATE `gameobject` SET `position_z` = 60.060 WHERE `guid` = 12101012;

UPDATE `creature` SET `position_x` = -11360.187, `position_y` = -3483.723, `position_z` = 48.760,
    `orientation` = 2.4 WHERE `guid` = 12101006;
UPDATE `creature` SET `position_x` = 3864.150, `position_y` = -7168.800, `position_z` = 22.360,
    `orientation` = 5.875916 WHERE `guid` = 12101003;
UPDATE `creature` SET `position_x` = 3859.800, `position_y` = -7178.870, `position_z` = 22.240,
    `orientation` = 5.875916 WHERE `guid` = 12101004;
UPDATE `creature` SET `position_x` = 2860.000, `position_y` = -5416.300, `position_z` = 167.500,
    `orientation` = 0 WHERE `guid` = 12101001;
UPDATE `creature` SET `position_x` = 1673.000, `position_y` = -2362.500, `position_z` = 66.400,
    `orientation` = 5.497787 WHERE `guid` = 12101002;
UPDATE `creature` SET `position_z` = -34.570 WHERE `guid` = 12101009;
UPDATE `creature` SET `position_z` = -34.150 WHERE `guid` = 12101012;
UPDATE `creature` SET `position_z` = -34.950 WHERE `guid` = 12101013;

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12101141 AND 12101155;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`,
    `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`,
    `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101141, 395754, 0, 4, 0, 1, 1, -11904.760, -3062.265, 21.483, 0.708005, 0, 0, 0.346655, 0.937993, 120, 100, 1,
    '', 0, 'Hellish Altar (High-Risk refinery)'),
(12101142, 395754, 0, 4, 0, 1, 1, -11859.276, -3339.825, 9.561, 0.012927, 0, 0, 0.006463, 0.999979, 120, 100, 1,
    '', 0, 'Hellish Altar (High-Risk refinery)'),
(12101143, 395754, 0, 4, 0, 1, 1, -11302.514, -2604.851, 89.651, 1.170936, 0, 0, 0.552589, 0.833454, 120, 100, 1,
    '', 0, 'Hellish Altar (High-Risk refinery)'),
(12101144, 395754, 0, 4, 0, 1, 1, -11533.069, -2684.656, 8.259, 5.604974, 0, 0, 0.332644, -0.943053, 120, 100, 1,
    '', 0, 'Hellish Altar (High-Risk refinery)'),
(12101145, 255024, 0, 4, 0, 1, 1, -11904.760, -3062.265, 21.483, 0.708005, 0, 0, 0.346655, 0.937993, 120, 100, 1,
    '', 0, 'Hellish Altar Prop (High-Risk refinery)'),
(12101146, 255024, 0, 4, 0, 1, 1, -11859.276, -3339.825, 9.561, 0.012927, 0, 0, 0.006463, 0.999979, 120, 100, 1,
    '', 0, 'Hellish Altar Prop (High-Risk refinery)'),
(12101147, 255024, 0, 4, 0, 1, 1, -11302.514, -2604.851, 89.651, 1.170936, 0, 0, 0.552589, 0.833454, 120, 100, 1,
    '', 0, 'Hellish Altar Prop (High-Risk refinery)'),
(12101148, 255024, 0, 4, 0, 1, 1, -11533.069, -2684.656, 8.259, 5.604974, 0, 0, 0.332644, -0.943053, 120, 100, 1,
    '', 0, 'Hellish Altar Prop (High-Risk refinery)'),
(12101149, 395721, 0, 139, 0, 1, 1, 1847.474, -5194.981, 112.971, 3.367693, 0, 0, 0.993617, -0.11281, 120, 100, 1,
    '', 0, 'Blessed Skinning Table (High-Risk refinery)'),
(12101150, 395828, 0, 46, 0, 1, 1, -7750.150, -2058.895, 133.440, 4.599213, 0, 0, 0.745967, -0.665983, 120, 100, 1,
    '', 0, 'Thaurissan War Forge (High-Risk refinery)'),
(12101151, 395804, 0, 46, 0, 1, 1, -7857.624, -1803.336, 113.865, 3.642697, 0, 0, 0.968776, -0.247939, 300, 100, 1,
    '', 0, 'Lava Bloom (High-Risk refinery)'),
(12101152, 395804, 0, 46, 0, 1, 1, -7719.913, -2143.414, 130.351, 3.980418, 0, 0, 0.913328, -0.407224, 300, 100, 1,
    '', 0, 'Lava Bloom (High-Risk refinery)'),
(12101153, 395804, 0, 46, 0, 1, 1, -7824.282, -2026.347, 134.242, 5.837786, 0, 0, 0.220863, -0.975305, 300, 100, 1,
    '', 0, 'Lava Bloom (High-Risk refinery)'),
(12101154, 395804, 0, 46, 0, 1, 1, -7529.212, -2123.268, 131.128, 4.585074, 0, 0, 0.750657, -0.660692, 300, 100, 1,
    '', 0, 'Lava Bloom (High-Risk refinery)'),
(12101155, 395843, 0, 139, 0, 1, 1, 2906.613, -3924.306, 111.362, 4.900088, 0, 0, 0.637731, -0.770259, 300, 100, 1,
    '', 0, 'Ravenous Scourgethorn (High-Risk refinery)');

DELETE FROM `creature` WHERE `guid` BETWEEN 12101141 AND 12101144;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12101141, 911882, 0, 4, 0, 1, 1, 0, -11900.962, -3059.013, 21.480, 0.708005, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Hell-Touched Warlock (High-Risk elite)'),
(12101142, 911882, 0, 4, 0, 1, 1, 0, -11854.276, -3339.760, 9.560, 0.012927, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Hell-Touched Warlock (High-Risk elite)'),
(12101143, 911882, 0, 4, 0, 1, 1, 0, -11300.298, -2599.753, 89.650, 1.151355, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Hell-Touched Warlock (High-Risk elite)'),
(12101144, 911882, 0, 4, 0, 1, 1, 0, -11529.176, -2687.793, 8.230, 5.604974, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Hell-Touched Warlock (High-Risk elite)');

COMMIT;

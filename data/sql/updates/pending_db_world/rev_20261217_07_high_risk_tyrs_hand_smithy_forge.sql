START TRANSACTION;

DELETE FROM `gameobject` WHERE `guid` = 12101158;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`,
    `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`,
    `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101158, 395676, 0, 139, 0, 1, 1, 1552.334, -5384.352, 80.030, 4.035542, 0, 0, 0.901759, -0.432239, 120, 100, 1,
    '', 0, 'Blessed Forge (High-Risk refinery)');

COMMIT;

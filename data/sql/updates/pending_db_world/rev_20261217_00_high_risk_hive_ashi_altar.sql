START TRANSACTION;

DELETE FROM `gameobject` WHERE `guid` = 12101156;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`,
    `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`,
    `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101156, 395763, 1, 1377, 0, 1, 1, -6256.703, 1155.045, -25.556, 5.226518, 0, 0, 0.504095, -0.863648, 120, 100, 1,
    '', 0, 'Unearthed Ancient Altar (High-Risk refinery)');

UPDATE `creature` SET `position_z` = -25.430, `orientation` = 5.226518 WHERE `guid` = 12101008;
UPDATE `creature` SET `position_z` = -24.700, `orientation` = 5.226518 WHERE `guid` = 12101010;
UPDATE `creature` SET `position_x` = -6262.300, `position_z` = -25.750,
    `orientation` = 5.226518 WHERE `guid` = 12101011;

COMMIT;

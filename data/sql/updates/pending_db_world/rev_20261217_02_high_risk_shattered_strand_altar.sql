START TRANSACTION;

DELETE FROM `gameobject` WHERE `guid` = 12101157;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`,
    `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`,
    `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101157, 395912, 1, 16, 0, 1, 1, 4113.640, -6932.922, 1.648, 6.279598, 0, 0, 0.001794, -0.999998, 120, 100, 1,
    '', 0, 'Altar of the Sea God (High-Risk refinery)');

DELETE FROM `creature` WHERE `guid` IN (12101157, 12101158);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12101157, 918578, 1, 16, 0, 1, 1, 0, 4113.640, -6927.922, 1.539, 4.712389, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Chosen of Arkkoran (High-Risk elite)'),
(12101158, 918578, 1, 16, 0, 1, 1, 0, 4113.640, -6937.922, 1.713, 1.570796, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Chosen of Arkkoran (High-Risk elite)');

COMMIT;

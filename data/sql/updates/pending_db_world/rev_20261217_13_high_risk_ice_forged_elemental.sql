START TRANSACTION;

UPDATE `creature_template` SET `minlevel` = 56, `maxlevel` = 56, `faction` = 14, `unit_class` = 8,
    `BaseAttackTime` = 2000, `RangeAttackTime` = 2000 WHERE `entry` = 918690;

DELETE FROM `creature` WHERE `guid` = 12101165;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12101165, 918690, 1, 618, 0, 1, 1, 0, 6332.899, -2543.914, 533.160, 2.632271, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Ice-Forged Elemental (High-Risk elite)');

COMMIT;

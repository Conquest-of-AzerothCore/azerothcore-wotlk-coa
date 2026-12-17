START TRANSACTION;

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 918588;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 918588 AND `source_type` = 0 AND `id` BETWEEN 0 AND 1 AND `link` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(918588, 0, 0, 0, 0, 0, 100, 0, 0, 0, 2200, 2200, 0, 0, 11, 993094, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Highborne Tailor - In Combat - Cast \'Lunarfire\''),
(918588, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Highborne Tailor - On Death - Say Line 0');

DELETE FROM `creature_text` WHERE `CreatureID` = 918588 AND `GroupID` = 0 AND `ID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
    `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(918588, 0, 0, 'No... my work...', 14, 0, 100, 0, 0, 0, 0, 0, 'Highborne Tailor - On Death');

DELETE FROM `creature` WHERE `guid` BETWEEN 12101166 AND 12101173;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12101166, 918588, 1, 618, 0, 1, 1, 0, 6353.515, -3945.985, 685.590, 5.929593, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Highborne Tailor (High-Risk elite)'),
(12101167, 918588, 1, 618, 0, 1, 1, 0, 6618.000, -3828.251, 654.230, 1.155407, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Highborne Tailor (High-Risk elite)'),
(12101168, 918588, 1, 618, 0, 1, 1, 0, 6623.373, -4077.966, 662.520, 5.047593, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Highborne Tailor (High-Risk elite)'),
(12101169, 918588, 1, 618, 0, 1, 1, 0, 6421.349, -4311.305, 666.740, 3.950593, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Highborne Tailor (High-Risk elite)'),
(12101170, 918588, 1, 16, 0, 1, 1, 0, 4927.378, -6954.935, 134.240, 6.174593, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Highborne Tailor (High-Risk elite)'),
(12101171, 918588, 1, 16, 0, 1, 1, 0, 4635.828, -6779.767, 216.360, 5.970593, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Highborne Tailor (High-Risk elite)'),
(12101172, 918588, 1, 16, 0, 1, 1, 0, 4310.904, -6857.323, 121.250, 2.915407, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Highborne Tailor (High-Risk elite)'),
(12101173, 918588, 1, 16, 0, 1, 1, 0, 4607.727, -7161.480, 122.160, 4.703593, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Highborne Tailor (High-Risk elite)');

COMMIT;

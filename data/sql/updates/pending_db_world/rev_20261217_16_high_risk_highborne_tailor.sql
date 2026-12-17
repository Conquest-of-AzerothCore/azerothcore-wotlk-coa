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

COMMIT;

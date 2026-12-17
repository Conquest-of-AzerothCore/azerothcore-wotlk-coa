START TRANSACTION;

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 918578;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 918578 AND `source_type` = 0 AND `id` BETWEEN 0 AND 6;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(918578, 0, 0, 3, 0, 1, 100, 0, 0, 0, 2200, 2200, 0, 0, 11, 993918, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Chosen of Arkkoran - In Combat - Cast \'Waterbolt\''),
(918578, 0, 1, 4, 0, 2, 100, 0, 2700, 2700, 2700, 2700, 0, 0, 11, 993918, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Chosen of Arkkoran - In Combat - Cast \'Waterbolt\''),
(918578, 0, 2, 5, 0, 4, 100, 0, 2700, 2700, 2700, 2700, 0, 0, 11, 993920, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Chosen of Arkkoran - In Combat - Cast \'Water Nova\''),
(918578, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Chosen of Arkkoran - In Combat - Set Event Phase 2'),
(918578, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Chosen of Arkkoran - In Combat - Set Event Phase 3'),
(918578, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Chosen of Arkkoran - In Combat - Set Event Phase 1'),
(918578, 0, 6, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Chosen of Arkkoran - On Reset - Set Event Phase 1');

COMMIT;

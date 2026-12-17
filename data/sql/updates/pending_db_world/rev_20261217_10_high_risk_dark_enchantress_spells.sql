START TRANSACTION;

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 918550;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 918550 AND `source_type` = 0 AND `id` BETWEEN 0 AND 3 AND `link` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(918550, 0, 0, 0, 0, 0, 100, 0, 3200, 24500, 21100, 26900, 0, 0, 11, 18399, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Dark Enchantress - In Combat - Cast \'Flamestrike\''),
(918550, 0, 1, 0, 0, 0, 100, 0, 3800, 19700, 13800, 32800, 0, 0, 11, 14145, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Dark Enchantress - In Combat - Cast \'Fire Blast\''),
(918550, 0, 2, 0, 0, 0, 100, 0, 7400, 12500, 8500, 23300, 0, 0, 11, 15230, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Dark Enchantress - In Combat - Cast \'Arcane Bolt\''),
(918550, 0, 3, 0, 0, 0, 100, 0, 0, 1200, 3400, 4800, 0, 0, 11, 15242, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Dark Enchantress - In Combat - Cast \'Fireball\'');

COMMIT;

-- Archmage Arugal (4275) teleports on a fixed schedule on Ascension: 20 sec into the fight to his spot in the lair,
-- 25 sec later to the west window, 25 sec later back, and so on; at 15% health to the north wall, where he stays.
-- Here he shadow-ported at random every 13 sec and teleported once at 50%. He is rooted after every teleport; his
-- curses still stop at 50%. Phase 3 at 15% keeps a timer due in the same update from moving him back, and evading
-- removes both timers so they never fire outside the fight or stack up on the next pull.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4275 AND `source_type` = 0 AND `id` IN (7, 8, 9, 10, 9011, 9012, 9013, 9014, 9030, 9031, 9032, 9033, 9034, 9035, 9036, 9037, 9038, 9039, 9040, 9041, 9042, 9043);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4275, 0, 9011, 0, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Ascension kit - Between 0-50% Health - Set Event Phase 2'),
(4275, 0, 9030, 9031, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 2, 20000, 20000, 50000, 50000, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - On Aggro - Create Timed Event 2 (after 20 s, then every 50 s)'),
(4275, 0, 9031, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 3, 45000, 45000, 50000, 50000, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Linked - Create Timed Event 3 (after 45 s, then every 50 s)'),
(4275, 0, 9032, 9033, 59, 3, 100, 0, 2, 0, 0, 0, 0, 0, 62, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, -102.798, 2124.22, 155.648, 1.17347, 'Archmage Arugal - On Timed Event 2 (Phase 1-2) - Teleport to his lair spot'),
(4275, 0, 9033, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Linked - Root'),
(4275, 0, 9034, 9035, 59, 3, 100, 0, 3, 0, 0, 0, 0, 0, 62, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, -105.61817, 2155.4783, 156.38713, 5.923532, 'Archmage Arugal - On Timed Event 3 (Phase 1-2) - Teleport to the west window'),
(4275, 0, 9035, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Linked - Root'),
(4275, 0, 9036, 9037, 2, 0, 100, 1, 0, 15, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Between 0-15% Health - Set Event Phase 3'),
(4275, 0, 9037, 9038, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, -84.25772, 2159.2773, 155.70534, 4.26554, 'Archmage Arugal - Linked - Teleport to the north wall'),
(4275, 0, 9038, 9039, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 74, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Linked - Remove Timed Event 2'),
(4275, 0, 9039, 9041, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 74, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Linked - Remove Timed Event 3'),
(4275, 0, 9041, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Linked - Root'),
(4275, 0, 9040, 9042, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - On Evade - Unroot'),
(4275, 0, 9042, 9043, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 74, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Linked - Remove Timed Event 2'),
(4275, 0, 9043, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 74, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Arugal - Linked - Remove Timed Event 3');

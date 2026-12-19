-- Stomper Kreeg's Ascension kit has no classic Whirlwind
DELETE FROM `smart_scripts` WHERE `entryorguid` = 14322 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(14322, 0, 0, 0, 1, 0, 100, 512, 1000, 1000, 20000, 20000, 0, 0, 88, 1432200, 1432202, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - Out of Combat - Random Range Script9'),
(14322, 0, 1, 0, 0, 0, 100, 16, 4000, 12000, 15000, 25000, 0, 0, 11, 22833, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - In Combat - Cast Booze Spit'),
(14322, 0, 2, 0, 0, 0, 100, 16, 3000, 11000, 15000, 21000, 0, 0, 11, 16740, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - In Combat - Cast War Stomp'),
(14322, 0, 3, 0, 0, 0, 100, 16, 3000, 5000, 10000, 10000, 0, 0, 11, 15577, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - In Combat - Cast Whirlwind'),
(14322, 0, 4, 5, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 11, 2100192, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - Between Health 0-50% - Cast ''Drunken Rage'' (No Repeat)'),
(14322, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - Between Health 0-50% - Say Line 0'),
(14322, 0, 6, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 11, 8269, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - Between Health 0-50% - Cast Frenzy'),
(14322, 0, 7, 0, 62, 0, 100, 512, 5721, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - On Gossip Select - Close Gossip'),
(14322, 0, 9000, 0, 0, 0, 100, 0, 8900, 10900, 9000, 10000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - Ascension kit - In Combat (first 8.9-10.9 s, then every 9-10 s) - Custom Cast ''Fierce Blow'' (200)'),
(14322, 0, 9001, 0, 0, 0, 100, 0, 10050, 12050, 25000, 27000, 0, 0, 11, 2100190, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - Ascension kit - In Combat (first 10.05-12.05 s, then every 25-27 s) - Cast ''Bladestorm'''),
(14322, 0, 9003, 0, 0, 0, 100, 0, 8000, 12000, 12000, 16000, 0, 0, 11, 16740, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - Ascension kit - In Combat (first 8-12 s, then every 12-16 s) - Cast ''War Stomp'''),
(14322, 0, 9004, 0, 0, 0, 100, 0, 4000, 5000, 15000, 17000, 0, 0, 11, 2100189, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Stomper Kreeg - Ascension kit - In Combat (first 4-5 s, then every 15-17 s) - Cast ''Booze Spit'' on the victim');

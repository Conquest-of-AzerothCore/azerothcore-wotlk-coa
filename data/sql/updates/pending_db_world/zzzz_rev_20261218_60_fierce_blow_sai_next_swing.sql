-- Fierce Blow (975011) takes the place of the caster's next melee swing. A triggered SmartAI cast
-- went off at once, on top of the swing.

DELETE FROM `smart_scripts` WHERE `entryorguid` = 6488 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(6488, 0, 1, 0, 0, 0, 100, 16, 5000, 8000, 6000, 14000, 0, 0, 11, 19642, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fallen Champion - In Combat - Cast Cleave'),
(6488, 0, 2, 0, 0, 0, 100, 16, 2000, 4000, 6000, 8000, 0, 0, 11, 19644, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fallen Champion - In Combat - Cast Strike'),
(6488, 0, 3, 0, 0, 0, 100, 16, 10000, 10000, 30000, 30000, 0, 0, 11, 21949, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fallen Champion - In Combat - Cast Rend'),
(6488, 0, 9000, 0, 0, 0, 100, 0, 6100, 8100, 8000, 9000, 0, 0, 11, 391369, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fallen Champion - Ascension kit - In Combat (first 6.1-8.1 s, then every 8-9 s) - Cast ''Rend'''),
(6488, 0, 9001, 0, 0, 0, 100, 0, 5700, 6200, 5700, 6200, 0, 0, 11, 389064, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fallen Champion - Ascension kit - In Combat (first 5.7-6.2 s, then every 5.7-6.2 s) - Cast ''Strike'''),
(6488, 0, 9002, 0, 0, 0, 100, 0, 8000, 10000, 8000, 9000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fallen Champion - Ascension kit - In Combat (first 8-10 s, then every 8-9 s) - Custom Cast ''Fierce Blow'' (100)'),
(6488, 0, 9003, 0, 0, 0, 100, 0, 4200, 4700, 5700, 6200, 0, 0, 11, 384916, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fallen Champion - Ascension kit - In Combat (first 4.2-4.7 s, then every 5.7-6.2 s) - Cast ''Cleave'''),
(6488, 0, 9004, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 0, 11, 7366, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fallen Champion - Ascension kit - Between 0-30% Health - Cast ''Berserker Stance''');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 6489 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(6489, 0, 1, 0, 0, 0, 100, 16, 5000, 8000, 30000, 30000, 0, 0, 11, 702, 2, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ironspine - In Combat - Cast Curse of Weakness'),
(6489, 0, 2, 0, 0, 0, 100, 16, 2000, 3000, 25000, 25000, 0, 0, 11, 3815, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ironspine - In Combat - Cast Poison Cloud'),
(6489, 0, 9000, 0, 0, 0, 100, 0, 1300, 3300, 10000, 12000, 0, 0, 11, 702, 2, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ironspine - Ascension kit - In Combat (first 1.3-3.3 s, then every 10-12 s) - Cast ''Curse of Weakness'''),
(6489, 0, 9001, 0, 0, 0, 100, 0, 3000, 5000, 15000, 17000, 0, 0, 11, 373235, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ironspine - Ascension kit - In Combat (first 3-5 s, then every 15-17 s) - Cast ''Poison Cloud'''),
(6489, 0, 9002, 0, 0, 0, 100, 0, 7400, 9400, 8000, 9000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ironspine - Ascension kit - In Combat (first 7.4-9.4 s, then every 8-9 s) - Custom Cast ''Fierce Blow'' (100)');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 6490 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(6490, 0, 1, 0, 0, 0, 100, 16, 7000, 11000, 70000, 70000, 0, 0, 11, 5137, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Azshir the Sleepless - In Combat - Cast Call of the Grave'),
(6490, 0, 2, 0, 0, 0, 100, 16, 6000, 8000, 20000, 20000, 0, 0, 11, 7399, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Azshir the Sleepless - In Combat - Cast Terrify'),
(6490, 0, 3, 0, 0, 0, 100, 16, 14000, 14000, 20000, 20000, 0, 0, 11, 9373, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Azshir the Sleepless - In Combat - Cast Soul Siphon'),
(6490, 0, 9000, 0, 0, 0, 100, 0, 8850, 10850, 10000, 12000, 0, 0, 11, 2100085, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Azshir the Sleepless - Ascension kit - In Combat (first 8.85-10.85 s, then every 10-12 s) - Cast ''Call of the Grave'''),
(6490, 0, 9001, 0, 0, 0, 100, 0, 8350, 10350, 9000, 10000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Azshir the Sleepless - Ascension kit - In Combat (first 8.35-10.35 s, then every 9-10 s) - Custom Cast ''Fierce Blow'' (100)'),
(6490, 0, 9002, 0, 0, 0, 100, 0, 20000, 22000, 20000, 22000, 0, 0, 11, 376710, 2, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Azshir the Sleepless - Ascension kit - In Combat (first 20-22 s, then every 20-22 s) - Cast ''Soul Siphon'''),
(6490, 0, 9003, 0, 0, 0, 100, 0, 10000, 12000, 10000, 12000, 0, 0, 11, 376819, 0, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Azshir the Sleepless - Ascension kit - In Combat (first 10-12 s, then every 10-12 s) - Cast ''Terrify''');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 7354 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(7354, 0, 1, 0, 0, 0, 100, 16, 0, 0, 3000, 4000, 0, 0, 11, 12471, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - In Combat - Cast Shadow Bolt'),
(7354, 0, 2, 0, 0, 0, 100, 16, 3000, 5000, 20000, 25000, 0, 0, 11, 11639, 1, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - In Combat - Cast Shadow Word: Pain'),
(7354, 0, 3, 0, 0, 0, 100, 16, 9000, 13000, 15000, 20000, 0, 0, 11, 7645, 1, 0, 0, 0, 0, 6, 20, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - In Combat - Cast Dominate Mind'),
(7354, 0, 4, 0, 2, 0, 100, 0, 0, 40, 12000, 16000, 0, 0, 11, 12039, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - Between 0-40% Health - Cast Heal'),
(7354, 0, 9000, 0, 0, 0, 100, 0, 1000, 1500, 3800, 4300, 0, 0, 11, 2102544, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - Ascension kit - In Combat (first 1-1.5 s, then every 3.8-4.3 s) - Cast ''Shadow Bolt'''),
(7354, 0, 9001, 0, 0, 0, 100, 0, 9300, 11300, 10000, 12000, 0, 0, 11, 2102726, 0, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - Ascension kit - In Combat (first 9.3-11.3 s, then every 10-12 s) - Cast ''Shadow Word: Pain'''),
(7354, 0, 9002, 0, 0, 0, 100, 0, 7000, 9000, 7000, 8000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - Ascension kit - In Combat (first 7-9 s, then every 7-8 s) - Custom Cast ''Fierce Blow'' (100)'),
(7354, 0, 9003, 0, 0, 0, 100, 0, 13800, 15800, 20000, 22000, 0, 0, 11, 377065, 0, 0, 0, 0, 0, 6, 0, 1, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - Ascension kit - In Combat (first 13.8-15.8 s, then every 20-22 s) - Cast ''Dominate Mind'''),
(7354, 0, 9010, 0, 2, 0, 100, 0, 0, 40, 10000, 10000, 0, 0, 11, 381459, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Ragglesnout - Ascension kit - Between 0-40% Health (every 10-10 s) - Cast ''Heal''');

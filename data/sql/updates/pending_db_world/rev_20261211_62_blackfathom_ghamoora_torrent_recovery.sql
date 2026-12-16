-- Ghamoo-ra (4887) turned and walked off the moment his Torrent channel ended, while its animation was still playing.
-- He now stands still for 2 sec after the 3 sec cast and 20.5 sec channel. Evading unroots him and drops the timers.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4887 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4887, 0, 0, 0, 0, 0, 100, 16, 3000, 6000, 7000, 12000, 0, 0, 11, 5568, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - In Combat - Cast Trample'),
(4887, 0, 9000, 0, 0, 0, 100, 0, 8000, 10000, 8000, 9000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - In Combat (first 8-10 s, then every 8-9 s) - Custom Cast ''Fierce Blow'' (200)'),
(4887, 0, 9010, 0, 0, 0, 100, 0, 3000, 5000, 20000, 22000, 0, 0, 218, 2102619, 2, 100, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - In Combat (first 3-5 s, then every 20-22 s) - Custom Cast ''Thunder Clap'' (100)'),
(4887, 0, 9011, 9012, 0, 0, 100, 0, 8000, 10000, 45000, 47000, 0, 0, 11, 5568, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - In Combat (first 8-10 s, then every 45-47 s) - Cast ''Trample'''),
(4887, 0, 9012, 9013, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 2102687, 1, 0, 0, 0, 0, 19, 300206, 100, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - Linked - Cast ''Torrent'' at Ghomoo-ra Dummy'),
(4887, 0, 9013, 9020, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 1, 24000, 24000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - Linked - Create Timed Event 1 (Trample after 24 s)'),
(4887, 0, 9014, 0, 59, 0, 100, 0, 1, 0, 0, 0, 0, 0, 11, 5568, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - On Timed Event 1 - Cast ''Trample'''),
(4887, 0, 9015, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 300206, 8, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - On Aggro - Summon Ghomoo-ra Dummy'),
(4887, 0, 9016, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 9, 300206, 0, 200, 0, 0, 0, 0, 0, 'Ghamoo-ra - On Evade - Despawn Ghomoo-ra Dummy'),
(4887, 0, 9017, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 9, 300206, 0, 200, 0, 0, 0, 0, 0, 'Ghamoo-ra - On Death - Despawn Ghomoo-ra Dummy'),
(4887, 0, 9020, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 3, 23500, 23500, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - Linked - Create Timed Event 3 (Torrent over after 23.5 s)'),
(4887, 0, 9021, 9022, 59, 0, 100, 0, 3, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - On Timed Event 3 - Root'),
(4887, 0, 9022, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 4, 2000, 2000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - Linked - Create Timed Event 4 (after 2 s)'),
(4887, 0, 9023, 0, 59, 0, 100, 0, 4, 0, 0, 0, 0, 0, 103, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Ascension kit - On Timed Event 4 - Unroot'),
(4887, 0, 9024, 9025, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - On Evade - Unroot'),
(4887, 0, 9025, 9026, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 74, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Linked - Remove Timed Event 3'),
(4887, 0, 9026, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 74, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghamoo-ra - Linked - Remove Timed Event 4');

-- Jandice Barov: the illusion phase is scripted, the old summon and hide events go away
DELETE FROM `smart_scripts` WHERE `entryorguid` = 10503 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(10503, 0, 0, 0, 0, 0, 100, 16, 3000, 11000, 30000, 30000, 0, 0, 11, 16098, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Jandice Barov - In Combat - Cast Curse of Blood'),
(10503, 0, 1, 0, 0, 0, 100, 16, 11000, 22000, 20000, 30000, 0, 0, 11, 8994, 0, 0, 0, 0, 0, 6, 20, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Jandice Barov - In Combat - Cast Banish'),
(10503, 0, 5, 6, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Jandice Barov - On Death - Say Line 0'),
(10503, 0, 6, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 11, 26096, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Jandice Barov - On Death - Cast Jandice Drops Journal DND'),
(10503, 0, 7, 0, 1, 0, 100, 513, 5000, 5000, 0, 0, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Jandice Barov - Out of Combat - Set Visible'),
(10503, 0, 9010, 0, 0, 0, 100, 0, 5000, 7000, 20000, 22000, 0, 0, 11, 16098, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Jandice Barov - Ascension kit - In Combat (first 5-7 s, then every 20-22 s) - Cast ''Curse of Blood'''),
(10503, 0, 9011, 0, 0, 0, 100, 0, 10000, 12000, 25000, 27000, 0, 0, 11, 8994, 0, 0, 0, 0, 0, 6, 0, 1, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Jandice Barov - Ascension kit - In Combat (first 10-12 s, then every 25-27 s) - Cast ''Banish'' on a random player other than the top threat');

-- Mythic Shadow Bolt Volley: 2 sec cast, interruptible, 1700 Shadow damage
UPDATE `spell_dbc` SET `CastingTimeIndex` = 5, `InterruptFlags` = 15, `PreventionType` = 1,
    `Description_Lang_enUS` = 'Hurls shadow bolts at everyone, inflicting 1700 Shadow damage.'
WHERE `ID` = 9985194;

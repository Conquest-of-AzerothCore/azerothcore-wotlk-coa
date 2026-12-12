-- Stratholme: remove Incorporeal Defense (16331, passive hidden +50% dodge) from The Unforgiven (10516),
-- Stratholme Courier (11082), Spectral Citizen (10384), and Ghostly Citizen (10385).
-- On Ascension live logs, Stratholme Courier (4.9%), Spectral Citizen (5.6%), Ghostly Citizen (0.0%), and
-- Hearthsinger Forresten (2.9%, already disabled in 5-man dungeons via event_flags = 528) did not have +50% dodge.
-- Full-block smart_scripts rewrite preserving all other rows, including Egan's Blaster (19-20) and /dance reset (30).
DELETE FROM `smart_scripts` WHERE `entryorguid` = 10516 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(10516, 0, 0, 0, 37, 0, 80, 512, 0, 0, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'The Unforgiven - On AI Init - Set Invisible'),
(10516, 0, 1, 2, 4, 0, 100, 769, 0, 0, 0, 0, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'The Unforgiven - On Aggro - Set Visible'),
(10516, 0, 2, 3, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 12, 10387, 8, 0, 0, 0, 0, 1, 0, 0, 0, 0, 3.0, 0.0, 0.0, 0.0, 'The Unforgiven - On Aggro - Summon Creature'),
(10516, 0, 3, 4, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 12, 10387, 8, 0, 0, 0, 0, 1, 0, 0, 0, 0, -3.0, 0.0, 0.0, 0.0, 'The Unforgiven - On Aggro - Summon Creature'),
(10516, 0, 4, 5, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 12, 10387, 8, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, -3.0, 0.0, 0.0, 'The Unforgiven - On Aggro - Summon Creature'),
(10516, 0, 5, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 12, 10387, 8, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 3.0, 0.0, 0.0, 'The Unforgiven - On Aggro - Summon Creature'),
(10516, 0, 6, 0, 106, 0, 100, 0, 4000, 9000, 8000, 15000, 0, 10, 11, 14907, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'The Unforgiven - In Combat - Cast Frost Nova'),
(10516, 0, 9000, 0, 0, 0, 100, 0, 8000, 12000, 12000, 16000, 0, 0, 11, 8822, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'The Unforgiven - Ascension kit - In Combat (first 8-12 s, then every 12-16 s) - Cast ''Stealth''');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 11082 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(11082, 0, 1, 0, 105, 0, 100, 0, 8000, 10000, 8000, 10000, 0, 5, 11, 15615, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Stratholme Courier - Victim Casting - Cast Pummel'),
(11082, 0, 2, 0, 0, 0, 100, 0, 3000, 8000, 11000, 17000, 0, 0, 11, 15618, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Stratholme Courier - In Combat - Cast Snap Kick'),
(11082, 0, 9000, 0, 0, 0, 100, 0, 8000, 10000, 8000, 9000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Stratholme Courier - Ascension kit - In Combat (first 8-10 s, then every 8-9 s) - Custom Cast ''Fierce Blow'' (200)');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 10384 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(10384, 0, 0, 0, 25, 0, 100, 512, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Reset - Set Event Phase'),
(10384, 0, 1, 2, 22, 1, 100, 512, 17, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received Bow - Store Target'),
(10384, 0, 2, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038400, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received - Run Script'),
(10384, 0, 3, 4, 22, 1, 100, 512, 34, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received Dance - Store Target'),
(10384, 0, 4, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038401, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received - Run Script'),
(10384, 0, 5, 6, 22, 1, 100, 512, 58, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received Kiss - Store Target'),
(10384, 0, 6, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038402, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received - Run Script'),
(10384, 0, 7, 8, 22, 1, 100, 512, 101, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received Wave - Store Target'),
(10384, 0, 8, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038403, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received - Run Script'),
(10384, 0, 9, 10, 22, 1, 100, 512, 77, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received Rude - Store Target'),
(10384, 0, 10, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038404, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received - Run Script'),
(10384, 0, 11, 12, 22, 1, 100, 512, 77, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received Rude - Store Target'),
(10384, 0, 12, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038405, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received - Run Script'),
(10384, 0, 13, 0, 4, 0, 100, 512, 0, 0, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Aggro - Set Event Phase'),
(10384, 0, 14, 0, 0, 0, 100, 0, 7000, 14000, 30000, 40000, 0, 0, 11, 16336, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - In Combat - Cast Haunting Phantoms'),
(10384, 0, 15, 0, 0, 0, 100, 0, 4000, 19000, 19000, 31000, 0, 0, 11, 16333, 0, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - In Combat - Cast Debilitating Touch'),
(10384, 0, 16, 17, 8, 0, 100, 769, 17372, 0, 0, 0, 0, 0, 11, 17408, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Spell Hit - Cast Summon Freed Soul'),
(10384, 0, 17, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Spell Hit - Despawn'),
(10384, 0, 19, 20, 8, 0, 100, 1, 17368, 0, 0, 0, 0, 0, 11, 17408, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Blaster Aura Hit - Summon Freed Soul'),
(10384, 0, 20, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - Linked - Despawn'),
(10384, 0, 30, 0, 22, 4, 100, 257, 34, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Citizen - On Emote Received Dance (In Combat) - Evade (No Repeat)');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 10385 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(10385, 0, 0, 0, 25, 0, 100, 512, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Reset - Set Event Phase'),
(10385, 0, 1, 2, 22, 1, 100, 512, 17, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received Bow - Store Target'),
(10385, 0, 2, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received - Run Script'),
(10385, 0, 3, 4, 22, 1, 100, 512, 34, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received Dance - Store Target'),
(10385, 0, 4, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038501, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received - Run Script'),
(10385, 0, 5, 6, 22, 1, 100, 512, 58, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received Kiss - Store Target'),
(10385, 0, 6, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038502, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received - Run Script'),
(10385, 0, 7, 8, 22, 1, 100, 512, 101, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received Wave - Store Target'),
(10385, 0, 8, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038503, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received - Run Script'),
(10385, 0, 9, 10, 22, 1, 100, 512, 77, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received Rude - Store Target'),
(10385, 0, 10, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038504, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received - Run Script'),
(10385, 0, 11, 12, 22, 1, 100, 512, 77, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received Rude - Store Target'),
(10385, 0, 12, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 1038505, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received - Run Script'),
(10385, 0, 13, 0, 4, 0, 100, 512, 0, 0, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Aggro - Set Event Phase'),
(10385, 0, 14, 0, 0, 0, 100, 0, 7000, 14000, 30000, 40000, 0, 0, 11, 16336, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - In Combat - Cast Haunting Phantoms'),
(10385, 0, 15, 0, 0, 0, 100, 0, 4000, 19000, 19000, 31000, 0, 0, 11, 7068, 0, 0, 0, 0, 0, 5, 20, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - In Combat - Cast Veil of Shadow'),
(10385, 0, 16, 17, 8, 0, 100, 769, 17372, 0, 0, 0, 0, 0, 11, 17408, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Spell Hit - Cast Summon Freed Soul'),
(10385, 0, 17, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Spell Hit - Despawn'),
(10385, 0, 19, 20, 8, 0, 100, 1, 17368, 0, 0, 0, 0, 0, 11, 17408, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Blaster Aura Hit - Summon Freed Soul'),
(10385, 0, 20, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - Linked - Despawn'),
(10385, 0, 30, 0, 22, 4, 100, 257, 34, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghostly Citizen - On Emote Received Dance (In Combat) - Evade (No Repeat)');

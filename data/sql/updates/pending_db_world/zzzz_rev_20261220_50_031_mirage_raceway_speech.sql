-- Mirage Raceway. Ambient lines also heard before accepting a quest and away from the starting gate.
-- 6XWV5eZq1M0 0:41, 0:47. The parked cars and all 115 sampled lap positions are in area 2240.
-- No changes to the racing NPCs 4251/4252, their routes, Daisy, the player's vehicle or its crew.
-- Cache 4946 and three recordings include the final word "Driver". Keep all other properties and locales.
UPDATE `creature_template`
SET `name` = 'Gnome Drag Car Driver', `AIName` = 'SmartAI'
WHERE `entry` = 4946 AND `name` IN ('Gnome Drag Car', 'Gnome Drag Car Driver')
  AND `AIName` = '' AND `ScriptName` = ''
  AND EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 21562 AND `id` = 4946 AND `map` = 1);

-- The private baseline has no text or scripts on these GUIDs. Use each speaker's recorded variants.
-- Type 12 and TextRange 1 deliver normal speech to the named subarea only.
DELETE FROM `creature_text` WHERE `CreatureID` IN (4946, 4945) AND `GroupID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `TextRange`, `comment`) VALUES
(4946, 0, 0, 'They call it Mirage Raceway ''cause after three laps, yer vision starts blurrin'' from the fumes!', 12, 0, 100, 1, 'Gnome Drag Car Driver - 6XWV5eZq1M0 0:00:41'),
(4946, 0, 1, 'Brakes are overrated! Momentum is my co-pilot!', 12, 0, 100, 1, 'Gnome Drag Car Driver - F3W2c1w0_kU 0:14:40'),
(4946, 0, 2, 'Nice dust cloud, slowpoke! Oh wait - that''s yer engine burnin''!', 12, 0, 100, 1, 'Gnome Drag Car Driver - 8rFMczHLQEQ 0:02:00'),
(4946, 0, 3, 'I don''t need a steering wheel - I''ve got luck and poor judgment!', 12, 0, 100, 1, 'Gnome Drag Car Driver - F3W2c1w0_kU 0:26:20'),
(4946, 0, 4, 'Who put these rocks here?! Oh wait - that was me!', 12, 0, 100, 1, 'Gnome Drag Car Driver - 3jzYLsS1JBM 1:43:15'),
(4945, 0, 0, 'They call it Mirage Raceway ''cause after three laps, yer vision starts blurrin'' from the fumes!', 12, 0, 100, 1, 'Goblin Drag Car - 3jzYLsS1JBM 1:15:30'),
(4945, 0, 1, 'Brakes are overrated! Momentum is my co-pilot!', 12, 0, 100, 1, 'Goblin Drag Car - F3W2c1w0_kU 0:13:00'),
(4945, 0, 2, 'Nice dust cloud, slowpoke! Oh wait - that''s yer engine burnin''!', 12, 0, 100, 1, 'Goblin Drag Car - 6XWV5eZq1M0 0:00:47'),
(4945, 0, 3, 'I don''t need a steering wheel - I''ve got luck and poor judgment!', 12, 0, 100, 1, 'Goblin Drag Car - 8rFMczHLQEQ 0:00:26'),
(4945, 0, 4, 'Who put these rocks here?! Oh wait - that was me!', 12, 0, 100, 1, 'Goblin Drag Car - F3W2c1w0_kU 0:25:00'),
(4945, 0, 5, 'Speed limit? Never heard of ''er!', 12, 0, 100, 1, 'Goblin Drag Car - 8rFMczHLQEQ 0:01:50'),
(4945, 0, 6, 'This baby''s got two speeds: Fast and ''Oh no, the brakes are on fire!''', 12, 0, 100, 1, 'Goblin Drag Car - 6XWV5eZq1M0 0:00:00');

-- One pair per occupied paddock, independent of quest state. The same player moving away from the
-- pits can hear both lines. Hold 21562 active only until the second line, then let it go idle.
-- Local event IDs 16 and 17 are single shots. Cooldown and the random delay windows are reconstructed.
-- 21561 is the only 4945 on Kalimdor, parked 128 yards away in the same grid.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (-21562);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-21562, 0, 0, 1, 101, 0, 100, 256, 1, 145, 4000, 170000, 220000, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mirage Raceway - Keep the parked driver active for one exchange'),
(-21562, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 16, 30000, 40000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mirage Raceway - Schedule the gnome line'),
(-21562, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 17, 55000, 70000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mirage Raceway - Schedule the goblin line'),
(-21562, 0, 3, 0, 59, 0, 100, 0, 16, 0, 0, 0, 0, 0, 84, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gnome Drag Car Driver - A remark from the pits'),
(-21562, 0, 4, 5, 59, 0, 100, 0, 17, 0, 0, 0, 0, 0, 84, 0, 0, 0, 0, 0, 0, 19, 4945, 140, 0, 0, 0, 0, 0, 0, 'Goblin Drag Car - A remark from the other pit'),
(-21562, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mirage Raceway - Release the parked driver after both lines');

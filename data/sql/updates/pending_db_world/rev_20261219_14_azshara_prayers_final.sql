-- Prayer responses and the spirits at the memorials.
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 916180, 14, 0, 'Mother Moon, lead the lost ones home.', 15, 0, 100, 'Well-Watcher Karania - First prayer - Whisper'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 916180 AND `t`.`name` = 'Well-Watcher Karania' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 916180 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 916180 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 916179, 14, 0, 'It''s been so long since anyone knelt beside me.', 15, 0, 100, 'Well-Watcher Delvanna - First prayer - Whisper'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 916179 AND `t`.`name` = 'Well-Watcher Delvanna' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 916179 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 916179 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 916178, 14, 0, 'Leave that candle burning, won''t you? It''s for my sister.', 15, 0, 100, 'Well-Watcher Nerielle - First prayer - Whisper'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 916178 AND `t`.`name` = 'Well-Watcher Nerielle' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 916178 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 916178 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 97524, 14, 0, 'Behind me! Get the children behind me!', 12, 0, 100, 'Forgotten Champion - Summoned at the monument - Speak'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 97524 AND `t`.`name` = 'Forgotten Champion' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 97524 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 97524 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 97525, 14, 0, 'Tell your queen that Thel''dralor will never kneel!', 12, 0, 100, 'Forgotten Noble - Summoned at the monument - Speak'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 97525 AND `t`.`name` = 'Forgotten Noble' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 97525 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 97525 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 97527, 14, 0, 'Ha! You heard me coming this time.', 12, 0, 100, 'Forgotten Ranger - Summoned at the monument - Speak'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 97527 AND `t`.`name` = 'Forgotten Ranger' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 97527 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 97527 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 97526, 14, 0, 'Halt! Give the watchword!', 12, 0, 100, 'Forgotten Sentinel - Summoned at the monument - Speak'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 97526 AND `t`.`name` = 'Forgotten Sentinel' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 97526 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 97526 AND `source_type` = 0 AND `id` = 14);
UPDATE `creature_template_addon` SET `auras` = '365039'
WHERE `entry` IN (97524, 97525, 97526, 97527) AND `auras` = '22650';
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (916180, 916179, 916178, 97524, 97525, 97527, 97526);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(97524, 0, 0, 0, 0, 0, 100, 0, 1600, 2600, 4100, 6400, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - In combat - Strike'),
(97524, 0, 1, 0, 0, 0, 100, 0, 4800, 6300, 9100, 12500, 0, 0, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - In combat - Cleave'),
(97524, 0, 14, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - Summoned at the monument - Speak'),
(97525, 0, 0, 0, 0, 0, 100, 0, 450, 1250, 3300, 4700, 0, 0, 11, 20829, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - In combat - Arcane Bolt'),
(97525, 0, 1, 0, 0, 0, 100, 0, 4200, 6600, 9900, 14400, 0, 0, 11, 13339, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - In combat - Fire Blast'),
(97525, 0, 14, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - Summoned at the monument - Speak'),
(97526, 0, 0, 0, 0, 0, 100, 0, 1400, 2400, 4800, 7200, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - In combat - Strike'),
(97526, 0, 1, 0, 9, 0, 100, 0, 0, 0, 2600, 3300, 6, 28, 11, 15620, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - At range - Shoot'),
(97526, 0, 2, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 2306, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - On spawn - Wear the recorded appearance'),
(97526, 0, 14, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - Summoned at the monument - Speak'),
(97527, 0, 0, 0, 9, 0, 100, 0, 0, 0, 2600, 3400, 6, 28, 11, 15620, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - At range - Shoot'),
(97527, 0, 1, 0, 9, 0, 100, 0, 2500, 4500, 10200, 14400, 6, 28, 11, 12551, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - At range - Frost Shot'),
(97527, 0, 2, 0, 9, 0, 100, 0, 1500, 2600, 6100, 8400, 0, 5, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - Close combat - Strike'),
(97527, 0, 14, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - Summoned at the monument - Speak'),
(916178, 0, 0, 14, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844202, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Nerielle - Receive /pray - Credit only this visitor'),
(916178, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Nerielle - First prayer - Whisper'),
(916179, 0, 0, 14, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844201, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Delvanna - Receive /pray - Credit only this visitor'),
(916179, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Delvanna - First prayer - Whisper'),
(916180, 0, 0, 14, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844200, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Karania - Receive /pray - Credit only this visitor'),
(916180, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Karania - First prayer - Whisper');

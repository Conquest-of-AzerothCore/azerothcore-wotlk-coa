-- Saving Christmas! (26145, #15907): criterion 34983 needs a criteria data row to count a Grumpus kill. The achievement
-- asks for the kill during the Feast of Winter Veil (type 16, holiday 141).
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 34983 AND `type` = 16;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(34983, 16, 141, 0, '');

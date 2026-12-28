-- Hangover in Azzar (90067, #16755): criterion 60111 counts Drunken Vomit 67468, which needs a criteria data row to
-- advance. The achievement asks for the bar of the Azzar Faire, which stands in Glorious Azzar Faire (area 10081).
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 60111 AND `type` = 6;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60111, 6, 10081, 0, '');

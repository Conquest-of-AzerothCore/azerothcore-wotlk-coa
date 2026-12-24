-- Wonka Snack (90226, #16198): criterion 60376 counts kill credit 379184, which needs a criteria data row to advance.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 60376 AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60376, 0, 0, 0, '');

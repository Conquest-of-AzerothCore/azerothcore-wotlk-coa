-- Wat da future be hidin' (90082, #16791): criterion 60156 counts Mojojuju's tarot reading credit 371917, which needs
-- a criteria data row to advance.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 60156 AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60156, 0, 0, 0, '');

-- Shadow Eye Adept (90285) and Veteran (90286): criteria 60393 and 60394 count won matches (credit 379188).
-- Savior (90298) and Guardian Angel of the Shadow Eye (90299): criteria 60397 and 60398 count revives (credit 379189).
-- They need a criteria data row each to advance.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (60393, 60394, 60397, 60398) AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60393, 0, 0, 0, ''),
(60394, 0, 0, 0, ''),
(60397, 0, 0, 0, ''),
(60398, 0, 0, 0, '');

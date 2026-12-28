-- Vaults of Inquisition (90001-90007) and Road to De Other Side (90011-90017) kill achievements (#16720): their
-- criteria need criteria data rows to count.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (
90001, 90002, 90003, 90004, 90005, 90006, 90007,
90020, 90021, 90022, 90023, 90024, 90025, 90026) AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(90001, 0, 0, 0, ''),
(90002, 0, 0, 0, ''),
(90003, 0, 0, 0, ''),
(90004, 0, 0, 0, ''),
(90005, 0, 0, 0, ''),
(90006, 0, 0, 0, ''),
(90007, 0, 0, 0, ''),
(90020, 0, 0, 0, ''),
(90021, 0, 0, 0, ''),
(90022, 0, 0, 0, ''),
(90023, 0, 0, 0, ''),
(90024, 0, 0, 0, ''),
(90025, 0, 0, 0, ''),
(90026, 0, 0, 0, '');

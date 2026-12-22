-- Azzar Faire achievements 90065, 90086, 90088 and 90089: their Achievement_Criteria.dbc rows need criteria data to count.
-- The Pipa kiss (60107) requires Pipa, Queen of Diamonds 371928 as target; torch, crab and moss criteria carry their own id.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (60107, 60161, 60163, 60164) AND `type` IN (0, 1);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60107, 1, 371928, 0, ''),
(60161, 0, 0, 0, ''),
(60163, 0, 0, 0, ''),
(60164, 0, 0, 0, '');

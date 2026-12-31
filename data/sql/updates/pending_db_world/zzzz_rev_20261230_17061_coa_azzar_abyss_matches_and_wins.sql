-- A.B.Y.S.S. achievements 90244 to 90246 and 90248 to 90250: their Achievement_Criteria.dbc rows need criteria data
-- to count. 60235 to 60237 count completed matches (kill credit 379164), 60239 to 60241 won matches (379165). The
-- steps for 100 matches (60238) and 100 wins (60242) have theirs already.
DELETE FROM `achievement_criteria_data`
WHERE `criteria_id` IN (60235, 60236, 60237, 60239, 60240, 60241) AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60235, 0, 0, 0, ''),
(60236, 0, 0, 0, ''),
(60237, 0, 0, 0, ''),
(60239, 0, 0, 0, ''),
(60240, 0, 0, 0, ''),
(60241, 0, 0, 0, '');

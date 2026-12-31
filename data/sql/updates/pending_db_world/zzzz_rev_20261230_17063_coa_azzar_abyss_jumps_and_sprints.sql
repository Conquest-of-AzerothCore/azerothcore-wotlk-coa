-- A.B.Y.S.S. achievements 90357 to 90362: their Achievement_Criteria.dbc rows need criteria data to count. 60255 to
-- 60257 count jumps (kill credit 379166), 60258 to 60260 sprints (379167).
DELETE FROM `achievement_criteria_data`
WHERE `criteria_id` IN (60255, 60256, 60257, 60258, 60259, 60260) AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60255, 0, 0, 0, ''),
(60256, 0, 0, 0, ''),
(60257, 0, 0, 0, ''),
(60258, 0, 0, 0, ''),
(60259, 0, 0, 0, ''),
(60260, 0, 0, 0, '');

-- Escapist's Jump (255592) and Wonka Sprint (257449), the two abilities of the A.B.Y.S.S. action bar.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_azzar_abyss_ability';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255592, 'spell_azzar_abyss_ability'),
(257449, 'spell_azzar_abyss_ability');

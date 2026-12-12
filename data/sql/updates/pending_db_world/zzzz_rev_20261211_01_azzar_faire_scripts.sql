DELETE FROM `spell_script_names` WHERE `spell_id` = 255944 AND `ScriptName` = 'spell_azzar_faire_noggenfogger_candy';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255944, 'spell_azzar_faire_noggenfogger_candy');

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (60179, 60180, 60181, 60205, 60208, 60220, 60225, 60238, 60242, 60297, 60304, 60370, 60395, 60475, 60481) AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60179, 0, 0, 0, ''),
(60180, 0, 0, 0, ''),
(60181, 0, 0, 0, ''),
(60205, 0, 0, 0, ''),
(60208, 0, 0, 0, ''),
(60220, 0, 0, 0, ''),
(60225, 0, 0, 0, ''),
(60238, 0, 0, 0, ''),
(60242, 0, 0, 0, ''),
(60297, 0, 0, 0, ''),
(60304, 0, 0, 0, ''),
(60370, 0, 0, 0, ''),
(60395, 0, 0, 0, ''),
(60475, 0, 0, 0, ''),
(60481, 0, 0, 0, '');

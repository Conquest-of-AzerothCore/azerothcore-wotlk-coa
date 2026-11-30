-- Deathstalker 804054 applies Anxiety 807776 only to Humanoids and players, as its tooltip states.
DELETE FROM `spell_script_names` WHERE `spell_id` = 804054 AND `ScriptName` = 'spell_ascension_reaper_deathstalker';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(804054, 'spell_ascension_reaper_deathstalker');

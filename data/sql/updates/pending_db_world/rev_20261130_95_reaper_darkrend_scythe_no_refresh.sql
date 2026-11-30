-- Darkrend Scythe 805205: additional bleed applications add a stack without refreshing the bleed's duration.
DELETE FROM `spell_script_names` WHERE `spell_id` = 805205 AND `ScriptName` = 'aura_ascension_reaper_darkrend_scythe';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(805205, 'aura_ascension_reaper_darkrend_scythe');

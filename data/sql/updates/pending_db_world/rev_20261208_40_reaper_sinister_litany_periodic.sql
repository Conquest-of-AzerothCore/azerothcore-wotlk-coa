-- Sinister Litany 805185: its one-use +50% also covers damage over time from the next Reaper ability (#15243).
DELETE FROM `spell_script_names` WHERE `spell_id` = 805185 AND `ScriptName` = 'aura_ascension_reaper_sinister_litany';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(805185, 'aura_ascension_reaper_sinister_litany');

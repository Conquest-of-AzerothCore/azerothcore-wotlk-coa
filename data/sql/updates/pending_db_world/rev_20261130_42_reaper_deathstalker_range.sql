-- Deathstalker 804054 grants its 807775 speed only while within $807776a2 yards of the marked target.
DELETE FROM `spell_script_names` WHERE `spell_id` = 807775 AND `ScriptName` = 'aura_ascension_reaper_deathstalker_speed';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(807775, 'aura_ascension_reaper_deathstalker_speed');

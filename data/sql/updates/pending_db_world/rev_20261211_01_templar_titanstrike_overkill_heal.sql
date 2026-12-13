-- Titanstrike heals for the full damage it deals, overkill included, as live does (#14090).
DELETE FROM `spell_script_names` WHERE `spell_id` = -806521 AND `ScriptName` = 'spell_ascension_templar_titanstrike';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-806521, 'spell_ascension_templar_titanstrike');

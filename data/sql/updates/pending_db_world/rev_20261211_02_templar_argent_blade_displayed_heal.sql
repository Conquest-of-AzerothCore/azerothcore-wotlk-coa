-- Argent Blade heals for the damage packet it deals, before Destiny Weaver converts it to the real pool (#15122).
DELETE FROM `spell_script_names` WHERE `spell_id` = -804929 AND `ScriptName` = 'spell_ascension_templar_argent_blade';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-804929, 'spell_ascension_templar_argent_blade');

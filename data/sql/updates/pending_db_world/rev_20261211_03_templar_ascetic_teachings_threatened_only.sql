-- Righteous Custodian's tick 572809 only touches enemies that already threaten the holder (#14852).
DELETE FROM `spell_script_names` WHERE `spell_id` = 572809 AND `ScriptName` = 'spell_ascension_templar_ascetic_teachings';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(572809, 'spell_ascension_templar_ascetic_teachings');

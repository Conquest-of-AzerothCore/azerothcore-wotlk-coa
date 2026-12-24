-- Wrath of Arugal (Mythic) lands over three seconds instead of at once.
DELETE FROM `spell_script_names` WHERE `spell_id` = 2102677 AND `ScriptName` = 'spell_coa_sfk_wrath_of_arugal';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(2102677, 'spell_coa_sfk_wrath_of_arugal');

-- Call of the Grave (Mythic) takes a health share.
DELETE FROM `spell_script_names` WHERE `spell_id` = 387251 AND `ScriptName` = 'spell_coa_dm_call_of_the_grave';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(387251, 'spell_coa_dm_call_of_the_grave');

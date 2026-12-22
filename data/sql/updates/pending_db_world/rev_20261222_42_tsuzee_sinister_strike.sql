-- Tsu'zee's Sinister Strike (Mythic) takes a health share.
DELETE FROM `spell_script_names` WHERE `spell_id` = 2100169 AND `ScriptName` = 'spell_coa_dm_tsuzee_sinister_strike';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(2100169, 'spell_coa_dm_tsuzee_sinister_strike');

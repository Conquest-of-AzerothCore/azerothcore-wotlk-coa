-- Defibrillate (chain 802175, all 8 ranks): only dead allies compete for the 5 resurrection slots (owner ruling
-- Q-tk-7 A, Tinker ADR 0013). The negative spell id binds every rank of the chain.
DELETE FROM `spell_script_names` WHERE `spell_id` = -802175 AND `ScriptName` = 'spell_ascension_tinker_defibrillate';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-802175, 'spell_ascension_tinker_defibrillate');

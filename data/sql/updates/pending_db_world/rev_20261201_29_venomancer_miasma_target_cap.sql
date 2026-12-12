DELETE FROM `spell_script_names` WHERE `spell_id` = 570208 AND `ScriptName` = 'aura_ascension_venomancer_miasma';
DELETE FROM `spell_script_names` WHERE `spell_id` = 570208 AND `ScriptName` = 'aura_ascension_venomancer_target_cap';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (570208, 'aura_ascension_venomancer_target_cap');
DELETE FROM `spell_script_names` WHERE `spell_id` = 704347 AND `ScriptName` = 'aura_ascension_venomancer_target_cap';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (704347, 'aura_ascension_venomancer_target_cap');

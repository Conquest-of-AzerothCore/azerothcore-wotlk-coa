UPDATE `instance_template` SET `script` = 'instance_azzar_faire_abyss' WHERE `map` = 968;
UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_faire_minigame_portal' WHERE `entry` IN (9997810, 99652);

DELETE FROM `spell_script_names` WHERE `spell_id` = 255753;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255753, 'spell_azzar_faire_minigame_return');

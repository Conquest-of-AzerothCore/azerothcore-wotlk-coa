-- Guardian: enforce live 100 ms shared ICD on Hero's March raid aura (803524) and bind War Drums echo script (587253).
UPDATE `spell_proc` SET `Cooldown` = 100 WHERE `SpellId` = 803524;

DELETE FROM `spell_script_names` WHERE `spell_id` = 587253 AND `ScriptName` = 'spell_ascension_guardian_war_drums_echo';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (587253, 'spell_ascension_guardian_war_drums_echo');

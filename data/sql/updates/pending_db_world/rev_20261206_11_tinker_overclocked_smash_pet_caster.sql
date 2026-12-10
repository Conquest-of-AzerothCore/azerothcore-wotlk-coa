-- Tinker Overclocked Smash (806782) is cast by the pet itself, like Hardwired Haymaker: owner ruling Q-tk-6 B,
-- ADR docs/adr/conformance/tinker/0012-tinker-overclocked-smash-cast-by-pet.md. 806778 is the periodic trigger the
-- pet carries from Overclocked Machine (806757).
DELETE FROM `spell_script_names` WHERE `spell_id` = 806778 AND `ScriptName` = 'aura_ascension_tinker_lifecycle';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (806778, 'aura_ascension_tinker_lifecycle');

-- Nature's Call 800146: up to 3 enemies attacking the ally target attack the Primalist (680430).
DELETE FROM `spell_script_names` WHERE `spell_id` = 800146 AND `ScriptName` = 'spell_ascension_natures_call';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(800146, 'spell_ascension_natures_call');

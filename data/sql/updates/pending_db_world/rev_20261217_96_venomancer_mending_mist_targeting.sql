-- Mending Mist (800899, 502951-502957): allies without the caster's mist first (#16098)
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_ascension_venomancer_mending_mist_targets';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(800899, 'spell_ascension_venomancer_mending_mist_targets'),
(502951, 'spell_ascension_venomancer_mending_mist_targets'),
(502952, 'spell_ascension_venomancer_mending_mist_targets'),
(502953, 'spell_ascension_venomancer_mending_mist_targets'),
(502954, 'spell_ascension_venomancer_mending_mist_targets'),
(502955, 'spell_ascension_venomancer_mending_mist_targets'),
(502956, 'spell_ascension_venomancer_mending_mist_targets'),
(502957, 'spell_ascension_venomancer_mending_mist_targets');

-- Mending Mist (800899, 502951-502957) and its burst (803538-803545): injured allies first (#16098)
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_ascension_venomancer_mending_mist_targets';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(800899, 'spell_ascension_venomancer_mending_mist_targets'),
(502951, 'spell_ascension_venomancer_mending_mist_targets'),
(502952, 'spell_ascension_venomancer_mending_mist_targets'),
(502953, 'spell_ascension_venomancer_mending_mist_targets'),
(502954, 'spell_ascension_venomancer_mending_mist_targets'),
(502955, 'spell_ascension_venomancer_mending_mist_targets'),
(502956, 'spell_ascension_venomancer_mending_mist_targets'),
(502957, 'spell_ascension_venomancer_mending_mist_targets'),
(803538, 'spell_ascension_venomancer_mending_mist_targets'),
(803539, 'spell_ascension_venomancer_mending_mist_targets'),
(803540, 'spell_ascension_venomancer_mending_mist_targets'),
(803541, 'spell_ascension_venomancer_mending_mist_targets'),
(803542, 'spell_ascension_venomancer_mending_mist_targets'),
(803543, 'spell_ascension_venomancer_mending_mist_targets'),
(803544, 'spell_ascension_venomancer_mending_mist_targets'),
(803545, 'spell_ascension_venomancer_mending_mist_targets');

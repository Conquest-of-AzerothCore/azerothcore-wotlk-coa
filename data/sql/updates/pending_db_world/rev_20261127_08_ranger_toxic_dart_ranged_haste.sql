-- Ranger Toxic Dart 807237 and ranks 807324-807330 (Ranger ADR 0006, owner Q-sql-1 rows 13-20): ranged haste
-- divides the period and the duration. One row per rank accepted by spell_ascension_ranger_toxic_dart::Validate.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_ascension_ranger_toxic_dart' AND `spell_id` IN (807237,
    807324, 807325, 807326, 807327, 807328, 807329, 807330);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(807237, 'spell_ascension_ranger_toxic_dart'),
(807324, 'spell_ascension_ranger_toxic_dart'),
(807325, 'spell_ascension_ranger_toxic_dart'),
(807326, 'spell_ascension_ranger_toxic_dart'),
(807327, 'spell_ascension_ranger_toxic_dart'),
(807328, 'spell_ascension_ranger_toxic_dart'),
(807329, 'spell_ascension_ranger_toxic_dart'),
(807330, 'spell_ascension_ranger_toxic_dart');

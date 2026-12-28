-- Etching of the Leylines/Magi (and Greater) keep their cast-time amount through save and load
DELETE FROM `spell_script_names` WHERE `spell_id` IN (561236, 561242, 560295, 561243) AND `ScriptName` = 'spell_ascension_runemaster_etching_cast_amount';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(561236, 'spell_ascension_runemaster_etching_cast_amount'),
(561242, 'spell_ascension_runemaster_etching_cast_amount'),
(560295, 'spell_ascension_runemaster_etching_cast_amount'),
(561243, 'spell_ascension_runemaster_etching_cast_amount');

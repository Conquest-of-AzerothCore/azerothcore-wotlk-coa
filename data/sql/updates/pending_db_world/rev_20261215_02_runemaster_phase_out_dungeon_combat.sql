-- Phase Out 500671 also drops the Runemaster out of combat inside a dungeon (#15818)
DELETE FROM `spell_script_names`
WHERE `spell_id` = 500671 AND `ScriptName` = 'spell_ascension_runemaster_phase_out_dungeon_combat';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(500671, 'spell_ascension_runemaster_phase_out_dungeon_combat');

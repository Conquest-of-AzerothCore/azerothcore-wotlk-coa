-- Totemic Smash: its area damage strikes up to 5 enemies within 8 yards of the target, as its tooltip reads from
-- Pulverize's area spell 500945, with the target among the 5.
DELETE FROM `spell_script_names` WHERE `spell_id` = -800178 AND `ScriptName` = 'spell_ascension_totemic_smash';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (-800178, 'spell_ascension_totemic_smash');

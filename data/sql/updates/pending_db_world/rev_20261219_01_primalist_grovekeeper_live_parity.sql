UPDATE `spell_proc` SET `Cooldown` = 250 WHERE `SpellId` = 806536;
UPDATE `spell_proc` SET `Cooldown` = 100 WHERE `SpellId` = 803973;

DELETE FROM `spell_bonus_data` WHERE `entry` IN (500693, 520412);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(500693, 0, 0, 0.3, 0, 'Primalist: Boulder Dash - 0 SP, 0.30 AP per Ascension live'),
(520412, 0, 0, 0, 0, 'Primalist: Earthquake - base damage only per Ascension live');

DELETE FROM `spell_script_names`
WHERE (`spell_id` IN (504824, 505208) AND `ScriptName` = 'aura_ascension_grove_guardian_pulse')
   OR (`spell_id` = 500693 AND `ScriptName` = 'spell_ascension_boulder_dash_damage');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(500693, 'spell_ascension_boulder_dash_damage'),
(504824, 'aura_ascension_grove_guardian_pulse'),
(505208, 'aura_ascension_grove_guardian_pulse');

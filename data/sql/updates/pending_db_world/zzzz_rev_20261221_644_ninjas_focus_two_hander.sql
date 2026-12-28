-- Enchant Weapon - Ninja's Focus (968686, #16479) reads "This is 35% stronger if you are wielding a single two handed
-- weapon", like Strider. Its Agility buff (968746) takes the script that already does this for Strider's (20046).
DELETE FROM `spell_script_names` WHERE `spell_id` = 968746 AND `ScriptName` = 'spell_ascension_enchant_strider';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(968746, 'spell_ascension_enchant_strider');

-- Primal Rush (500696 chain): "You and your pet rush forward" when Spirit Beast Master 92148 is known.
DELETE FROM `spell_script_names` WHERE `spell_id` = -500696 AND `ScriptName` = 'spell_ascension_primal_rush_pet';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-500696, 'spell_ascension_primal_rush_pet');

-- Ranger Viper's Bite strike 803105 (Ranger ADR 0041, owner Q-r29-1 engine_hook): Nature damage against a poisoned target.
DELETE FROM `spell_script_names` WHERE `spell_id` = 803105 AND `ScriptName` = 'spell_ascension_ranger_vipers_bite_strike';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(803105, 'spell_ascension_ranger_vipers_bite_strike');

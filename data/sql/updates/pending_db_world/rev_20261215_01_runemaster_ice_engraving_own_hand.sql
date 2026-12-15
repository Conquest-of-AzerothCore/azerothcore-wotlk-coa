-- Ice Engraving 653266 rolls only on its own weapon's hits, as Fire 653211 and Air 653225 (#15349)
DELETE FROM `spell_script_names` WHERE `spell_id` = 653266 AND `ScriptName` = 'aura_ascension_runemaster_ice_engraving';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(653266, 'aura_ascension_runemaster_ice_engraving');

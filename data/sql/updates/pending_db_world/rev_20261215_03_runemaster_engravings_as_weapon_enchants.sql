-- Every weapon engraving proc rolls only on its own weapon's hits; a spell from no hand draws one of two engravings
-- (#15349). Water's proc aura 653216 now follows the engraved weapon like Air 653225 and Earth 653221.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 653214 AND `spell_effect` = 653216 AND `type` = 2;

DELETE FROM `spell_script_names` WHERE `spell_id` = 653214
    AND `ScriptName` = 'aura_ascension_runemaster_engraving_per_weapon';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(653214, 'aura_ascension_runemaster_engraving_per_weapon');

DELETE FROM `spell_script_names` WHERE `spell_id` = 653266 AND `ScriptName` = 'aura_ascension_runemaster_ice_engraving';
DELETE FROM `spell_script_names` WHERE `spell_id` IN (653216, 653221, 653266, 653267)
    AND `ScriptName` = 'aura_ascension_runemaster_engraving_hand';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(653216, 'aura_ascension_runemaster_engraving_hand'),
(653221, 'aura_ascension_runemaster_engraving_hand'),
(653266, 'aura_ascension_runemaster_engraving_hand'),
(653267, 'aura_ascension_runemaster_engraving_hand');

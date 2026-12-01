-- Shadowhide Infusion (312915) can proc from triggered spells, so it answered the bonus damage of a raid damage
-- aura with a Shadowhide Strike, which the aura answered again, up to the core's nested cast limit (#14494, #14509). The
-- tooltip limits the infusion to the wearer's abilities.
DELETE FROM `spell_script_names` WHERE `spell_id` = 312915 AND `ScriptName` = 'aura_ascension_shadowhide_infusion';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (312915, 'aura_ascension_shadowhide_infusion');

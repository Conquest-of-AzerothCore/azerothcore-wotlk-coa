-- Fierce Blow (975011) deals one melee swing of its caster everywhere, the way Ascension logged it (median
-- ratio 1.00 to a white swing). The Normal-dungeon spell factor and the Vaults/Road-only script give way to
-- one script for every creature.
DELETE FROM `coa_dungeon_normal_spell_damage` WHERE `spell_id` = 975011;
DELETE FROM `spell_script_names` WHERE `spell_id` = 975011 AND `ScriptName` IN ('spell_coa_custom_dungeon_fierce_blow', 'spell_coa_fierce_blow');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (975011, 'spell_coa_fierce_blow');

-- Douse (#13332): "Striking an enemy with Seismic spells" includes Seismic Grasp, whose hit deals no damage.
-- SpellTypeMask 5 lets non-damaging Seismic hits reach the aura script, which keeps every damaging trigger and
-- accepts a non-damaging hit only from Seismic Grasp (SpellFamilyFlags[2] 0x40000), so the Seismic Crash
-- application still adds no strike to its five periodic ones.
UPDATE `spell_proc` SET `SpellTypeMask` = 5 WHERE `SpellId` = 807558;
SET @ScriptName = 'aura_ascension_primalist_douse';
DELETE FROM `spell_script_names` WHERE `spell_id` = 807558 AND `ScriptName` = @ScriptName;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (807558, @ScriptName);

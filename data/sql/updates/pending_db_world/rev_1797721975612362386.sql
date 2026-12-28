DELETE FROM `spell_script_names` WHERE `spell_id` = 804849 AND `ScriptName` = 'aura_ascension_bloodmage_blood_shards';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(804849, 'aura_ascension_bloodmage_blood_shards');

DELETE FROM `spell_proc` WHERE `SpellId` = 804849;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(804849, 32, 0, 0, 0, 0, 262144, 1, 2, 3, 0, 0, 0, 100, 0, 0);

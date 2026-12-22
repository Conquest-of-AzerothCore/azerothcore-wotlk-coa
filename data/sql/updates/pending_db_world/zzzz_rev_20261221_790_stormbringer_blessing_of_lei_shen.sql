-- Blessing of Lei Shen healed for the damage taken from a level-scaled creature's real health, not for the damage
-- shown. Its heal is now a proc of Stormflow's damage ticks (tooltip: "heals you equal to the damage dealt").
DELETE FROM `spell_script_names` WHERE `spell_id` = 561228 AND `ScriptName` = 'aura_ascension_blessing_of_lei_shen';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(561228, 'aura_ascension_blessing_of_lei_shen');

DELETE FROM `spell_proc` WHERE `SpellId` = 561228;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(561228, 0, 22, 0, 65536, 0, 262144, 1, 2, 3, 0, 0, 0, 100, 0, 0);

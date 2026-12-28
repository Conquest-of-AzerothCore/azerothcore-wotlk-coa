-- Ale of The God-King (805780, 573064, 573224, 573225, 573077): proc on melee
-- spells (Crushing Blow, Ancestral Whirl) as well as melee auto-attacks, with a
-- 250 ms cooldown so simultaneous swing + melee spell hits do not double-proc.
DELETE FROM `spell_proc` WHERE `SpellId` IN (805780, 573064, 573224, 573225, 573077);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(805780, 0, 0, 0, 0, 0, 20, 1, 2, 9283, 2, 0, 0, 100, 250, 10),
(573064, 0, 0, 0, 0, 0, 20, 1, 2, 9283, 2, 0, 0, 100, 250, 10),
(573224, 0, 0, 0, 0, 0, 20, 1, 2, 9283, 2, 0, 0, 100, 250, 10),
(573225, 0, 0, 0, 0, 0, 20, 1, 2, 9283, 2, 0, 0, 100, 250, 10),
(573077, 0, 0, 0, 0, 0, 20, 1, 2, 9283, 2, 0, 0, 100, 250, 10);

-- God-King's Might (805785): let native SPELL_EFFECT_SCHOOL_DAMAGE run so
-- 5-target chaining, 0.60 bounce falloff, and melee critical strikes apply.
DELETE FROM `spell_script_names`
WHERE `spell_id` = 805785 AND `ScriptName` = 'spell_ascension_barbarian_conversion';

-- Honored Ancestor (51265): teach Crushing Blow (800478), Grab (800477), and
-- Odyn's Guidance (800476) through the native SUMMON_PET default-spell table.
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 51265;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`) VALUES
(51265, 0, 800478),
(51265, 1, 800477),
(51265, 2, 800476);

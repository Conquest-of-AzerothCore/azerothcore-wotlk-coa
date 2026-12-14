-- Owlbeast Talon procced but gave no buff: its randomizers (202151 and tiers 312762, 316762, 320762) use Ascension
-- effect 184, which the core leaves as EffectNULL. The script casts one of the five tooltip buffs at random.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_worldforged_owlbeast_talon_random'
  AND `spell_id` IN (202151, 312762, 316762, 320762);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(202151, 'spell_worldforged_owlbeast_talon_random'),
(312762, 'spell_worldforged_owlbeast_talon_random'),
(316762, 'spell_worldforged_owlbeast_talon_random'),
(320762, 'spell_worldforged_owlbeast_talon_random');

-- The tooltip reads a 10% chance; the base dummy's Spell.dbc ProcChance is 12.
DELETE FROM `spell_proc` WHERE `SpellId` = 202152;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202152, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 10, 0, 0);

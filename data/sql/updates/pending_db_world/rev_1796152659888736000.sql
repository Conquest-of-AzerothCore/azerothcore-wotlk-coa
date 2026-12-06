-- Worldforged items rebuilt from their in-game tooltips: Ancient Whetstone, Chillhammer, Lens of
-- Questionable Visions, Goblin Racing Boots, Aion of Desolation, Zapping Rod, Reliever's Burden and Murloc Crown.
-- The scripted checks live in AscensionWorldforgedItemProcs.cpp; the health check is a conditions row.

-- Ancient Whetstone - tier weapon enchant passives, all melee hits (DBC 10%); the base passive 201174 is
-- written by rev_20261122_956_ancient_whetstone_fire_proc.sql with the same values
DELETE FROM `spell_proc` WHERE `SpellId` IN (312475, 316475, 320475);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(312475, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316475, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320475, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- Chillhammer - Ice Bash on the next Physical ability against a marked target (script consumes the mark)
DELETE FROM `spell_proc` WHERE `SpellId` IN (202118, 312678, 316678, 320678);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202118, 1, 0, 0, 0, 0, 272, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312678, 1, 0, 0, 0, 0, 272, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316678, 1, 0, 0, 0, 0, 272, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320678, 1, 0, 0, 0, 0, 272, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- Lens of Questionable Visions - 10% on using the lens (script: only from its own use spell)
DELETE FROM `spell_proc` WHERE `SpellId` IN (202044, 312558, 316558, 320558);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202044, 0, 0, 0, 0, 0, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(312558, 0, 0, 0, 0, 0, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(316558, 0, 0, 0, 0, 0, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(320558, 0, 0, 0, 0, 0, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0);

-- Goblin Racing Boots - 25% Kaboom Carrot on using the boots (script: only from its own use spell)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304031, 313026, 317026, 321026);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304031, 0, 0, 0, 0, 0, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(313026, 0, 0, 0, 0, 0, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(317026, 0, 0, 0, 0, 0, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(321026, 0, 0, 0, 0, 0, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0);

-- Aion of Desolation - every Phantom Scythe hit grants a stack of attack power (script: only from the scythe)
DELETE FROM `spell_proc` WHERE `SpellId` IN (201144, 312425, 316425, 320425);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201144, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312425, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316425, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320425, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- Zapping Rod - 10% when dealing damage with spells or abilities, 5 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (201018, 312242, 316242, 320242);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201018, 0, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(312242, 0, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(316242, 0, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(320242, 0, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 5000, 0);

-- Reliever's Burden - 33% on melee hits against a target below 35% (base) / 50% (tiers), 4 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (202076, 312606, 316606, 320606);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202076, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 4000, 0),
(312606, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 4000, 0),
(316606, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 4000, 0),
(320606, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 4000, 0);

-- Murloc Crown - 10% on any direct damage, 5 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (304185, 313329, 317329, 321329);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304185, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(313329, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(317329, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(321329, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 5000, 0);

-- Chillhammer Ice Bash - the tooltips: base no scaling, tiers SP and AP 5.6% / 6.4% / 7.3%
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202117, 312677, 316677, 320677);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202117, 0, 0, 0, 0, 'Chillhammer Ice Bash (202117)'),
(312677, 0.056, 0, 0.056, 0, 'Chillhammer Ice Bash (312677)'),
(316677, 0.064, 0, 0.064, 0, 'Chillhammer Ice Bash (316677)'),
(320677, 0.073, 0, 0.073, 0, 'Chillhammer Ice Bash (320677)');

-- Aion of Desolation Phantom Scythe - the tooltips: base no scaling, tiers SP and AP 8% / 9.2% / 10.4%
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201142, 312421, 316421, 320421);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201142, 0, 0, 0, 0, 'Aion of Desolation Phantom Scythe (201142)'),
(312421, 0.08, 0, 0.08, 0, 'Aion of Desolation Phantom Scythe (312421)'),
(316421, 0.092, 0, 0.092, 0, 'Aion of Desolation Phantom Scythe (316421)'),
(320421, 0.104, 0, 0.104, 0, 'Aion of Desolation Phantom Scythe (320421)');

-- Script bindings. The Ancient Whetstone trinket equip auras (201176, 312474, 316474, 320474) remove the
-- whetstone weapon enchant (1005 base, 25189 tiers) when the trinket is unequipped; the enchant's own passives
-- (201174, 312475) remove it when the enchanted weapon is put in the bags.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_proc_from_spell' AND `spell_id` IN (202044,
  312558, 316558, 320558, 304031, 313026, 317026, 321026, 201144, 312425, 316425, 320425);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(202044, 'aura_worldforged_proc_from_spell'),
(312558, 'aura_worldforged_proc_from_spell'),
(316558, 'aura_worldforged_proc_from_spell'),
(320558, 'aura_worldforged_proc_from_spell'),
(304031, 'aura_worldforged_proc_from_spell'),
(313026, 'aura_worldforged_proc_from_spell'),
(317026, 'aura_worldforged_proc_from_spell'),
(321026, 'aura_worldforged_proc_from_spell'),
(201144, 'aura_worldforged_proc_from_spell'),
(312425, 'aura_worldforged_proc_from_spell'),
(316425, 'aura_worldforged_proc_from_spell'),
(320425, 'aura_worldforged_proc_from_spell');
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_chill_mark_proc' AND `spell_id` IN (202118,
  312678, 316678, 320678);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(202118, 'aura_worldforged_chill_mark_proc'),
(312678, 'aura_worldforged_chill_mark_proc'),
(316678, 'aura_worldforged_chill_mark_proc'),
(320678, 'aura_worldforged_chill_mark_proc');
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_whetstone_tier' AND `spell_id` IN (312475);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(312475, 'aura_worldforged_whetstone_tier');
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_whetstone_marker' AND `spell_id` IN (201176,
  312474, 316474, 320474);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(201176, 'aura_worldforged_whetstone_marker'),
(312474, 'aura_worldforged_whetstone_marker'),
(316474, 'aura_worldforged_whetstone_marker'),
(320474, 'aura_worldforged_whetstone_marker');
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_whetstone_enchant' AND `spell_id` IN (201174,
  312475);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(201174, 'aura_worldforged_whetstone_enchant'),
(312475, 'aura_worldforged_whetstone_enchant');

-- Reliever's Burden only procs on a target below 35% (base) / 50% (tiers) health
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 24 AND `SourceEntry` IN (202076, 312606, 316606, 320606);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(24, 0, 202076, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Reliever''s Burden: target below 35 percent health'),
(24, 0, 312606, 0, 0, 38, 1, 50, 2, 0, 0, 0, 0, '', 'Reliever''s Burden: target below 50 percent health'),
(24, 0, 316606, 0, 0, 38, 1, 50, 2, 0, 0, 0, 0, '', 'Reliever''s Burden: target below 50 percent health'),
(24, 0, 320606, 0, 0, 38, 1, 50, 2, 0, 0, 0, 0, '', 'Reliever''s Burden: target below 50 percent health');

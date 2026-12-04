-- Dungeon set bonuses whose proc dummies carry Spell.dbc ProcFlags 0 and had no spell_proc row, so
-- SpellMgr::LoadSpellProcs skipped them and they never procced. Chance stays 0 so the loader uses each record's own
-- ProcChance.
-- 823714 Necropile 3-piece, "Casting damaging spells": the Dreadmist 3-piece (823716) row, flags 69632.
-- 823713 Devout 3-piece, "Healing a target below 50% health": direct heals and heal ticks, flags 279552.
-- 823721 Wildheart 3-piece, "Directly Healing a target below 50% health": direct heals only, flags 17408.
-- 823724 Cadaverous and 823742 Deathbone 3-piece, "Hitting an enemy target for the first time": any landed damaging
-- hit, flags 69972 as the classic any-damage set rows.
DELETE FROM `spell_proc` WHERE `SpellId` IN (823713, 823714, 823721, 823724, 823742);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(823713, 0, 0, 0, 0, 0, 279552, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(823714, 0, 0, 0, 0, 0, 69632, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(823721, 0, 0, 0, 0, 0, 17408, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(823724, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(823742, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- Cadaverous and Deathbone 3-piece proc only while the target lacks the wearer's Imposing Presence mark 823706.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (823724, 823742)
  AND `ScriptName` = 'aura_ascension_tier_set_imposing_presence';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(823724, 'aura_ascension_tier_set_imposing_presence'),
(823742, 'aura_ascension_tier_set_imposing_presence');

-- Devout and Wildheart 3-piece proc only when the healed target was below half health before the heal and is not
-- at full health after it.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (823713, 823721)
  AND `ScriptName` = 'aura_ascension_tier_set_nurturing_touch';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(823713, 'aura_ascension_tier_set_nurturing_touch'),
(823721, 'aura_ascension_tier_set_nurturing_touch');

-- Devout and Wildheart 6-piece: Nurturing Intent 823755 stops refreshing while Depleted Soul 823756 (the 30 s
-- Mythical Protector cooldown) is on the wearer.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (823712, 823720)
  AND `ScriptName` = 'aura_ascension_tier_set_nurturing_intent';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(823712, 'aura_ascension_tier_set_nurturing_intent'),
(823720, 'aura_ascension_tier_set_nurturing_intent');

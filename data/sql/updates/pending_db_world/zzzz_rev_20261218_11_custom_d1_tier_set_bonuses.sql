-- Wire 3-piece and 6-piece dungeon tier set bonuses for the 6 custom D1 sets
-- (Tenacity 190, Thornheart 1230, Lightborne 1231, Courage 1232, Bravery 1233, Currents 1234).
-- Thornheart 3-piece (823722) is already wired in zzzz_rev_20261218_01_coa_items_transmog_wave1.sql.
-- Chance stays 0 so SpellMgr::LoadSpellProcs uses each record''s Spell.dbc ProcChance (100).
-- 823729 Currents and 823745 Lightborne 3-piece, "Healing a target below 50% health": direct heals and heal ticks, flags 279552.
-- 823734 Bravery, 823736 Courage and 823778 Tenacity 3-piece, "Hitting an enemy target for the first time": any landed
-- damaging hit, flags 69972.
DELETE FROM `spell_proc` WHERE `SpellId` IN (823729, 823734, 823736, 823745, 823778);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(823729, 0, 0, 0, 0, 0, 279552, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(823734, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(823736, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(823745, 0, 0, 0, 0, 0, 279552, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(823778, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- Bravery, Courage and Tenacity 3-piece proc only while the target lacks the wearer''s Imposing Presence mark 823706.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (823734, 823736, 823778)
    AND `ScriptName` = 'aura_ascension_tier_set_imposing_presence';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(823734, 'aura_ascension_tier_set_imposing_presence'),
(823736, 'aura_ascension_tier_set_imposing_presence'),
(823778, 'aura_ascension_tier_set_imposing_presence');

-- Currents and Lightborne 3-piece proc only when the healed target was below half health before the heal and is not
-- at full health after it.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (823729, 823745)
    AND `ScriptName` = 'aura_ascension_tier_set_nurturing_touch';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(823729, 'aura_ascension_tier_set_nurturing_touch'),
(823745, 'aura_ascension_tier_set_nurturing_touch');

-- Currents and Lightborne 6-piece: Nurturing Intent 823755 stops refreshing while Depleted Soul 823756 is on the wearer.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (823728, 823744)
    AND `ScriptName` = 'aura_ascension_tier_set_nurturing_intent';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(823728, 'aura_ascension_tier_set_nurturing_intent'),
(823744, 'aura_ascension_tier_set_nurturing_intent');

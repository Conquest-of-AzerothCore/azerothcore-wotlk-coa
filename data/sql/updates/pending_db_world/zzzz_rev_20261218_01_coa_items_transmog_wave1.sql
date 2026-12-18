-- Wave 1 pure-SQL world fixes for items and transmog/vanity (#10509, #13361, #14773, #16019).

-- #10509: Vestments of Insatiable Greed (295143) omitted Carapace of Insatiable Greed (295148, ItemSet 61237).
DELETE FROM `ethereal_bazaar_set_cache`
WHERE `cache_item` = 295143 AND `member_item` = 295148;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(295143, 295148, 11, 1);

-- #16019: Skyforged Ore-namental Attire (284101) omitted Skyforged Ore-namental Shirt (284118).
DELETE FROM `ethereal_bazaar_set_cache`
WHERE `cache_item` = 284101 AND `member_item` = 284118;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(284101, 284118, 9, 1);

-- #13361: Thornheart 3-piece proc dummy 823722 ("Casting damaging spells has a chance to unleash Mythical Rot")
-- carries Spell.dbc ProcFlags 0 and lacked a spell_proc row, matching sibling 823710/823714/823716 rows.
DELETE FROM `spell_proc` WHERE `SpellId` = 823722;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(823722, 0, 0, 0, 0, 0, 69632, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- #14773: Bloodforged Fiery Retributer (6019968) proc payload 909160 (Fire Strike) tooltip advertises
-- +0.01*$SP + 0.007*$AP scaling, but had no spell_bonus_data entry.
DELETE FROM `spell_bonus_data` WHERE `entry` = 909160;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(909160, 0.01, 0, 0.007, 0, 'Bloodforged Fiery Retributer - Fire Strike');

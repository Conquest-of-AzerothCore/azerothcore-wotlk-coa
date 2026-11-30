-- Primalist (class 31) earth fix wave, server values from the server Spell.dbc.
-- Quakeformer 680419 "Casting Wildclaw and Seismic abilities": the proc mask adds Seismic Smash 300693
-- (SpellFamilyFlags word2 0x400) and Seismic Wave 805462 (word1 0x100), the six-spell Seismic set
-- (80, 4194560, 263168) of Earth's Guidance plus Wildclaw (word0 0x1). The rest of the row is unchanged.
DELETE FROM `spell_proc` WHERE `SpellId` = 680419;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
`SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
`DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(680419, 0, 37, 81, 4194560, 263168, 69904, 7, 1, 0, 0, 0, 0, 25, 0, 0);

-- Volcanic Blast rank 2 681480 procs on every Physical or Nature critical strike like rank 1 680451
-- (ProcChance 100), per owner ruling OD-15. rev_20260919_20_coa_proc_chance_parity.sql set its Chance to 0,
-- which restored the DBC ProcChance 90; this file sorts after it, so its Chance 100 is the one that stays.
DELETE FROM `spell_proc` WHERE `SpellId` = 681480;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
`SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
`DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(681480, 9, 0, 0, 0, 0, 332116, 1, 2, 2, 2, 0, 0, 100, 0, 0);

-- Tooltip coefficients with no spell_bonus_data row: Earthquake (chain head 520412, periodic Nature damage of a
-- persistent area aura) and Earth's Embrace 806143 (periodic heal of effect 2).
DELETE FROM `spell_bonus_data` WHERE `entry` IN (520412, 806143);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(520412, 0, 0.3, 0, 0.15, 'Primalist: Earthquake - "${$m1+0+$spn*0.3+$AP*.15}" every $T1 sec'),
(806143, 0, 0.5, 0, 0, 'Primalist: Earth''s Embrace - "${$m2+0+$SP*.5}" every $t2 sec');

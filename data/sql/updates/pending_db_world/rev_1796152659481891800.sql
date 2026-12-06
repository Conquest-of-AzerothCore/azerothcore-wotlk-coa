-- Worldforged equip proc auras that trigger on dodge, parry, block or miss outcomes.
-- Chance 0 keeps the DBC ProcChance.

-- H1 Dodge / parry / block / miss outcomes
-- Chitensunder Greataxe (Chitinsunder Greataxe)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304247, 313446, 317446, 321446);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304247, 0, 0, 0, 0, 0, 20, 7, 2, 8304, 0, 0, 0, 0, 0, 0),
(313446, 0, 0, 0, 0, 0, 20, 7, 2, 8304, 0, 0, 0, 0, 0, 0),
(317446, 0, 0, 0, 0, 0, 20, 7, 2, 8304, 0, 0, 0, 0, 0, 0),
(321446, 0, 0, 0, 0, 0, 20, 7, 2, 8304, 0, 0, 0, 0, 0, 0);
-- Quel'thalas Commander Aegis
DELETE FROM `spell_proc` WHERE `SpellId` IN (202134, 312722, 316722, 320722);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202134, 0, 0, 0, 0, 0, 680, 7, 0, 16, 0, 0, 0, 0, 18000, 0),
(312722, 0, 0, 0, 0, 0, 680, 7, 0, 16, 0, 0, 0, 0, 18000, 0),
(316722, 0, 0, 0, 0, 0, 680, 7, 0, 16, 0, 0, 0, 0, 18000, 0),
(320722, 0, 0, 0, 0, 0, 680, 7, 0, 16, 0, 0, 0, 0, 18000, 0);
-- Tainted Wasteblade
DELETE FROM `spell_proc` WHERE `SpellId` IN (202139, 312733, 316733, 320733);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202139, 0, 0, 0, 0, 0, 40, 7, 0, 32, 0, 0, 0, 0, 3000, 0),
(312733, 0, 0, 0, 0, 0, 40, 7, 0, 32, 0, 0, 0, 0, 3000, 0),
(316733, 0, 0, 0, 0, 0, 40, 7, 0, 32, 0, 0, 0, 0, 3000, 0),
(320733, 0, 0, 0, 0, 0, 40, 7, 0, 32, 0, 0, 0, 0, 3000, 0);
-- The Master's Bottle
DELETE FROM `spell_proc` WHERE `SpellId` IN (201139, 312417, 316417, 320417);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201139, 0, 0, 0, 0, 0, 40, 7, 0, 32, 0, 0, 0, 0, 15000, 0),
(312417, 0, 0, 0, 0, 0, 40, 7, 0, 32, 0, 0, 0, 0, 15000, 0),
(316417, 0, 0, 0, 0, 0, 40, 7, 0, 32, 0, 0, 0, 0, 15000, 0),
(320417, 0, 0, 0, 0, 0, 40, 7, 0, 32, 0, 0, 0, 0, 15000, 0);
-- Soldiers Bulwark (Soldier's Bulwark)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304241, 313435, 317435, 321435);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304241, 0, 0, 0, 0, 0, 680, 7, 0, 8256, 0, 0, 0, 0, 30000, 0),
(313435, 0, 0, 0, 0, 0, 680, 7, 0, 8256, 0, 0, 0, 0, 30000, 0),
(317435, 0, 0, 0, 0, 0, 680, 7, 0, 8256, 0, 0, 0, 0, 30000, 0),
(321435, 0, 0, 0, 0, 0, 680, 7, 0, 8256, 0, 0, 0, 0, 30000, 0);
-- Tidal Focus (Tide Weaver Shell)
DELETE FROM `spell_proc` WHERE `SpellId` IN (313874, 317874, 321874, 901950);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313874, 0, 0, 0, 0, 0, 680, 7, 0, 8256, 0, 0, 0, 0, 0, 0),
(317874, 0, 0, 0, 0, 0, 680, 7, 0, 8256, 0, 0, 0, 0, 0, 0),
(321874, 0, 0, 0, 0, 0, 680, 7, 0, 8256, 0, 0, 0, 0, 0, 0),
(901950, 0, 0, 0, 0, 0, 680, 7, 0, 8256, 0, 0, 0, 0, 0, 0);
-- Eldara's Stargazer
DELETE FROM `spell_proc` WHERE `SpellId` IN (201045, 312271, 316271, 320271);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201045, 0, 0, 0, 0, 0, 69904, 7, 2, 12, 0, 0, 0, 0, 0, 0),
(312271, 0, 0, 0, 0, 0, 69904, 7, 2, 12, 0, 0, 0, 0, 0, 0),
(316271, 0, 0, 0, 0, 0, 69904, 7, 2, 12, 0, 0, 0, 0, 0, 0),
(320271, 0, 0, 0, 0, 0, 69904, 7, 2, 12, 0, 0, 0, 0, 0, 0);
-- Sentinel Sharpshooter
DELETE FROM `spell_proc` WHERE `SpellId` IN (304239, 313431, 317431, 321431);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304239, 0, 0, 0, 0, 0, 320, 7, 2, 4, 0, 0, 0, 0, 0, 0),
(313431, 0, 0, 0, 0, 0, 320, 7, 2, 4, 0, 0, 0, 0, 0, 0),
(317431, 0, 0, 0, 0, 0, 320, 7, 2, 4, 0, 0, 0, 0, 0, 0),
(321431, 0, 0, 0, 0, 0, 320, 7, 2, 4, 0, 0, 0, 0, 0, 0);

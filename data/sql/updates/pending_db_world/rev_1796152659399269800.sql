-- Worldforged equip proc auras with DBC ProcFlags 0 and no spell_proc row never procced.
-- Fixed-pattern groups; Chance 0 keeps the DBC ProcChance unless a group says otherwise. Base items share
-- their tiers' cooldown.

-- A1 Melee hits
-- Worn Grunt Axe, Mother's Loose Fang, Githyiss' Dripping Fang item spell (Dripping Fang, Mother's Loose Fang, Worn Gru
DELETE FROM `spell_proc` WHERE `SpellId` IN (313526, 317526, 321526, 355046);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313526, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317526, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321526, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(355046, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Garren's Pitchfork
DELETE FROM `spell_proc` WHERE `SpellId` IN (302995, 312777, 316777, 320777);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(302995, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(312777, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(316777, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(320777, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 45000, 0);
-- Gravedigger's Delight - Item spell (Gravedigger's Delight)
DELETE FROM `spell_proc` WHERE `SpellId` IN (303110, 312944, 316944, 320944);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303110, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 10000, 0),
(312944, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 10000, 0),
(316944, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 10000, 0),
(320944, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 10000, 0);
-- Snaggle's Engage Whistle
DELETE FROM `spell_proc` WHERE `SpellId` IN (303021, 312812, 316812, 320812);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303021, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312812, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316812, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320812, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Hull Breaker item entry spell (Hull Breaker)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304009, 312984, 316984, 320984);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304009, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(312984, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(316984, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(320984, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 30000, 0);
-- Venom infused screwdriver (Venom-Infused Screwdriver)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304152, 313264, 317264, 321264);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304152, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(313264, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317264, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321264, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- A2 Melee auto attacks only
-- Bleakheart Heartpiercer (Bleakheart Piercer, Scourgewarped Bow, Tarothae's Vow) - melee and ranged auto
-- attacks, because the bow carries the same proc
DELETE FROM `spell_proc` WHERE `SpellId` IN (313530, 317530, 321530, 355048);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313530, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317530, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321530, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(355048, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- A3 Melee abilities only
-- Toughened Gavel
DELETE FROM `spell_proc` WHERE `SpellId` IN (313889, 317889, 321889, 901962);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313889, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317889, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321889, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(901962, 0, 0, 0, 0, 0, 16, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- A4 Melee ability crits
-- Jungle Ring of Nature Influence (Nature's Defiance)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304102, 313164, 317164, 321164);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304102, 0, 0, 0, 0, 0, 16, 1, 2, 2, 0, 0, 0, 0, 25000, 0),
(313164, 0, 0, 0, 0, 0, 16, 1, 2, 2, 0, 0, 0, 0, 25000, 0),
(317164, 0, 0, 0, 0, 0, 16, 1, 2, 2, 0, 0, 0, 0, 25000, 0),
(321164, 0, 0, 0, 0, 0, 16, 1, 2, 2, 0, 0, 0, 0, 25000, 0);

-- B1 Melee and ranged hits
-- Ravenclaw Bone Necklace
DELETE FROM `spell_proc` WHERE `SpellId` IN (303036, 312823, 316823, 320823);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303036, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 8000, 0),
(312823, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 8000, 0),
(316823, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 8000, 0),
(320823, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 8000, 0);
-- Icon of Karn Maurados (Icon of Khan Maraudos)
DELETE FROM `spell_proc` WHERE `SpellId` IN (313198, 317198, 321198);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313198, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(317198, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(321198, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 45000, 0);

-- B2 Melee and ranged auto attacks
-- Stolen Lordaeron Jewel (Ancient Lordaeron Jewel)
DELETE FROM `spell_proc` WHERE `SpellId` IN (303037, 312827, 316827, 320827);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303037, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312827, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316827, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320827, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- B3 Physical damage (school 1)
-- Icon of Hakkar (Idol to Hakkar)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304196, 313355, 317355, 321355);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304196, 1, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(313355, 1, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(317355, 1, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(321355, 1, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 15000, 0);

-- C1 Ranged attacks
-- Bristlebow
DELETE FROM `spell_proc` WHERE `SpellId` IN (302997, 312781, 316781, 320781);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(302997, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312781, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316781, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320781, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Overwatch Bow, Rusty Defias Gun (Old Defias Gun, Overwatch Bow)
DELETE FROM `spell_proc` WHERE `SpellId` IN (302998, 312785, 316785, 320785);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(302998, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 8000, 0),
(312785, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 8000, 0),
(316785, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 8000, 0),
(320785, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 8000, 0);
-- Sorrow Bolter
DELETE FROM `spell_proc` WHERE `SpellId` IN (304165, 313288, 317288, 321288);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304165, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(313288, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317288, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321288, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- D1 Damaging spells (direct)
-- Ambereye Amulet
DELETE FROM `spell_proc` WHERE `SpellId` IN (304122, 313202, 317202, 321202);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304122, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(313202, 0, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(317202, 0, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(321202, 0, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 45000, 0);
-- Arctikus' Imbued Stick (Arctic Imbued Stick)
DELETE FROM `spell_proc` WHERE `SpellId` IN (303043, 312837, 316837, 320837);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303043, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312837, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316837, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320837, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Aurora Orb
DELETE FROM `spell_proc` WHERE `SpellId` IN (202125, 312698, 316698, 320698);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202125, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(312698, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(316698, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(320698, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0);
-- Bloodkeeper's Staff (Blood Keeper's Staff)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304194, 313351, 317351, 321351);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304194, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 20000, 0),
(313351, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 20000, 0),
(317351, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 20000, 0),
(321351, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 20000, 0);
-- Bonescourge Dagger
DELETE FROM `spell_proc` WHERE `SpellId` IN (202089, 312624, 316624, 320624);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202089, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312624, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316624, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320624, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Branch of Mourning
DELETE FROM `spell_proc` WHERE `SpellId` IN (201146, 312429, 316429, 320429);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201146, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 12000, 0),
(312429, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 12000, 0),
(316429, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 12000, 0),
(320429, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 12000, 0);
-- Crown of Stone
DELETE FROM `spell_proc` WHERE `SpellId` IN (304083, 313123, 317123, 321123);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304083, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(313123, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(317123, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(321123, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0);
-- Denflame Channeler
DELETE FROM `spell_proc` WHERE `SpellId` IN (202038, 312543, 316543, 320543);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202038, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312543, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316543, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320543, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Flamescale Spire
DELETE FROM `spell_proc` WHERE `SpellId` IN (201128, 312402, 316402, 320402);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201128, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 2000, 0),
(312402, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 2000, 0),
(316402, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 2000, 0),
(320402, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 2000, 0);
-- Focus of the Grand Scribe (Lyre of the Grand Scribe)
DELETE FROM `spell_proc` WHERE `SpellId` IN (201047, 312276, 316276, 320276);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201047, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(312276, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(316276, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(320276, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0);
-- Hive Regal Claw
DELETE FROM `spell_proc` WHERE `SpellId` IN (202096, 312639, 316639, 320639);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202096, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(312639, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(316639, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(320639, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0);
-- Moltenflow Tome
DELETE FROM `spell_proc` WHERE `SpellId` IN (201109, 312371, 316371, 320371);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201109, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(312371, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(316371, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(320371, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0);
-- The Eternal's Journal
DELETE FROM `spell_proc` WHERE `SpellId` IN (202093, 312632, 316632, 320632);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202093, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(312632, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(316632, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0),
(320632, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 30000, 0);
-- Zamael's Corrupted Twilight
DELETE FROM `spell_proc` WHERE `SpellId` IN (201075, 312324, 316324, 320324);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201075, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(312324, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(316324, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(320324, 0, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 5000, 0);

-- D2 Any direct damage (spells and attacks)
-- Water Binder's Staff (Water Binder)
DELETE FROM `spell_proc` WHERE `SpellId` IN (201020, 312246, 316246, 320246);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201020, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(312246, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(316246, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(320246, 0, 0, 0, 0, 0, 69972, 1, 2, 0, 0, 0, 0, 0, 5000, 0);

-- D3 School-limited damage
-- Bogcaller (Bogcaller Totem)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304061, 313095, 317095, 321095);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304061, 8, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(313095, 8, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(317095, 8, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(321095, 8, 0, 0, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 15000, 0);
-- Boom (Boom-Hammer)
DELETE FROM `spell_proc` WHERE `SpellId` IN (313897, 317897, 321897, 901965);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313897, 4, 0, 0, 0, 0, 327680, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317897, 4, 0, 0, 0, 0, 327680, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321897, 4, 0, 0, 0, 0, 327680, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(901965, 4, 0, 0, 0, 0, 327680, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Dalaran acuity (Dalaran Apprentice Stave)
DELETE FROM `spell_proc` WHERE `SpellId` IN (313901, 317901, 321901, 901967);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313901, 64, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(317901, 64, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(321901, 64, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(901967, 64, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0);
-- Windsong Totem
DELETE FROM `spell_proc` WHERE `SpellId` IN (202129, 312709, 316709, 320709);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202129, 8, 0, 0, 0, 0, 327680, 1, 2, 0, 0, 0, 0, 0, 18000, 0),
(312709, 8, 0, 0, 0, 0, 327680, 1, 2, 0, 0, 0, 0, 0, 18000, 0),
(316709, 8, 0, 0, 0, 0, 327680, 1, 2, 0, 0, 0, 0, 0, 18000, 0),
(320709, 8, 0, 0, 0, 0, 327680, 1, 2, 0, 0, 0, 0, 0, 18000, 0);
-- Libram of Amphibious Devotion
DELETE FROM `spell_proc` WHERE `SpellId` IN (304255, 313459, 317459, 321459);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304255, 2, 0, 0, 0, 0, 65552, 1, 2, 0, 0, 0, 0, 0, 3000, 0),
(313459, 2, 0, 0, 0, 0, 65552, 1, 2, 0, 0, 0, 0, 0, 3000, 0),
(317459, 2, 0, 0, 0, 0, 65552, 1, 2, 0, 0, 0, 0, 0, 3000, 0),
(321459, 2, 0, 0, 0, 0, 65552, 1, 2, 0, 0, 0, 0, 0, 3000, 0);

-- D4 School-limited spell crits
-- Gravecall Staff
DELETE FROM `spell_proc` WHERE `SpellId` IN (201156, 312444, 316444, 320444);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201156, 32, 0, 0, 0, 0, 65536, 1, 2, 2, 0, 0, 0, 0, 0, 0),
(312444, 32, 0, 0, 0, 0, 65536, 1, 2, 2, 0, 0, 0, 0, 0, 0),
(316444, 32, 0, 0, 0, 0, 65536, 1, 2, 2, 0, 0, 0, 0, 0, 0),
(320444, 32, 0, 0, 0, 0, 65536, 1, 2, 2, 0, 0, 0, 0, 0, 0);
-- Lava Absorbing Blade
DELETE FROM `spell_proc` WHERE `SpellId` IN (201114, 312379, 316379, 320379);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201114, 4, 0, 0, 0, 0, 65536, 1, 2, 2, 0, 0, 0, 0, 2000, 0),
(312379, 4, 0, 0, 0, 0, 65536, 1, 2, 2, 0, 0, 0, 0, 2000, 0),
(316379, 4, 0, 0, 0, 0, 65536, 1, 2, 2, 0, 0, 0, 0, 2000, 0),
(320379, 4, 0, 0, 0, 0, 65536, 1, 2, 2, 0, 0, 0, 0, 2000, 0);

-- E1 Periodic damage
-- Darkflight Totem - base 10% (DBC 25%) with an 8 sec cooldown. Totems cannot be equipped on CoA, so the base row
-- keeps its first-pass values instead of the tiers' 5 sec cooldown; revisit if totems become wearable.
DELETE FROM `spell_proc` WHERE `SpellId` IN (201131, 312406, 316406, 320406);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201131, 4, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 10, 8000, 0),
(312406, 4, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(316406, 4, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(320406, 4, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 5000, 0);
-- Lost Scout's Idol
DELETE FROM `spell_proc` WHERE `SpellId` IN (202080, 312610, 316610, 320610);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202080, 8, 0, 0, 0, 0, 262144, 3, 2, 0, 0, 0, 0, 0, 0, 0),
(312610, 8, 0, 0, 0, 0, 262144, 3, 2, 0, 0, 0, 0, 0, 0, 0),
(316610, 8, 0, 0, 0, 0, 262144, 3, 2, 0, 0, 0, 0, 0, 0, 0),
(320610, 8, 0, 0, 0, 0, 262144, 3, 2, 0, 0, 0, 0, 0, 0, 0);
-- Toxic (Syndicate Stinger)
DELETE FROM `spell_proc` WHERE `SpellId` IN (313905, 317905, 321905, 901969);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313905, 8, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317905, 8, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321905, 8, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(901969, 8, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Graveyard Slicer (Graveyard Striker)
DELETE FROM `spell_proc` WHERE `SpellId` IN (202091, 312628, 316628, 320628);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202091, 1, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(312628, 1, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(316628, 1, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 15000, 0),
(320628, 1, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 15000, 0);
-- Frostsaber Halbeard (Frostsaber Halberd)
DELETE FROM `spell_proc` WHERE `SpellId` IN (202121);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202121, 1, 0, 0, 0, 0, 262144, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- E2 Periodic healing
-- Corrupted Dragon Idol (Corrupted Dragon Eye)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304175, 313312, 317312, 321312);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304175, 8, 0, 0, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 35000, 0),
(313312, 8, 0, 0, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 35000, 0),
(317312, 8, 0, 0, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 35000, 0),
(321312, 8, 0, 0, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 35000, 0);
-- Guide to Elven Restoration - Vol. I
DELETE FROM `spell_proc` WHERE `SpellId` IN (303094, 312934, 316934, 320934);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303094, 0, 0, 0, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 15000, 0),
(312934, 0, 0, 0, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 15000, 0),
(316934, 0, 0, 0, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 15000, 0),
(320934, 0, 0, 0, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 15000, 0);

-- F1 Healing spells
-- Last Guardian
DELETE FROM `spell_proc` WHERE `SpellId` IN (304018, 312996, 316996, 320996);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304018, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 12000, 0),
(312996, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 12000, 0),
(316996, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 12000, 0),
(320996, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 12000, 0);
-- Riverheart Crest item entry spell (Riverheart Crest)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304020, 313000, 317000, 321000);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304020, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(313000, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(317000, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(321000, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 0, 0);

-- F2 Damage and healing spells
-- Blossoming growth Dummy proc (Staff of Twin Blossoms)
DELETE FROM `spell_proc` WHERE `SpellId` IN (316770, 320770);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(316770, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 40000, 0),
(320770, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 40000, 0);
-- Zaetar's blessing Dummy proc (Zaetar's Lost Heirloom)
DELETE FROM `spell_proc` WHERE `SpellId` IN (202825, 312766, 316766, 320766);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202825, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 35000, 0),
(312766, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 35000, 0),
(316766, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 35000, 0),
(320766, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 35000, 0);
-- Sunken Empire's Restoration Dummy Proc (Necklace of the Sunken Empire)
DELETE FROM `spell_proc` WHERE `SpellId` IN (202017, 312508, 316508, 320508);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202017, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 50000, 0),
(312508, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 50000, 0),
(316508, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 50000, 0),
(320508, 0, 0, 0, 0, 0, 81920, 3, 2, 0, 0, 0, 0, 0, 50000, 0);

-- F3 Any spell cast
-- Orb of Dawn
DELETE FROM `spell_proc` WHERE `SpellId` IN (304126, 313210, 317210, 321210);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304126, 0, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 45000, 0),
(313210, 0, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 45000, 0),
(317210, 0, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 45000, 0),
(321210, 0, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 45000, 0);
-- Sorrow's Light
DELETE FROM `spell_proc` WHERE `SpellId` IN (304079, 313116, 317116, 321116);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304079, 0, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 24000, 0),
(313116, 0, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 24000, 0),
(317116, 0, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 24000, 0),
(321116, 0, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 24000, 0);

-- G1 Struck by melee or ranged
-- Captain's Shield
DELETE FROM `spell_proc` WHERE `SpellId` IN (302999, 312789, 316789, 320789);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(302999, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(312789, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(316789, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(320789, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0);
-- Moarg saw shield (Mo'arg Saw Shield)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304222, 313414, 317414, 321414);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304222, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(313414, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(317414, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(321414, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0);
-- Stormgarde Buckler (Stromgarde Buckler)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304143, 313249, 317249, 321249);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304143, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 25000, 0),
(313249, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 25000, 0),
(317249, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 25000, 0),
(321249, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 25000, 0);
-- Tribal War Shield (Crystallized Shield)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304106, 313169, 317169, 321169);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304106, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 30000, 0),
(313169, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 30000, 0),
(317169, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 30000, 0),
(321169, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 30000, 0);
-- The Jitters
DELETE FROM `spell_proc` WHERE `SpellId` IN (303067, 312884, 316884, 320884);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303067, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(312884, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(316884, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(320884, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0);
-- Tide Turner
DELETE FROM `spell_proc` WHERE `SpellId` IN (303069, 312888, 316888, 320888);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303069, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 8000, 0),
(312888, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 8000, 0),
(316888, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 8000, 0),
(320888, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 8000, 0);
-- Tuel Rune Item (Beth'Amara Shard) - DBC chance (base 15%, tiers 8%), no cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (201052, 312283, 316283, 320283);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201052, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(312283, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(316283, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(320283, 0, 0, 0, 0, 0, 680, 1, 0, 0, 0, 0, 0, 0, 0, 0);

-- G2 Struck by melee only
-- Thunderer's Fur Cloak (Thunder Fur Cloak)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304114, 313181, 317181, 321181);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304114, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 0, 45000, 0),
(313181, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 0, 45000, 0),
(317181, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 0, 45000, 0),
(321181, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 0, 45000, 0);

-- G3 Taking direct damage
-- Thistlefur Fur Shroud
DELETE FROM `spell_proc` WHERE `SpellId` IN (303066, 312880, 316880, 320880);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303066, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(312880, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(316880, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 0, 0),
(320880, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 0, 0);

-- G4 Taking Fire damage
-- Shadowsilk Seared Cuirass
DELETE FROM `spell_proc` WHERE `SpellId` IN (304206, 313376, 317376, 321376);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304206, 4, 0, 0, 0, 0, 1048576, 0, 0, 0, 0, 0, 0, 0, 5000, 0),
(313376, 4, 0, 0, 0, 0, 1048576, 0, 0, 0, 0, 0, 0, 0, 5000, 0),
(317376, 4, 0, 0, 0, 0, 1048576, 0, 0, 0, 0, 0, 0, 0, 5000, 0),
(321376, 4, 0, 0, 0, 0, 1048576, 0, 0, 0, 0, 0, 0, 0, 5000, 0);

-- I1 Killing a target that yields XP/honor
-- The Undying Eye
DELETE FROM `spell_proc` WHERE `SpellId` IN (304124, 313206, 317206, 321206);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304124, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 45000, 0),
(313206, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 10000, 0),
(317206, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 10000, 0),
(321206, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 10000, 0);

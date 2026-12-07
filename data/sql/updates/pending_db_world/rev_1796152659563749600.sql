-- Worldforged equip proc auras that trigger from named class spells (SpellFamily masks).
-- Chance 0 keeps the DBC ProcChance.

-- J1 Class spell named (needs SpellFamily mask)
-- Hatefury Skull Totem
DELETE FROM `spell_proc` WHERE `SpellId` IN (304139, 313239, 317239, 321239);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304139, 0, 11, 1024, 0, 0, 65536, 1, 2, 0, 2, 0, 0, 0, 8000, 0),
(313239, 0, 11, 1024, 0, 0, 65536, 1, 2, 0, 2, 0, 0, 0, 8000, 0),
(317239, 0, 11, 1024, 0, 0, 65536, 1, 2, 0, 2, 0, 0, 0, 8000, 0),
(321239, 0, 11, 1024, 0, 0, 65536, 1, 2, 0, 2, 0, 0, 0, 8000, 0);
-- Heretical Libram
DELETE FROM `spell_proc` WHERE `SpellId` IN (304135, 313231, 317231, 321231);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304135, 0, 10, 8388608, 32768, 0, 16, 1, 2, 0, 2, 0, 0, 0, 45000, 0),
(313231, 0, 10, 8388608, 32768, 0, 16, 1, 2, 0, 2, 0, 0, 0, 45000, 0),
(317231, 0, 10, 8388608, 32768, 0, 16, 1, 2, 0, 2, 0, 0, 0, 45000, 0),
(321231, 0, 10, 8388608, 32768, 0, 16, 1, 2, 0, 2, 0, 0, 0, 45000, 0);
-- Libram of Ancient Warding
DELETE FROM `spell_proc` WHERE `SpellId` IN (202060, 312577, 316577, 320577);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202060, 0, 10, 8388608, 0, 8, 256, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(312577, 0, 10, 8388608, 0, 8, 256, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(316577, 0, 10, 8388608, 0, 8, 256, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(320577, 0, 10, 8388608, 0, 8, 256, 7, 2, 0, 0, 0, 0, 0, 0, 0);
-- Libram of the Third Host
DELETE FROM `spell_proc` WHERE `SpellId` IN (304137, 313235, 317235, 321235);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304137, 0, 10, 0, 32768, 0, 16, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(313235, 0, 10, 0, 32768, 0, 16, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(317235, 0, 10, 0, 32768, 0, 16, 1, 2, 0, 0, 0, 0, 0, 45000, 0),
(321235, 0, 10, 0, 32768, 0, 16, 1, 2, 0, 0, 0, 0, 0, 45000, 0);
-- Lost Faith
DELETE FROM `spell_proc` WHERE `SpellId` IN (304230, 313421, 317421, 321421);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304230, 0, 10, 3221225472, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(313421, 0, 10, 3221225472, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(317421, 0, 10, 3221225472, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(321421, 0, 10, 3221225472, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 0, 0, 0);
-- Firebrand Libram
DELETE FROM `spell_proc` WHERE `SpellId` IN (201100, 312358, 316358, 320358);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201100, 0, 10, 8388608, 0, 0, 16, 1, 2, 0, 2, 0, 0, 0, 0, 0),
(312358, 0, 10, 8388608, 0, 0, 16, 1, 2, 0, 2, 0, 0, 0, 0, 0),
(316358, 0, 10, 8388608, 0, 0, 16, 1, 2, 0, 2, 0, 0, 0, 0, 0),
(320358, 0, 10, 8388608, 0, 0, 16, 1, 2, 0, 2, 0, 0, 0, 0, 0);
-- Hivebreaker's Ward (Hivebreakers' Ward)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304148, 313260, 317260, 321260);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304148, 0, 11, 1048576, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(313260, 0, 11, 1048576, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317260, 0, 11, 1048576, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321260, 0, 11, 1048576, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0);
-- Stonewalker's Totem
DELETE FROM `spell_proc` WHERE `SpellId` IN (202034, 312538, 316538, 320538);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202034, 0, 11, 1048576, 0, 0, 65536, 1, 2, 0, 0, 2, 0, 0, 0, 0),
(312538, 0, 11, 1048576, 0, 0, 65536, 1, 2, 0, 0, 2, 0, 0, 0, 0),
(316538, 0, 11, 1048576, 0, 0, 65536, 1, 2, 0, 0, 2, 0, 0, 0, 0),
(320538, 0, 11, 1048576, 0, 0, 65536, 1, 2, 0, 0, 2, 0, 0, 0, 0);
-- Idol of Aerie (Idol of the Aerie)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304088, 313134, 317134, 321134);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304088, 0, 7, 16, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(313134, 0, 7, 16, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(317134, 0, 7, 16, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(321134, 0, 7, 16, 0, 0, 262144, 2, 2, 0, 0, 0, 0, 0, 0, 0);
-- Idol of Breathing Life
DELETE FROM `spell_proc` WHERE `SpellId` IN (201183, 312487, 316487, 320487);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201183, 0, 7, 0, 4194308, 0, 16384, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(312487, 0, 7, 0, 4194308, 0, 16384, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(316487, 0, 7, 0, 4194308, 0, 16384, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(320487, 0, 7, 0, 4194308, 0, 16384, 7, 2, 0, 0, 0, 0, 0, 0, 0);
-- Idol of the Broodmother
DELETE FROM `spell_proc` WHERE `SpellId` IN (304099, 313156, 317156, 321156);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304099, 0, 11, 0, 8, 0, 16384, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(313156, 0, 11, 0, 8, 0, 16384, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(317156, 0, 11, 0, 8, 0, 16384, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(321156, 0, 11, 0, 8, 0, 16384, 7, 1, 0, 0, 0, 0, 0, 0, 0);
-- Relic of Grim Wrath (Grimtotem Relic)
DELETE FROM `spell_proc` WHERE `SpellId` IN (304170, 313299, 317299, 321299);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304170, 0, 7, 1, 0, 0, 65536, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(313299, 0, 7, 1, 0, 0, 65536, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(317299, 0, 7, 1, 0, 0, 65536, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(321299, 0, 7, 1, 0, 0, 65536, 7, 1, 0, 0, 0, 0, 0, 0, 0);
-- Stonebloom Idol
DELETE FROM `spell_proc` WHERE `SpellId` IN (202041, 312550, 316550, 320550);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202041, 0, 7, 0, 1, 0, 4096, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(312550, 0, 7, 0, 1, 0, 4096, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(316550, 0, 7, 0, 1, 0, 4096, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(320550, 0, 7, 0, 1, 0, 4096, 7, 2, 0, 0, 0, 0, 0, 0, 0);
-- Timbermaw Idol
DELETE FROM `spell_proc` WHERE `SpellId` IN (202149, 312757, 316757, 320757);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202149, 0, 7, 524288, 0, 64, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(312757, 0, 7, 524288, 0, 64, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(316757, 0, 7, 524288, 0, 64, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(320757, 0, 7, 524288, 0, 64, 1024, 7, 1, 0, 0, 0, 0, 0, 0, 0);
-- Totem of Venc
DELETE FROM `spell_proc` WHERE `SpellId` IN (201030, 312251, 316251, 320251);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201030, 0, 11, 0, 16, 0, 16, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(312251, 0, 11, 0, 16, 0, 16, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(316251, 0, 11, 0, 16, 0, 16, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(320251, 0, 11, 0, 16, 0, 16, 7, 2, 0, 0, 0, 0, 0, 0, 0);
-- Thermal Pendant - Frost (Thermal Pendant)
DELETE FROM `spell_proc` WHERE `SpellId` IN (202108, 202110, 312659, 316659, 320659);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202108, 16, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(202110, 4, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(312659, 16, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(316659, 16, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0),
(320659, 16, 0, 0, 0, 0, 81920, 7, 1, 0, 0, 0, 0, 0, 0, 0);
-- Chillhammer
DELETE FROM `spell_proc` WHERE `SpellId` IN (202115, 312675, 316675, 320675);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202115, 16, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(312675, 16, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(316675, 16, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(320675, 16, 0, 0, 0, 0, 65808, 1, 2, 0, 0, 0, 0, 0, 0, 0);

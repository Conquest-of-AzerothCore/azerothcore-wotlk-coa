-- Worldforged ranged procs whose DBC proc chance is 0.
-- Stormpiercer: 2 procs per minute on ranged attacks (its tooltip names no chance; Worldforged balance decision).
-- Maestra's Training Longbow: 2 procs per minute, 12 sec cooldown
-- (stated on the tiers, applied to the base as well).

-- Stormpiercer
DELETE FROM `spell_proc` WHERE `SpellId` IN (304116, 313185, 317185, 321185);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304116, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 2, 0, 0, 0),
(313185, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 2, 0, 0, 0),
(317185, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 2, 0, 0, 0),
(321185, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 2, 0, 0, 0);

-- Maestra's Training Longbow
DELETE FROM `spell_proc` WHERE `SpellId` IN (303020, 312808, 316808, 320808);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303020, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 2, 0, 12000, 0),
(312808, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 2, 0, 12000, 0),
(316808, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 2, 0, 12000, 0),
(320808, 0, 0, 0, 0, 0, 320, 1, 2, 0, 0, 0, 2, 0, 12000, 0);

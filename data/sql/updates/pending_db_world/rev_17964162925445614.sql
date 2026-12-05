DELETE FROM `spell_proc` WHERE `SpellId` = 520168;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(520168, 0, 28, 0, 0, 1024, 65536, 7, 1, 0, 8, 0, 0, 100, 0, 1);

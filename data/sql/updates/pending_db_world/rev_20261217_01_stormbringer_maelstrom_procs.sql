DELETE FROM `spell_proc` WHERE `SpellId` IN (567559, 707542);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(567559, 0, 22, 0, 32769, 0, 65536, 1, 2, 3, 0, 0, 0, 100, 100, 0),
(707542, 0, 22, 32768, 0, 0, 65536, 1, 2, 0, 2, 0, 0, 60, 1000, 0);

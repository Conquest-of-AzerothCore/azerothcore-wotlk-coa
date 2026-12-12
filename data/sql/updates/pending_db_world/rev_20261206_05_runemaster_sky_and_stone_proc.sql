DELETE FROM `spell_proc` WHERE `SpellId` = 560053;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(560053, 0, 38, 0, 0x00060000, 0, 0x00010000, 0x1, 0x2, 0, 0x2, 0, 0, 0, 0, 0);

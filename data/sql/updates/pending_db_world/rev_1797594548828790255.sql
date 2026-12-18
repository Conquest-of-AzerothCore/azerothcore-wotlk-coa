-- Venomancer Beetle Form (Effect) 804288 -> Rage Generation 804099 (+10 Rage):
-- physical hits taken (normal, critical, or absorbed), 1000 ms ICD.
DELETE FROM `spell_proc` WHERE `SpellId` = 804288;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(804288, 1, 0, 0, 0, 0, 139944, 1, 0, 1027, 2, 0, 0, 100, 1000, 0);

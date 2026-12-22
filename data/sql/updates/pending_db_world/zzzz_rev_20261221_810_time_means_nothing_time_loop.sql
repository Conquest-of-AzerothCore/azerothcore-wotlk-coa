-- Time Means Nothing (572357): Chromatic Shards cast by Time Loop are triggered casts and must also apply 572405.
-- Source: Spell.dbc 572357 tooltip; live combat logs of 2026-08, where Time Loop shards apply it.
DELETE FROM `spell_proc` WHERE `SpellId` = 572357;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(572357, 0, 28, 0, 4096, 33554432, 65536, 1, 2, 0, 2, 0, 0, 100, 0, 0);

-- Runemaster live parity (Ascension Aug 2026 Patch M logs):
-- 1) Weapon Engravings (653211, 653216, 653221, 653225, 653266, 653267) allow triggered direct-damage spells to proc
--    (PROC_ATTR_TRIGGERED_CAN_PROC = 2). Engraving payload spells are blocked from re-proccing engravings in C++.
-- 2) Arcane Engraving (653267) has no 5-second proc internal cooldown on Ascension live.
-- 3) Leyfrost (712464) includes Fracture (803018, SpellFamilyFlags[2] & 0x04000000 = 67108864).
UPDATE `spell_proc` SET `AttributesMask` = `AttributesMask` | 2 WHERE `SpellId` IN (653211, 653216, 653221, 653225, 653266, 653267);
UPDATE `spell_proc` SET `Cooldown` = 0 WHERE `SpellId` = 653267;
UPDATE `spell_proc` SET `SpellFamilyMask2` = `SpellFamilyMask2` | 67108864 WHERE `SpellId` = 712464;

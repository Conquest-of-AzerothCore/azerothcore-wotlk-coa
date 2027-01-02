-- Rose of Remembrance (Passive) 23994, worn through items 1414520, 7414520 and 7714520, rolled 35% on every direct heal
-- with no internal cooldown, so its 15 sec buff 23995 stayed up almost permanently. The client data names no cooldown;
-- 45 sec is an owner ruling of 2027-01-02.
DELETE FROM `spell_proc` WHERE `SpellId` = 23994;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(23994, 0, 0, 0, 0, 0, 16384, 2, 2, 0, 0, 0, 0, 35, 45000, 0);

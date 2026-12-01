-- Natural Efficiency (706167): it heals on every root, stun or incapacitate, so a triggered spell's control effect
-- counts too. Same entry as the one generated from the DBC, plus PROC_ATTR_TRIGGERED_CAN_PROC (2).
DELETE FROM `spell_proc` WHERE `SpellId` = 706167;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(706167, 0, 0, 0, 0, 0, 174760, 7, 2, 0, 2, 0, 0, 100, 0, 0);

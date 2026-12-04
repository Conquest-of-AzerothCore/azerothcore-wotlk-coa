--
-- Neptulon's Wrath (#14775): drop PROC_ATTR_TRIGGERED_CAN_PROC (AttributesMask 2 -> 0) on 537250 so triggered
-- direct-damage procs (such as Body of Lightning 800406 or Douse 807559) do not trigger Froststorm 537252,
-- matching Spell.dbc (no SPELL_ATTR3_CAN_PROC_FROM_PROCS) and the other Exhaustion raid damage auras.
DELETE FROM `spell_proc` WHERE `SpellId` = 537250;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
`SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
`DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(537250, 0, 0, 0, 0, 0, 69972, 1, 2, 3, 0, 0, 0, 100, 0, 0);

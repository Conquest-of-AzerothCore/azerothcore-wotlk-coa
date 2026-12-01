-- Time Out! (802229 / 803896 / 803897) reads "While active, your damage taken is reduced by $s1% but any direct
-- damage taken may end the effect." (#14389). The ranks carry ProcChance 70, the DBC value behind "may", and
-- Titan's Gaze 804462 ("Your Time Out! no longer breaks on damage") confirms that breaking is the baseline.
-- Nothing ended Time Out! on damage: no interrupt flag, spell_proc row or script.
-- ProcFlags 139944 = taken melee auto attack 0x8 | taken melee damage-class spell 0x20 | taken ranged auto attack
-- 0x80 | taken ranged damage-class spell 0x200 | taken negative no-class spell 0x2000 | taken negative magic
-- damage-class spell 0x20000; PROC_FLAG_TAKEN_PERIODIC is left out, so damage over time never breaks it.
-- SpellTypeMask 1 = damage, SpellPhaseMask 2 = hit, HitMask 0 = the default hit results. AttributesMask 2
-- (PROC_ATTR_TRIGGERED_CAN_PROC) lets triggered direct-damage spells count. Chance 70 is the ranks' ProcChance.
-- aura_ascension_time_out_break skips Titan's Gaze owners and removes the rank; the linked-spell rows from
-- rev_20260923_4804_time_out_cancel.sql then remove the stasis 802228.
DELETE FROM `spell_proc` WHERE `SpellId` IN (802229, 803896, 803897);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
`SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
`DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(802229, 0, 0, 0, 0, 0, 139944, 1, 2, 0, 2, 0, 0, 70, 0, 0),
(803896, 0, 0, 0, 0, 0, 139944, 1, 2, 0, 2, 0, 0, 70, 0, 0),
(803897, 0, 0, 0, 0, 0, 139944, 1, 2, 0, 2, 0, 0, 70, 0, 0);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (802229, 803896, 803897)
AND `ScriptName` = 'aura_ascension_time_out_break';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(802229, 'aura_ascension_time_out_break'),
(803896, 'aura_ascension_time_out_break'),
(803897, 'aura_ascension_time_out_break');

-- Beatdown 705047 (claim 203): "Chance increased by 15% while wielding a polearm." The passive's 10 sec periodic
-- Effect[2] casts the helper 706586 (EquippedItemClass 2, EquippedItemSubClassMask 64 polearm,
-- SPELLMOD_CHANCE_OF_SUCCESS +15 on Beatdown's own proc chance). 706586 is not passive, so Spell::CheckItems asks
-- Player::HasItemFitToSpellRequirements, whose "keep active non-passive auras when disarmed" branch answers true for an
-- aura spell when no fitting weapon sits in any slot: the helper was cast with a dagger set or with no weapon and the
-- chance read 20% instead of 5%. The engine branch serves every class and is left as it is; the Ranger polearm gate
-- (spell_ascension_ranger_polearm_gate, AscensionRangerSecondary.cpp, OnCheckCast on the main hand weapon) already
-- binds the three sibling helpers 803854, 707887 and 712481 (rev_20260928_81, _83, _84) and is bound to 706586 here.
-- A helper already up when the polearm leaves stays for the rest of its 11 sec duration (Ranger ADR 0027).
DELETE FROM `spell_script_names` WHERE `spell_id` = 706586 AND `ScriptName` = 'spell_ascension_ranger_polearm_gate';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(706586, 'spell_ascension_ranger_polearm_gate');

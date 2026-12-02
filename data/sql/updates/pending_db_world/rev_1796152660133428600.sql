-- Smuggled Arcane Crystal - Corrupted Essence ends with the crystal's buff.
-- Each damaging or healing cast refreshes the 15 sec essence, so while casting it never expired and outlived the
-- 60 spell power buff. A negative trigger and effect link removes the essence when the buff aura is removed
-- (expiry, cancel or death). Works with the current worldserver; no script needed.
DELETE FROM `spell_linked_spell` WHERE `type` = 0 AND (`spell_trigger`, `spell_effect`) IN ((-901981, -901973),
  (-313918, -313919), (-317918, -317919), (-321918, -321919));
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(-901981, -901973, 0, 'Smuggled Arcane Crystal - remove Corrupted Essence when the buff ends'),
(-313918, -313919, 0, 'Smuggled Arcane Crystal (T1) - remove Corrupted Essence when the buff ends'),
(-317918, -317919, 0, 'Smuggled Arcane Crystal (T2) - remove Corrupted Essence when the buff ends'),
(-321918, -321919, 0, 'Smuggled Arcane Crystal (T3) - remove Corrupted Essence when the buff ends');

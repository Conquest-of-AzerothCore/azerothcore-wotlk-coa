-- Earthmother's Precision (#13257): only Seismic Crash applies the spell-hit debuff 555724, as the 555723 tooltip
-- states. ProcFlags 332116 included PROC_FLAG_DONE_MELEE_AUTO_ATTACK (0x4), which bypasses the Seismic Crash family
-- mask, so every landed white swing reset the debuff to 15 seconds. 332112 keeps every other trigger flag.
UPDATE `spell_proc` SET `ProcFlags` = 332112 WHERE `SpellId` = 555723;

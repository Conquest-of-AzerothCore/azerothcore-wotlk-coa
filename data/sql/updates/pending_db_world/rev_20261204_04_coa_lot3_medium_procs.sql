-- Clear PROC_ATTR_TRIGGERED_CAN_PROC on broad unmasked procs for Ranger
-- (Dream Flowers 92117, Petalkeeper 520925, Red Dream 521451) and
-- Stormbringer (Storm Ascendance 681110), and enforce the live 500 ms
-- internal cooldown on Chronomancer's Ahead of the Game (560948) while
-- preserving its live triggered-spell proc admission.
UPDATE `spell_proc` SET `AttributesMask` = `AttributesMask` & ~2 WHERE `SpellId` IN (92117, 520925, 521451, 681110);
UPDATE `spell_proc` SET `Cooldown` = 500 WHERE `SpellId` = 560948;

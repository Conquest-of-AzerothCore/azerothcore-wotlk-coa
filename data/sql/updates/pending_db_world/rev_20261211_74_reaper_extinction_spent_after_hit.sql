-- Extinction 560414 was spent when Slaughter was cast, so Crimson Death's extra Slaughter, cast at the hit, no
-- longer had the health exemption and was refused above 35% health (#15409). It is now spent when the cast finishes.
UPDATE `spell_proc` SET `SpellPhaseMask` = 4 WHERE `SpellId` = 560414;

-- Turn the Blade 707170: a parried melee ability deals no damage and is typed NO_DMG_HEAL, so it must reach the proc.
UPDATE `spell_proc` SET `SpellTypeMask` = 5 WHERE `SpellId` = 707170;

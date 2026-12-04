-- Vanguard's Shield 804383: an incoming magic or none-class harmful spell reaches the proc (stack loss).
UPDATE `spell_proc` SET `ProcFlags` = 139308 WHERE `SpellId` = 804383;
-- Reflective Shield 300927: the reflect event carries no damage, so it is typed NO_DMG_HEAL.
UPDATE `spell_proc` SET `SpellTypeMask` = 5 WHERE `SpellId` = 300927;

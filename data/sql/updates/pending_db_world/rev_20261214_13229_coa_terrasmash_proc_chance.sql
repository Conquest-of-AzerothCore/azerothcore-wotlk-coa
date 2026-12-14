-- Terrasmash 706220 (#13229, owner ruling 2026-12-14): off-hand damage launches a Geode at 60%, up from 30%, as the
-- live patch of 20-22 August 2026 states ("Terrasmash now has a 60% chance to proc up from 30%."). Spell.dbc keeps
-- ProcChance 30, so the Description's $h is replaced by the literal 60.
UPDATE `spell_proc` SET `Chance` = 60 WHERE `SpellId` = 706220;

DELETE FROM `coa_client_spell_description` WHERE `ID` = 706220;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`) VALUES
(706220, 'Damage dealt by your off hand weapon now has a 60% chance to launch a |cffffffffGeode|r at the enemy.@s:804002:0@');

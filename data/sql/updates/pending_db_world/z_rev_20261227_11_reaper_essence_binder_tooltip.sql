-- Essence Binder (Reaper, Domination talent). Values match AscensionReaperSpellContracts.cpp: +3% maximum health on the
-- Reaper (800436) and -10% Attack Power on the target (800437), both 12 sec. The first sentence of 560919 is unchanged.
-- 800437 is the debuff on the enemy: its client text named Strength and Stamina, which it never reduced.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (560919, 800437);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(560919, '|cffffffffSoul Strike|r now steals some of the target\'s Strength for $800436d, granting it to you at increased value.\r\n\r\nFor the same duration, your maximum health is increased by 3% and the target\'s Attack Power is reduced by 10%.', NULL),
(800437, '', 'Attack Power reduced by 10%.');

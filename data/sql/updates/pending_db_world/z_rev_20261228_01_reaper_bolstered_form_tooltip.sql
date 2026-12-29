-- Bolstered Form (Reaper). Values match AscensionReaperSpellContracts.cpp: 25% parry chance and 25% less damage taken for
-- 15 sec. The client data still holds 30% armor and 30% parry, so both numbers are written out here.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 680337;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(680337, 'Assume a bolstered form for $d, generating $/10;359505s1 Runic Power, reducing all damage taken by 25% and increasing your parry chance by 25%.', 'Damage taken reduced by 25%. Parry chance increased by 25%.');

-- Resources of the Earth 560548 (#14822, owner ruling 2026-12-14): the Spell.dbc Description reads "citical
-- strikes". The streamed Description is the Spell.dbc text with that word corrected; the ToolTip stays the DBC one.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 560548;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(560548, 'Increases your critical strike chance by $s2% and your critical strikes now grant allies |cffffffffReplenishment|r.@s:1257670:0@', NULL);

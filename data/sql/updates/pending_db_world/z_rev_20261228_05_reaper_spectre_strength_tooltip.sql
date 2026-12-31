-- Spectre Strength (Reaper class talent): the armor penetration half is now a
-- percentage of the armor penetration you already have, like the Strength half.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (804671, 807886);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(804671, 'Increases your total Strength by $s1% and your total Armor penetration by $s2% of its value.', NULL),
(807886, 'Increases your total Strength by $s1% and your total Armor penetration by $s2% of its value.', NULL);

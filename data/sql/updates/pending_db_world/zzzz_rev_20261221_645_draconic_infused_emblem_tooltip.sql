-- Draconic Infused Emblem (#12631): the client text of Chromatic Infusion (27675) left out the level term and read
-- 5 spell power, while the server gives 100 at level 60. Text only.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 27675;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(27675, 'Increases your spell power by ${$m1+$ppl1} for $d.', '');

-- Gatorbite Axe and Kang the Decapitator (#16339): the client texts of their bleeds (21948, 17153) left out the level
-- term or the 10 ticks and read 1 and 75 damage, while the server deals 250 and 740 at level 60 (it truncates each tick; the text shows 748).
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (17153, 21948);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(17153, 'Wounds the target causing them to bleed for ${($m1+$ppl1)*10} damage over $d.', ''),
(21948, 'Wounds the target causing them to bleed for ${($m1+$ppl1)*10} damage over $d.', 'Bleeding for $s1 damage every $t1 sec.');

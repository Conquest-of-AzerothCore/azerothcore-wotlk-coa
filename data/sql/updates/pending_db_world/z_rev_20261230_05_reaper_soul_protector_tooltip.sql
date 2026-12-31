-- Soul Protector 300553 (Reaper class talent): 22 magic resistance at level 60, but the text showed 43. The spell has a
-- spellbook tab, so the client's $m2 already holds its level scaling and $m2+$ppl2 counted it twice. The base 1 is
-- written out and only $ppl2 (0.35 per level) is read.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 300553;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(300553, 'Increases Armor contribution from items by $s1% and increases your magic resistances by ${1+$ppl2}.', NULL);

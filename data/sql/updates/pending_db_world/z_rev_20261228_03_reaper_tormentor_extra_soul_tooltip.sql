-- Tormentor 92147 (Reaper, Domination level 10 passive): adds the extra Tormented Soul below the unchanged Spell.dbc
-- text. Matches AscensionReaperTormentedSouls.cpp: one extra soul at 3 Reaped Souls, counted before Soulfused
-- Constitution doubles the total (4 stacks, or 8).
DELETE FROM `coa_client_spell_description` WHERE `ID` = 92147;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(92147, '|cFF66DDFFLevel 10 Passive|r\r\nConsuming |cFFFFFFFFSoul Infusion|r now reduces the cooldown of |cFFFFFFFFTormented Souls|r by $/1000;504558s1 sec.\r\n\r\nUsing |cFFFFFFFFTormented Souls|r with 3 |cff5ee2ffReaped Souls|r provides an additional charge.', NULL);

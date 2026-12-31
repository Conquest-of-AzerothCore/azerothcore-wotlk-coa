-- Reliquary of the Lost 500631 (Reaper): melee abilities launch the stored Soul Bolts. Values match
-- AscensionReaperReliquary.cpp: 60 degrees, 15 yards, one bolt per 0.5 sec, 6 sec. The damage formula is unchanged.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 500631;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(500631, 'Store |cff5ee2ffReaped Souls|r in your weapon and transform their energy into |cFFFFFFFFSoul Bolts|r.\r\n\r\nFor 6 sec, each melee ability you use launches one |cFFFFFFFFSoul Bolt|r at the enemy struck and all enemies in front of you within 15 yards, up to once every 0.5 sec, dealing ${$500627m1*$<scalingbp>+$AP*.4} Shadowfrost Damage. Unused |cFFFFFFFFSoul Bolts|r launch on their own before the time ends.\r\n\r\nConsumes |cff5ee2ffReaped Souls|r and |cff5ee2ffSoul Infusion|r.', NULL);

-- Thrown (176) SkillRaceClassInfo 233 also allows Primalist (class 31, bit 30 = 1073741824) without dropping other classes
-- DBC base row 233 ClassMask = 2568 (0x00000A08); with Primalist bit 30 = 2568 + 1073741824 = 1073744392
INSERT IGNORE INTO `skillraceclassinfo_dbc` (`ID`, `SkillID`, `RaceMask`, `ClassMask`, `Flags`, `MinLevel`, `SkillTierID`, `SkillCostIndex`) VALUES
(233, 176, -1, 1073744392, 128, 0, 0, 0);
UPDATE `skillraceclassinfo_dbc` SET `ClassMask` = IF((`ClassMask` & 1073741824) = 0, `ClassMask` + 1073741824, `ClassMask`) WHERE `ID` = 233;

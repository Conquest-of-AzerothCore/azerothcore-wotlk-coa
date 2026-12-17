-- Hour of Twilight (255275) has no SkillLineAbility row, so the client files it under General instead of
-- Corruption (#14603). The talent (CharacterAdvancement 33953) sits in Tab 65 (Corruption) with Corrupting
-- Whispers (CharacterAdvancement 4041), whose spell 92130 is in SkillLine 89 (Corruption) through row 24176. The
-- client only places a spell into a tab through an existing row, so an unused row is repurposed, as for Gatling
-- Gun (#13642, row 845). Row 846 duplicates row 12778: both map Disengage (781) in SkillLine 50 with ClassMask 512
-- and differ only in MinSkillLineRank (1 against 0), which AcquireMethod 0 ignores, and row 10136 also covers
-- spell 781, so it keeps its tab.
DELETE FROM `skilllineability_dbc` WHERE `ID` = 846;
INSERT INTO `skilllineability_dbc` (`ID`, `SkillLine`, `Spell`, `RaceMask`, `ClassMask`, `ExcludeRace`,
    `ExcludeClass`, `MinSkillLineRank`, `SupercededBySpell`, `AcquireMethod`, `TrivialSkillLineRankHigh`,
    `TrivialSkillLineRankLow`, `CharacterPoints_1`, `CharacterPoints_2`) VALUES
(846, 89, 255275, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0);

CREATE TABLE IF NOT EXISTS `coa_client_skill_line_ability` (
    `ID` INT UNSIGNED NOT NULL,
    `SkillLine` INT UNSIGNED NOT NULL,
    PRIMARY KEY (`ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

DELETE FROM `coa_client_skill_line_ability` WHERE `ID` = 846;
INSERT INTO `coa_client_skill_line_ability` (`ID`, `SkillLine`) VALUES
(846, 89);

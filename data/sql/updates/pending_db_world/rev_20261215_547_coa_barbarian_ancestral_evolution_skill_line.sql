-- Ancestral Evolution (806229) is a Barbarian Ancestry spell whose siblings, such as Thane's Guard (800132, row
-- 86199) and War Cry (500995, row 86130), sit in SkillLine 47 (Ancestry). It had no SkillLineAbility row, so the
-- client filed it under the General spellbook tab (#14252). The client only places a spell into a tab through an
-- existing row, so an unused row is repurposed, as for Gatling Gun (#13642, row 845). Row 832 duplicates row
-- 12792: both map Wing Clip (2974) in SkillLine 50 with ClassMask 512 and differ only in MinSkillLineRank (1
-- against 0), which AcquireMethod 0 ignores, and row 10137 also covers spell 2974, so it keeps its tab.
DELETE FROM `skilllineability_dbc` WHERE `ID` = 832;
INSERT INTO `skilllineability_dbc` (`ID`, `SkillLine`, `Spell`, `RaceMask`, `ClassMask`, `ExcludeRace`,
    `ExcludeClass`, `MinSkillLineRank`, `SupercededBySpell`, `AcquireMethod`, `TrivialSkillLineRankHigh`,
    `TrivialSkillLineRankLow`, `CharacterPoints_1`, `CharacterPoints_2`) VALUES
(832, 47, 806229, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0);

CREATE TABLE IF NOT EXISTS `coa_client_skill_line_ability` (
    `ID` INT UNSIGNED NOT NULL,
    `SkillLine` INT UNSIGNED NOT NULL,
    PRIMARY KEY (`ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

DELETE FROM `coa_client_skill_line_ability` WHERE `ID` = 832;
INSERT INTO `coa_client_skill_line_ability` (`ID`, `SkillLine`) VALUES
(832, 47);

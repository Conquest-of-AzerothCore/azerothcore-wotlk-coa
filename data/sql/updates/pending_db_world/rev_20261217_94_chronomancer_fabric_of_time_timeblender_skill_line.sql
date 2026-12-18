-- Fabric of Time, Timeblender (572378) replaces Fabric of Time (806299) for the Time specialization once Timeblender
-- (555737) is learned (AscensionTalentReplacementData.h), but it has no SkillLineAbility row, so the spellbook lists it
-- under General instead of the Chronomancer Time section (#16091). 806299 (row 89665) and the other Time abilities use
-- SkillLine 81.
-- The client only moves a spell into a tab when an existing SkillLineAbility row is overwritten, and no row with a
-- missing spell is left, so row 840 is reused: it maps Mongoose Bite (1495) to SkillLine 50 for ClassMask 512 only,
-- while row 10135 maps the same spell to the same SkillLine for every class, so Mongoose Bite keeps its tab.
DELETE FROM `skilllineability_dbc` WHERE `ID` = 840;
INSERT INTO `skilllineability_dbc` (`ID`, `SkillLine`, `Spell`, `RaceMask`, `ClassMask`, `ExcludeRace`, `ExcludeClass`, `MinSkillLineRank`, `SupercededBySpell`, `AcquireMethod`, `TrivialSkillLineRankHigh`, `TrivialSkillLineRankLow`, `CharacterPoints_1`, `CharacterPoints_2`) VALUES
(840, 81, 572378, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0);

CREATE TABLE IF NOT EXISTS `coa_client_skill_line_ability` (
    `ID` INT UNSIGNED NOT NULL,
    `SkillLine` INT UNSIGNED NOT NULL,
    PRIMARY KEY (`ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

DELETE FROM `coa_client_skill_line_ability` WHERE `ID` = 840;
INSERT INTO `coa_client_skill_line_ability` (`ID`, `SkillLine`) VALUES
(840, 81);

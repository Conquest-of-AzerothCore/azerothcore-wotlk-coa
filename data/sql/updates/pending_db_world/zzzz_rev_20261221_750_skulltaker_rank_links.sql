-- Skulltaker ranks 1, 8 and 9 name spell 805665 as their next rank, which is not in Spell.dbc, so
-- Player::SendUnlearnSpells leaves the superseded ranks out and the client keeps offering rank 1 (#16500).
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (86272, 49969, 49970);
INSERT INTO `skilllineability_dbc` (`ID`, `SkillLine`, `Spell`, `RaceMask`, `ClassMask`, `ExcludeRace`,
    `ExcludeClass`, `MinSkillLineRank`, `SupercededBySpell`, `AcquireMethod`, `TrivialSkillLineRankHigh`,
    `TrivialSkillLineRankLow`, `CharacterPoints_1`, `CharacterPoints_2`) VALUES
(86272, 64, 800168, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(49969, 64, 803899, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(49970, 64, 803900, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0);

DELETE FROM `coa_client_skill_line_ability` WHERE `ID` IN (86272, 49969, 49970);
INSERT INTO `coa_client_skill_line_ability` (`ID`, `SkillLine`) VALUES
(86272, 64),
(49969, 64),
(49970, 64);

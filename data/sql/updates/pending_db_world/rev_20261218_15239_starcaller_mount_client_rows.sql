-- Stream the Starcaller mount SkillLineAbility rows to the client, so it uses the faction race masks of
-- rev_20261208_15239: Huntress Saber (row 20077) for every Alliance race, Moonchaser Kodo (row 24763) for every
-- Horde race. Without them the client keeps the DBC masks and hides the Kodo from every Horde race but Tauren.
DELETE FROM `coa_client_skill_line_ability` WHERE `ID` IN (20077, 24763);
INSERT INTO `coa_client_skill_line_ability` (`ID`, `SkillLine`) VALUES
(20077, 93),
(24763, 93);

-- Hellstorm (802342) is a Hellfire talent (CharacterAdvancement 34100, Tab 46), but SkillLineAbility row 22140
-- files it under SkillLine 66 (Defiance). Publish the row with SkillLine 65 (Hellfire) (#5280).
DELETE FROM `coa_client_skill_line_ability` WHERE `ID` = 22140;
INSERT INTO `coa_client_skill_line_ability` (`ID`, `SkillLine`) VALUES
(22140, 65);

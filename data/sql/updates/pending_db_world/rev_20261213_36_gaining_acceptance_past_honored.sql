-- #14411: Gaining Acceptance can be turned in past Honored, as players report from Ascension (maintainer decision
-- 2026-12-13); the Friendly minimum stays.
UPDATE `quest_template_addon` SET `RequiredMaxRepFaction` = 0, `RequiredMaxRepValue` = 0
WHERE `ID` = 13662 AND `RequiredMaxRepFaction` = 59 AND `RequiredMaxRepValue` = 9000;

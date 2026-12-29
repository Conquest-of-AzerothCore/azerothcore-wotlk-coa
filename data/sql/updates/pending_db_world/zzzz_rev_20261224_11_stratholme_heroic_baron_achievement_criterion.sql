-- Stratholme Heroic: Baron Rivendare (18496) has no criterion in Achievement_Criteria.dbc, so it could never complete:
-- 35696 is missing between 35695 and 35697. It is added here like its Mythic version 36092. The client does not have
-- this criterion.
DELETE FROM `achievement_criteria_dbc` WHERE `ID` = 35696;
INSERT INTO `achievement_criteria_dbc` (`ID`, `Achievement_Id`, `Type`, `Asset_Id`, `Quantity`, `Description_Lang_enUS`,
  `Description_Lang_Mask`, `Ui_Order`) VALUES
(35696, 18496, 0, 10440, 1, 'Defeated: Baron Rivendare in Stratholme Heroic:', 16712190, 1);

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 35696 AND `type` = 12;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(35696, 12, 1, 0, '');

-- Two classic dungeon boss achievements have no criterion in Achievement_Criteria.dbc, so they could never complete.
-- Stratholme Heroic: Baron Rivendare (18496): its criterion 35696 is missing between 35695 and 35697. It is added here
-- like its Mythic version 36092. The client does not have this criterion.
-- Maraudon - Pristine Waters Mythic: Princess Theradras (143706): its criterion 143706 belongs to Zul'Farrak Mythic:
-- Chief Ukorz Sandscalp (143705) instead, which then needed both bosses. It moves to its own achievement.
DELETE FROM `achievement_criteria_dbc` WHERE `ID` IN (35696, 143706);
INSERT INTO `achievement_criteria_dbc` (`ID`, `Achievement_Id`, `Type`, `Asset_Id`, `Quantity`, `Description_Lang_enUS`,
  `Description_Lang_Mask`, `Ui_Order`) VALUES
(35696, 18496, 0, 10440, 1, 'Defeated: Baron Rivendare in Stratholme Heroic:', 16712190, 1),
(143706, 143706, 0, 12201, 1, 'Princess Theradras', 16712190, 1);

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 35696 AND `type` = 12;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(35696, 12, 1, 0, '');

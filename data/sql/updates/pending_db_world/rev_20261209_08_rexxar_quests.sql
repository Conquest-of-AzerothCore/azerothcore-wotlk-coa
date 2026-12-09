UPDATE `quest_template` SET `QuestLevel` = 6 WHERE `ID` IN (1660007, 1660008, 1660039);

UPDATE `quest_poi` SET `ObjectiveIndex` = 4 WHERE (`QuestID`, `id`) IN ((17001, 1), (1660059, 1), (1660059, 2));

UPDATE `quest_poi` SET `ObjectiveIndex` = -1 WHERE (`QuestID`, `id`) IN ((17001, 0));

UPDATE `quest_poi` SET `ObjectiveIndex` = 5 WHERE (`QuestID`, `id`) IN ((1660059, 3));

UPDATE `quest_poi` SET `ObjectiveIndex` = 6 WHERE (`QuestID`, `id`) IN ((1660059, 4));

UPDATE `quest_poi` SET `WorldMapAreaId` = 30 WHERE (`QuestID`, `id`) IN ((17001, 0));

DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((17001, 1, 1), (17001, 1, 2), (17001, 1, 3), (1660059, 4, 3));
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(17001, 1, 1, -8995, -515, NULL),
(17001, 1, 2, -8995, -655, NULL),
(17001, 1, 3, -9100, -655, NULL),
(1660059, 4, 3, -9480, -80, NULL);

UPDATE `quest_poi_points` SET `X` = -9535 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 1, 0), (1660059, 1, 3));

UPDATE `quest_poi_points` SET `X` = -9470 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 1, 1), (1660059, 1, 2));

UPDATE `quest_poi_points` SET `X` = -9450 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 2, 0), (1660059, 2, 3));

UPDATE `quest_poi_points` SET `X` = -9365 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 2, 1), (1660059, 2, 2));

UPDATE `quest_poi_points` SET `X` = -9540 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 3, 0), (1660059, 3, 3));

UPDATE `quest_poi_points` SET `X` = -9465 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 3, 1), (1660059, 3, 2));

UPDATE `quest_poi_points` SET `X` = -9410 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 4, 1), (1660059, 4, 2));

UPDATE `quest_poi_points` SET `X` = -9494 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((17001, 0, 0));

UPDATE `quest_poi_points` SET `X` = -9100 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((17001, 1, 0));

UPDATE `quest_poi_points` SET `X` = -9480 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 4, 0));

UPDATE `quest_poi_points` SET `Y` = 105 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 1, 0), (1660059, 1, 1));

UPDATE `quest_poi_points` SET `Y` = 35 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 1, 2), (1660059, 1, 3));

UPDATE `quest_poi_points` SET `Y` = -10 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 2, 0), (1660059, 2, 1));

UPDATE `quest_poi_points` SET `Y` = -95 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 2, 2), (1660059, 2, 3));

UPDATE `quest_poi_points` SET `Y` = 140 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 3, 0), (1660059, 3, 1));

UPDATE `quest_poi_points` SET `Y` = 55 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 3, 2), (1660059, 3, 3));

UPDATE `quest_poi_points` SET `Y` = 5 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 4, 0), (1660059, 4, 1));

UPDATE `quest_poi_points` SET `Y` = 84 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((17001, 0, 0));

UPDATE `quest_poi_points` SET `Y` = -515 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((17001, 1, 0));

UPDATE `quest_poi_points` SET `Y` = -80 WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((1660059, 4, 2));

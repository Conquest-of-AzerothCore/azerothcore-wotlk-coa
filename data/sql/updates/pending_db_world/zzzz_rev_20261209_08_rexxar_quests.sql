UPDATE `quest_template` SET `QuestLevel` = 6 WHERE `ID` IN (1660007, 1660008, 1660039);

DELETE FROM `quest_poi` WHERE `QuestID` IN (17001, 1660059);

INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(17001, 0, -1, 0, 30, 0, 0, 1, NULL),
(17001, 1, 4, 0, 30, 0, 0, 1, NULL),
(1660059, 0, -1, 0, 30, 0, 0, 1, NULL),
(1660059, 1, 4, 0, 30, 0, 0, 1, NULL),
(1660059, 2, 4, 0, 30, 0, 0, 1, NULL),
(1660059, 3, 5, 0, 30, 0, 0, 1, NULL),
(1660059, 4, 6, 0, 30, 0, 0, 1, NULL);

DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`) IN ((17001, 0), (17001, 1), (1660059, 1), (1660059, 2), (1660059, 3), (1660059, 4));

INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(17001, 0, 0, -9494, 84, NULL),
(17001, 1, 0, -9100, -515, NULL),
(17001, 1, 1, -8995, -515, NULL),
(17001, 1, 2, -8995, -655, NULL),
(17001, 1, 3, -9100, -655, NULL),
(1660059, 1, 0, -9535, 105, NULL),
(1660059, 1, 1, -9470, 105, NULL),
(1660059, 1, 2, -9470, 35, NULL),
(1660059, 1, 3, -9535, 35, NULL),
(1660059, 2, 0, -9450, -10, NULL),
(1660059, 2, 1, -9365, -10, NULL),
(1660059, 2, 2, -9365, -95, NULL),
(1660059, 2, 3, -9450, -95, NULL),
(1660059, 3, 0, -9540, 140, NULL),
(1660059, 3, 1, -9465, 140, NULL),
(1660059, 3, 2, -9465, 55, NULL),
(1660059, 3, 3, -9540, 55, NULL),
(1660059, 4, 0, -9480, 5, NULL),
(1660059, 4, 1, -9410, 5, NULL),
(1660059, 4, 2, -9410, -80, NULL),
(1660059, 4, 3, -9480, -80, NULL);

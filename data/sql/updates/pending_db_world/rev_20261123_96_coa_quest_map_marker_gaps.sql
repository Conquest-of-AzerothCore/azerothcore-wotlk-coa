-- Quest map markers missing for four Auberdine quests (turn-in only), for the Offering Bowl in Communion Banquet,
-- and the Vulture Egg area of No Place for Scavengers widened over the two nest spots placed on 2026-11-23
DELETE FROM `quest_poi` WHERE `QuestID` IN (1314, 255097, 255098, 500009);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(1314, 0, -1, 1, 42, 0, 0, 1),
(255097, 0, -1, 1, 42, 0, 0, 1),
(255098, 0, -1, 1, 381, 0, 0, 1),
(500009, 0, -1, 1, 42, 0, 0, 1);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (1314, 255097, 255098, 500009);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(1314, 0, 0, 7336, -747),
(255097, 0, 0, 6343, 562),
(255098, 0, 0, 10142, 2352),
(500009, 0, 0, 5455, 515);

DELETE FROM `quest_poi` WHERE `QuestID` = 1660016 AND `id` = 2;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(1660016, 2, 0, 1, 41, 0, 0, 1);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 1660016 AND `Idx1` = 2;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(1660016, 2, 0, 10833, 441);

DELETE FROM `quest_poi_points` WHERE `QuestID` = 1660073 AND `Idx1` = 2;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(1660073, 2, 0, 10140, 940),
(1660073, 2, 1, 10150, 900),
(1660073, 2, 2, 10185, 888),
(1660073, 2, 3, 10218, 895),
(1660073, 2, 4, 10215, 918),
(1660073, 2, 5, 10175, 962),
(1660073, 2, 6, 10150, 968);

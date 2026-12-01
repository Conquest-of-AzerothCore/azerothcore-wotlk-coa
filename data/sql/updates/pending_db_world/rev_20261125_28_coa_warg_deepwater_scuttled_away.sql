-- Warg Deepwater (1683) gives and takes The One That Scuttled Away (18175) and stands at his live spot on the
-- Thelsamar ferry pier (SuperTrack 21383), as on the live realm
DELETE FROM `creature_queststarter` WHERE `quest` = 18175;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(1683, 18175);
DELETE FROM `creature_questender` WHERE `quest` = 18175;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(1683, 18175);
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` = 1683;
DELETE FROM `quest_poi` WHERE `QuestID` = 18175 AND `id` = 1;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(18175, 1, -1, 0, 35, 0, 0, 1, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 18175 AND `Idx1` = 1;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(18175, 1, 0, -5218, -3113, 0);

UPDATE `creature` SET `position_x` = -5177.16, `position_y` = -3168.03, `position_z` = 303.323, `areaId` = 144 WHERE `guid` = 8220 AND `id` = 1683;
UPDATE `quest_poi_points` SET `X` = -5177, `Y` = -3168 WHERE `QuestID` = 18175 AND `Idx1` = 1 AND `Idx2` = 0;

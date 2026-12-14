-- The Dark Iron War (303, #15700) and Defeat Nek'rosh (474, #15707) are Group quests (QuestInfoID 1) in the live
-- client cache (AscensionDB WDB captures); the server kept stock QuestInfoID 0.
UPDATE `quest_template` SET `QuestInfoID` = 1 WHERE `ID` IN (303, 474) AND `QuestInfoID` = 0;

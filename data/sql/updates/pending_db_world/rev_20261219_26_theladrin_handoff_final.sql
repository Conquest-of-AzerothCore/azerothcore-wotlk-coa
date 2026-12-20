-- Insert the handoff only for the original quest chain.
START TRANSACTION;
SELECT (
    EXISTS (SELECT 1 FROM `quest_template` WHERE `ID` = 85024 AND `RewardNextQuest` = 85029)
    AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID` = 85029 AND `RequiredNpcOrGo1` = 916183
        AND BINARY `QuestDescription` = 'I do not know whom, or what, the spirits speak of.\n\nIf such a conjuring were summoned by magic, surely its presence would have been apparent upon my return to Thel’dralor.\n\nPerhaps the spirits’ words are more literal, more tangible than I have interpreted.\n\nSeek out Groundskeeper Theladrin. If there is anyone with deep knowledge of these ruins still alive… it would be him.')
    AND EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID` = 85029 AND `PrevQuestID` = 85024)
    AND EXISTS (SELECT 1 FROM `creature_questender` WHERE `id` = 916188 AND `quest` = 85024)
    AND EXISTS (SELECT 1 FROM `creature_queststarter` WHERE `id` = 916188 AND `quest` = 85029)
    AND NOT EXISTS (SELECT 1 FROM `creature_queststarter` WHERE `id` = 916183 AND `quest` = 85029)
    AND NOT EXISTS (SELECT 1 FROM `quest_template` WHERE `ID` = 1844325)
    AND NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID` = 1844325)
    AND NOT EXISTS (SELECT 1 FROM `quest_offer_reward` WHERE `ID` = 1844325)
    AND NOT EXISTS (SELECT 1 FROM `creature_queststarter` WHERE `quest` = 1844325)
    AND NOT EXISTS (SELECT 1 FROM `creature_questender` WHERE `quest` = 1844325)
    AND NOT EXISTS (SELECT 1 FROM `quest_poi` WHERE `QuestID` = 1844325)
    AND NOT EXISTS (SELECT 1 FROM `quest_poi_points` WHERE `QuestID` = 1844325)
) INTO @handoff_ok;
REPLACE INTO `quest_template`
    (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `AllowableRaces`, `RewardNextQuest`,
     `LogTitle`, `LogDescription`, `QuestDescription`, `QuestCompletionLog`, `VerifiedBuild`)
SELECT 1844325, 2, `QuestLevel`, `MinLevel`, `QuestSortID`, `AllowableRaces`, 85029,
       'A Word with Theladrin', 'Speak with Groundskeeper Theladrin in the Remnants of Thel’dralor.',
       '<Aerithel falls silent.>$B$B<You should ask Groundskeeper Theladrin about the shining light. Look for him in the ruins southeast of the Heart.>', 'Speak with Groundskeeper Theladrin', 12340
FROM `quest_template` WHERE `ID` = 85029 AND @handoff_ok;
REPLACE INTO `quest_template_addon` (`ID`, `PrevQuestID`) SELECT 1844325, 85024 WHERE @handoff_ok;
REPLACE INTO `creature_queststarter` (`id`, `quest`) SELECT 916188, 1844325 WHERE @handoff_ok;
REPLACE INTO `creature_questender` (`id`, `quest`) SELECT 916183, 1844325 WHERE @handoff_ok;
REPLACE INTO `quest_offer_reward` (`ID`, `RewardText`) SELECT 1844325, 'Of course I have a moment. What does Aerithel need?' WHERE @handoff_ok;
REPLACE INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Flags`)
SELECT 1844325, 0, -1, 1, 181, 1 WHERE @handoff_ok;
REPLACE INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`)
SELECT 1844325, 0, 0, 4372, -7184 WHERE @handoff_ok;
UPDATE `quest_template` SET `RewardNextQuest` = 1844325 WHERE `ID` = 85024 AND @handoff_ok;
UPDATE `quest_template_addon` SET `PrevQuestID` = 1844325 WHERE `ID` = 85029 AND @handoff_ok;
UPDATE `creature_queststarter` SET `id` = 916183 WHERE `quest` = 85029 AND `id` = 916188 AND @handoff_ok;
UPDATE `quest_template` SET `QuestDescription` = 'Filaria spoke with the dead? I’d all but given up hope of that.$B$BTell me what they said, $N. As near to their own words as you can.'
WHERE `ID` = 85029 AND @handoff_ok;
COMMIT;

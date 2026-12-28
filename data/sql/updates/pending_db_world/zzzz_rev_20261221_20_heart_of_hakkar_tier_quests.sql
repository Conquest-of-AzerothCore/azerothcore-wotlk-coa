-- The Heart of Hakkar: the Heroic, Mythic and Ascended hearts start quests 308183, 408183 and 208183, which had no
-- template. Titles, required hearts and rewards are the Dawnrise quest cache of 2026-09-01; Molthor's texts are the
-- Normal quest's. The Bloodforged heart started the Normal quest, which needs heart 19802, so accepting it destroyed the
-- Bloodforged one. No capture holds a Bloodforged quest: 508183 and its title are this server's own.
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardXPDifficulty`,
    `RewardMoneyDifficulty`, `StartItem`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`,
    `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardFactionID1`,
    `RewardFactionValue1`, `LogTitle`, `LogDescription`, `QuestDescription`, `RequiredItemId1`, `RequiredItemCount1`,
    `VerifiedBuild`) VALUES
(208183, 2, 60, 60, 19, 7, 6525, 219802, 219948, 1, 219950, 1, 219949, 1, 270, 7, 'Ascended: The Heart of Hakkar',
    'Bring the Heart of Hakkar to Molthor on Yojamba Isle.',
    'The Heart of Hakkar burns from within.  Although the Soulflayer is defeated, the kernel of his power yet remains in this cursed organ.',
    219802, 1, 12340),
(308183, 2, 60, 60, 19, 7, 6525, 319802, 319948, 1, 319950, 1, 319949, 1, 270, 7, 'Heroic: The Heart of Hakkar',
    'Bring the Heart of Hakkar to Molthor on Yojamba Isle.',
    'The Heart of Hakkar burns from within.  Although the Soulflayer is defeated, the kernel of his power yet remains in this cursed organ.',
    319802, 1, 12340),
(408183, 2, 60, 60, 19, 7, 6525, 1319802, 1319948, 1, 1319950, 1, 1319949, 1, 270, 7, 'Mythic: The Heart of Hakkar',
    'Bring the Heart of Hakkar to Molthor on Yojamba Isle.',
    'The Heart of Hakkar burns from within.  Although the Soulflayer is defeated, the kernel of his power yet remains in this cursed organ.',
    1319802, 1, 12340),
(508183, 2, 60, 60, 19, 7, 6525, 120498, 6019948, 1, 6019950, 1, 6019949, 1, 270, 7, 'Bloodforged: The Heart of Hakkar',
    'Bring the Heart of Hakkar to Molthor on Yojamba Isle.',
    'The Heart of Hakkar burns from within.  Although the Soulflayer is defeated, the kernel of his power yet remains in this cursed organ.',
    120498, 1, 0)
ON DUPLICATE KEY UPDATE `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`),
    `MinLevel` = VALUES(`MinLevel`), `QuestSortID` = VALUES(`QuestSortID`),
    `RewardXPDifficulty` = VALUES(`RewardXPDifficulty`), `RewardMoneyDifficulty` = VALUES(`RewardMoneyDifficulty`),
    `StartItem` = VALUES(`StartItem`), `RewardChoiceItemID1` = VALUES(`RewardChoiceItemID1`),
    `RewardChoiceItemQuantity1` = VALUES(`RewardChoiceItemQuantity1`),
    `RewardChoiceItemID2` = VALUES(`RewardChoiceItemID2`),
    `RewardChoiceItemQuantity2` = VALUES(`RewardChoiceItemQuantity2`),
    `RewardChoiceItemID3` = VALUES(`RewardChoiceItemID3`),
    `RewardChoiceItemQuantity3` = VALUES(`RewardChoiceItemQuantity3`), `RewardFactionID1` = VALUES(`RewardFactionID1`),
    `RewardFactionValue1` = VALUES(`RewardFactionValue1`), `LogTitle` = VALUES(`LogTitle`),
    `LogDescription` = VALUES(`LogDescription`), `QuestDescription` = VALUES(`QuestDescription`),
    `RequiredItemId1` = VALUES(`RequiredItemId1`), `RequiredItemCount1` = VALUES(`RequiredItemCount1`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `quest_template_addon` WHERE `ID` IN (208183, 308183, 408183, 508183);
INSERT INTO `quest_template_addon` (`ID`, `ProvidedItemCount`) VALUES
(208183, 1),
(308183, 1),
(408183, 1),
(508183, 1);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (208183, 308183, 408183, 508183);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(208183, 'Ah, the Heart of Hakkar.  So the Soulflayer has been slain!  Our world is saved!$B$B$N, your service to us cannot be overstated.  You truly are a hero of this realm!', 0),
(308183, 'Ah, the Heart of Hakkar.  So the Soulflayer has been slain!  Our world is saved!$B$B$N, your service to us cannot be overstated.  You truly are a hero of this realm!', 0),
(408183, 'Ah, the Heart of Hakkar.  So the Soulflayer has been slain!  Our world is saved!$B$B$N, your service to us cannot be overstated.  You truly are a hero of this realm!', 0),
(508183, 'Ah, the Heart of Hakkar.  So the Soulflayer has been slain!  Our world is saved!$B$B$N, your service to us cannot be overstated.  You truly are a hero of this realm!', 0);

DELETE FROM `quest_request_items` WHERE `ID` IN (208183, 308183, 408183, 508183);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(208183, 1, 0, '$N, the reek of an evil soul surrounds you.  Have you been cursed by the Soulflayer?', 0),
(308183, 1, 0, '$N, the reek of an evil soul surrounds you.  Have you been cursed by the Soulflayer?', 0),
(408183, 1, 0, '$N, the reek of an evil soul surrounds you.  Have you been cursed by the Soulflayer?', 0),
(508183, 1, 0, '$N, the reek of an evil soul surrounds you.  Have you been cursed by the Soulflayer?', 0);

DELETE FROM `creature_questender` WHERE `id` = 14875 AND `quest` IN (208183, 308183, 408183, 508183);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(14875, 208183),
(14875, 308183),
(14875, 408183),
(14875, 508183);

DELETE FROM `quest_poi` WHERE `QuestID` IN (208183, 308183, 408183, 508183);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`,
    `VerifiedBuild`) VALUES
(208183, 0, 4, 0, 37, 0, 0, 1, 0),
(208183, 1, -1, 0, 37, 0, 0, 1, 0),
(308183, 0, 4, 0, 37, 0, 0, 1, 0),
(308183, 1, -1, 0, 37, 0, 0, 1, 0),
(408183, 0, 4, 0, 37, 0, 0, 1, 0),
(408183, 1, -1, 0, 37, 0, 0, 1, 0),
(508183, 0, -1, 0, 37, 0, 0, 1, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (208183, 308183, 408183, 508183);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(208183, 0, 0, -11787, -1649, 0),
(208183, 1, 0, -11812, 1261, 0),
(308183, 0, 0, -11787, -1649, 0),
(308183, 1, 0, -11812, 1261, 0),
(408183, 0, 0, -11787, -1649, 0),
(408183, 1, 0, -11812, 1261, 0),
(508183, 0, 0, -11812, 1261, 0);

UPDATE `item_template` SET `startquest` = 508183 WHERE `entry` = 120498;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 14875 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
    `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
    `target_y`, `target_z`, `target_o`, `comment`) VALUES
(14875, 0, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 5, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Molthor - On Gossip Hello - Play Emote 4'),
(14875, 0, 1, 4, 20, 0, 100, 512, 8183, 0, 0, 0, 0, 0, 53, 1, 14875, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Molthor - On Quest \'The Heart of Hakkar\' Finished - Start Waypoint'),
(14875, 0, 2, 0, 40, 0, 100, 512, 11, 14875, 0, 0, 0, 0, 80, 1487500, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Molthor - On Waypoint 12 Reached - Run Script'),
(14875, 0, 3, 0, 40, 0, 100, 512, 11, 14875, 0, 0, 0, 0, 54, 39000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Molthor - On Waypoint 12 Reached - Pause Waypoint'),
(14875, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 0, 0, 0, 10, 436, 15076, 0, 0, 0, 0, 0, 0,
    'Molthor - On Quest \'The Heart of Hakkar\' Finished - Set Data 0 0'),
(14875, 0, 5, 4, 20, 0, 100, 512, 208183, 0, 0, 0, 0, 0, 53, 1, 14875, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Molthor - On Quest \'Ascended: The Heart of Hakkar\' Finished - Start Waypoint'),
(14875, 0, 6, 4, 20, 0, 100, 512, 308183, 0, 0, 0, 0, 0, 53, 1, 14875, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Molthor - On Quest \'Heroic: The Heart of Hakkar\' Finished - Start Waypoint'),
(14875, 0, 7, 4, 20, 0, 100, 512, 408183, 0, 0, 0, 0, 0, 53, 1, 14875, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Molthor - On Quest \'Mythic: The Heart of Hakkar\' Finished - Start Waypoint'),
(14875, 0, 8, 4, 20, 0, 100, 512, 508183, 0, 0, 0, 0, 0, 53, 1, 14875, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Molthor - On Quest \'Bloodforged: The Heart of Hakkar\' Finished - Start Waypoint');

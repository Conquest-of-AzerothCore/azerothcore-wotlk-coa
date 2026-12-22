-- Prestige: Battlegrounds, Dungeons and Open World (80954-80956) had empty progress and turn-in windows at Chromie.
-- No source keeps the realm's wording (quest cache, AscensionES, Exiles export): this text is newly written.
DELETE FROM `quest_offer_reward` WHERE `ID` IN (80954, 80955, 80956);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`,
  `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(80954, 0, 0, 0, 0, 0, 0, 0, 0, 'You did it, $N! Max level again, and five battlegrounds behind you. I have your runes and tokens right here. Whenever you''re ready to do it all over again, just ask.', 0),
(80955, 0, 0, 0, 0, 0, 0, 0, 0, 'Welcome back, $N! You made it to max level again and cleared five dungeons on the way. These runes and tokens are yours. Come and see me if you''d like another go.', 0),
(80956, 0, 0, 0, 0, 0, 0, 0, 0, 'There you are, $N! Back at max level, with 25 world quests done along the way. Here are your runes and tokens. If you ever want to start over again, you know where to find me.', 0);

DELETE FROM `quest_request_items` WHERE `ID` IN (80954, 80955, 80956);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(80954, 0, 0, 'How is the leveling going, $N? Come back once you''ve reached max level and finished five battlegrounds.', 0),
(80955, 0, 0, 'How is the leveling going, $N? Come back once you''ve reached max level and finished five dungeons.', 0),
(80956, 0, 0, 'How is the leveling going, $N? Come back once you''ve reached max level and finished 25 world quests.', 0);
